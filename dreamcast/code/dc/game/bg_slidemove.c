/* bg_slidemove.c; part of the bg_pmove functionality. */
#include "../../qcommon/q_shared.h"
#include "../shared/dc_public.h"
#include "../../game/bg_local.h"

#define MAX_CLIP_PLANES 5

qboolean PM_SlideMove(qboolean gravity) {
    int bumpcount, numbumps;
    vec3_t dir;
    float d;
    int numplanes;
    vec3_t planes[MAX_CLIP_PLANES];
    vec3_t primal_velocity;
    vec3_t clipVelocity;
    int i, j, k;
    trace_t trace;
    vec3_t end;
    float time_left;
    float into;
    vec3_t endVelocity;
    vec3_t endClipVelocity;

    numbumps = 4;

    VectorCopy(pm->ps->velocity, primal_velocity);

    if (gravity) {
        VectorCopy(pm->ps->velocity, endVelocity);
        endVelocity[2] -= pm->ps->gravity * pml.frametime;
        pm->ps->velocity[2] = (pm->ps->velocity[2] + endVelocity[2]) * 0.5f;
        primal_velocity[2] = endVelocity[2];
        if (pml.groundPlane) {
            PM_ClipVelocity(pm->ps->velocity, pml.groundTrace.plane.normal, pm->ps->velocity, OVERCLIP);
        }
    }

    time_left = pml.frametime;

    if (pml.groundPlane) {
        numplanes = 1;
        VectorCopy(pml.groundTrace.plane.normal, planes[0]);
    } else {
        numplanes = 0;
    }

    VectorNormalize2(pm->ps->velocity, planes[numplanes]);
    numplanes++;

    for (bumpcount = 0; bumpcount < numbumps; bumpcount++) {
        VectorMA(pm->ps->origin, time_left, pm->ps->velocity, end);

        pm->trace(&trace, pm->ps->origin, pm->mins, pm->maxs, end, pm->ps->clientNum, pm->tracemask);

        if (trace.allsolid) {
            pm->ps->velocity[2] = 0;
            return qtrue;
        }

        if (trace.fraction > 0) {
            VectorCopy(trace.endpos, pm->ps->origin);
        }

        if (trace.fraction == 1) {
            break;
        }

        PM_AddTouchEnt(trace.entityNum);

        time_left -= time_left * trace.fraction;

        if (numplanes >= MAX_CLIP_PLANES) {
            VectorClear(pm->ps->velocity);
            return qtrue;
        }

        for (i = 0; i < numplanes; i++) {
            if (DotProduct(trace.plane.normal, planes[i]) > 0.99f) {
                VectorAdd(trace.plane.normal, pm->ps->velocity, pm->ps->velocity);
                break;
            }
        }
        if (i < numplanes) {
            continue;
        }
        VectorCopy(trace.plane.normal, planes[numplanes]);
        numplanes++;

        for (i = 0; i < numplanes; i++) {
            into = DotProduct(pm->ps->velocity, planes[i]);
            if (into >= 0.1f) {
                continue;
            }

            if (-into > pml.impactSpeed) {
                pml.impactSpeed = -into;
            }

            PM_ClipVelocity(pm->ps->velocity, planes[i], clipVelocity, OVERCLIP);

            PM_ClipVelocity(endVelocity, planes[i], endClipVelocity, OVERCLIP);

            for (j = 0; j < numplanes; j++) {
                if (j == i) {
                    continue;
                }
                if (DotProduct(clipVelocity, planes[j]) >= 0.1f) {
                    continue;
                }

                PM_ClipVelocity(clipVelocity, planes[j], clipVelocity, OVERCLIP);
                PM_ClipVelocity(endClipVelocity, planes[j], endClipVelocity, OVERCLIP);

                if (DotProduct(clipVelocity, planes[i]) >= 0) {
                    continue;
                }

                CrossProduct(planes[i], planes[j], dir);
                VectorNormalize(dir);
                d = DotProduct(dir, pm->ps->velocity);
                VectorScale(dir, d, clipVelocity);

                CrossProduct(planes[i], planes[j], dir);
                VectorNormalize(dir);
                d = DotProduct(dir, endVelocity);
                VectorScale(dir, d, endClipVelocity);

                for (k = 0; k < numplanes; k++) {
                    if (k == i || k == j) {
                        continue;
                    }
                    if (DotProduct(clipVelocity, planes[k]) >= 0.1f) {
                        continue;
                    }

                    VectorClear(pm->ps->velocity);
                    return qtrue;
                }
            }

            VectorCopy(clipVelocity, pm->ps->velocity);
            VectorCopy(endClipVelocity, endVelocity);
            break;
        }
    }

    if (gravity) {
        VectorCopy(endVelocity, pm->ps->velocity);
    }

    if (pm->ps->pm_time) {
        VectorCopy(primal_velocity, pm->ps->velocity);
    }

    return (bumpcount != 0);
}

void PM_StepSlideMove(qboolean gravity) {
    vec3_t start_o, start_v;
    vec3_t down_o, down_v;
    trace_t trace;
    vec3_t up, down;

    VectorCopy(pm->ps->origin, start_o);
    VectorCopy(pm->ps->velocity, start_v);

    if (PM_SlideMove(gravity) == 0) {
        return;
    }

    VectorCopy(start_o, down);
    down[2] -= STEPSIZE;
    pm->trace(&trace, start_o, pm->mins, pm->maxs, down, pm->ps->clientNum, pm->tracemask);
    VectorSet(up, 0, 0, 1);
    if (pm->ps->velocity[2] > 0 && (trace.fraction == 1.0f ||
                                    DotProduct(trace.plane.normal, up) < 0.7f)) {
        return;
    }

    VectorCopy(pm->ps->origin, down_o);
    VectorCopy(pm->ps->velocity, down_v);
    (void)down_o;
    (void)down_v;

    VectorCopy(start_o, up);
    up[2] += STEPSIZE;

    pm->trace(&trace, up, pm->mins, pm->maxs, up, pm->ps->clientNum, pm->tracemask);
    if (trace.allsolid) {
        if (pm->debugLevel) {
            Com_Printf("%i:bend can't step\n", c_pmove);
        }
        return;
    }

    VectorCopy(up, pm->ps->origin);
    VectorCopy(start_v, pm->ps->velocity);

    PM_SlideMove(gravity);

    VectorCopy(pm->ps->origin, down);
    down[2] -= STEPSIZE;
    pm->trace(&trace, pm->ps->origin, pm->mins, pm->maxs, down, pm->ps->clientNum, pm->tracemask);
    if (!trace.allsolid) {
        VectorCopy(trace.endpos, pm->ps->origin);
    }
    if (trace.fraction < 1.0f) {
        PM_ClipVelocity(pm->ps->velocity, trace.plane.normal, pm->ps->velocity, OVERCLIP);
    }

    {
        float delta;

        delta = pm->ps->origin[2] - start_o[2];
        if (delta > 2) {
            if (delta < 7) {
                PM_AddEvent(EV_STEP_4);
            } else if (delta < 11) {
                PM_AddEvent(EV_STEP_8);
            } else if (delta < 15) {
                PM_AddEvent(EV_STEP_12);
            } else {
                PM_AddEvent(EV_STEP_16);
            }
        }
        if (pm->debugLevel) {
            Com_Printf("%i:stepped\n", c_pmove);
        }
    }
}
