/* g_combat.c; the DC build has no kill log, a four-client obituary range and one death event. */
#include "g_local.h"


void AddScore(gentity_t *ent, int score) {
    if (!ent->client) {
        return;
    }
    if (level.warmupTime) {
        return;
    }
    ent->client->ps.persistant[PERS_SCORE] += score;
    if (g_gametype.integer == GT_TEAM)
        level.teamScores[ent->client->ps.persistant[PERS_TEAM]] += score;
    CalculateRanks();
}

void TossClientItems(gentity_t *self) {
    gitem_t *item;
    int weapon;
    float angle;
    int i;
    gentity_t *drop;

    weapon = self->s.weapon;

    if (weapon == WP_MACHINEGUN || weapon == WP_GRAPPLING_HOOK) {
        if (self->client->ps.weaponstate == WEAPON_DROPPING) {
            weapon = self->client->pers.cmd.weapon;
        }
        if (!(self->client->ps.stats[STAT_WEAPONS] & (1 << weapon))) {
            weapon = WP_NONE;
        }
    }

    if (weapon > WP_MACHINEGUN && weapon != WP_GRAPPLING_HOOK &&
        self->client->ps.ammo[weapon]) {
        item = BG_FindItemForWeapon(weapon);

        Drop_Item(self, item, 0);
    }

    if (g_gametype.integer != GT_TEAM) {
        angle = 45;
        for (i = 1; i < PW_NUM_POWERUPS; i++) {
            if (self->client->ps.powerups[i] > level.time) {
                item = BG_FindItemForPowerup(i);
                if (!item) {
                    continue;
                }
                drop = Drop_Item(self, item, angle);
                drop->count = (self->client->ps.powerups[i] - level.time) / 1000;
                if (drop->count < 1) {
                    drop->count = 1;
                }
                angle += 45;
            }
        }
    }
}

void LookAtKiller(gentity_t *self, gentity_t *inflictor, gentity_t *attacker) {
    vec3_t dir;
    vec3_t angles;

    if (attacker && attacker != self) {
        VectorSubtract(attacker->s.pos.trBase, self->s.pos.trBase, dir);
    } else if (inflictor && inflictor != self) {
        VectorSubtract(inflictor->s.pos.trBase, self->s.pos.trBase, dir);
    } else {
        self->client->ps.stats[STAT_DEAD_YAW] = self->s.angles[YAW];
        return;
    }

    self->client->ps.stats[STAT_DEAD_YAW] = vectoyaw(dir);

    angles[YAW] = vectoyaw(dir);
    angles[PITCH] = 0;
    angles[ROLL] = 0;
    (void)angles;
}

void GibEntity(gentity_t *self, int killer) {
    G_AddEvent(self, EV_GIB_PLAYER, killer);
    self->takedamage = qfalse;
    self->s.eType = ET_INVISIBLE;
    self->r.contents = 0;
}

void body_die(gentity_t *self, gentity_t *inflictor, gentity_t *attacker, int damage, int meansOfDeath) {
    (void)inflictor;
    (void)attacker;
    (void)damage;
    (void)meansOfDeath;
    if (self->health > GIB_HEALTH) {
        return;
    }
    if (!g_blood.integer) {
        self->health = GIB_HEALTH + 1;
        return;
    }

    GibEntity(self, 0);
}

