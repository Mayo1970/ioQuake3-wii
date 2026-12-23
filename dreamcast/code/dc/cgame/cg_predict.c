#include "cg_local.h"

static pmove_t cg_pmove;

static int cg_numSolidEntities;
static centity_t *cg_solidEntities[MAX_ENTITIES_IN_SNAPSHOT];
static int cg_numTriggerEntities;
static centity_t *cg_triggerEntities[MAX_ENTITIES_IN_SNAPSHOT];

void CG_BuildSolidList(void)
{
    int i;
    centity_t *cent;
    snapshot_t *snap;
    entityState_t *ent;

    cg_numSolidEntities = 0;
    cg_numTriggerEntities = 0;

    if (g_client->nextSnap && !g_client->nextFrameTeleport && !g_client->thisFrameTeleport) {
        snap = g_client->nextSnap;
    } else {
        snap = g_client->snap;
    }

    for (i = 0; i < snap->numEntities; i++) {
        cent = &cg_entities[snap->entities[i].number];
        ent = &cent->currentState;

        if (ent->eType == ET_ITEM || ent->eType == ET_PUSH_TRIGGER || ent->eType == ET_TELEPORT_TRIGGER) {
            cg_triggerEntities[cg_numTriggerEntities] = cent;
            cg_numTriggerEntities++;
            continue;
        }

        if (cent->nextState.solid) {
            cg_solidEntities[cg_numSolidEntities] = cent;
            cg_numSolidEntities++;
            continue;
        }
    }
}

static void CG_ClipMoveToEntities(const vec3_t start, const vec3_t mins, const vec3_t maxs, const vec3_t end,
                                  int skipNumber, int mask, trace_t *tr)
{
    int i, x, zd, zu;
    trace_t trace;
    entityState_t *ent;
    clipHandle_t cmodel;
    vec3_t bmins, bmaxs;
    vec3_t origin, angles;
    centity_t *cent;

    for (i = 0; i < cg_numSolidEntities; i++) {
        cent = cg_solidEntities[i];
        ent = &cent->currentState;

        if (ent->number == skipNumber) {
            continue;
        }

        if (ent->solid == SOLID_BMODEL) {
            cmodel = trap_CM_InlineModel(ent->modelindex);
            VectorCopy(cent->lerpAngles, angles);
            BG_EvaluateTrajectory(&cent->currentState.pos, g_client->physicsTime, origin);
        } else {
            x = (ent->solid & 255);
            zd = ((ent->solid >> 8) & 255);
            zu = ((ent->solid >> 16) & 255) - 32;

            bmins[0] = bmins[1] = -x;
            bmaxs[0] = bmaxs[1] = x;
            bmins[2] = -zd;
            bmaxs[2] = zu;

            cmodel = trap_CM_TempBoxModel(bmins, bmaxs);
            VectorCopy(vec3_origin, angles);
            VectorCopy(cent->lerpOrigin, origin);
        }

        trap_CM_TransformedBoxTrace(&trace, start, end, mins, maxs, cmodel, mask, origin, angles);

        if (trace.allsolid || trace.fraction < tr->fraction) {
            trace.entityNum = ent->number;
            *tr = trace;
        } else if (trace.startsolid) {
            tr->startsolid = qtrue;
        }
        if (tr->allsolid) {
            return;
        }
    }
}

void CG_Trace(trace_t *result, const vec3_t start, const vec3_t mins, const vec3_t maxs, const vec3_t end,
              int skipNumber, int mask)
{
    trace_t t;

    trap_CM_BoxTrace(&t, start, end, mins, maxs, 0, mask);
    t.entityNum = t.fraction != 1.0 ? ENTITYNUM_WORLD : ENTITYNUM_NONE;
    CG_ClipMoveToEntities(start, mins, maxs, end, skipNumber, mask, &t);

    *result = t;
}

int CG_PointContents(const vec3_t point, int passEntityNum)
{
    int i;
    entityState_t *ent;
    centity_t *cent;
    clipHandle_t cmodel;
    int contents;

    contents = trap_CM_PointContents(point, 0);

    for (i = 0; i < cg_numSolidEntities; i++) {
        cent = cg_solidEntities[i];

        ent = &cent->currentState;

        if (ent->number == passEntityNum) {
            continue;
        }

        if (ent->solid != SOLID_BMODEL) {
            continue;
        }

        cmodel = trap_CM_InlineModel(ent->modelindex);
        if (!cmodel) {
            continue;
        }

        contents |= trap_CM_TransformedPointContents(point, cmodel, ent->origin, ent->angles);
    }

    return contents;
}

