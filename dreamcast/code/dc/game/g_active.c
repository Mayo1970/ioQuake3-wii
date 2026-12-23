/* g_active.c; the DC build has no jump pads in G_TouchTriggers and adds an armor regen dmflag. */
#include "g_local.h"

void P_DamageFeedback(gentity_t *player) {
    gclient_t *client;
    float count;
    vec3_t angles;

    client = player->client;
    if (client->ps.pm_type == PM_DEAD) {
        return;
    }

    count = client->damage_blood + client->damage_armor;
    if (count == 0) {
        return;
    }

    if (count > 255) {
        count = 255;
    }

    if (client->damage_fromWorld) {
        client->ps.damagePitch = 255;
        client->ps.damageYaw = 255;

        client->damage_fromWorld = qfalse;
    } else {
        vectoangles(client->damage_from, angles);
        client->ps.damagePitch = angles[PITCH] / 360.0 * 256;
        client->ps.damageYaw = angles[YAW] / 360.0 * 256;
    }

    if ((level.time > player->pain_debounce_time) && !(player->flags & FL_GODMODE)) {
        player->pain_debounce_time = level.time + 700;
        G_AddEvent(player, EV_PAIN, player->health);
        client->ps.damageEvent++;
    }

    client->ps.damageCount = count;

    client->damage_blood = 0;
    client->damage_armor = 0;
    client->damage_knockback = 0;
}

void P_WorldEffects(gentity_t *ent) {
    qboolean envirosuit;
    int waterlevel;

    if (ent->client->noclip) {
        ent->client->airOutTime = level.time + 12000;
        return;
    }

    waterlevel = ent->waterlevel;

    envirosuit = ent->client->ps.powerups[PW_BATTLESUIT] > level.time;

    if (waterlevel == 3) {
        if (envirosuit) {
            ent->client->airOutTime = level.time + 10000;
        }

        if (ent->client->airOutTime < level.time) {
            ent->client->airOutTime += 1000;
            if (ent->health > 0) {
                ent->damage += 2;
                if (ent->damage > 15)
                    ent->damage = 15;

                if (ent->health <= ent->damage) {
                    G_Sound(ent, CHAN_VOICE, G_SoundIndex("*drown.adp"));
                } else if (rand() & 1) {
                    G_Sound(ent, CHAN_VOICE, G_SoundIndex("sound/player/gurp1.adp"));
                } else {
                    G_Sound(ent, CHAN_VOICE, G_SoundIndex("sound/player/gurp2.adp"));
                }

                ent->pain_debounce_time = level.time + 200;

                G_Damage(ent, NULL, NULL, NULL, NULL, ent->damage, DAMAGE_NO_ARMOR, MOD_WATER);
            }
        }
    } else {
        ent->client->airOutTime = level.time + 12000;
        ent->damage = 2;
    }

    if (waterlevel && (ent->watertype & (CONTENTS_LAVA | CONTENTS_SLIME))) {
        if (ent->health > 0 && ent->pain_debounce_time <= level.time) {
            if (envirosuit) {
                G_AddEvent(ent, EV_POWERUP_BATTLESUIT, 0);
            } else {
                if (ent->watertype & CONTENTS_LAVA) {
                    G_Damage(ent, NULL, NULL, NULL, NULL, 30 * waterlevel, 0, MOD_LAVA);
                }

                if (ent->watertype & CONTENTS_SLIME) {
                    G_Damage(ent, NULL, NULL, NULL, NULL, 10 * waterlevel, 0, MOD_SLIME);
                }
            }
        }
    }
}

void G_SetClientSound(gentity_t *ent) {
    if (ent->waterlevel && (ent->watertype & (CONTENTS_LAVA | CONTENTS_SLIME))) {
        ent->s.loopSound = level.snd_fry;
    } else {
        ent->s.loopSound = 0;
    }
}

