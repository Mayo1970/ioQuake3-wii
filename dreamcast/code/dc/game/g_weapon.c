/* g_weapon.c; an early g_weapon with rand spreads, reward counters in persistant and no kamikaze or nailgun. */
#include "g_local.h"

#define MACHINEGUN_SPREAD 200
#define MACHINEGUN_DAMAGE 7
#define MACHINEGUN_TEAM_DAMAGE 5
#define DEFAULT_SHOTGUN_DAMAGE 10
#define MAX_RAIL_HITS 4

static float s_quadFactor;
static vec3_t forward, right, up;
static vec3_t muzzle;

void Weapon_Gauntlet(gentity_t *ent) {
    (void)ent;
}

qboolean CheckGauntletAttack(gentity_t *ent) {
    trace_t tr;
    vec3_t end;
    gentity_t *tent;
    gentity_t *traceEnt;
    int damage;

    AngleVectors(ent->client->ps.viewangles, forward, right, up);

    CalcMuzzlePoint(ent, forward, right, up, muzzle);

    VectorMA(muzzle, 32, forward, end);

    trap_Trace(&tr, muzzle, NULL, NULL, end, ent->s.number, MASK_SHOT);
    if (tr.surfaceFlags & SURF_NOIMPACT) {
        return qfalse;
    }

    traceEnt = &g_entities[tr.entityNum];

    if (traceEnt->takedamage && traceEnt->client) {
        tent = G_TempEntity(tr.endpos, EV_MISSILE_HIT);
        tent->s.otherEntityNum = traceEnt->s.number;
        tent->s.eventParm = DirToByte(tr.plane.normal);
        tent->s.weapon = ent->s.weapon;
    }

    if (!traceEnt->takedamage) {
        return qfalse;
    }

    if (ent->client->ps.powerups[PW_QUAD]) {
        G_AddEvent(ent, EV_POWERUP_QUAD, 0);
        s_quadFactor = g_quadfactor.value;
    } else {
        s_quadFactor = 1;
    }

    damage = 50 * s_quadFactor;
    G_Damage(traceEnt, ent, ent, forward, tr.endpos, damage, 0, MOD_GAUNTLET);

    return qtrue;
}

void SnapVectorTowards(vec3_t v, vec3_t to) {
    int i;

    for (i = 0; i < 3; i++) {
        if (to[i] <= v[i]) {
            v[i] = (int)v[i];
        } else {
            v[i] = (int)v[i] + 1;
        }
    }
}

void Bullet_Fire(gentity_t *ent, float spread, int damage) {
    trace_t tr;
    vec3_t end;
    float r;
    float u;
    gentity_t *tent;
    gentity_t *traceEnt;

    damage *= s_quadFactor;

    r = crandom() * spread;
    u = crandom() * spread;
    VectorMA(muzzle, 8192, forward, end);
    VectorMA(end, r, right, end);
    VectorMA(end, u, up, end);

    trap_Trace(&tr, muzzle, NULL, NULL, end, ent->s.number, MASK_SHOT);
    if (tr.surfaceFlags & SURF_NOIMPACT) {
        return;
    }

    traceEnt = &g_entities[tr.entityNum];

    SnapVectorTowards(tr.endpos, muzzle);

    if (traceEnt->takedamage && traceEnt->client) {
        tent = G_TempEntity(tr.endpos, EV_BULLET_HIT_FLESH);
        tent->s.eventParm = traceEnt->s.number;
        if (LogAccuracyHit(traceEnt, ent)) {
            ent->client->ps.persistant[PERS_ACCURACY_HITS]++;
        }
    } else {
        tent = G_TempEntity(tr.endpos, EV_BULLET_HIT_WALL);
        tent->s.eventParm = DirToByte(tr.plane.normal);
    }
    tent->s.otherEntityNum = ent->s.number;

    if (traceEnt->takedamage) {
        G_Damage(traceEnt, ent, ent, forward, tr.endpos, damage, 0, MOD_MACHINEGUN);
    }
}

