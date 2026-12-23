#include "cg_local.h"

static void CG_OffsetThirdPersonView(void)
{
    vec3_t forward, right, up;
    vec3_t view;
    vec3_t focusAngles;
    trace_t trace;
    static vec3_t mins = { -4, -4, -4 };
    static vec3_t maxs = { 4, 4, 4 };
    vec3_t focusPoint;
    float focusDist;
    float forwardScale, sideScale;
    float angle;
    float s, c;

    g_client->refdef.vieworg[2] += g_client->predictedPlayerState.viewheight;

    if (dc_cl.demoPlayback) {
        s = sin((g_client->time * (0.05f * 65536.0f / 360.0f)) * (2 * M_PI / 65536)); c = cos((g_client->time * (0.05f * 65536.0f / 360.0f)) * (2 * M_PI / 65536));
        angle = s * 75;
        SinCos(angle, sideScale, forwardScale);
    } else if (cl_paused->integer) {
        angle = 135 + (dc_cl.time - dc_cl.levelStart) * 0.01f;
        SinCos(angle, sideScale, forwardScale);
        g_client->refdefViewAngles[PITCH] = 0;
        g_client->refdefViewAngles[ROLL] = 0;
    } else {
        angle = 0;
        forwardScale = 1;
        sideScale = 0;
    }

    VectorCopy(g_client->refdefViewAngles, focusAngles);

    if (g_client->predictedPlayerState.stats[STAT_HEALTH] <= 0) {
        focusAngles[YAW] = g_client->predictedPlayerState.stats[STAT_DEAD_YAW];
        g_client->refdefViewAngles[YAW] = g_client->predictedPlayerState.stats[STAT_DEAD_YAW];
    }

    if (focusAngles[PITCH] > 45) {
        focusAngles[PITCH] = 45;
    }
    AngleVectors(focusAngles, forward, NULL, NULL);

    VectorMA(g_client->refdef.vieworg, FOCUS_DISTANCE, forward, focusPoint);

    VectorCopy(g_client->refdef.vieworg, view);

    view[2] += 8;

    g_client->refdefViewAngles[PITCH] *= 0.5;

    AngleVectors(g_client->refdefViewAngles, forward, right, up);

    VectorMA(view, -128 * forwardScale, forward, view);
    VectorMA(view, -128 * sideScale, right, view);

    CG_Trace(&trace, g_client->refdef.vieworg, mins, maxs, view, g_client->predictedPlayerState.clientNum, MASK_SOLID);

    if (trace.fraction != 1.0) {
        VectorCopy(trace.endpos, view);
        view[2] += (1.0 - trace.fraction) * 32;

        CG_Trace(&trace, g_client->refdef.vieworg, mins, maxs, view, g_client->predictedPlayerState.clientNum, MASK_SOLID);
        VectorCopy(trace.endpos, view);
    }

    VectorCopy(view, g_client->refdef.vieworg);

    VectorSubtract(focusPoint, g_client->refdef.vieworg, focusPoint);
    focusDist = sqrt(focusPoint[0] * focusPoint[0] + focusPoint[1] * focusPoint[1]);
    if (focusDist < 1) {
        focusDist = 1;
    }
    g_client->refdefViewAngles[PITCH] = -180 / M_PI * atan2(focusPoint[2], focusDist);
    g_client->refdefViewAngles[YAW] -= angle;
}

static void CG_StepOffset(void)
{
    int timeDelta;

    timeDelta = g_client->time - g_client->stepTime;
    if (timeDelta < STEP_TIME) {
        g_client->refdef.vieworg[2] -= g_client->stepChange
            * (STEP_TIME - timeDelta) / STEP_TIME;
    }
}