void player_die(gentity_t *self, gentity_t *inflictor, gentity_t *attacker, int damage, int meansOfDeath) {
    gentity_t *ent;
    int anim;
    int contents;
    int killer;
    int i;

    (void)damage;
    if (self->client->ps.pm_type == PM_DEAD) {
        return;
    }

    if (level.intermissiontime) {
        return;
    }

    if (self->client && self->client->hook) {
        Weapon_HookFree(self->client->hook);
    }

    self->client->ps.pm_type = PM_DEAD;

    if (attacker) {
        killer = attacker->s.number;
    } else {
        killer = ENTITYNUM_WORLD;
    }

    if (killer < 0 || killer >= MAX_CLIENTS) {
        killer = ENTITYNUM_WORLD;
    }

    ent = G_TempEntity(self->r.currentOrigin, EV_OBITUARY);
    ent->s.eventParm = meansOfDeath;
    ent->s.otherEntityNum = self->s.number;
    ent->s.otherEntityNum2 = killer;
    ent->r.svFlags = SVF_BROADCAST;

    self->enemy = attacker;

    self->client->ps.persistant[PERS_KILLED]++;

    if (attacker && attacker->client) {
        if (attacker == self || OnSameTeam(self, attacker)) {
            AddScore(attacker, -1);
        } else {
            AddScore(attacker, 1);

            if (meansOfDeath == MOD_GAUNTLET) {
                attacker->client->ps.persistant[PERS_GAUNTLET_FRAG_COUNT]++;
                attacker->client->ps.persistant[PERS_REWARD] = REWARD_GAUNTLET;
                attacker->client->ps.persistant[PERS_REWARD_COUNT]++;

                attacker->client->ps.eFlags &= ~(EF_AWARD_IMPRESSIVE | EF_AWARD_EXCELLENT | EF_AWARD_GAUNTLET);
                attacker->client->ps.eFlags |= EF_AWARD_GAUNTLET;
                attacker->client->rewardTime = level.time + REWARD_SPRITE_TIME;

                self->client->ps.persistant[PERS_REWARD] = REWARD_GAUNTLET;
                self->client->ps.persistant[PERS_REWARD_COUNT]++;
            }

            if (level.time - attacker->client->lastKillTime < CARNAGE_REWARD_TIME) {
                attacker->client->ps.persistant[PERS_REWARD_COUNT]++;
                attacker->client->ps.persistant[PERS_REWARD] = REWARD_EXCELLENT;
                attacker->client->ps.persistant[PERS_EXCELLENT_COUNT]++;

                attacker->client->ps.eFlags &= ~(EF_AWARD_IMPRESSIVE | EF_AWARD_EXCELLENT | EF_AWARD_GAUNTLET);
                attacker->client->ps.eFlags |= EF_AWARD_EXCELLENT;
                attacker->client->rewardTime = level.time + REWARD_SPRITE_TIME;
            }
            attacker->client->lastKillTime = level.time;
        }
    } else {
        AddScore(self, -1);
    }

    Team_FragBonuses(self, inflictor, attacker);

    contents = trap_PointContents(self->r.currentOrigin, -1);
    if (!(contents & CONTENTS_NODROP)) {
        TossClientItems(self);
    }

    Cmd_Score_f(self);
    for (i = 0; i < level.maxclients; i++) {
        gclient_t *client;

        client = &level.clients[i];
        if (client->pers.connected != CON_CONNECTED) {
            continue;
        }
        if (client->sess.sessionTeam != TEAM_SPECTATOR) {
            continue;
        }
        if (client->sess.spectatorClient == self->s.number) {
            Cmd_Score_f(g_entities + i);
        }
    }

    self->takedamage = qtrue;

    self->s.weapon = WP_NONE;
    self->s.powerups = 0;
    self->r.contents = CONTENTS_CORPSE;

    self->s.angles[0] = 0;
    self->s.angles[2] = 0;
    LookAtKiller(self, inflictor, attacker);

    VectorCopy(self->s.angles, self->client->ps.viewangles);

    self->s.loopSound = 0;

    self->r.maxs[2] = -8;

    self->client->respawnTime = level.time + 1700;

    memset(self->client->ps.powerups, 0, sizeof(self->client->ps.powerups));

    if (self->health <= GIB_HEALTH && !(contents & CONTENTS_NODROP) && g_blood.integer) {
        GibEntity(self, killer);
    } else {
        static int i;

        switch (i) {
        case 0:
            anim = BOTH_DEATH1;
            break;
        case 1:
            anim = BOTH_DEATH2;
            break;
        case 2:
        default:
            anim = BOTH_DEATH3;
            break;
        }

        if (self->health <= GIB_HEALTH) {
            self->health = GIB_HEALTH + 1;
        }

        self->client->ps.legsAnim =
            ((self->client->ps.legsAnim & ANIM_TOGGLEBIT) ^ ANIM_TOGGLEBIT) | anim;
        self->client->ps.torsoAnim =
            ((self->client->ps.torsoAnim & ANIM_TOGGLEBIT) ^ ANIM_TOGGLEBIT) | anim;

        G_AddEvent(self, EV_DEATH2, killer);

        self->die = body_die;

        i = (i + 1) % 3;
    }

    trap_LinkEntity(self);
}