static void CG_InterpolatePlayerState(qboolean grabAngles)
{
    float f;
    int i;
    playerState_t *out;
    snapshot_t *prev, *next;

    out = &g_client->predictedPlayerState;
    prev = g_client->snap;
    next = g_client->nextSnap;

    *out = g_client->snap->ps;

    if (grabAngles) {
        usercmd_t cmd;
        int cmdNum;

        cmdNum = trap_GetCurrentCmdNumber();
        trap_GetUserCmd(cmdNum, &cmd);

        PM_UpdateViewAngles(out, &cmd);
    }

    if (g_client->nextFrameTeleport) {
        return;
    }

    if (!next || next->serverTime <= prev->serverTime) {
        return;
    }

    f = (float)(g_client->time - prev->serverTime) / (next->serverTime - prev->serverTime);

    i = next->ps.bobCycle;
    if (i < prev->ps.bobCycle) {
        i += 256;
    }
    out->bobCycle = prev->ps.bobCycle + f * (i - prev->ps.bobCycle);

    for (i = 0; i < 3; i++) {
        out->origin[i] = prev->ps.origin[i] + f * (next->ps.origin[i] - prev->ps.origin[i]);
        if (!grabAngles) {
            out->viewangles[i] = LerpAngle(prev->ps.viewangles[i], next->ps.viewangles[i], f);
        }
        out->velocity[i] = prev->ps.velocity[i] + f * (next->ps.velocity[i] - prev->ps.velocity[i]);
    }
}

static void CG_TouchItem(centity_t *cent)
{
    gitem_t *item;

    if (!cg_predictItems->integer) {
        return;
    }
    if (!BG_PlayerTouchesItem(&g_client->predictedPlayerState, &cent->currentState, g_client->time)) {
        return;
    }

    if (cent->miscTime == g_client->time) {
        return;
    }

    if (!BG_CanItemBeGrabbed(cgs.gametype, &cent->currentState, &g_client->predictedPlayerState)) {
        return;
    }

    item = &bg_itemlist[cent->currentState.modelindex];

    if (g_client->predictedPlayerState.persistant[PERS_TEAM] == TEAM_RED && item->giTag == PW_REDFLAG)
        return;
    if (g_client->predictedPlayerState.persistant[PERS_TEAM] == TEAM_BLUE && item->giTag == PW_BLUEFLAG)
        return;

    BG_AddPredictableEventToPlayerstate(EV_ITEM_PICKUP, cent->currentState.modelindex,
                                        &g_client->predictedPlayerState);

    cent->currentState.eFlags |= EF_NODRAW;

    cent->miscTime = g_client->time;

    if (item->giType == IT_WEAPON) {
        g_client->predictedPlayerState.stats[STAT_WEAPONS] |= 1 << item->giTag;
        if (!g_client->predictedPlayerState.ammo[item->giTag]) {
            g_client->predictedPlayerState.ammo[item->giTag] = 1;
        }
    }
}

static void CG_TouchTriggerPrediction(void)
{
    int i;
    trace_t trace;
    entityState_t *ent;
    clipHandle_t cmodel;
    centity_t *cent;
    qboolean spectator;

    if (g_client->predictedPlayerState.stats[STAT_HEALTH] <= 0) {
        return;
    }

    spectator = (g_client->predictedPlayerState.pm_type == PM_SPECTATOR);

    if (g_client->predictedPlayerState.pm_type != PM_NORMAL && !spectator) {
        return;
    }

    for (i = 0; i < cg_numTriggerEntities; i++) {
        cent = cg_triggerEntities[i];
        ent = &cent->currentState;

        if (ent->eType == ET_ITEM && !spectator) {
            CG_TouchItem(cent);
            continue;
        }

        if (ent->solid != SOLID_BMODEL) {
            continue;
        }

        cmodel = trap_CM_InlineModel(ent->modelindex);
        if (!cmodel) {
            continue;
        }

        trap_CM_BoxTrace(&trace, g_client->predictedPlayerState.origin, g_client->predictedPlayerState.origin,
                    cg_pmove.mins, cg_pmove.maxs, cmodel, -1);

        if (!trace.startsolid) {
            continue;
        }

        if (ent->eType == ET_TELEPORT_TRIGGER) {
            g_client->hyperspace = qtrue;
        } else {
            float s;
            vec3_t dir;

            if (spectator) {
                continue;
            }

            if (g_client->predictedPlayerState.powerups[PW_FLIGHT]) {
                continue;
            }

            VectorNormalize2(ent->origin2, dir);
            s = DotProduct(g_client->predictedPlayerState.velocity, dir);
            if (s < 500) {
                BG_AddPredictableEventToPlayerstate(EV_JUMP_PAD, 0, &g_client->predictedPlayerState);
            }
            VectorCopy(ent->origin2, g_client->predictedPlayerState.velocity);
        }
    }
}