static void CG_OffsetFirstPersonView(void)
{
    float *origin;
    float *angles;
    float bob;
    float ratio;
    float delta;
    float speed;
    float f;
    vec3_t predictedVelocity;
    int timeDelta;

    if (g_client->snap->ps.pm_type == PM_INTERMISSION) {
        return;
    }

    origin = g_client->refdef.vieworg;
    angles = g_client->refdefViewAngles;

    if (g_client->snap->ps.stats[STAT_HEALTH] <= 0) {
        angles[ROLL] = 40;
        angles[PITCH] = -15;
        angles[YAW] = g_client->snap->ps.stats[STAT_DEAD_YAW];
        origin[2] += g_client->predictedPlayerState.viewheight;
        return;
    }

    VectorAdd(angles, g_client->kick_angles, angles);

    if (g_client->damageTime) {
        ratio = g_client->time - g_client->damageTime;
        if (ratio < DAMAGE_DEFLECT_TIME) {
            ratio /= DAMAGE_DEFLECT_TIME;
            angles[PITCH] += ratio * g_client->v_dmg_pitch;
            angles[ROLL] += ratio * g_client->v_dmg_roll;
        } else {
            ratio = 1.0 - (ratio - DAMAGE_DEFLECT_TIME) / DAMAGE_RETURN_TIME;
            if (ratio > 0) {
                angles[PITCH] += ratio * g_client->v_dmg_pitch;
                angles[ROLL] += ratio * g_client->v_dmg_roll;
            }
        }
    }

    VectorCopy(g_client->predictedPlayerState.velocity, predictedVelocity);

    delta = DotProduct(predictedVelocity, g_client->refdef.viewaxis[0]);
    angles[PITCH] += delta * 0.002f;

    delta = DotProduct(predictedVelocity, g_client->refdef.viewaxis[1]);
    angles[ROLL] -= delta * 0.005f;

    speed = g_client->xyspeed > 200 ? g_client->xyspeed : 200;

    delta = g_client->bobfracsin * speed * 0.002f;
    if (g_client->predictedPlayerState.pm_flags & PMF_DUCKED)
        delta *= 3;
    angles[PITCH] += delta;
    delta = g_client->bobfracsin * speed * 0.002f;
    if (g_client->predictedPlayerState.pm_flags & PMF_DUCKED)
        delta *= 3;
    if (g_client->bobcycle & 1)
        delta = -delta;
    angles[ROLL] += delta;

    origin[2] += g_client->predictedPlayerState.viewheight;

    timeDelta = g_client->time - g_client->duckTime;
    if (timeDelta < DUCK_TIME) {
        g_client->refdef.vieworg[2] -= g_client->duckChange
            * (DUCK_TIME - timeDelta) / DUCK_TIME;
    }

    bob = g_client->bobfracsin * g_client->xyspeed * 0.005f;
    if (bob > 6) {
        bob = 6;
    }

    origin[2] += bob;

    delta = g_client->time - g_client->landTime;
    if (delta < LAND_DEFLECT_TIME) {
        f = delta / LAND_DEFLECT_TIME;
        g_client->refdef.vieworg[2] += g_client->landChange * f;
    } else if (delta < LAND_DEFLECT_TIME + LAND_RETURN_TIME) {
        delta -= LAND_DEFLECT_TIME;
        f = 1.0 - (delta / LAND_RETURN_TIME);
        g_client->refdef.vieworg[2] += g_client->landChange * f;
    }

    CG_StepOffset();

    VectorAdd(origin, g_client->kick_origin, origin);
}

void CG_ZoomDown_f(cg_t *cg)
{
    if (cg->zoomed) {
        return;
    }
    cg->zoomed = qtrue;
    cg->zoomTime = cg->time;
}

void CG_ZoomUp_f(cg_t *cg)
{
    if (!cg->zoomed) {
        return;
    }
    cg->zoomed = qfalse;
    cg->zoomTime = cg->time;
}

static void CG_CalcFov(void)
{
    float fov_x, fov_y;
    float f;
    float s, c;

    if (g_client->predictedPlayerState.pm_type == PM_INTERMISSION) {
        fov_x = 90;
    } else {
        if (g_client->zoomed) {
            f = (g_client->time - g_client->zoomTime) * 1.0f / ZOOM_TIME;
            if (f > 1.0) {
                fov_x = 22.5;
            } else {
                fov_x = 90 + f * (22.5 - 90);
            }
        } else {
            f = (g_client->time - g_client->zoomTime) * 1.0f / ZOOM_TIME;
            if (f > 1.0) {
                fov_x = 90;
            } else {
                fov_x = 22.5 + f * (90 - 22.5);
            }
        }
    }

    s = sin((fov_x * 32768.0f / 360.0f) * (2 * M_PI / 65536)); c = cos((fov_x * 32768.0f / 360.0f) * (2 * M_PI / 65536));
    fov_y = atan2(g_client->refdef.height, g_client->refdef.width * c / s) * 360 / M_PI;

    g_client->refdef.fov_x = fov_x;
    g_client->refdef.fov_y = fov_y;

    if (!g_client->zoomed) {
        g_client->zoomSensitivity = 1;
    } else {
        g_client->zoomSensitivity = g_client->refdef.fov_y * 1.0f / 75.0;
    }
}

static void CG_DamageBlendBlob(void)
{
    int t;
    int maxTime;
    refEntity_t ent;

    if (!g_client->damageValue) {
        return;
    }

    maxTime = DAMAGE_TIME;
    t = g_client->time - g_client->damageTime;
    if (t <= 0 || t >= maxTime) {
        return;
    }

    memset(&ent, 0, sizeof(ent));
    ent.reType = RT_SPRITE;
    ent.renderfx = RF_FIRST_PERSON;

    VectorMA(g_client->refdef.vieworg, 8, g_client->refdef.viewaxis[0], ent.origin);
    VectorMA(ent.origin, g_client->damageX * -8, g_client->refdef.viewaxis[1], ent.origin);
    VectorMA(ent.origin, g_client->damageY * 8, g_client->refdef.viewaxis[2], ent.origin);

    ent.radius = g_client->damageValue * 3;
    ent.customShader = cgs.viewBloodShader;
    ent.shaderRGBA[0] = 255;
    ent.shaderRGBA[1] = 255;
    ent.shaderRGBA[2] = 255;
    ent.shaderRGBA[3] = 200 * (1.0 - ((float)t / maxTime));
    trap_R_AddRefEntityToScene(&ent);
}