void BFG_Fire(gentity_t *ent) {
    gentity_t *m;

    m = fire_bfg(ent, muzzle, forward);
    m->damage *= s_quadFactor;
    m->splashDamage *= s_quadFactor;
}

qboolean ShotgunPellet(vec3_t start, vec3_t end, gentity_t *ent) {
    trace_t tr;
    int damage;
    gentity_t *traceEnt;

    trap_Trace(&tr, start, NULL, NULL, end, ent->s.number, MASK_SHOT);
    traceEnt = &g_entities[tr.entityNum];

    if (tr.surfaceFlags & SURF_NOIMPACT) {
        return qfalse;
    }

    if (traceEnt->takedamage) {
        damage = DEFAULT_SHOTGUN_DAMAGE * s_quadFactor;
        G_Damage(traceEnt, ent, ent, forward, tr.endpos, damage, 0, MOD_SHOTGUN);
        if (LogAccuracyHit(traceEnt, ent)) {
            return qtrue;
        }
    }
    return qfalse;
}

void ShotgunPattern(vec3_t origin, vec3_t origin2, int seed, gentity_t *ent) {
    int i;
    float r, u;
    vec3_t end;
    vec3_t forward, right, up;
    int oldScore;
    qboolean hitClient = qfalse;

    (void)seed;
    VectorNormalize2(origin2, forward);
    PerpendicularVector(right, forward);
    CrossProduct(forward, right, up);

    oldScore = ent->client->ps.persistant[PERS_SCORE];
    (void)oldScore;

    for (i = 0; i < DEFAULT_SHOTGUN_COUNT; i++) {
        r = crandom() * DEFAULT_SHOTGUN_SPREAD;
        u = crandom() * DEFAULT_SHOTGUN_SPREAD;
        VectorMA(origin, 8192, forward, end);
        VectorMA(end, r, right, end);
        VectorMA(end, u, up, end);
        if (ShotgunPellet(origin, end, ent) && !hitClient) {
            hitClient = qtrue;
            ent->client->ps.persistant[PERS_ACCURACY_HITS]++;
        }
    }
}

void weapon_supershotgun_fire(gentity_t *ent) {
    gentity_t *tent;

    tent = G_TempEntity(muzzle, EV_SHOTGUN);
    VectorScale(forward, 4096, tent->s.origin2);
    SnapVector(tent->s.origin2);
    tent->s.eventParm = rand() & 255;
    tent->s.otherEntityNum = ent->s.number;

    ShotgunPattern(tent->s.pos.trBase, tent->s.origin2, tent->s.eventParm, ent);
}

void weapon_grenadelauncher_fire(gentity_t *ent) {
    gentity_t *m;

    forward[2] += 0.2f;
    VectorNormalize(forward);

    m = fire_grenade(ent, muzzle, forward);
    m->damage *= s_quadFactor;
    m->splashDamage *= s_quadFactor;
}

void Weapon_RocketLauncher_Fire(gentity_t *ent) {
    gentity_t *m;

    m = fire_rocket(ent, muzzle, forward);
    m->damage *= s_quadFactor;
    m->splashDamage *= s_quadFactor;
}

void Weapon_Plasmagun_Fire(gentity_t *ent) {
    gentity_t *m;

    m = fire_plasma(ent, muzzle, forward);
    m->damage *= s_quadFactor;
    m->splashDamage *= s_quadFactor;
}

