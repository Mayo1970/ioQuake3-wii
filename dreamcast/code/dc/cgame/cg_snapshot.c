#include "cg_local.h"

static void CG_ResetEntity(centity_t *cent)
{
    cent->previousEvent = 0;

    cent->trailTime = g_client->snap->serverTime;

    cent->lerpOrigin[0] = cent->currentState.origin[0];
    cent->lerpOrigin[1] = cent->currentState.origin[1];
    cent->lerpOrigin[2] = cent->currentState.origin[2];
    cent->lerpAngles[0] = cent->currentState.angles[0];
    cent->lerpAngles[1] = cent->currentState.angles[1];
    cent->lerpAngles[2] = cent->currentState.angles[2];
    if (cent->currentState.eType == ET_PLAYER) {
        CG_ResetPlayerEntity(cent);
    }
}

static void CG_TransitionEntity(centity_t *cent)
{
    if (g_8c232bdc == dc_cl.framecount) {
        return;
    }

    cent->currentState = cent->nextState;
    cent->currentValid = qtrue;

    if (!cent->interpolate) {
        CG_ResetEntity(cent);
    }

    cent->interpolate = qfalse;

    CG_CheckEvents(cent);
}

void CG_SetInitialSnapshot(snapshot_t *snap)
{
    int i;
    centity_t *cent;
    entityState_t *state;

    g_client->snap = snap;

    BG_PlayerStateToEntityState(&snap->ps, &cg_entities[snap->ps.clientNum].currentState, qfalse);

    CG_BuildSolidList();

    CG_ExecuteNewServerCommands(snap->serverCommandSequence);

    CG_Respawn();

    for (i = 0; i < g_client->snap->numEntities; i++) {
        state = &g_client->snap->entities[i];
        cent = &cg_entities[state->number];

        cent->currentState = *state;
        cent->interpolate = qfalse;
        cent->currentValid = qtrue;

        CG_ResetEntity(cent);

        CG_CheckEvents(cent);
    }
}

static void CG_TransitionSnapshot(void)
{
    centity_t *cent;
    snapshot_t *oldFrame;
    int i;

    CG_ExecuteNewServerCommands(g_client->nextSnap->serverCommandSequence);

    if (g_8c232bdc != dc_cl.framecount) {
        for (i = 0; i < g_client->snap->numEntities; i++) {
            cg_entities[g_client->snap->entities[i].number].currentValid = qfalse;
        }
    }

    oldFrame = g_client->snap;
    g_client->snap = g_client->nextSnap;

    BG_PlayerStateToEntityState(&g_client->snap->ps, &cg_entities[g_client->snap->ps.clientNum].currentState, qfalse);
    cg_entities[g_client->snap->ps.clientNum].interpolate = qfalse;

    if (g_8c232bdc != dc_cl.framecount) {
        for (i = 0; i < g_client->snap->numEntities; i++) {
            cent = &cg_entities[g_client->snap->entities[i].number];
            CG_TransitionEntity(cent);
        }
    }

    g_client->nextSnap = NULL;

    if (oldFrame) {
        playerState_t *ops, *ps;

        ops = &oldFrame->ps;
        ps = &g_client->snap->ps;
        if ((ps->eFlags ^ ops->eFlags) & EF_TELEPORT_BIT) {
            g_client->thisFrameTeleport = qtrue;
        }

        if (dc_cl.demoPlayback || (g_client->snap->ps.pm_flags & PMF_FOLLOW)
            || cg_nopredict->integer || cg_synchronousClients->integer) {
            CG_TransitionPlayerState(ps, ops);
        }
    }
}