int CheckArmor(gentity_t *ent, int damage, int dflags) {
    gclient_t *client;
    int save;
    int count;

    if (!damage)
        return 0;

    client = ent->client;

    if (!client)
        return 0;

    if (dflags & DAMAGE_NO_ARMOR)
        return 0;

    count = client->ps.stats[STAT_ARMOR];
    save = ceil(damage * ARMOR_PROTECTION);
    if (save >= count)
        save = count;

    if (!save)
        return 0;

    client->ps.stats[STAT_ARMOR] -= save;

    return save;
}

void G_Damage(gentity_t *targ, gentity_t *inflictor, gentity_t *attacker,
              vec3_t dir, vec3_t point, int damage, int dflags, int mod) {
    gclient_t *client;
    int take;
    int save;
    int asave;
    int knockback;

    (void)point;
    if (!targ->takedamage) {
        return;
    }

    if (level.intermissionQueued) {
        return;
    }

    if (!inflictor) {
        inflictor = &g_entities[ENTITYNUM_WORLD];
    }
    if (!attacker) {
        attacker = &g_entities[ENTITYNUM_WORLD];
    }

    if (targ->s.eType == ET_MOVER) {
        if (targ->use && targ->moverState == MOVER_POS1) {
            targ->use(targ, inflictor, attacker);
        }
        return;
    }

    if (attacker->client && attacker != targ) {
        damage = damage * attacker->client->ps.stats[STAT_MAX_HEALTH] / 100;
    }

    client = targ->client;

    if (client) {
        if (client->noclip) {
            return;
        }
    }

    if (!dir) {
        dflags |= DAMAGE_NO_KNOCKBACK;
    } else {
        VectorNormalize(dir);
    }

    knockback = damage;
    if (knockback > 200) {
        knockback = 200;
    }
    if (targ->flags & FL_NO_KNOCKBACK) {
        knockback = 0;
    }
    if (dflags & DAMAGE_NO_KNOCKBACK) {
        knockback = 0;
    }

    if (knockback && targ->client) {
        vec3_t kvel;
        float mass;

        mass = 200;

        VectorScale(dir, g_knockback.value * (float)knockback / mass, kvel);
        VectorAdd(targ->client->ps.velocity, kvel, targ->client->ps.velocity);

        if (!targ->client->ps.pm_time) {
            int t;

            t = knockback * 2;
            if (t < 50) {
                t = 50;
            }
            if (t > 200) {
                t = 200;
            }
            targ->client->ps.pm_time = t;
            targ->client->ps.pm_flags |= PMF_TIME_KNOCKBACK;
        }
    }

    if (!(dflags & DAMAGE_NO_PROTECTION)) {
        if (targ != attacker && OnSameTeam(targ, attacker)) {
            if (!g_friendlyFire.integer) {
                return;
            }
        }

        if (targ->flags & FL_GODMODE) {
            return;
        }
    }

    if (client && client->ps.powerups[PW_BATTLESUIT]) {
        G_AddEvent(targ, EV_POWERUP_BATTLESUIT, 0);
        if (dflags & DAMAGE_RADIUS) {
            return;
        }
        damage *= 0.5;
    }

    if (attacker->client && targ != attacker && targ->health > 0) {
        if (OnSameTeam(targ, attacker)) {
            attacker->client->ps.persistant[PERS_HITS] -= damage;
        } else {
            attacker->client->ps.persistant[PERS_HITS] += damage;
        }
    }

    if (targ == attacker) {
        damage *= 0.5;
    }

    if (damage < 1) {
        damage = 1;
    }
    take = damage;
    save = 0;

    asave = CheckArmor(targ, take, dflags);
    take -= asave;

    if (g_debugDamage.integer) {
        G_DPrintf("client:%i health:%i damage:%i armor:%i\n", targ->s.number,
                    targ->health, take, asave);
    }

    if (client) {
        if (attacker) {
            client->ps.persistant[PERS_ATTACKER] = attacker->s.number;
        } else {
            client->ps.persistant[PERS_ATTACKER] = ENTITYNUM_WORLD;
        }
        client->damage_armor += asave;
        client->damage_blood += take;
        client->damage_knockback += knockback;
        if (dir) {
            VectorCopy(dir, client->damage_from);
            client->damage_fromWorld = qfalse;
        } else {
            VectorCopy(targ->r.currentOrigin, client->damage_from);
            client->damage_fromWorld = qtrue;
        }
    }

    Team_CheckHurtCarrier(targ, attacker);

    if (targ->client) {
        targ->client->lasthurt_client = attacker->s.number;
        targ->client->lasthurt_mod = mod;
    }

    if (take) {
        targ->health = targ->health - take;
        if (targ->client) {
            targ->client->ps.stats[STAT_HEALTH] = targ->health;
        }

        if (targ->health <= 0) {
            if (client)
                targ->flags |= FL_NO_KNOCKBACK;

            if (targ->health < -999)
                targ->health = -999;

            targ->enemy = attacker;
            targ->die(targ, inflictor, attacker, take, mod);
            return;
        } else if (targ->pain) {
            targ->pain(targ, attacker, take);
        }
    }
    (void)save;
}