void weapon_railgun_fire(gentity_t *ent) {
    vec3_t end;
    trace_t trace;
    gentity_t *tent;
    gentity_t *traceEnt;
    int damage;
    int i;
    int hits;
    int unlinked;
    gentity_t *unlinkedEntities[MAX_RAIL_HITS];

    damage = 100 * s_quadFactor;

    VectorMA(muzzle, 8192, forward, end);

    unlinked = 0;
    hits = 0;
    do {
        trap_Trace(&trace, muzzle, NULL, NULL, end, ent->s.number, MASK_SHOT);
        if (trace.entityNum >= ENTITYNUM_MAX_NORMAL) {
            break;
        }
        traceEnt = &g_entities[trace.entityNum];
        if (traceEnt->takedamage) {
            if (LogAccuracyHit(traceEnt, ent)) {
                hits++;
            }
            G_Damage(traceEnt, ent, ent, forward, trace.endpos, damage, 0, MOD_RAILGUN);
        }
        if (trace.contents & CONTENTS_SOLID) {
            break;
        }
        trap_UnlinkEntity(traceEnt);
        unlinkedEntities[unlinked] = traceEnt;
        unlinked++;
    } while (unlinked < MAX_RAIL_HITS);

    for (i = 0; i < unlinked; i++) {
        trap_LinkEntity(unlinkedEntities[i]);
    }

    SnapVectorTowards(trace.endpos, muzzle);

    tent = G_TempEntity(trace.endpos, EV_RAILTRAIL);

    tent->s.clientNum = ent->s.clientNum;

    VectorCopy(muzzle, tent->s.origin2);
    VectorMA(tent->s.origin2, 4, right, tent->s.origin2);
    VectorMA(tent->s.origin2, -1, up, tent->s.origin2);

    if (trace.surfaceFlags & SURF_NOIMPACT) {
        tent->s.eventParm = 255;
    } else {
        tent->s.eventParm = DirToByte(trace.plane.normal);
    }
    tent->s.clientNum = ent->s.clientNum;

    if (hits == 0) {
        ent->client->accurateCount = 0;
    } else {
        ent->client->accurateCount += hits;
        if (ent->client->accurateCount >= 2) {
            ent->client->accurateCount -= 2;
            ent->client->ps.persistant[PERS_REWARD_COUNT]++;
            ent->client->ps.persistant[PERS_REWARD] = REWARD_IMPRESSIVE;
            ent->client->ps.persistant[PERS_IMPRESSIVE_COUNT]++;
            ent->client->ps.eFlags &= ~(EF_AWARD_IMPRESSIVE | EF_AWARD_EXCELLENT | EF_AWARD_GAUNTLET);
            ent->client->ps.eFlags |= EF_AWARD_IMPRESSIVE;
            ent->client->rewardTime = level.time + REWARD_SPRITE_TIME;
        }
        ent->client->ps.persistant[PERS_ACCURACY_HITS]++;
    }
}

void Weapon_GrapplingHook_Fire(gentity_t *ent) {
    if (!ent->client->fireHeld && !ent->client->hook) {
        fire_grapple(ent, muzzle, forward);
    }

    ent->client->fireHeld = qtrue;
}

void Weapon_HookFree(gentity_t *ent) {
    ent->parent->client->hook = NULL;
    ent->parent->client->ps.pm_flags &= ~PMF_GRAPPLE_PULL;
    G_FreeEntity(ent);
}

void Weapon_HookThink(gentity_t *ent) {
    if (ent->enemy) {
        vec3_t v, oldorigin;

        VectorCopy(ent->r.currentOrigin, oldorigin);
        v[0] = ent->enemy->r.currentOrigin[0] + (ent->enemy->r.mins[0] + ent->enemy->r.maxs[0]) * 0.5;
        v[1] = ent->enemy->r.currentOrigin[1] + (ent->enemy->r.mins[1] + ent->enemy->r.maxs[1]) * 0.5;
        v[2] = ent->enemy->r.currentOrigin[2] + (ent->enemy->r.mins[2] + ent->enemy->r.maxs[2]) * 0.5;
        SnapVectorTowards(v, oldorigin);

        G_SetOrigin(ent, v);
    }

    VectorCopy(ent->r.currentOrigin, ent->parent->client->ps.grapplePoint);
}

