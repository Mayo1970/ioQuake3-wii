// The engine has one listener, so sounds near the other split screen players move to that listener.
#define DC_CG_SOUND
#include "cg_local.h"

#define RECENT_SOUNDS 32
#define REPEAT_TIME 100

static struct { int entityNum, view, time; sfxHandle_t sfx; } recent[RECENT_SOUNDS];
static int numRecent;

// Each view gets the same events, but the sound must play one time.
static qboolean IsRepeat(int entityNum, sfxHandle_t sfx)
{
    int i, n;

    if (dc_cl.numLocalClients == 1) {
        return qfalse;
    }
    for (i = 0; i < RECENT_SOUNDS; i++) {
        if (recent[i].sfx == sfx && recent[i].entityNum == entityNum && recent[i].view != dc_view
            && abs(dc_cl.time - recent[i].time) < REPEAT_TIME) {
            return qtrue;
        }
    }
    n = numRecent++ % RECENT_SOUNDS;
    recent[n].entityNum = entityNum;
    recent[n].view = dc_view;
    recent[n].time = dc_cl.time;
    recent[n].sfx = sfx;
    return qfalse;
}

// Finds the nearest player, and puts the sound at the same position relative to the listener.
static void ToListener(const vec3_t origin, vec3_t out)
{
    int i, j;
    float dist, best = 0;
    vec3_t delta, nearest;
    refdef_t *from = NULL, *to;

    VectorCopy(origin, out);
    for (i = 0; i < dc_cl.numLocalClients; i++) {
        cg_t *cg = cgs.localCg[dc_viewClient[i]];

        if (!cg || !cg->snap) {
            continue;
        }
        VectorSubtract(origin, cg->refdef.vieworg, delta);
        dist = VectorLengthSquared(delta);
        if (!from || dist < best) {
            best = dist;
            from = &cg->refdef;
            VectorCopy(delta, nearest);
        }
    }
    to = cgs.localCg[dc_viewClient[0]] ? &cgs.localCg[dc_viewClient[0]]->refdef : NULL;
    if (!from || !to || from == to) {
        return;
    }
    VectorCopy(to->vieworg, out);
    for (j = 0; j < 3; j++) {
        VectorMA(out, DotProduct(nearest, from->viewaxis[j]), to->viewaxis[j], out);
    }
}

void DC_StartSound(vec3_t origin, int entityNum, int channel, sfxHandle_t sfx)
{
    vec3_t pos;

    if (IsRepeat(entityNum, sfx)) {
        return;
    }
    if (origin && dc_cl.numLocalClients > 1) {
        ToListener(origin, pos);
        origin = pos;
    }
    trap_S_StartSound(origin, entityNum, channel, sfx);
}

void DC_StartLocalSound(sfxHandle_t sfx, int channel)
{
    if (!IsRepeat(-2, sfx)) {
        trap_S_StartLocalSound(sfx, channel);
    }
}

void DC_AddLoopingSound(int entityNum, const vec3_t origin, const vec3_t velocity, sfxHandle_t sfx)
{
    vec3_t pos;

    if (dc_cl.numLocalClients > 1) {
        ToListener(origin, pos);
        origin = pos;
    }
    trap_S_AddLoopingSound(entityNum, origin, velocity, sfx);
}

void DC_UpdateEntityPosition(int entityNum, const vec3_t origin)
{
    vec3_t pos;

    if (dc_cl.numLocalClients > 1) {
        ToListener(origin, pos);
        origin = pos;
    }
    trap_S_UpdateEntityPosition(entityNum, origin);
}