qboolean CanDamage(gentity_t *targ, vec3_t origin) {
    vec3_t dest;
    trace_t tr;
    vec3_t midpoint;

    VectorAdd(targ->r.absmin, targ->r.absmax, midpoint);
    VectorScale(midpoint, 0.5, midpoint);

    VectorCopy(midpoint, dest);
    trap_Trace(&tr, origin, vec3_origin, vec3_origin, dest, ENTITYNUM_NONE, MASK_SOLID);
    if (tr.fraction == 1.0)
        return qtrue;

    VectorCopy(midpoint, dest);
    dest[0] += 15.0;
    dest[1] += 15.0;
    trap_Trace(&tr, origin, vec3_origin, vec3_origin, dest, ENTITYNUM_NONE, MASK_SOLID);
    if (tr.fraction == 1.0)
        return qtrue;

    VectorCopy(midpoint, dest);
    dest[0] += 15.0;
    dest[1] -= 15.0;
    trap_Trace(&tr, origin, vec3_origin, vec3_origin, dest, ENTITYNUM_NONE, MASK_SOLID);
    if (tr.fraction == 1.0)
        return qtrue;

    VectorCopy(midpoint, dest);
    dest[0] -= 15.0;
    dest[1] += 15.0;
    trap_Trace(&tr, origin, vec3_origin, vec3_origin, dest, ENTITYNUM_NONE, MASK_SOLID);
    if (tr.fraction == 1.0)
        return qtrue;

    VectorCopy(midpoint, dest);
    dest[0] -= 15.0;
    dest[1] -= 15.0;
    trap_Trace(&tr, origin, vec3_origin, vec3_origin, dest, ENTITYNUM_NONE, MASK_SOLID);
    if (tr.fraction == 1.0)
        return qtrue;

    return qfalse;
}

qboolean G_RadiusDamage(vec3_t origin, gentity_t *attacker, float damage, float radius,
                        gentity_t *ignore, int mod) {
    float points, dist;
    gentity_t *ent;
    int entityList[MAX_GENTITIES];
    int numListedEntities;
    vec3_t mins, maxs;
    vec3_t v;
    vec3_t dir;
    int i, e;
    qboolean hitClient = qfalse;

    if (radius < 1) {
        radius = 1;
    }

    for (i = 0; i < 3; i++) {
        mins[i] = origin[i] - radius;
        maxs[i] = origin[i] + radius;
    }

    numListedEntities = trap_EntitiesInBox(mins, maxs, entityList, MAX_GENTITIES);

    for (e = 0; e < numListedEntities; e++) {
        ent = &g_entities[entityList[e]];

        if (ent == ignore)
            continue;
        if (!ent->takedamage)
            continue;

        for (i = 0; i < 3; i++) {
            if (origin[i] < ent->r.absmin[i]) {
                v[i] = ent->r.absmin[i] - origin[i];
            } else if (origin[i] > ent->r.absmax[i]) {
                v[i] = origin[i] - ent->r.absmax[i];
            } else {
                v[i] = 0;
            }
        }

        dist = VectorLength(v);
        if (dist >= radius) {
            continue;
        }

        points = damage * (1.0 - dist / radius);

        if (CanDamage(ent, origin)) {
            if (LogAccuracyHit(ent, attacker)) {
                hitClient = qtrue;
            }
            VectorSubtract(ent->r.currentOrigin, origin, dir);
            dir[2] += 24;
            G_Damage(ent, NULL, attacker, dir, origin, (int)points, DAMAGE_RADIUS, mod);
        }
    }

    return hitClient;
}
