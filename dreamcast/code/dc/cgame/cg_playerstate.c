#include "cg_local.h"

void fn_8c043764(int clientNum, int type)
{
    int localNum;
    int i;

    if (cgs.localCg[clientNum] && !dc_cl.demoPlayback && !cl_paused->integer) {
        localNum = cgs.localCg[clientNum]->localNum;
        if (dc_cl.local[localNum].rumble->integer) {
            for (i = 0; i < 4; i++) {
                if (dc_cl.localNums[i] == localNum) {
                    DC_Rumble(i, type);
                }
            }
        }
    }
}

void CG_CheckAmmo(void)
{
    int i;
    int total;
    int previous;
    int weapons;

    weapons = g_client->snap->ps.stats[STAT_WEAPONS];
    total = 0;
    for (i = WP_MACHINEGUN; i < WP_NUM_WEAPONS; i++) {
        if (!(weapons & (1 << i))) {
            continue;
        }
        switch (i) {
        case WP_ROCKET_LAUNCHER:
        case WP_GRENADE_LAUNCHER:
        case WP_RAILGUN:
        case WP_SHOTGUN:
            total += g_client->snap->ps.ammo[i] * 1000;
            break;
        default:
            total += g_client->snap->ps.ammo[i] * 200;
            break;
        }
        if (total >= 5000) {
            g_client->lowAmmoWarning = 0;
            return;
        }
    }

    if (!g_client->lowAmmoWarning) {
        trap_S_StartLocalSound(cgs.noAmmoSound, CHAN_LOCAL_SOUND);
    }

    if (total == 0) {
        g_client->lowAmmoWarning = 2;
    } else {
        g_client->lowAmmoWarning = 1;
    }
}

void CG_DamageFeedback(int yawByte, int pitchByte, int damage)
{
    float left, front, up;
    float kick;
    int health;
    float scale;
    vec3_t dir;
    vec3_t angles;
    float dist;
    float yaw, pitch;

    g_client->attackerTime = g_client->time + 2000;

    health = g_client->snap->ps.stats[STAT_HEALTH];
    if (health < 40) {
        scale = 1;
    } else {
        scale = 40.0f / health;
    }
    kick = damage * scale;

    if (kick < 5)
        kick = 5;
    if (kick > 10)
        kick = 10;

    if (yawByte == 255 && pitchByte == 255) {
        g_client->damageX = 0;
        g_client->damageY = 0;
        g_client->v_dmg_roll = 0;
        g_client->v_dmg_pitch = -kick;
    } else {
        pitch = pitchByte / 255.0f * 360;
        yaw = yawByte / 255.0f * 360;

        angles[PITCH] = pitch;
        angles[YAW] = yaw;
        angles[ROLL] = 0;

        AngleVectors(angles, dir, NULL, NULL);
        dir[0] = vec3_origin[0] - dir[0];
        dir[1] = vec3_origin[1] - dir[1];
        dir[2] = vec3_origin[2] - dir[2];

        front = dir[0] * g_client->refdef.viewaxis[0][0] + dir[1] * g_client->refdef.viewaxis[0][1] + dir[2] * g_client->refdef.viewaxis[0][2];
        left = dir[0] * g_client->refdef.viewaxis[1][0] + dir[1] * g_client->refdef.viewaxis[1][1] + dir[2] * g_client->refdef.viewaxis[1][2];
        up = dir[0] * g_client->refdef.viewaxis[2][0] + dir[1] * g_client->refdef.viewaxis[2][1] + dir[2] * g_client->refdef.viewaxis[2][2];

        dir[0] = front;
        dir[1] = left;
        dir[2] = 0;
        dist = VectorLength(dir);
        if (dist < 0.1f) {
            dist = 0.1f;
        }

        g_client->v_dmg_roll = kick * left;

        g_client->v_dmg_pitch = -kick * front;

        if (front <= 0.1f) {
            front = 0.1f;
        }
        g_client->damageX = -left / front;
        g_client->damageY = up / dist;
    }

    if (g_client->damageX > 1.0f) {
        g_client->damageX = 1.0f;
    }
    if (g_client->damageX < -1.0f) {
        g_client->damageX = -1.0f;
    }

    if (g_client->damageY > 1.0f) {
        g_client->damageY = 1.0f;
    }
    if (g_client->damageY < -1.0f) {
        g_client->damageY = -1.0f;
    }

    if (kick > 10) {
        kick = 10;
    }
    g_client->damageValue = kick;
    g_client->v_dmg_time = g_client->time + DAMAGE_TIME;
    g_client->damageTime = g_client->snap->serverTime;
}

