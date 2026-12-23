/* g_missile.c; the DC build has no metal-step impacts and no target_ent clears. */
#include "g_local.h"

#define MISSILE_PRESTEP_TIME 50

void G_BounceMissile(gentity_t *ent, trace_t *trace) {
    vec3_t velocity;
    float dot;
    int hitTime;

    hitTime = level.previousTime + (level.time - level.previousTime) * trace->fraction;
    BG_EvaluateTrajectoryDelta(&ent->s.pos, hitTime, velocity);
    dot = DotProduct(velocity, trace->plane.normal);
    VectorMA(velocity, -2 * dot, trace->plane.normal, ent->s.pos.trDelta);

    if (ent->s.eFlags & EF_BOUNCE_HALF) {
        VectorScale(ent->s.pos.trDelta, 0.65, ent->s.pos.trDelta);
        if (trace->plane.normal[2] > 0.2 && VectorLength(ent->s.pos.trDelta) < 40) {
            G_SetOrigin(ent, trace->endpos);
            return;
        }
    }

    VectorAdd(ent->r.currentOrigin, trace->plane.normal, ent->r.currentOrigin);
    VectorCopy(ent->r.currentOrigin, ent->s.pos.trBase);
    ent->s.pos.trTime = level.time;
}

void G_MissileImpact(gentity_t *ent, trace_t *trace) {
    gentity_t *other;
    qboolean hitClient = qfalse;

    other = &g_entities[trace->entityNum];

    if (!other->takedamage &&
        (ent->s.eFlags & (EF_BOUNCE | EF_BOUNCE_HALF))) {
        G_BounceMissile(ent, trace);
        G_AddEvent(ent, EV_GRENADE_BOUNCE, 0);
        return;
    }

    if (other->takedamage) {
        if (ent->damage) {
            vec3_t velocity;

            if (LogAccuracyHit(other, &g_entities[ent->r.ownerNum])) {
                g_entities[ent->r.ownerNum].client->ps.persistant[PERS_ACCURACY_HITS]++;
                hitClient = qtrue;
            }
            BG_EvaluateTrajectoryDelta(&ent->s.pos, level.time, velocity);
            if (VectorLength(velocity) == 0) {
                velocity[2] = 1;
            }
            G_Damage(other, ent, &g_entities[ent->r.ownerNum], velocity,
                        ent->s.origin, ent->damage,
                        0, ent->methodOfDeath);
        }
    }

    if (!strcmp(ent->classname, "hook")) {
        gentity_t *nent;
        vec3_t v;

        nent = G_Spawn();
        if (other->takedamage && other->client) {

            G_AddEvent(nent, EV_MISSILE_HIT, DirToByte(trace->plane.normal));
            nent->s.otherEntityNum = other->s.number;

            ent->enemy = other;

            v[0] = other->r.currentOrigin[0] + (other->r.mins[0] + other->r.maxs[0]) * 0.5;
            v[1] = other->r.currentOrigin[1] + (other->r.mins[1] + other->r.maxs[1]) * 0.5;
            v[2] = other->r.currentOrigin[2] + (other->r.mins[2] + other->r.maxs[2]) * 0.5;

            SnapVectorTowards(v, ent->s.pos.trBase);
        } else {
            VectorCopy(trace->endpos, v);
            G_AddEvent(nent, EV_MISSILE_MISS, DirToByte(trace->plane.normal));
            ent->enemy = NULL;
        }

        SnapVectorTowards(v, ent->s.pos.trBase);

        nent->freeAfterEvent = qtrue;
        nent->s.eType = ET_GENERAL;
        ent->s.eType = ET_GRAPPLE;

        G_SetOrigin(ent, v);
        G_SetOrigin(nent, v);

        ent->think = Weapon_HookThink;
        ent->nextthink = level.time + FRAMETIME;

        ent->parent->client->ps.pm_flags |= PMF_GRAPPLE_PULL;
        VectorCopy(ent->r.currentOrigin, ent->parent->client->ps.grapplePoint);

        trap_LinkEntity(ent);
        trap_LinkEntity(nent);

        return;
    }

    if (other->takedamage && other->client) {
        G_AddEvent(ent, EV_MISSILE_HIT, DirToByte(trace->plane.normal));
        ent->s.otherEntityNum = other->s.number;
    } else {
        G_AddEvent(ent, EV_MISSILE_MISS, DirToByte(trace->plane.normal));
    }

    ent->freeAfterEvent = qtrue;

    ent->s.eType = ET_GENERAL;

    SnapVectorTowards(trace->endpos, ent->s.pos.trBase);

    G_SetOrigin(ent, trace->endpos);

    if (ent->splashDamage) {
        if (G_RadiusDamage(trace->endpos, ent->parent, ent->splashDamage, ent->splashRadius,
                           other, ent->splashMethodOfDeath)) {
            if (!hitClient) {
                g_entities[ent->r.ownerNum].client->ps.persistant[PERS_ACCURACY_HITS]++;
            }
        }
    }

    trap_LinkEntity(ent);
}