void ClientImpacts(gentity_t *ent, pmove_t *pm) {
    int i, j;
    trace_t trace;
    gentity_t *other;

    memset(&trace, 0, sizeof(trace));
    for (i = 0; i < pm->numtouch; i++) {
        for (j = 0; j < i; j++) {
            if (pm->touchents[j] == pm->touchents[i]) {
                break;
            }
        }
        if (j != i) {
            continue;
        }
        other = &g_entities[pm->touchents[i]];

        if ((ent->r.svFlags & SVF_BOT) && (ent->touch)) {
            ent->touch(ent, other, &trace);
        }

        if (!other->touch) {
            continue;
        }

        other->touch(other, ent, &trace);
    }
}

void G_TouchTriggers(gentity_t *ent) {
    int i, num;
    int touch[MAX_GENTITIES];
    gentity_t *hit;
    trace_t trace;
    vec3_t mins, maxs;
    static vec3_t range = {40, 40, 52};

    if (!ent->client) {
        return;
    }

    if (ent->client->ps.stats[STAT_HEALTH] <= 0) {
        return;
    }

    VectorSubtract(ent->client->ps.origin, range, mins);
    VectorAdd(ent->client->ps.origin, range, maxs);

    num = trap_EntitiesInBox(mins, maxs, touch, MAX_GENTITIES);

    VectorAdd(ent->client->ps.origin, ent->r.mins, mins);
    VectorAdd(ent->client->ps.origin, ent->r.maxs, maxs);

    for (i = 0; i < num; i++) {
        hit = &g_entities[touch[i]];

        if (!hit->touch && !ent->touch) {
            continue;
        }
        if (!(hit->r.contents & CONTENTS_TRIGGER)) {
            continue;
        }

        if (ent->client->sess.sessionTeam == TEAM_SPECTATOR) {
            if (hit->s.eType != ET_TELEPORT_TRIGGER) {
                continue;
            }
        }

        if (hit->s.eType == ET_ITEM) {
            if (!BG_PlayerTouchesItem(&ent->client->ps, &hit->s, level.time)) {
                continue;
            }
        } else {
            if (!trap_EntityContact(mins, maxs, hit)) {
                continue;
            }
        }

        memset(&trace, 0, sizeof(trace));

        if (hit->touch) {
            hit->touch(hit, ent, &trace);
        }

        if ((ent->r.svFlags & SVF_BOT) && (ent->touch)) {
            ent->touch(ent, hit, &trace);
        }
    }
}

void SpectatorThink(gentity_t *ent, usercmd_t *ucmd) {
    pmove_t pm;
    gclient_t *client;

    client = ent->client;

    if (client->sess.spectatorState != SPECTATOR_FOLLOW) {
        client->ps.pm_type = PM_SPECTATOR;
        client->ps.speed = 400;

        memset(&pm, 0, sizeof(pm));
        pm.ps = &client->ps;
        pm.cmd = *ucmd;
        pm.tracemask = MASK_PLAYERSOLID & ~CONTENTS_BODY;
        pm.trace = trap_Trace;
        pm.pointcontents = trap_PointContents;

        Pmove(&pm);

        VectorCopy(client->ps.origin, ent->s.origin);

        G_TouchTriggers(ent);
        trap_UnlinkEntity(ent);
    }

    client->oldbuttons = client->buttons;
    client->buttons = ucmd->buttons;

    if ((client->buttons & BUTTON_ATTACK) && !(client->oldbuttons & BUTTON_ATTACK)) {
        Cmd_FollowCycle_f(ent, 1);
    }
}