void Weapon_LightningFire(gentity_t *ent) {
    trace_t tr;
    vec3_t end;
    gentity_t *traceEnt, *tent;
    int damage;

    damage = 8 * s_quadFactor;

    VectorMA(muzzle, LIGHTNING_RANGE, forward, end);

    trap_Trace(&tr, muzzle, NULL, NULL, end, ent->s.number, MASK_SHOT);

    if (tr.entityNum == ENTITYNUM_NONE) {
        return;
    }

    traceEnt = &g_entities[tr.entityNum];

    if (traceEnt->takedamage && traceEnt->client) {
        tent = G_TempEntity(tr.endpos, EV_MISSILE_HIT);
        tent->s.otherEntityNum = traceEnt->s.number;
        tent->s.eventParm = DirToByte(tr.plane.normal);
        tent->s.weapon = ent->s.weapon;
        if (LogAccuracyHit(traceEnt, ent)) {
            ent->client->ps.persistant[PERS_ACCURACY_HITS]++;
        }
    } else if (!(tr.surfaceFlags & SURF_NOIMPACT)) {
        tent = G_TempEntity(tr.endpos, EV_MISSILE_MISS);
        tent->s.eventParm = DirToByte(tr.plane.normal);
    }

    if (traceEnt->takedamage) {
        G_Damage(traceEnt, ent, ent, forward, tr.endpos, damage, 0, MOD_LIGHTNING);
    }
}

qboolean LogAccuracyHit(gentity_t *target, gentity_t *attacker) {
    if (!target->takedamage) {
        return qfalse;
    }

    if (target == attacker) {
        return qfalse;
    }

    if (!target->client) {
        return qfalse;
    }

    if (!attacker->client) {
        return qfalse;
    }

    if (target->client->ps.stats[STAT_HEALTH] <= 0) {
        return qfalse;
    }

    if (OnSameTeam(target, attacker)) {
        return qfalse;
    }

    return qtrue;
}

void CalcMuzzlePoint(gentity_t *ent, vec3_t forward, vec3_t right, vec3_t up, vec3_t muzzlePoint) {
    (void)right;
    (void)up;
    VectorCopy(ent->s.pos.trBase, muzzlePoint);
    muzzlePoint[2] += ent->client->ps.viewheight;
    VectorMA(muzzlePoint, 14, forward, muzzlePoint);
    SnapVector(muzzlePoint);
}

void FireWeapon(gentity_t *ent) {
    if (ent->client->ps.powerups[PW_QUAD]) {
        s_quadFactor = g_quadfactor.value;
    } else {
        s_quadFactor = 1;
    }

    if (ent->s.weapon != WP_GRAPPLING_HOOK && ent->s.weapon != WP_GAUNTLET) {
        ent->client->ps.persistant[PERS_ACCURACY_SHOTS]++;
    }

    AngleVectors(ent->client->ps.viewangles, forward, right, up);

    CalcMuzzlePoint(ent, forward, right, up, muzzle);

    switch (ent->s.weapon) {
    case WP_GAUNTLET:
        Weapon_Gauntlet(ent);
        break;
    case WP_LIGHTNING:
        Weapon_LightningFire(ent);
        break;
    case WP_SHOTGUN:
        weapon_supershotgun_fire(ent);
        break;
    case WP_MACHINEGUN:
        if (g_gametype.integer != GT_TEAM) {
            Bullet_Fire(ent, MACHINEGUN_SPREAD, MACHINEGUN_DAMAGE);
        } else {
            Bullet_Fire(ent, MACHINEGUN_SPREAD, MACHINEGUN_TEAM_DAMAGE);
        }
        break;
    case WP_GRENADE_LAUNCHER:
        weapon_grenadelauncher_fire(ent);
        break;
    case WP_ROCKET_LAUNCHER:
        Weapon_RocketLauncher_Fire(ent);
        break;
    case WP_PLASMAGUN:
        Weapon_Plasmagun_Fire(ent);
        break;
    case WP_RAILGUN:
        weapon_railgun_fire(ent);
        break;
    case WP_BFG:
        BFG_Fire(ent);
        break;
    case WP_GRAPPLING_HOOK:
        Weapon_GrapplingHook_Fire(ent);
        break;
    default:
        break;
    }
}