void CG_Respawn(void)
{
    g_client->thisFrameTeleport = qtrue;

    g_client->weaponSelectTime = g_client->time + 1000;

    g_client->weaponSelect = g_client->snap->ps.weapon;
}

void CG_CheckPlayerstateEvents(playerState_t *ps, playerState_t *ops)
{
    int i;
    int event;
    centity_t *cent;

    if (ps->externalEvent && ps->externalEvent != ops->externalEvent) {
        cent = &cg_entities[ps->clientNum];
        cent->currentState.event = ps->externalEvent;
        cent->currentState.eventParm = ps->externalEventParm;
        CG_EntityEvent(cent, cent->lerpOrigin);
    }

    cent = &g_client->predictedPlayerEntity;

    for (i = ps->eventSequence - MAX_PS_EVENTS; i < ps->eventSequence; i++) {
        if (ps->events[i & (MAX_PS_EVENTS - 1)] != ops->events[i & (MAX_PS_EVENTS - 1)]
            || i >= ops->eventSequence) {
            event = ps->events[i & (MAX_PS_EVENTS - 1)];

            cent->currentState.event = event;
            cent->currentState.eventParm = ps->eventParms[i & (MAX_PS_EVENTS - 1)];
            CG_EntityEvent(cent, cent->lerpOrigin);
        }
    }
}