qboolean ClientInactivityTimer(gclient_t *client) {
    if (!g_inactivity.integer) {
        client->inactivityTime = level.time + 60 * 1000;
        client->inactivityWarning = qfalse;
    } else if (client->pers.cmd.forwardmove ||
               client->pers.cmd.rightmove ||
               client->pers.cmd.upmove ||
               (client->pers.cmd.buttons & BUTTON_ATTACK)) {
        client->inactivityTime = level.time + g_inactivity.integer * 1000;
        client->inactivityWarning = qfalse;
    } else if (!client->pers.localClient) {
        if (level.time > client->inactivityTime) {
            trap_DropClient(client - level.clients, "Dropped due to inactivity");
            return qfalse;
        }
        if (level.time > client->inactivityTime - 10000 && !client->inactivityWarning) {
            client->inactivityWarning = qtrue;
            trap_SendServerCommand(client - level.clients, "cp \"Ten seconds until inactivity drop!\n\"");
        }
    }
    return qtrue;
}

void ClientTimerActions(gentity_t *ent, int msec) {
    gclient_t *client;

    client = ent->client;
    client->timeResidual += msec;

    while (client->timeResidual >= 1000) {
        client->timeResidual -= 1000;

        if (client->ps.powerups[PW_REGEN]) {
            if (ent->health < client->ps.stats[STAT_MAX_HEALTH]) {
                ent->health += 15;
                if (ent->health > client->ps.stats[STAT_MAX_HEALTH] * 1.1) {
                    ent->health = client->ps.stats[STAT_MAX_HEALTH] * 1.1;
                }
                G_AddEvent(ent, EV_POWERUP_REGEN, 0);
            } else if (ent->health < client->ps.stats[STAT_MAX_HEALTH] * 2) {
                ent->health += 5;
                if (ent->health > client->ps.stats[STAT_MAX_HEALTH] * 2) {
                    ent->health = client->ps.stats[STAT_MAX_HEALTH] * 2;
                }
                G_AddEvent(ent, EV_POWERUP_REGEN, 0);
            }
        } else {
            if (ent->health > client->ps.stats[STAT_MAX_HEALTH]) {
                ent->health--;
            }
        }

        if (client->ps.stats[STAT_ARMOR] > client->ps.stats[STAT_MAX_HEALTH]) {
            client->ps.stats[STAT_ARMOR]--;
        } else if (!(ent->r.svFlags & SVF_BOT) && (g_dmflags.integer & 0x10000)) {
            if (client->ps.stats[STAT_ARMOR] < client->ps.stats[STAT_MAX_HEALTH]) {
                client->ps.stats[STAT_ARMOR] += 2;
                if (client->ps.stats[STAT_ARMOR] > client->ps.stats[STAT_MAX_HEALTH]) {
                    client->ps.stats[STAT_ARMOR] = client->ps.stats[STAT_MAX_HEALTH];
                }
            }
        }
    }
}

void ClientIntermissionThink(gclient_t *client) {
    client->ps.eFlags &= ~EF_TALK;
    client->ps.eFlags &= ~EF_FIRING;

    client->oldbuttons = client->buttons;
    client->buttons = client->pers.cmd.buttons;
    if (client->buttons & (BUTTON_ATTACK | BUTTON_USE_HOLDABLE) & (client->oldbuttons ^ client->buttons)) {
        client->readyToExit = 1;
    }
}

void ClientEvents(gentity_t *ent, int oldEventSequence) {
    int i;
    int event;
    gclient_t *client;
    int damage;
    vec3_t dir;
    vec3_t origin, angles;

    client = ent->client;

    if (oldEventSequence < client->ps.eventSequence - MAX_PS_EVENTS) {
        oldEventSequence = client->ps.eventSequence - MAX_PS_EVENTS;
    }
    for (i = oldEventSequence; i < client->ps.eventSequence; i++) {
        event = client->ps.events[i & (MAX_PS_EVENTS - 1)];

        switch (event) {
        case EV_FALL_MEDIUM:
        case EV_FALL_FAR:
            if (ent->s.eType != ET_PLAYER) {
                break;
            }
            if (g_dmflags.integer & DF_NO_FALLING) {
                break;
            }
            if (event == EV_FALL_FAR) {
                damage = 10;
            } else {
                damage = 5;
            }
            VectorSet(dir, 0, 0, 1);
            (void)dir;
            ent->pain_debounce_time = level.time + 200;
            G_Damage(ent, NULL, NULL, NULL, NULL, damage, 0, MOD_FALLING);
            break;

        case EV_FIRE_WEAPON:
            FireWeapon(ent);
            break;

        case EV_USE_ITEM1:
            SelectSpawnPoint(ent->client->ps.origin, origin, angles);
            TeleportPlayer(ent, origin, angles);
            break;

        case EV_USE_ITEM2:
            ent->health = ent->client->ps.stats[STAT_MAX_HEALTH];
            break;

        default:
            break;
        }
    }
}