void G_ExplodeMissile(gentity_t *ent) {
    vec3_t dir;
    vec3_t origin;

    BG_EvaluateTrajectory(&ent->s.pos, level.time, origin);
    SnapVector(origin);
    G_SetOrigin(ent, origin);

    dir[0] = dir[1] = 0;
    dir[2] = 1;

    ent->s.eType = ET_GENERAL;
    G_AddEvent(ent, EV_MISSILE_MISS, DirToByte(dir));

    ent->freeAfterEvent = qtrue;

    if (ent->splashDamage) {
        if (G_RadiusDamage(ent->r.currentOrigin, ent->parent, ent->splashDamage, ent->splashRadius, NULL,
                           ent->splashMethodOfDeath)) {
            g_entities[ent->r.ownerNum].client->ps.persistant[PERS_ACCURACY_HITS]++;
        }
    }

    trap_LinkEntity(ent);
}

void G_RunMissile(gentity_t *ent) {
    vec3_t origin;
    trace_t tr;

    BG_EvaluateTrajectory(&ent->s.pos, level.time, origin);

    trap_Trace(&tr, ent->r.currentOrigin, ent->r.mins, ent->r.maxs, origin,
                ent->r.ownerNum, ent->clipmask);

    VectorCopy(tr.endpos, ent->r.currentOrigin);

    if (tr.startsolid) {
        tr.fraction = 0;
    }

    trap_LinkEntity(ent);

    if (tr.fraction != 1) {
        if (tr.surfaceFlags & SURF_NOIMPACT) {
            if (ent->parent && ent->parent->client->hook == ent) {
                ent->parent->client->hook = NULL;
            }
            G_FreeEntity(ent);
            return;
        }
        G_MissileImpact(ent, &tr);
        if (ent->s.eType != ET_MISSILE) {
            return;
        }
    }
    G_RunThink(ent);
}

gentity_t *fire_plasma(gentity_t *self, vec3_t start, vec3_t dir) {
    gentity_t *bolt;

    VectorNormalize(dir);

    bolt = G_Spawn();
    bolt->classname = "plasma";
    bolt->nextthink = level.time + 10000;
    bolt->think = G_ExplodeMissile;
    bolt->s.eType = ET_MISSILE;
    bolt->r.svFlags = SVF_USE_CURRENT_ORIGIN;
    bolt->s.weapon = WP_PLASMAGUN;
    bolt->r.ownerNum = self->s.number;
    bolt->parent = self;
    bolt->damage = 20;
    bolt->splashDamage = 15;
    bolt->splashRadius = 20;
    bolt->methodOfDeath = MOD_PLASMA;
    bolt->splashMethodOfDeath = MOD_PLASMA_SPLASH;
    bolt->clipmask = MASK_SHOT;

    bolt->s.pos.trType = TR_LINEAR;
    bolt->s.pos.trTime = level.time - MISSILE_PRESTEP_TIME;
    VectorCopy(start, bolt->s.pos.trBase);
    VectorScale(dir, 2000, bolt->s.pos.trDelta);
    SnapVector(bolt->s.pos.trDelta);

    VectorCopy(start, bolt->r.currentOrigin);

    return bolt;
}

gentity_t *fire_grenade(gentity_t *self, vec3_t start, vec3_t dir) {
    gentity_t *bolt;

    VectorNormalize(dir);

    bolt = G_Spawn();
    bolt->classname = "grenade";
    bolt->nextthink = level.time + 2500;
    bolt->think = G_ExplodeMissile;
    bolt->s.eType = ET_MISSILE;
    bolt->r.svFlags = SVF_USE_CURRENT_ORIGIN;
    bolt->s.weapon = WP_GRENADE_LAUNCHER;
    bolt->s.eFlags = EF_BOUNCE_HALF;
    bolt->r.ownerNum = self->s.number;
    bolt->parent = self;
    bolt->damage = 100;
    bolt->splashDamage = 100;
    bolt->splashRadius = 150;
    bolt->methodOfDeath = MOD_GRENADE;
    bolt->splashMethodOfDeath = MOD_GRENADE_SPLASH;
    bolt->clipmask = MASK_SHOT;

    bolt->s.pos.trType = TR_GRAVITY;
    bolt->s.pos.trTime = level.time - MISSILE_PRESTEP_TIME;
    VectorCopy(start, bolt->s.pos.trBase);
    VectorScale(dir, 700, bolt->s.pos.trDelta);
    SnapVector(bolt->s.pos.trDelta);

    VectorCopy(start, bolt->r.currentOrigin);

    return bolt;
}