static void CG_SetNextSnap(snapshot_t *snap)
{
    int num;
    entityState_t *es;
    centity_t *cent;

    g_client->nextSnap = snap;

    BG_PlayerStateToEntityState(&snap->ps, &cg_entities[snap->ps.clientNum].nextState, qfalse);
    cg_entities[g_client->snap->ps.clientNum].interpolate = qtrue;

    if (g_8c232bdc != dc_cl.framecount) {
        for (num = 0; num < snap->numEntities; num++) {
            es = &snap->entities[num];
            cent = &cg_entities[es->number];

            cent->nextState = *es;

            if (!cent->currentValid || ((cent->currentState.eFlags ^ es->eFlags) & EF_TELEPORT_BIT)) {
                cent->interpolate = qfalse;
            } else {
                cent->interpolate = qtrue;
            }
        }
    }

    if (g_client->snap && ((snap->ps.eFlags ^ g_client->snap->ps.eFlags) & EF_TELEPORT_BIT)) {
        g_client->nextFrameTeleport = qtrue;
    } else {
        g_client->nextFrameTeleport = qfalse;
    }

    if (g_client->nextSnap->ps.clientNum != g_client->snap->ps.clientNum) {
        g_client->nextFrameTeleport = qtrue;
        fn_8c0466e4(g_client);
    }

    if ((g_client->nextSnap->snapFlags ^ g_client->snap->snapFlags) & SNAPFLAG_SERVERCOUNT) {
        g_client->nextFrameTeleport = qtrue;
    }

    CG_BuildSolidList();
}

static snapshot_t *CG_ReadNextSnapshot(void)
{
    qboolean r;
    snapshot_t *dest;

    if (g_client->latestSnapshotNum > g_client->processedSnapshotNum + 1000) {
        ErrorDrop("CG_ReadNextSnapshot: way out of range, %i > %i",
            g_client->latestSnapshotNum, g_client->processedSnapshotNum);
    }

    if (g_client->snap == &g_client->activeSnapshots[0]) {
        dest = &g_client->activeSnapshots[1];
    } else {
        dest = &g_client->activeSnapshots[0];
    }

    while (g_client->processedSnapshotNum < g_client->latestSnapshotNum) {
        g_client->processedSnapshotNum++;
        r = trap_GetSnapshot(g_client->processedSnapshotNum, dest);

        if (r) {
            CG_AddLagometerSnapshotInfo(dest);
            return dest;
        }

        CG_AddLagometerSnapshotInfo(NULL);
    }

    return NULL;
}

void CG_ProcessSnapshots(void)
{
    snapshot_t *snap;
    int n;

    trap_GetCurrentSnapshotNumber(&n, &g_client->latestSnapshotTime);
    if (n != g_client->latestSnapshotNum) {
        if (n < g_client->latestSnapshotNum) {
            ErrorDrop("CG_ProcessSnapshots: n < cg->latestSnapshotNum");
        }
        g_client->latestSnapshotNum = n;
    }

    while (!g_client->snap) {
        snap = CG_ReadNextSnapshot();
        if (!snap) {
            return;
        }

        if (!(snap->snapFlags & SNAPFLAG_NOT_ACTIVE)) {
            CG_SetInitialSnapshot(snap);
        }
    }

    do {
        if (!g_client->nextSnap) {
            snap = CG_ReadNextSnapshot();

            if (!snap) {
                break;
            }

            CG_SetNextSnap(snap);

            if (g_client->nextSnap->serverTime < g_client->snap->serverTime) {
                ErrorDrop("CG_ProcessSnapshots: Server time went backwards");
            }
        }

        if (g_client->time >= g_client->snap->serverTime && g_client->time < g_client->nextSnap->serverTime) {
            break;
        }

        CG_TransitionSnapshot();
    } while (1);

    if (g_client->time < g_client->snap->serverTime) {
        g_client->time = g_client->snap->serverTime;
    }
    if (g_client->nextSnap != NULL && g_client->nextSnap->serverTime <= g_client->time) {
        ErrorDrop("CG_ProcessSnapshots: cg->nextSnap->serverTime <= cg->time");
    }

    g_8c232bdc = dc_cl.framecount;
}