void ClientThink_real(gentity_t *ent) {
    gclient_t *client;
    pmove_t pm;
    vec3_t oldOrigin;
    int oldEventSequence;
    int msec;
    usercmd_t *ucmd;

    client = ent->client;

    ucmd = &ent->client->pers.cmd;

    if (ucmd->serverTime > level.time + 200) {
        ucmd->serverTime = level.time + 200;
    }
    if (ucmd->serverTime < level.time - 1000) {
        ucmd->serverTime = level.time - 1000;
    }

    msec = ucmd->serverTime - client->ps.commandTime;
    if (msec < 1 && client->sess.spectatorState != SPECTATOR_FOLLOW) {
        return;
    }
    if (msec > 200) {
        msec = 200;
    }

    if (level.intermissiontime) {
        ClientIntermissionThink(client);
        return;
    }

    if (client->sess.sessionTeam == TEAM_SPECTATOR) {
        if (client->sess.spectatorState == SPECTATOR_SCOREBOARD) {
            return;
        }
        SpectatorThink(ent, ucmd);
        return;
    }

    if (!ClientInactivityTimer(client)) {
        return;
    }

    if (level.time > client->rewardTime) {
        client->ps.eFlags &= ~(EF_AWARD_IMPRESSIVE | EF_AWARD_EXCELLENT | EF_AWARD_GAUNTLET);
    }

    if (client->noclip) {
        client->ps.pm_type = PM_NOCLIP;
    } else if (client->ps.stats[STAT_HEALTH] <= 0) {
        client->ps.pm_type = PM_DEAD;
    } else {
        client->ps.pm_type = PM_NORMAL;
    }

    client->ps.gravity = g_gravity.value;

    client->ps.speed = g_speed.value;

    if (client->ps.powerups[PW_HASTE]) {
        client->ps.speed *= 1.3;
    }

    if (client->ps.weapon == WP_GRAPPLING_HOOK &&
        client->hook && !(ucmd->buttons & BUTTON_ATTACK)) {
        Weapon_HookFree(client->hook);
    }

    oldEventSequence = client->ps.eventSequence;

    memset(&pm, 0, sizeof(pm));

    if (client->ps.weapon == WP_GAUNTLET && (ucmd->buttons & BUTTON_ATTACK) && client->ps.weaponTime <= 0) {
        pm.gauntletHit = CheckGauntletAttack(ent);
    }

    pm.ps = &client->ps;
    pm.cmd = *ucmd;
    if (pm.ps->pm_type == PM_DEAD) {
        pm.tracemask = MASK_PLAYERSOLID & ~CONTENTS_BODY;
    } else if (ent->r.svFlags & SVF_BOT) {
        pm.tracemask = MASK_PLAYERSOLID | CONTENTS_BOTCLIP;
    } else {
        pm.tracemask = MASK_PLAYERSOLID;
    }
    pm.trace = trap_Trace;
    pm.pointcontents = trap_PointContents;
    pm.debugLevel = g_debugMove.integer;
    pm.noFootsteps = (g_dmflags.integer & DF_NO_FOOTSTEPS) > 0;

    VectorCopy(client->ps.origin, oldOrigin);
    (void)oldOrigin;

    Pmove(&pm);

    if (ent->client->ps.eventSequence != oldEventSequence) {
        ent->eventTime = level.time;
    }
    BG_PlayerStateToEntityState(&ent->client->ps, &ent->s, qtrue);
    if (!(ent->client->ps.eFlags & EF_FIRING)) {
        client->fireHeld = qfalse;
    }

    VectorCopy(ent->client->ps.origin, ent->r.currentOrigin);

    VectorCopy(pm.mins, ent->r.mins);
    VectorCopy(pm.maxs, ent->r.maxs);

    ent->waterlevel = pm.waterlevel;
    ent->watertype = pm.watertype;

    ClientEvents(ent, oldEventSequence);

    trap_LinkEntity(ent);
    if (!ent->client->noclip) {
        G_TouchTriggers(ent);
    }

    ClientImpacts(ent, &pm);

    client->oldbuttons = client->buttons;
    client->buttons = ucmd->buttons;
    client->latched_buttons |= client->buttons & ~client->oldbuttons;

    if (client->ps.stats[STAT_HEALTH] <= 0) {
        if (level.time > client->respawnTime) {
            if (level.time - client->respawnTime > g_forcerespawn.integer * 1000) {
                respawn(ent);
                return;
            }

            if (ucmd->buttons & (BUTTON_ATTACK | BUTTON_USE_HOLDABLE)) {
                respawn(ent);
            }
        }
        return;
    }

    ClientTimerActions(ent, msec);
}