static void CG_CalcViewValues(int localClient)
{
    playerState_t *ps;

    memset(&g_client->refdef, 0, sizeof(g_client->refdef));

    g_client->refdef.width = 640;
    g_client->refdef.height = 480;

    ps = &g_client->predictedPlayerState;

    if (ps->pm_type == PM_INTERMISSION) {
        VectorCopy(ps->origin, g_client->refdef.vieworg);
        VectorCopy(ps->viewangles, g_client->refdefViewAngles);
        AnglesToAxis(g_client->refdefViewAngles, g_client->refdef.viewaxis);
        CG_CalcFov();
        return;
    }

    g_client->bobcycle = (ps->bobCycle & 128) >> 7;
    g_client->bobfracsin = fabs(sin((ps->bobCycle & 127) / 127.0 * M_PI));
    g_client->xyspeed = sqrt(ps->velocity[0] * ps->velocity[0] +
        ps->velocity[1] * ps->velocity[1]);

    VectorCopy(ps->origin, g_client->refdef.vieworg);
    VectorCopy(ps->viewangles, g_client->refdefViewAngles);

    if (cg_errorDecay->value > 0) {
        int t;
        float f;

        t = g_client->time - g_client->predictedErrorTime;
        f = (cg_errorDecay->value - t) / cg_errorDecay->value;
        if (f > 0 && f < 1) {
            VectorMA(g_client->refdef.vieworg, f, g_client->predictedError, g_client->refdef.vieworg);
        } else {
            g_client->predictedErrorTime = 0;
        }
    }

    if (g_client->renderingThirdPerson) {
        CG_OffsetThirdPersonView();
    } else {
        CG_OffsetFirstPersonView();
    }

    AnglesToAxis(g_client->refdefViewAngles, g_client->refdef.viewaxis);

    if (g_client->hyperspace) {
        g_client->refdef.rdflags |= RDF_NOWORLDMODEL | RDF_HYPERSPACE;
    }

    CG_CalcFov();
}

static void CG_PowerupTimerSounds(void)
{
    int i;
    int t;

    for (i = 0; i < MAX_POWERUPS; i++) {
        t = g_client->snap->ps.powerups[i];
        if (t <= g_client->time) {
            continue;
        }
        if (t - g_client->time >= POWERUP_BLINKS * POWERUP_BLINK_TIME) {
            continue;
        }
        if ((t - g_client->time) / POWERUP_BLINK_TIME != (t - g_client->oldTime) / POWERUP_BLINK_TIME) {
            trap_S_StartSound(NULL, g_client->snap->ps.clientNum, CHAN_ITEM, cgs.wearOffSound);
        }
    }
}

void CG_DrawActiveFrame(int localClient, int serverTime)
{
    /* A struct wrapper around the per-client cg pointer gives the disc r2/r3 choice. */
    g_client = cgs.localCg[localClient];
    g_client->time = serverTime;

    trap_R_ClearScene();

    CG_ProcessSnapshots();

    if (!g_client->snap || (g_client->snap->snapFlags & SNAPFLAG_NOT_ACTIVE)) {
        return;
    }

    trap_SetUserCmdValue(g_client->weaponSelect, g_client->zoomSensitivity);

    g_client->clientFrame++;

    CG_PredictPlayerState();

    g_client->renderingThirdPerson = g_client->snap->ps.persistant[PERS_TEAM] != TEAM_SPECTATOR
        && (g_client->snap->ps.stats[STAT_HEALTH] <= 0 || g_client->thirdPerson->integer
            || dc_cl.demoPlayback || cl_paused->integer);

    CG_CalcViewValues(localClient);

    if (!g_client->renderingThirdPerson) {
        CG_DamageBlendBlob();
    }

    if (!g_client->hyperspace) {
        CG_AddPacketEntities();
        CG_AddMarks();
        CG_AddLocalEntities();
    }
    CG_AddViewWeapon(&g_client->predictedPlayerState);

    g_client->refdef.time = g_client->time;
    memcpy(g_client->refdef.areamask, g_client->snap->areamask, sizeof(g_client->refdef.areamask));

    if (!dc_view) {
        trap_S_Respatialize(g_client->snap->ps.clientNum, g_client->refdef.vieworg, g_client->refdef.viewaxis, qfalse);
    }

    CG_PowerupTimerSounds();

    g_client->frametime = g_client->time - g_client->oldTime;
    if (g_client->frametime < 0) {
        g_client->frametime = 0;
    }
    g_client->oldTime = g_client->time;
    CG_AddLagometerFrameInfo();

    if (DC_ViewHidden()) {
        return;
    }

    DC_RenderScene(&g_client->refdef);

    CG_Draw2D();
}