gentity_t *fire_bfg(gentity_t *self, vec3_t start, vec3_t dir) {
    gentity_t *bolt;

    VectorNormalize(dir);

    bolt = G_Spawn();
    bolt->classname = "bfg";
    bolt->nextthink = level.time + 10000;
    bolt->think = G_ExplodeMissile;
    bolt->s.eType = ET_MISSILE;
    bolt->r.svFlags = SVF_USE_CURRENT_ORIGIN;
    bolt->s.weapon = WP_BFG;
    bolt->r.ownerNum = self->s.number;
    bolt->parent = self;
    bolt->damage = 100;
    bolt->splashDamage = 100;
    bolt->splashRadius = 120;
    bolt->methodOfDeath = MOD_BFG;
    bolt->splashMethodOfDeath = MOD_BFG_SPLASH;
    bolt->clipmask = MASK_SHOT;

    bolt->s.pos.trType = TR_LINEAR;
    bolt->s.pos.trTime = level.time - MISSILE_PRESTEP_TIME;
    VectorCopy(start, bolt->s.pos.trBase);
    VectorScale(dir, 2000, bolt->s.pos.trDelta);
    SnapVector(bolt->s.pos.trDelta);
    VectorCopy(start, bolt->r.currentOrigin);

    return bolt;
}

gentity_t *fire_rocket(gentity_t *self, vec3_t start, vec3_t dir) {
    gentity_t *bolt;

    VectorNormalize(dir);

    bolt = G_Spawn();
    bolt->classname = "rocket";
    bolt->nextthink = level.time + 10000;
    bolt->think = G_ExplodeMissile;
    bolt->s.eType = ET_MISSILE;
    bolt->r.svFlags = SVF_USE_CURRENT_ORIGIN;
    bolt->s.weapon = WP_ROCKET_LAUNCHER;
    bolt->r.ownerNum = self->s.number;
    bolt->parent = self;
    bolt->damage = 100;
    bolt->splashDamage = 100;
    bolt->splashRadius = 120;
    bolt->methodOfDeath = MOD_ROCKET;
    bolt->splashMethodOfDeath = MOD_ROCKET_SPLASH;
    bolt->clipmask = MASK_SHOT;

    bolt->s.pos.trType = TR_LINEAR;
    bolt->s.pos.trTime = level.time - MISSILE_PRESTEP_TIME;
    VectorCopy(start, bolt->s.pos.trBase);
    VectorScale(dir, 900, bolt->s.pos.trDelta);
    SnapVector(bolt->s.pos.trDelta);
    VectorCopy(start, bolt->r.currentOrigin);

    return bolt;
}

gentity_t *fire_grapple(gentity_t *self, vec3_t start, vec3_t dir) {
    gentity_t *hook;

    VectorNormalize(dir);

    hook = G_Spawn();
    hook->classname = "hook";
    hook->nextthink = level.time + 10000;
    hook->think = Weapon_HookFree;
    hook->s.eType = ET_MISSILE;
    hook->r.svFlags = SVF_USE_CURRENT_ORIGIN;
    hook->s.weapon = WP_GRAPPLING_HOOK;
    hook->r.ownerNum = self->s.number;
    hook->methodOfDeath = MOD_GRAPPLE;
    hook->clipmask = MASK_SHOT;
    hook->parent = self;

    hook->s.pos.trType = TR_LINEAR;
    hook->s.pos.trTime = level.time - MISSILE_PRESTEP_TIME;
    hook->s.otherEntityNum = self->s.number;
    VectorCopy(start, hook->s.pos.trBase);
    VectorScale(dir, 800, hook->s.pos.trDelta);
    SnapVector(hook->s.pos.trDelta);
    VectorCopy(start, hook->r.currentOrigin);

    self->client->hook = hook;

    return hook;
}