void CG_PredictPlayerState(void)
{
    int cmdNum, current;
    playerState_t oldPlayerState;
    qboolean moved;
    usercmd_t oldestCmd;
    usercmd_t latestCmd;

    g_client->hyperspace = qfalse;

    if (!g_client->validPPS) {
        g_client->validPPS = qtrue;
        g_client->predictedPlayerState = g_client->snap->ps;
    }

    if (dc_cl.demoPlayback || (g_client->snap->ps.pm_flags & PMF_FOLLOW)) {
        CG_InterpolatePlayerState(qfalse);
        return;
    }

    if (cg_nopredict->integer || cg_synchronousClients->integer) {
        CG_InterpolatePlayerState(qtrue);
        return;
    }

    cg_pmove.ps = &g_client->predictedPlayerState;
    cg_pmove.trace = CG_Trace;
    cg_pmove.pointcontents = CG_PointContents;
    if (cg_pmove.ps->pm_type == PM_DEAD) {
        cg_pmove.tracemask = MASK_PLAYERSOLID & ~CONTENTS_BODY;
    } else {
        cg_pmove.tracemask = MASK_PLAYERSOLID;
    }
    if (g_client->snap->ps.persistant[PERS_TEAM] == TEAM_SPECTATOR) {
        cg_pmove.tracemask &= ~CONTENTS_BODY;
    }
    cg_pmove.noFootsteps = (cgs.dmflags & DF_NO_FOOTSTEPS) > 0;

    // The solid list is shared, and the last view to build it can be a different one.
    if (dc_cl.numLocalClients > 1) {
        CG_BuildSolidList();
    }

    oldPlayerState = g_client->predictedPlayerState;

    current = trap_GetCurrentCmdNumber();

    cmdNum = current - CMD_BACKUP + 1;
    trap_GetUserCmd(cmdNum, &oldestCmd);
    if (oldestCmd.serverTime > g_client->snap->ps.commandTime
        && oldestCmd.serverTime < g_client->time) {
        if (cg_showmiss->integer) {
            Com_DPrintf("exceeded PACKET_BACKUP on commands\n");
        }
        return;
    }

    trap_GetUserCmd(current, &latestCmd);

    if (g_client->nextSnap && !g_client->nextFrameTeleport && !g_client->thisFrameTeleport) {
        g_client->predictedPlayerState = g_client->nextSnap->ps;
        g_client->physicsTime = g_client->nextSnap->serverTime;
    } else {
        g_client->predictedPlayerState = g_client->snap->ps;
        g_client->physicsTime = g_client->snap->serverTime;
    }

    moved = qfalse;
    for (cmdNum = current - CMD_BACKUP + 1; cmdNum <= current; cmdNum++) {
        trap_GetUserCmd(cmdNum, &cg_pmove.cmd);

        if (cg_pmove.cmd.serverTime <= g_client->predictedPlayerState.commandTime) {
            continue;
        }

        if (cg_pmove.cmd.serverTime > latestCmd.serverTime) {
            continue;
        }

        if (g_client->predictedPlayerState.commandTime == oldPlayerState.commandTime) {
            vec3_t delta;
            float len;

            if (g_client->thisFrameTeleport) {
                VectorClear(g_client->predictedError);
                if (cg_showmiss->integer) {
                    Com_DPrintf("PredictionTeleport\n");
                }
                g_client->thisFrameTeleport = qfalse;
            } else {
                vec3_t adjusted;
                CG_AdjustPositionForMover(g_client->predictedPlayerState.origin,
                            g_client->predictedPlayerState.groundEntityNum, g_client->physicsTime,
                            g_client->oldTime, adjusted);

                VectorSubtract(oldPlayerState.origin, adjusted, delta);
                len = VectorLength(delta);
                if (len > 0.1) {
                    if (cg_showmiss->integer) {
                        Com_DPrintf("Prediction miss: %f\n", len);
                    }
                    if (cg_errorDecay->integer) {
                        int t;
                        float f;

                        t = g_client->time - g_client->predictedErrorTime;
                        f = (cg_errorDecay->value - t) / cg_errorDecay->value;
                        if (f < 0) {
                            f = 0;
                        }
                        if (f > 0 && cg_showmiss->integer) {
                            Com_DPrintf("Double prediction decay: %f\n", f);
                        }
                        VectorScale(g_client->predictedError, f, g_client->predictedError);
                    } else {
                        VectorClear(g_client->predictedError);
                    }
                    VectorAdd(delta, g_client->predictedError, g_client->predictedError);
                    g_client->predictedErrorTime = g_client->oldTime;
                }
            }
        }

        cg_pmove.gauntletHit = qfalse;

        Pmove(&cg_pmove);

        moved = qtrue;

        CG_TouchTriggerPrediction();
    }

    if (cg_showmiss->integer > 1) {
        Com_DPrintf("[%i : %i] ", cg_pmove.cmd.serverTime, g_client->time);
    }

    if (!moved) {
        if (cg_showmiss->integer) {
            Com_DPrintf("not moved\n");
        }
        return;
    }

    CG_AdjustPositionForMover(g_client->predictedPlayerState.origin, g_client->predictedPlayerState.groundEntityNum,
                g_client->physicsTime, g_client->time, g_client->predictedPlayerState.origin);

    CG_TransitionPlayerState(&g_client->predictedPlayerState, &oldPlayerState);
}