void CG_CheckLocalSounds(playerState_t *ps, playerState_t *ops)
{
    int highScore;
    const char *s;

    if (ps->persistant[PERS_HITS] > ops->persistant[PERS_HITS]) {
        trap_S_StartLocalSound(cgs.hitSound, CHAN_LOCAL_SOUND);
    } else if (ps->persistant[PERS_HITS] < ops->persistant[PERS_HITS]) {
        trap_S_StartLocalSound(cgs.hitTeamSound, CHAN_LOCAL_SOUND);
    }

    if (ps->stats[STAT_HEALTH] < ops->stats[STAT_HEALTH] - 1) {
        fn_8c043764(ps->clientNum, 8);
        if (ps->stats[STAT_HEALTH] > 0) {
            CG_PainEvent(&g_client->predictedPlayerEntity, ps->stats[STAT_HEALTH]);
        }
    }

    if (g_client->intermissionStarted) {
        return;
    }

    if (ps->persistant[PERS_REWARD_COUNT] > ops->persistant[PERS_REWARD_COUNT]) {
        switch (ps->persistant[PERS_REWARD]) {
        case REWARD_IMPRESSIVE:
            trap_S_StartLocalSound(cgs.impressiveSound, CHAN_ANNOUNCER);
            g_client->rewardTime = g_client->time + 2000;
            g_client->rewardShader = cgs.medalImpressive;
            g_client->rewardCount = ps->persistant[PERS_IMPRESSIVE_COUNT];
            g_client->rewardSound = cgs.lcdImpressive;
            break;
        case REWARD_EXCELLENT:
            trap_S_StartLocalSound(cgs.excellentSound, CHAN_ANNOUNCER);
            g_client->rewardTime = g_client->time + 2000;
            g_client->rewardShader = cgs.medalExcellent;
            g_client->rewardCount = ps->persistant[PERS_EXCELLENT_COUNT];
            g_client->rewardSound = cgs.lcdExcellent;
            break;
        case REWARD_DENIED:
            trap_S_StartLocalSound(cgs.deniedSound, CHAN_ANNOUNCER);
            break;
        case REWARD_GAUNTLET:
            trap_S_StartLocalSound(cgs.humiliationSound, CHAN_ANNOUNCER);
            if (ps->stats[STAT_HEALTH] > 0) {
                g_client->rewardTime = g_client->time + 2000;
                g_client->rewardShader = cgs.medalGauntlet;
                g_client->rewardCount = ps->persistant[PERS_GAUNTLET_FRAG_COUNT];
                g_client->rewardSound = cgs.lcdGauntlet;
            }
            break;
        default:
            ErrorDrop("Bad reward_t");
        }
    } else {
        s = fn_8c040c34(CS_WARMUP);
        if (!s[0]) {
            if (ps->persistant[PERS_RANK] != ops->persistant[PERS_RANK]) {
                if (cgs.gametype >= GT_TEAM) {
                    if (ps->persistant[PERS_RANK] == 2) {
                        trap_S_StartLocalSound(cgs.teamsTiedSound, CHAN_ANNOUNCER);
                    } else if (ps->persistant[PERS_RANK] == 0) {
                        trap_S_StartLocalSound(cgs.redLeadsSound, CHAN_ANNOUNCER);
                    } else if (ps->persistant[PERS_RANK] == 1) {
                        trap_S_StartLocalSound(cgs.blueLeadsSound, CHAN_ANNOUNCER);
                    }
                } else if (dc_cl.numLocalClients == 1) {
                    if (ps->persistant[PERS_RANK] == 0) {
                        trap_S_StartLocalSound(cgs.takenLeadSound, CHAN_ANNOUNCER);
                    } else if (ps->persistant[PERS_RANK] == RANK_TIED_FLAG) {
                        trap_S_StartLocalSound(cgs.tiedLeadSound, CHAN_ANNOUNCER);
                    } else if ((ops->persistant[PERS_RANK] & ~RANK_TIED_FLAG) == 0) {
                        trap_S_StartLocalSound(cgs.lostLeadSound, CHAN_ANNOUNCER);
                    }
                }
            }
        }
    }

    if (cgs.timelimit > 0) {
        int msec;

        msec = g_client->time - cgs.levelStartTime;

        if (cgs.timelimit > 5 && !(g_client->timelimitWarnings & 1) && msec > (cgs.timelimit - 5) * 60 * 1000) {
            g_client->timelimitWarnings |= 1;
            trap_S_StartLocalSound(cgs.fiveMinuteSound, CHAN_ANNOUNCER);
        }
        if (!(g_client->timelimitWarnings & 2) && msec > (cgs.timelimit - 1) * 60 * 1000) {
            g_client->timelimitWarnings |= 2;
            trap_S_StartLocalSound(cgs.oneMinuteSound, CHAN_ANNOUNCER);
        }
        if (!(g_client->timelimitWarnings & 4) && msec > (cgs.timelimit * 60 + 2) * 1000) {
            g_client->timelimitWarnings |= 4;
            trap_S_StartLocalSound(cgs.suddenDeathSound, CHAN_ANNOUNCER);
        }
    }

    if (cgs.fraglimit > 0 && cgs.gametype != GT_CTF) {
        highScore = cgs.scores1;
        if (cgs.fraglimit > 3 && !(g_client->fraglimitWarnings & 1) && highScore == (cgs.fraglimit - 3)) {
            g_client->fraglimitWarnings |= 1;
            trap_S_StartLocalSound(cgs.threeFragSound, CHAN_ANNOUNCER);
        }
        if (cgs.fraglimit > 2 && !(g_client->fraglimitWarnings & 2) && highScore == (cgs.fraglimit - 2)) {
            g_client->fraglimitWarnings |= 2;
            trap_S_StartLocalSound(cgs.twoFragSound, CHAN_ANNOUNCER);
        }
        if (!(g_client->fraglimitWarnings & 4) && highScore == (cgs.fraglimit - 1)) {
            g_client->fraglimitWarnings |= 4;
            trap_S_StartLocalSound(cgs.oneFragSound, CHAN_ANNOUNCER);
        }
    }
}

void CG_TransitionPlayerState(playerState_t *ps, playerState_t *ops)
{
    if (ps->clientNum != ops->clientNum) {
        g_client->thisFrameTeleport = qtrue;
        *ops = *ps;
    }

    if (ps->damageEvent != ops->damageEvent && ps->damageCount) {
        CG_DamageFeedback(ps->damageYaw, ps->damagePitch, ps->damageCount);
    }

    if (ps->persistant[PERS_SPAWN_COUNT] != ops->persistant[PERS_SPAWN_COUNT]) {
        CG_Respawn();
    }

    if (g_client->snap->ps.pm_type != PM_INTERMISSION
        && ps->persistant[PERS_TEAM] != TEAM_SPECTATOR) {
        CG_CheckLocalSounds(ps, ops);
    }

    CG_CheckAmmo();

    CG_CheckPlayerstateEvents(ps, ops);

    if (ps->viewheight != ops->viewheight) {
        g_client->duckChange = ps->viewheight - ops->viewheight;
        g_client->duckTime = g_client->time;
    }
}