void ClientThink(int clientNum) {
    gentity_t *ent;

    ent = g_entities + clientNum;
    trap_GetUsercmd(clientNum, &ent->client->pers.cmd);

    ent->client->lastCmdTime = level.time;

    if (!g_synchronousClients.integer) {
        ClientThink_real(ent);
    }
}

void G_RunClient(gentity_t *ent) {
    if (!g_synchronousClients.integer) {
        return;
    }
    ent->client->pers.cmd.serverTime = level.time;
    ClientThink_real(ent);
}

void SpectatorClientEndFrame(gentity_t *ent) {
    gclient_t *cl;

    if (ent->client->sess.spectatorState == SPECTATOR_FOLLOW) {
        int clientNum;

        clientNum = ent->client->sess.spectatorClient;

        if (clientNum == -1) {
            clientNum = level.follow1;
        } else if (clientNum == -2) {
            clientNum = level.follow2;
        }
        if (clientNum >= 0) {
            cl = &level.clients[clientNum];
            if (cl->pers.connected == CON_CONNECTED && cl->sess.sessionTeam != TEAM_SPECTATOR) {
                ent->client->ps = cl->ps;
                ent->client->ps.pm_flags |= PMF_FOLLOW;
                return;
            } else {
                if (ent->client->sess.spectatorClient >= 0) {
                    ent->client->sess.spectatorState = SPECTATOR_FREE;
                    ClientBegin(ent->client - level.clients);
                }
            }
        }
    }

    if (ent->client->sess.spectatorState == SPECTATOR_SCOREBOARD) {
        ent->client->ps.pm_flags |= PMF_SCOREBOARD;
    } else {
        ent->client->ps.pm_flags &= ~PMF_SCOREBOARD;
    }
}

void ClientEndFrame(gentity_t *ent) {
    int i;

    if (ent->client->sess.sessionTeam == TEAM_SPECTATOR) {
        SpectatorClientEndFrame(ent);
        return;
    }

    for (i = 0; i < MAX_POWERUPS; i++) {
        if (ent->client->ps.powerups[i] < level.time) {
            ent->client->ps.powerups[i] = 0;
        }
    }

    if (level.intermissiontime) {
        return;
    }

    P_WorldEffects(ent);

    P_DamageFeedback(ent);

    if (level.time - ent->client->lastCmdTime > 1000) {
        ent->s.eFlags |= EF_CONNECTION;
    } else {
        ent->s.eFlags &= ~EF_CONNECTION;
    }

    ent->client->ps.stats[STAT_HEALTH] = ent->health;

    G_SetClientSound(ent);

    BG_PlayerStateToEntityState(&ent->client->ps, &ent->s, qtrue);
}
