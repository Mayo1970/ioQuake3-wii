#include "cg_local.h"

static void CG_MachineGunEjectBrass(centity_t *cent)
{
    localEntity_t *le;
    refEntity_t *re;
    vec3_t velocity, xvelocity;
    vec3_t offset, xoffset;
    float waterScale = 1.0f;
    vec3_t v[3];

    if (!cg_flag54) {
        return;
    }

    le = CG_AllocLocalEntity();
    re = &le->refEntity;

    velocity[0] = 0;
    velocity[1] = -50 + 40 * crandom();
    velocity[2] = 100 + 50 * crandom();

    le->leType = LE_FRAGMENT;
    le->startTime = g_client->time;
    le->endTime = le->startTime + BRASS_TIME + (BRASS_TIME / 4) * random();

    le->pos.trType = TR_GRAVITY;
    le->pos.trTime = g_client->time - (rand() & 15);

    AnglesToAxis(cent->lerpAngles, v);

    offset[0] = 8;
    offset[1] = -4;
    offset[2] = 24;

    xoffset[0] = offset[0] * v[0][0] + offset[1] * v[1][0] + offset[2] * v[2][0];
    xoffset[1] = offset[0] * v[0][1] + offset[1] * v[1][1] + offset[2] * v[2][1];
    xoffset[2] = offset[0] * v[0][2] + offset[1] * v[1][2] + offset[2] * v[2][2];
    VectorAdd(cent->lerpOrigin, xoffset, re->origin);

    VectorCopy(re->origin, le->pos.trBase);

    if (CG_PointContents(re->origin, -1) & CONTENTS_WATER) {
        waterScale = 0.10f;
    }

    xvelocity[0] = velocity[0] * v[0][0] + velocity[1] * v[1][0] + velocity[2] * v[2][0];
    xvelocity[1] = velocity[0] * v[0][1] + velocity[1] * v[1][1] + velocity[2] * v[2][1];
    xvelocity[2] = velocity[0] * v[0][2] + velocity[1] * v[1][2] + velocity[2] * v[2][2];
    VectorScale(xvelocity, waterScale, le->pos.trDelta);

    AxisCopy(axisDefault, re->axis);
    re->hModel = cgs.machinegunBrassModel;

    le->bounceFactor = 0.4f * waterScale;

    le->angles.trType = TR_LINEAR;
    le->angles.trTime = g_client->time;
    le->angles.trBase[0] = rand() & 31;
    le->angles.trBase[1] = rand() & 31;
    le->angles.trBase[2] = rand() & 31;
    le->angles.trDelta[0] = 2;
    le->angles.trDelta[1] = 1;
    le->angles.trDelta[2] = 0;

    le->leFlags = LEF_TUMBLE;
    le->leBounceSoundType = LEBS_BRASS;
    le->leMarkType = LEMT_NONE;
}

static void CG_ShotgunEjectBrass(centity_t *cent)
{
    localEntity_t *le;
    refEntity_t *re;
    vec3_t velocity, xvelocity;
    vec3_t offset, xoffset;
    vec3_t v[3];
    int i;

    if (!cg_flag54) {
        return;
    }

    for (i = 0; i < 2; i++) {
        float waterScale = 1.0f;

        le = CG_AllocLocalEntity();
        re = &le->refEntity;

        velocity[0] = 60 + 60 * crandom();
        if (i == 0) {
            velocity[1] = 40 + 10 * crandom();
        } else {
            velocity[1] = -40 + 10 * crandom();
        }
        velocity[2] = 100 + 50 * crandom();

        le->leType = LE_FRAGMENT;
        le->startTime = g_client->time;
        le->endTime = le->startTime + BRASS_TIME * 3 + BRASS_TIME * random();

        le->pos.trType = TR_GRAVITY;
        le->pos.trTime = g_client->time;

        AnglesToAxis(cent->lerpAngles, v);

        offset[0] = 8;
        offset[1] = 0;
        offset[2] = 24;

        xoffset[0] = offset[0] * v[0][0] + offset[1] * v[1][0] + offset[2] * v[2][0];
        xoffset[1] = offset[0] * v[0][1] + offset[1] * v[1][1] + offset[2] * v[2][1];
        xoffset[2] = offset[0] * v[0][2] + offset[1] * v[1][2] + offset[2] * v[2][2];
        VectorAdd(cent->lerpOrigin, xoffset, re->origin);
        VectorCopy(re->origin, le->pos.trBase);
        if (CG_PointContents(re->origin, -1) & CONTENTS_WATER) {
            waterScale = 0.10f;
        }

        xvelocity[0] = velocity[0] * v[0][0] + velocity[1] * v[1][0] + velocity[2] * v[2][0];
        xvelocity[1] = velocity[0] * v[0][1] + velocity[1] * v[1][1] + velocity[2] * v[2][1];
        xvelocity[2] = velocity[0] * v[0][2] + velocity[1] * v[1][2] + velocity[2] * v[2][2];
        VectorScale(xvelocity, waterScale, le->pos.trDelta);

        AxisCopy(axisDefault, re->axis);
        re->hModel = cgs.shotgunBrassModel;
        le->bounceFactor = 0.3f;

        le->angles.trType = TR_LINEAR;
        le->angles.trTime = g_client->time;
        le->angles.trBase[0] = rand() & 31;
        le->angles.trBase[1] = rand() & 31;
        le->angles.trBase[2] = rand() & 31;
        le->angles.trDelta[0] = 1;
        le->angles.trDelta[1] = 0.5f;
        le->angles.trDelta[2] = 0;

        le->leFlags = LEF_TUMBLE;
        le->leBounceSoundType = LEBS_BRASS;
        le->leMarkType = LEMT_NONE;
    }
}

void CG_RailTrail(clientInfo_t *ci, vec3_t start, vec3_t end)
{
    localEntity_t *le;
    refEntity_t *re;

    le = CG_AllocLocalEntity();
    re = &le->refEntity;

    le->leType = LE_FADE_RGB;
    le->startTime = g_client->time;
    le->endTime = g_client->time + (float)RAIL_TRAIL_TIME;
    le->lifeRate = 1.0f / (le->endTime - le->startTime);

    re->shaderTime = g_client->time / 1000.0f;
    re->reType = RT_RAIL_RINGS;
    re->customShader = cgs.railRingsShader;

    VectorCopy(start, re->origin);
    VectorCopy(end, re->oldorigin);

    re->origin[2] -= 8;
    re->oldorigin[2] -= 8;

    le->color[0] = ci->color[0] * 0.75f;
    le->color[1] = ci->color[1] * 0.75f;
    le->color[2] = ci->color[2] * 0.75f;
    le->color[3] = 1.0f;

    AxisClear(re->axis);

    le = CG_AllocLocalEntity();
    re = &le->refEntity;

    le->leType = LE_FADE_RGB;
    le->startTime = g_client->time;
    le->endTime = g_client->time + (float)RAIL_TRAIL_TIME;
    le->lifeRate = 1.0f / (le->endTime - le->startTime);

    re->shaderTime = g_client->time / 1000.0f;
    re->reType = RT_RAIL_CORE;
    re->customShader = cgs.railCoreShader;

    VectorCopy(start, re->origin);
    VectorCopy(end, re->oldorigin);

    re->origin[2] -= 8;
    re->oldorigin[2] -= 8;

    le->color[0] = ci->color[0] * 0.75f;
    le->color[1] = ci->color[1] * 0.75f;
    le->color[2] = ci->color[2] * 0.75f;
    le->color[3] = 1.0f;

    AxisClear(re->axis);
}

static void CG_RocketTrail(centity_t *ent, const weaponInfo_t *wi)
{
    int step;
    vec3_t origin, lastPos;
    int t;
    int startTime, contents;
    int lastContents;
    entityState_t *es;
    vec3_t up;
    localEntity_t *smoke;

    up[0] = 0;
    up[1] = 0;
    up[2] = 0;

    step = 50;

    es = &ent->currentState;
    startTime = ent->trailTime;
    t = step * ((startTime + step) / step);

    BG_EvaluateTrajectory(&es->pos, g_client->time, origin);
    contents = CG_PointContents(origin, -1);

    if (es->pos.trType == TR_STATIONARY) {
        ent->trailTime = g_client->time;
        return;
    }

    BG_EvaluateTrajectory(&es->pos, ent->trailTime, lastPos);
    lastContents = CG_PointContents(lastPos, -1);

    ent->trailTime = g_client->time;

    if (contents & (CONTENTS_WATER | CONTENTS_SLIME | CONTENTS_LAVA)) {
        if (contents & lastContents & CONTENTS_WATER) {
            CG_BubbleTrail(lastPos, origin, 8);
        }
        return;
    }

    for (; t <= ent->trailTime; t += step) {
        BG_EvaluateTrajectory(&es->pos, t, lastPos);

        smoke = CG_SmokePuff(lastPos, up,
                            wi->trailRadius,
                            1, 1, 1, 0.33f,
                            wi->wiTrailTime,
                            t,
                            0,
                            cgs.smokePuffShader);
        smoke->leType = LE_SCALE_FADE;
    }
}

void CG_GrappleTrail(centity_t *ent, const weaponInfo_t *wi)
{
    vec3_t origin;
    entityState_t *es;
    vec3_t forward, up;
    refEntity_t beam;

    es = &ent->currentState;

    BG_EvaluateTrajectory(&es->pos, g_client->time, origin);
    ent->trailTime = g_client->time;

    memset(&beam, 0, sizeof(beam));
    VectorCopy(cg_entities[ent->currentState.otherEntityNum].lerpOrigin, beam.origin);
    beam.origin[2] += 26;
    AngleVectors(cg_entities[ent->currentState.otherEntityNum].lerpAngles, forward, NULL, up);
    VectorMA(beam.origin, -6, up, beam.origin);
    VectorCopy(origin, beam.oldorigin);

    if (Distance(beam.origin, beam.oldorigin) < 64)
        return;

    beam.reType = RT_LIGHTNING;
    beam.customShader = cgs.lightningShader;

    AxisClear(beam.axis);
    beam.shaderRGBA[0] = 0xff;
    beam.shaderRGBA[1] = 0xff;
    beam.shaderRGBA[2] = 0xff;
    beam.shaderRGBA[3] = 0xff;
    trap_R_AddRefEntityToScene(&beam);
}

static void CG_GrenadeTrail(centity_t *ent, const weaponInfo_t *wi)
{
    CG_RocketTrail(ent, wi);
}

void CG_RegisterWeapon(int weaponNum)
{
    weaponInfo_t *weaponInfo;
    gitem_t *item, *ammo;
    char path[64];
    vec3_t mins, maxs;
    int i;
    int flags;

    if (weaponNum == 0) {
        return;
    }

    weaponInfo = &cg_weapons[weaponNum];

    if (weaponInfo->registered) {
        return;
    }

    memset(weaponInfo, 0, sizeof(*weaponInfo));
    weaponInfo->registered = qtrue;

    for (item = bg_itemlist + 1; item->classname; item++) {
        if (item->giType == IT_WEAPON && item->giTag == weaponNum) {
            weaponInfo->item = item;
            break;
        }
    }
    if (!item->classname) {
        ErrorDrop("Couldn't find weapon %i", weaponNum);
    }
    CG_RegisterItemVisuals(item - bg_itemlist);

    if (dc_cl.numLocalClients <= 1) {
        flags = 0;
    } else {
        flags = 2;
    }

    weaponInfo->weaponModel = DC_RegisterModel(item->world_model[0], flags);

    trap_R_ModelBounds(weaponInfo->weaponModel, mins, maxs);
    for (i = 0; i < 3; i++) {
        weaponInfo->weaponMidpoint[i] = mins[i] + 0.5f * (maxs[i] - mins[i]);
    }

    weaponInfo->weaponIcon = trap_R_RegisterShader(item->icon);
    weaponInfo->ammoIcon = trap_R_RegisterShader(item->icon);

    for (ammo = bg_itemlist + 1; ammo->classname; ammo++) {
        if (ammo->giType == IT_AMMO && ammo->giTag == weaponNum) {
            break;
        }
    }
    if (ammo->classname && ammo->world_model[0]) {
        weaponInfo->ammoModel = DC_RegisterModel(ammo->world_model[0], 2);
    }

    strcpy(path, item->world_model[0]);
    COM_StripExtension(path, path, sizeof(path));
    strcat(path, "_flash.md3");
    weaponInfo->flashModel = DC_RegisterModel(path, flags);

    if (weaponNum == WP_MACHINEGUN || weaponNum == WP_GAUNTLET || weaponNum == WP_BFG) {
        strcpy(path, item->world_model[0]);
        COM_StripExtension(path, path, sizeof(path));
        strcat(path, "_barrel.md3");
        weaponInfo->barrelModel = DC_RegisterModel(path, flags);
    }

    strcpy(path, item->world_model[0]);
    COM_StripExtension(path, path, sizeof(path));
    strcat(path, "_hand.md3");
    weaponInfo->handsModel = DC_RegisterModel(path, flags);

    if (!weaponInfo->handsModel) {
        weaponInfo->handsModel = DC_RegisterModel("models/weapons2/shotgun/shotgun_hand.md3", flags);
    }

    switch (weaponNum) {
    case WP_GAUNTLET:
        MAKERGB(weaponInfo->flashDlightColor, 0.6f, 0.6f, 1);
        weaponInfo->firingSound = DC_RegisterSound("sound/weapons/melee/fstrun.adp");
        weaponInfo->flashSound[0] = DC_RegisterSound("sound/weapons/melee/fstatck.adp");
        break;

    case WP_LIGHTNING:
        MAKERGB(weaponInfo->flashDlightColor, 0.6f, 0.6f, 1);
        weaponInfo->readySound = DC_RegisterSound("sound/weapons/melee/fsthum.adp");
        weaponInfo->firingSound = DC_RegisterSound("sound/weapons/lightning/lg_hum.adp");

        weaponInfo->flashSound[0] = DC_RegisterSound("sound/weapons/lightning/lg_fire.adp");
        cgs.lightningShader = trap_R_RegisterShader("lightningBolt");
        cgs.lightningExplosionModel = DC_RegisterModel("models/weaphits/crackle.md3", 2);
        cgs.sfx_lghit1 = DC_RegisterSound("sound/weapons/lightning/lg_hit.adp");
        cgs.sfx_lghit2 = DC_RegisterSound("sound/weapons/lightning/lg_hit2.adp");
        cgs.sfx_lghit3 = DC_RegisterSound("sound/weapons/lightning/lg_hit3.adp");
        break;

    case WP_GRAPPLING_HOOK:
        MAKERGB(weaponInfo->flashDlightColor, 0.6f, 0.6f, 1);
        weaponInfo->missileModel = DC_RegisterModel("models/ammo/rocket/rocket.md3", 2);
        weaponInfo->missileTrailFunc = CG_GrappleTrail;
        weaponInfo->missileDlight = 200;
        weaponInfo->wiTrailTime = 2000;
        weaponInfo->trailRadius = 64;
        MAKERGB(weaponInfo->missileDlightColor, 1, 1, 0.5f);
        MAKERGB(weaponInfo->flashDlightColor, 0.6f, 0.6f, 0.5f);
        weaponInfo->readySound = DC_RegisterSound("sound/weapons/melee/fsthum.adp");
        weaponInfo->firingSound = DC_RegisterSound("sound/weapons/melee/fstrun.adp");
        break;

    case WP_MACHINEGUN:
        MAKERGB(weaponInfo->flashDlightColor, 1, 1, 0);
        weaponInfo->flashSound[0] = DC_RegisterSound("sound/weapons/machinegun/machgf1b.adp");
        weaponInfo->flashSound[1] = DC_RegisterSound("sound/weapons/machinegun/machgf2b.adp");
        weaponInfo->flashSound[2] = DC_RegisterSound("sound/weapons/machinegun/machgf3b.adp");
        weaponInfo->flashSound[3] = DC_RegisterSound("sound/weapons/machinegun/machgf4b.adp");
        weaponInfo->ejectBrassFunc = CG_MachineGunEjectBrass;
        cgs.bulletExplosionShader = trap_R_RegisterShader("bulletExplosion");
        cgs.sfx_ric1 = DC_RegisterSound("sound/weapons/machinegun/ric1.adp");
        cgs.sfx_ric2 = DC_RegisterSound("sound/weapons/machinegun/ric2.adp");
        cgs.sfx_ric3 = DC_RegisterSound("sound/weapons/machinegun/ric3.adp");
        break;

    case WP_SHOTGUN:
        MAKERGB(weaponInfo->flashDlightColor, 1, 1, 0);
        weaponInfo->flashSound[0] = DC_RegisterSound("sound/weapons/shotgun/sshotf1b.adp");
        weaponInfo->ejectBrassFunc = CG_ShotgunEjectBrass;
        break;

    case WP_ROCKET_LAUNCHER:
        weaponInfo->missileModel = DC_RegisterModel("models/ammo/rocket/rocket.md3", 2);
        weaponInfo->missileSound = DC_RegisterSound("sound/weapons/rocket/rockfly.adp");
        weaponInfo->missileTrailFunc = CG_RocketTrail;
        weaponInfo->missileDlight = 200;
        weaponInfo->wiTrailTime = 2000;
        weaponInfo->trailRadius = 64;
        MAKERGB(weaponInfo->missileDlightColor, 1, 0.75f, 0);
        MAKERGB(weaponInfo->flashDlightColor, 1, 0.75f, 0);
        weaponInfo->flashSound[0] = DC_RegisterSound("sound/weapons/rocket/rocklf1a.adp");
        cgs.rocketExplosionShader = trap_R_RegisterShader("rocketExplosion");
        cgs.sfx_rockexp = DC_RegisterSound("sound/weapons/rocket/rocklx1a.adp");
        break;

    case WP_GRENADE_LAUNCHER:
        weaponInfo->missileModel = DC_RegisterModel("models/ammo/grenade1.md3", 2);
        weaponInfo->missileTrailFunc = CG_GrenadeTrail;
        weaponInfo->wiTrailTime = 700;
        weaponInfo->trailRadius = 32;
        MAKERGB(weaponInfo->flashDlightColor, 1, 0.7f, 0.5f);
        weaponInfo->flashSound[0] = DC_RegisterSound("sound/weapons/grenade/grenlf1a.adp");
        cgs.grenadeExplosionShader = trap_R_RegisterShader("grenadeExplosion");
        cgs.sfx_rockexp = DC_RegisterSound("sound/weapons/rocket/rocklx1a.adp");
        break;

    case WP_PLASMAGUN:
        weaponInfo->missileSound = DC_RegisterSound("sound/weapons/plasma/lasfly.adp");
        MAKERGB(weaponInfo->flashDlightColor, 0.6f, 0.6f, 1);
        weaponInfo->flashSound[0] = DC_RegisterSound("sound/weapons/plasma/hyprbf1a.adp");
        cgs.plasmaExplosionShader = trap_R_RegisterShader("plasmaExplosion");
        cgs.sfx_plasmaexp = DC_RegisterSound("sound/weapons/plasma/plasmx1a.adp");
        break;

    case WP_RAILGUN:
        weaponInfo->readySound = DC_RegisterSound("sound/weapons/railgun/rg_hum.adp");
        MAKERGB(weaponInfo->flashDlightColor, 1, 0.5f, 0);
        weaponInfo->flashSound[0] = DC_RegisterSound("sound/weapons/railgun/railgf1a.adp");
        cgs.railExplosionShader = trap_R_RegisterShader("railExplosion");
        cgs.railRingsShader = trap_R_RegisterShader("railDisc");
        cgs.railCoreShader = trap_R_RegisterShader("railCore");
        cgs.sfx_plasmaexp = DC_RegisterSound("sound/weapons/plasma/plasmx1a.adp");
        break;

    case WP_BFG:
        weaponInfo->readySound = DC_RegisterSound("sound/weapons/bfg/bfg_hum.adp");
        MAKERGB(weaponInfo->flashDlightColor, 1, 0.7f, 1);
        weaponInfo->flashSound[0] = DC_RegisterSound("sound/weapons/bfg/bfg_fire.adp");
        cgs.bfgExplosionShader = trap_R_RegisterShader("bfgExplosion");
        weaponInfo->missileModel = DC_RegisterModel("models/weaphits/bfg.md3", 2);
        weaponInfo->missileSound = DC_RegisterSound("sound/weapons/rocket/rockfly.adp");
        cgs.sfx_rockexp = DC_RegisterSound("sound/weapons/rocket/rocklx1a.adp");
        break;

    default:
        MAKERGB(weaponInfo->flashDlightColor, 1, 1, 1);
        weaponInfo->flashSound[0] = DC_RegisterSound("sound/weapons/rocket/rocklf1a.adp");
        break;
    }
}

static int CG_MapTorsoToWeaponFrame(clientInfo_t *ci, int frame)
{
    if (frame >= ci->animations[TORSO_DROP].firstFrame
        && frame < ci->animations[TORSO_DROP].firstFrame + 9) {
        return frame - ci->animations[TORSO_DROP].firstFrame + 6;
    }

    if (frame >= ci->animations[TORSO_ATTACK].firstFrame
        && frame < ci->animations[TORSO_ATTACK].firstFrame + 6) {
        return 1 + frame - ci->animations[TORSO_ATTACK].firstFrame;
    }

    if (frame >= ci->animations[TORSO_ATTACK2].firstFrame
        && frame < ci->animations[TORSO_ATTACK2].firstFrame + 6) {
        return 1 + frame - ci->animations[TORSO_ATTACK].firstFrame;
    }

    return 0;
}

static void CG_CalculateWeaponPosition(vec3_t origin, vec3_t angles)
{
    float scale;
    int delta;
    float fracsin;

    VectorCopy(g_client->refdef.vieworg, origin);
    VectorCopy(g_client->refdefViewAngles, angles);

    if (g_client->bobcycle & 1) {
        scale = -g_client->xyspeed;
    } else {
        scale = g_client->xyspeed;
    }

    angles[ROLL] += scale * g_client->bobfracsin * 0.005f;
    angles[YAW] += scale * g_client->bobfracsin * 0.01f;
    angles[PITCH] += g_client->xyspeed * g_client->bobfracsin * 0.005f;

    delta = g_client->time - g_client->landTime;
    if (delta < LAND_DEFLECT_TIME) {
        origin[2] += g_client->landChange * 0.25f * delta / LAND_DEFLECT_TIME;
    } else if (delta < LAND_DEFLECT_TIME + LAND_RETURN_TIME) {
        origin[2] += g_client->landChange * 0.25f *
            (LAND_DEFLECT_TIME + LAND_RETURN_TIME - delta) / LAND_RETURN_TIME;
    }

    scale = g_client->xyspeed + 40;
    fracsin = sin(g_client->time * 0.001f);
    angles[ROLL] += scale * fracsin * 0.01f;
    angles[YAW] += scale * fracsin * 0.01f;
    angles[PITCH] += scale * fracsin * 0.01f;
}

static void CG_LightningBolt(centity_t *cent, vec3_t origin)
{
    trace_t trace;
    refEntity_t beam;
    vec3_t forward;
    vec3_t muzzlePoint, endPoint;

    if (cent->currentState.weapon != WP_LIGHTNING) {
        return;
    }

    memset(&beam, 0, sizeof(beam));

    VectorCopy(cent->lerpOrigin, muzzlePoint);
    AngleVectors(cent->lerpAngles, forward, NULL, NULL);

    muzzlePoint[2] += DEFAULT_VIEWHEIGHT;

    VectorMA(muzzlePoint, 14, forward, muzzlePoint);

    VectorMA(muzzlePoint, LIGHTNING_RANGE, forward, endPoint);

    CG_Trace(&trace, muzzlePoint, vec3_origin, vec3_origin, endPoint,
                cent->currentState.number, MASK_SHOT);

    VectorCopy(trace.endpos, beam.oldorigin);

    VectorCopy(origin, beam.origin);

    beam.reType = RT_LIGHTNING;
    beam.customShader = cgs.lightningShader;
    trap_R_AddRefEntityToScene(&beam);

    if (trace.fraction < 1.0f) {
        vec3_t angles;
        vec3_t dir;

        VectorSubtract(beam.oldorigin, beam.origin, dir);
        VectorNormalize(dir);

        memset(&beam, 0, sizeof(beam));
        beam.hModel = cgs.lightningExplosionModel;

        VectorMA(trace.endpos, -16, dir, beam.origin);

        angles[0] = rand() % 360;
        angles[1] = rand() % 360;
        angles[2] = rand() % 360;
        AnglesToAxis(angles, beam.axis);
        trap_R_AddRefEntityToScene(&beam);
    }
}

static void CG_SpawnRailTrail(centity_t *cent, vec3_t origin)
{
    clientInfo_t *ci;

    if (cent->currentState.weapon != WP_RAILGUN) {
        return;
    }
    if (!cent->pe.railgunFlash) {
        return;
    }
    cent->pe.railgunFlash = qtrue;
    ci = &cgs.clientinfo[cent->currentState.clientNum];
    CG_RailTrail(ci, origin, cent->pe.railgunImpact);
}

#define SPIN_SPEED 0.9f
#define COAST_TIME 1000
static float CG_MachinegunSpinAngle(centity_t *cent)
{
    int delta;
    float angle;
    float speed;

    delta = g_client->time - cent->pe.barrelTime;
    if (cent->pe.barrelSpinning) {
        angle = cent->pe.barrelAngle + delta * SPIN_SPEED;
    } else {
        if (delta > COAST_TIME) {
            delta = COAST_TIME;
        }

        speed = 0.5f * (SPIN_SPEED + (float)(COAST_TIME - delta) / COAST_TIME);
        angle = cent->pe.barrelAngle + delta * speed;
    }

    if (cent->pe.barrelSpinning == !(cent->currentState.eFlags & EF_FIRING)) {
        cent->pe.barrelTime = g_client->time;
        cent->pe.barrelAngle = AngleMod(angle);
        cent->pe.barrelSpinning = !!(cent->currentState.eFlags & EF_FIRING);
    }

    return angle;
}

static void CG_AddWeaponWithPowerups(refEntity_t *gun, int powerups)
{
    if (powerups & (1 << PW_INVIS)) {
        gun->customShader = cgs.invisShader;
        trap_R_AddRefEntityToScene(gun);
    } else {
        trap_R_AddRefEntityToScene(gun);

        if (powerups & (1 << PW_BATTLESUIT)) {
            gun->customShader = cgs.battleWeaponShader;
            trap_R_AddRefEntityToScene(gun);
        }
        if (powerups & (1 << PW_QUAD)) {
            gun->customShader = cgs.quadWeaponShader;
            trap_R_AddRefEntityToScene(gun);
        }
    }
}

void CG_AddPlayerWeapon(refEntity_t *parent, playerState_t *ps, centity_t *cent)
{
    refEntity_t gun;
    refEntity_t barrel;
    refEntity_t flash;
    vec3_t angles;
    int weaponNum;
    weaponInfo_t *weapon;
    centity_t *nonPredictedCent;

    weaponNum = cent->currentState.weapon;

    weapon = &cg_weapons[weaponNum];

    memset(&gun, 0, sizeof(gun));
    VectorCopy(parent->lightingOrigin, gun.lightingOrigin);
    gun.shadowPlane = parent->shadowPlane;
    gun.renderfx = parent->renderfx;

    if (ps) {
        if (g_client->predictedPlayerState.weapon == WP_RAILGUN
            && g_client->predictedPlayerState.weaponstate == WEAPON_FIRING) {
            float f;

            f = (float)g_client->predictedPlayerState.weaponTime / 1500;
            gun.shaderRGBA[1] = 0;
            gun.shaderRGBA[0] =
            gun.shaderRGBA[2] = 255 * (1.0f - f);
        } else {
            gun.shaderRGBA[0] = 255;
            gun.shaderRGBA[1] = 255;
            gun.shaderRGBA[2] = 255;
            gun.shaderRGBA[3] = 255;
        }
    }

    gun.hModel = weapon->weaponModel;
    if (!gun.hModel) {
        return;
    }

    if (!ps) {
        cent->pe.lightningFiring = qfalse;
        if ((cent->currentState.eFlags & EF_FIRING) && weapon->firingSound) {
            trap_S_AddLoopingSound(cent->currentState.number, cent->lerpOrigin, vec3_origin, weapon->firingSound);
            cent->pe.lightningFiring = qtrue;
        } else if (weapon->readySound) {
            trap_S_AddLoopingSound(cent->currentState.number, cent->lerpOrigin, vec3_origin, weapon->readySound);
        }
    }

    CG_PositionEntityOnTag(&gun, parent, parent->hModel, "tag_weapon");

    CG_AddWeaponWithPowerups(&gun, cent->currentState.powerups);

    if (weaponNum == WP_MACHINEGUN || weaponNum == WP_GAUNTLET || weaponNum == WP_BFG) {
        memset(&barrel, 0, sizeof(barrel));
        VectorCopy(parent->lightingOrigin, barrel.lightingOrigin);
        barrel.shadowPlane = parent->shadowPlane;
        barrel.renderfx = parent->renderfx;

        barrel.hModel = weapon->barrelModel;
        angles[YAW] = 0;
        angles[PITCH] = 0;
        angles[ROLL] = CG_MachinegunSpinAngle(cent);
        AnglesToAxis(angles, barrel.axis);

        CG_PositionRotatedEntityOnTag(&barrel, &gun, weapon->weaponModel, "tag_barrel");

        CG_AddWeaponWithPowerups(&barrel, cent->currentState.powerups);
    }

    nonPredictedCent = &cg_entities[cent->currentState.clientNum];

    if ((nonPredictedCent - cg_entities) != cent->currentState.clientNum) {
        nonPredictedCent = cent;
    }

    if ((nonPredictedCent->currentState.eFlags & EF_FIRING) && weaponNum == WP_GAUNTLET
        && nonPredictedCent->currentState.clientNum == g_client->snap->ps.clientNum) {
        fn_8c043764(nonPredictedCent->currentState.clientNum, 0);
    }

    if ((weaponNum == WP_LIGHTNING || weaponNum == WP_GAUNTLET || weaponNum == WP_GRAPPLING_HOOK)
        && (nonPredictedCent->currentState.eFlags & EF_FIRING)) {
    } else {
        if (g_client->time - cent->muzzleFlashTime > MUZZLE_FLASH_TIME && !cent->pe.railgunFlash) {
            return;
        }
    }

    memset(&flash, 0, sizeof(flash));
    VectorCopy(parent->lightingOrigin, flash.lightingOrigin);
    flash.shadowPlane = parent->shadowPlane;
    flash.renderfx = parent->renderfx;

    flash.hModel = weapon->flashModel;
    if (!flash.hModel) {
        return;
    }
    angles[YAW] = 0;
    angles[PITCH] = 0;
    angles[ROLL] = crandom() * 10;
    AnglesToAxis(angles, flash.axis);

    if (weaponNum == WP_RAILGUN) {
        clientInfo_t *ci;

        ci = &cgs.clientinfo[cent->currentState.clientNum];
        flash.shaderRGBA[0] = 255 * ci->color[0];
        flash.shaderRGBA[1] = 255 * ci->color[1];
        flash.shaderRGBA[2] = 255 * ci->color[2];
    }

    CG_PositionRotatedEntityOnTag(&flash, &gun, weapon->weaponModel, "tag_flash");
    trap_R_AddRefEntityToScene(&flash);

    if (ps || g_client->renderingThirdPerson ||
        cent->currentState.number != g_client->predictedPlayerState.clientNum) {
        CG_LightningBolt(nonPredictedCent, flash.origin);

        CG_SpawnRailTrail(cent, flash.origin);

        if (weapon->flashDlightColor[0] || weapon->flashDlightColor[1] || weapon->flashDlightColor[2]) {
            trap_R_AddLightToScene(flash.origin, 200 + (rand() & 31), weapon->flashDlightColor[0],
                        weapon->flashDlightColor[1], weapon->flashDlightColor[2]);
        }
    }
}

void CG_AddViewWeapon(playerState_t *ps)
{
    refEntity_t hand;
    centity_t *cent;
    clientInfo_t *ci;
    vec3_t angles;
    weaponInfo_t *weapon;
    int i;

    if (g_client->renderingThirdPerson) {
        return;
    }

    if (ps->persistant[PERS_TEAM] == TEAM_SPECTATOR) {
        return;
    }

    if (ps->pm_type == PM_INTERMISSION) {
        return;
    }

    cent = &g_client->predictedPlayerEntity;
    weapon = &cg_weapons[ps->weapon];

    memset(&hand, 0, sizeof(hand));

    CG_CalculateWeaponPosition(hand.origin, angles);

    AnglesToAxis(angles, hand.axis);

    ci = &cgs.clientinfo[cent->currentState.clientNum];
    hand.frame = CG_MapTorsoToWeaponFrame(ci, cent->pe.torso.frame);
    hand.oldframe = CG_MapTorsoToWeaponFrame(ci, cent->pe.torso.oldFrame);
    hand.backlerp = cent->pe.torso.backlerp;

    hand.hModel = weapon->handsModel;
    hand.renderfx = RF_DEPTHHACK | RF_FIRST_PERSON | RF_MINLIGHT;

    // The console squeezed the picture into half the height; here only the gun, or it is out of view.
    if (dc_cl.numLocalClients == 2 && !DC_FullView()) {
        for (i = 0; i < 3; i++) {
            float up = DotProduct(hand.axis[i], g_client->refdef.viewaxis[2]);

            VectorMA(hand.axis[i], -0.5f * up, g_client->refdef.viewaxis[2], hand.axis[i]);
        }
        hand.nonNormalizedAxes = qtrue;
    }

    CG_AddPlayerWeapon(&hand, ps, &g_client->predictedPlayerEntity);
}
void CG_DrawWeaponSelect(void)
{
    int i;
    int bits;
    int count;
    int x, y, w, h;
    int color, colorLo;
    char *name;
    float alpha;

    if (!g_client->weaponSelectTime) {
        return;
    }
    if (g_client->time <= g_client->weaponSelectTime) {
        alpha = 1.0f;
    } else {
        alpha = 1.0f - (g_client->time - g_client->weaponSelectTime) * 0.0025f;
        if (alpha <= 0) {
            g_client->weaponSelectTime = 0;
            return;
        }
    }

    if (dc_cl.numLocalClients == 1) {
        if (g_client->statusbar->integer) {
            y = 305;
        } else {
            y = 415;
        }
        w = 32;
        h = 32;
    } else if (dc_cl.numLocalClients == 2) {
        if (g_client->statusbar->integer) {
            y = 335;
        } else {
            y = 411;
        }
        w = 32;
        h = 40;
    } else {
        if (g_client->statusbar->integer) {
            y = 340;
        } else {
            y = 411;
        }
        w = 45;
        h = 45;
    }

    g_client->itemPickupTime = 0;

    bits = g_client->snap->ps.stats[STAT_WEAPONS];
    count = 0;
    for (i = 1; i < WP_NUM_WEAPONS; i++) {
        if (bits & (1 << i)) {
            count++;
        }
    }

    colorLo = (int)(alpha * 170) | 0xffffff00;
    x = 320 - count * (w + 8) / 2;

    for (i = 1; i < WP_NUM_WEAPONS; i++) {
        if (!(bits & (1 << i))) {
            continue;
        }

        if (i == g_client->weaponSelect) {
            fn_8c0af2bc(x - 4, y - 4, w + 8, h + 8, (int)(alpha * 255) | 0xc0c00000, cgs.selectShader);
            color = (int)(alpha * 255) | 0xffffff00;
        } else {
            color = colorLo;
        }
        fn_8c0af2bc(x, y, w, h, color, cg_weapons[i].weaponIcon);

        if (!g_client->snap->ps.ammo[i]) {
            fn_8c0af2bc(x, y, w, h, colorLo, cgs.noammoShader);
        }

        x += w + 8;
    }

    if (dc_cl.numLocalClients == 1 && cg_weapons[g_client->weaponSelect].item) {
        name = cg_weapons[g_client->weaponSelect].item->pickup_name;
        if (name) {
            fn_8c0aef24(320, y - 24, &g_8c10d6e0, (int)(alpha * 255) | 0xa0a0a000, 8, name);
        }
    }
}

static qboolean CG_WeaponSelectable(cg_t *cg, int i)
{
    if (!cg->snap->ps.ammo[i]) {
        return qfalse;
    }
    if (!(cg->snap->ps.stats[STAT_WEAPONS] & (1 << i))) {
        return qfalse;
    }

    return qtrue;
}

void CG_OutOfAmmoChange(void)
{
    int i;

    g_client->weaponSelectTime = g_client->time + 1000;

    for (i = 15; i > 0; i--) {
        if (CG_WeaponSelectable(g_client, i)) {
            g_client->weaponSelect = i;
            break;
        }
    }
}

void CG_FireWeapon(centity_t *cent)
{
    entityState_t *ent;
    int c;
    weaponInfo_t *weap;

    ent = &cent->currentState;
    if (ent->weapon == WP_NONE) {
        return;
    }
    if (ent->weapon >= WP_NUM_WEAPONS) {
        ErrorDrop("CG_FireWeapon: ent->weapon >= WP_NUM_WEAPONS");
        return;
    }
    weap = &cg_weapons[ent->weapon];

    if (ent->clientNum == g_client->snap->ps.clientNum) {
        if (ent->weapon == WP_MACHINEGUN) {
            fn_8c043764(ent->clientNum, 1);
        } else if (ent->weapon == WP_SHOTGUN || ent->weapon == WP_GRENADE_LAUNCHER) {
            fn_8c043764(ent->clientNum, 2);
        } else if (ent->weapon == WP_ROCKET_LAUNCHER) {
            fn_8c043764(ent->clientNum, 3);
        } else if (ent->weapon == WP_LIGHTNING) {
            fn_8c043764(ent->clientNum, 4);
        } else if (ent->weapon == WP_PLASMAGUN) {
            fn_8c043764(ent->clientNum, 5);
        } else if (ent->weapon == WP_RAILGUN) {
            fn_8c043764(ent->clientNum, 6);
        } else if (ent->weapon == WP_BFG) {
            fn_8c043764(ent->clientNum, 7);
        }
    }

    cent->muzzleFlashTime = g_client->time;

    if (ent->weapon == WP_LIGHTNING) {
        if (cent->pe.lightningFiring) {
            return;
        }
    }

    if (cent->currentState.powerups & (1 << PW_QUAD)) {
        trap_S_StartSound(NULL, cent->currentState.number, CHAN_ITEM, cgs.quadSound);
    }

    for (c = 0; c < 4; c++) {
        if (!weap->flashSound[c]) {
            break;
        }
    }
    if (c > 0) {
        c = rand() % c;
        if (weap->flashSound[c]) {
            trap_S_StartSound(NULL, ent->number, CHAN_WEAPON, weap->flashSound[c]);
        }
    }

    if (weap->ejectBrassFunc && cg_flag54) {
        weap->ejectBrassFunc(cent);
    }
}
void CG_MissileHitWall(int weapon, int clientNum, vec3_t origin, vec3_t dir)
{
    qhandle_t mod;
    qhandle_t mark;
    qhandle_t shader;
    sfxHandle_t sfx;
    float radius;
    float light;
    vec3_t lightColor;
    localEntity_t *le;
    int r;
    qboolean alphaFade;
    qboolean isSprite;
    int duration;

    mark = 0;
    radius = 32;
    sfx = 0;
    mod = 0;
    shader = 0;
    light = 0;
    lightColor[0] = 1;
    lightColor[1] = 1;
    lightColor[2] = 0;

    isSprite = qfalse;
    duration = 600;

    switch (weapon) {
    default:
    case WP_LIGHTNING:
        r = rand() & 3;
        if (r < 2) {
            sfx = cgs.sfx_lghit2;
        } else if (r == 2) {
            sfx = cgs.sfx_lghit1;
        } else {
            sfx = cgs.sfx_lghit3;
        }
        mark = cgs.holeMarkShader;
        radius = 12;
        break;
    case WP_GRENADE_LAUNCHER:
        mod = cgs.dishFlashModel;
        shader = cgs.grenadeExplosionShader;
        sfx = cgs.sfx_rockexp;
        mark = cgs.burnMarkShader;
        radius = 64;
        light = 300;
        isSprite = qtrue;
        break;
    case WP_ROCKET_LAUNCHER:
        mod = cgs.dishFlashModel;
        shader = cgs.rocketExplosionShader;
        sfx = cgs.sfx_rockexp;
        mark = cgs.burnMarkShader;
        radius = 64;
        light = 300;
        isSprite = qtrue;
        duration = 1000;
        lightColor[0] = 1;
        lightColor[1] = 0.75f;
        lightColor[2] = 0.0f;
        break;
    case WP_RAILGUN:
        mod = cgs.ringFlashModel;
        shader = cgs.railExplosionShader;
        sfx = cgs.sfx_plasmaexp;
        mark = cgs.energyMarkShader;
        radius = 24;
        break;
    case WP_PLASMAGUN:
        mod = cgs.ringFlashModel;
        shader = cgs.plasmaExplosionShader;
        sfx = cgs.sfx_plasmaexp;
        mark = cgs.energyMarkShader;
        radius = 16;
        break;
    case WP_BFG:
        mod = cgs.dishFlashModel;
        shader = cgs.bfgExplosionShader;
        sfx = cgs.sfx_rockexp;
        mark = cgs.burnMarkShader;
        radius = 32;
        isSprite = qtrue;
        break;
    case WP_SHOTGUN:
        mod = cgs.bulletFlashModel;
        shader = cgs.bulletExplosionShader;
        mark = cgs.bulletMarkShader;
        sfx = 0;
        radius = 4;
        break;

    case WP_MACHINEGUN:
        mod = cgs.bulletFlashModel;
        shader = cgs.bulletExplosionShader;
        mark = cgs.bulletMarkShader;

        r = rand() & 3;
        if (r < 2) {
            sfx = cgs.sfx_ric1;
        } else if (r == 2) {
            sfx = cgs.sfx_ric2;
        } else {
            sfx = cgs.sfx_ric3;
        }

        radius = 8;
        break;
    }

    if (sfx) {
        trap_S_StartSound(origin, ENTITYNUM_WORLD, CHAN_AUTO, sfx);
    }

    if (mod) {
        le = CG_MakeExplosion(origin, dir,
                         mod, shader,
                         duration, isSprite);
        le->light = light;
        VectorCopy(lightColor, le->lightColor);
        if (weapon == WP_RAILGUN) {
            VectorCopy(cgs.clientinfo[clientNum].color, le->color);
        }
    }

    alphaFade = (mark == cgs.energyMarkShader);
    if (weapon == WP_RAILGUN) {
        float *color;

        color = cgs.clientinfo[clientNum].color;
        CG_ImpactMark(mark, origin, dir, random() * 360, color[0], color[1], color[2], 1, alphaFade, radius, qfalse);
    } else {
        CG_ImpactMark(mark, origin, dir, random() * 360, 1, 1, 1, 1, alphaFade, radius, qfalse);
    }
}

void CG_MissileHitPlayer(int weapon, vec3_t origin, vec3_t dir, int entityNum)
{
    CG_Bleed(origin, entityNum);

    switch (weapon) {
    case WP_GRENADE_LAUNCHER:
    case WP_ROCKET_LAUNCHER:
        CG_MissileHitWall(weapon, 0, origin, dir);
        break;
    default:
        break;
    }
}

static void CG_ShotgunPellet(vec3_t start, vec3_t end, int skipNum)
{
    trace_t tr;
    int sourceContentType, destContentType;

    CG_Trace(&tr, start, NULL, NULL, end, skipNum, MASK_SHOT);

    sourceContentType = trap_CM_PointContents(start, 0);
    destContentType = trap_CM_PointContents(tr.endpos, 0);

    if (sourceContentType == destContentType) {
        if (sourceContentType & CONTENTS_WATER) {
            CG_BubbleTrail(start, tr.endpos, 32);
        }
    } else if (sourceContentType & CONTENTS_WATER) {
        trace_t trace;

        trap_CM_BoxTrace(&trace, end, start, NULL, NULL, 0, CONTENTS_WATER);
        CG_BubbleTrail(start, trace.endpos, 32);
    } else if (destContentType & CONTENTS_WATER) {
        trace_t trace;

        trap_CM_BoxTrace(&trace, start, end, NULL, NULL, 0, CONTENTS_WATER);
        CG_BubbleTrail(tr.endpos, trace.endpos, 32);
    }

    if (tr.surfaceFlags & SURF_NOIMPACT) {
        return;
    }

    if (cg_entities[tr.entityNum].currentState.eType == ET_PLAYER) {
        CG_MissileHitPlayer(WP_SHOTGUN, tr.endpos, tr.plane.normal, tr.entityNum);
    } else {
        if (tr.surfaceFlags & SURF_NOIMPACT) {
            return;
        }
        CG_MissileHitWall(WP_SHOTGUN, 0, tr.endpos, tr.plane.normal);
    }
}

static void CG_ShotgunPattern(vec3_t origin, vec3_t origin2, int otherEntNum)
{
    int i;
    float r, u;
    vec3_t end;
    vec3_t forward, right, up;

    VectorNormalize2(origin2, forward);
    PerpendicularVector(right, forward);
    CrossProduct(forward, right, up);

    for (i = 0; i < DEFAULT_SHOTGUN_COUNT; i++) {
        r = crandom() * DEFAULT_SHOTGUN_SPREAD;
        u = crandom() * DEFAULT_SHOTGUN_SPREAD;
        VectorMA(origin, 8192, forward, end);
        VectorMA(end, r, right, end);
        VectorMA(end, u, up, end);

        CG_ShotgunPellet(origin, end, otherEntNum);
    }
}

void CG_ShotgunFire(entityState_t *es)
{
    vec3_t v;

    VectorSubtract(es->origin2, es->pos.trBase, v);
    VectorNormalize(v);
    VectorScale(v, 32, v);
    VectorAdd(es->pos.trBase, v, v);
    CG_ShotgunPattern(es->pos.trBase, es->origin2, es->otherEntityNum);
}

void CG_Tracer(vec3_t source, vec3_t dest)
{
    vec3_t forward, right;
    polyVert_t verts[4];
    vec3_t line;
    float len, begin, end;
    vec3_t start, finish;
    vec3_t midpoint;

    VectorSubtract(dest, source, forward);
    len = VectorNormalize(forward);

    if (len < 100) {
        return;
    }
    begin = 50 + random() * (len - 60);
    end = begin + 100;
    if (end > len) {
        end = len;
    }
    VectorMA(source, begin, forward, start);
    VectorMA(source, end, forward, finish);

    line[0] = DotProduct(forward, g_client->refdef.viewaxis[1]);
    line[1] = DotProduct(forward, g_client->refdef.viewaxis[2]);

    VectorScale(g_client->refdef.viewaxis[1], line[1], right);
    VectorMA(right, -line[0], g_client->refdef.viewaxis[2], right);
    VectorNormalize(right);

    VectorMA(finish, 1, right, verts[0].xyz);
    verts[0].st[0] = 0;
    verts[0].st[1] = 1;
    verts[0].modulate[0] = 255;
    verts[0].modulate[1] = 255;
    verts[0].modulate[2] = 255;
    verts[0].modulate[3] = 255;

    VectorMA(finish, -1, right, verts[1].xyz);
    verts[1].st[0] = 1;
    verts[1].st[1] = 0;
    verts[1].modulate[0] = 255;
    verts[1].modulate[1] = 255;
    verts[1].modulate[2] = 255;
    verts[1].modulate[3] = 255;

    VectorMA(start, -1, right, verts[2].xyz);
    verts[2].st[0] = 1;
    verts[2].st[1] = 1;
    verts[2].modulate[0] = 255;
    verts[2].modulate[1] = 255;
    verts[2].modulate[2] = 255;
    verts[2].modulate[3] = 255;

    VectorMA(start, 1, right, verts[3].xyz);
    verts[3].st[0] = 0;
    verts[3].st[1] = 0;
    verts[3].modulate[0] = 255;
    verts[3].modulate[1] = 255;
    verts[3].modulate[2] = 255;
    verts[3].modulate[3] = 255;

    trap_R_AddPolyToScene(cgs.tracerShader, 4, verts);

    midpoint[0] = (start[0] + finish[0]) * 0.5f;
    midpoint[1] = (start[1] + finish[1]) * 0.5f;
    midpoint[2] = (start[2] + finish[2]) * 0.5f;

    trap_S_StartSound(midpoint, ENTITYNUM_WORLD, CHAN_AUTO, cgs.tracerSound);
}

static qboolean CG_CalcMuzzlePoint(int entityNum, vec3_t muzzle)
{
    vec3_t forward;
    centity_t *cent;
    int anim;

    if (entityNum == g_client->snap->ps.clientNum) {
        VectorCopy(g_client->snap->ps.origin, muzzle);
        muzzle[2] += g_client->snap->ps.viewheight;
        AngleVectors(g_client->snap->ps.viewangles, forward, NULL, NULL);
        VectorMA(muzzle, 14, forward, muzzle);
        return qtrue;
    }

    cent = &cg_entities[entityNum];
    if (!cent->currentValid) {
        return qfalse;
    }

    VectorCopy(cent->currentState.pos.trBase, muzzle);

    AngleVectors(cent->currentState.apos.trBase, forward, NULL, NULL);
    anim = cent->currentState.legsAnim & ~ANIM_TOGGLEBIT;
    if (anim == LEGS_WALKCR || anim == LEGS_IDLECR) {
        muzzle[2] += CROUCH_VIEWHEIGHT;
    } else {
        muzzle[2] += DEFAULT_VIEWHEIGHT;
    }

    VectorMA(muzzle, 14, forward, muzzle);

    return qtrue;
}

void CG_Bullet(vec3_t end, int sourceEntityNum, vec3_t normal, qboolean flesh, int fleshEntityNum)
{
    trace_t trace;
    int sourceContentType, destContentType;
    vec3_t start;

    if (sourceEntityNum >= 0 && cg_flag60) {
        if (CG_CalcMuzzlePoint(sourceEntityNum, start)) {
            sourceContentType = trap_CM_PointContents(start, 0);
            destContentType = trap_CM_PointContents(end, 0);

            if ((sourceContentType == destContentType) && (sourceContentType & CONTENTS_WATER)) {
                CG_BubbleTrail(start, end, 32);
            } else if ((sourceContentType & CONTENTS_WATER)) {
                trap_CM_BoxTrace(&trace, end, start, NULL, NULL, 0, CONTENTS_WATER);
                CG_BubbleTrail(start, trace.endpos, 32);
            } else if ((destContentType & CONTENTS_WATER)) {
                trap_CM_BoxTrace(&trace, start, end, NULL, NULL, 0, CONTENTS_WATER);
                CG_BubbleTrail(end, trace.endpos, 32);
            }

            if (random() < 0.5f) {
                CG_Tracer(start, end);
            }
        }
    }

    if (flesh) {
        CG_Bleed(end, fleshEntityNum);
    } else {
        CG_MissileHitWall(WP_MACHINEGUN, 0, end, normal);
    }
}

void CG_NextWeapon_f(int localNum)
{
    cg_t *cg;
    int i, sel;

    cg = cgs.localCg[localNum];
    if (!cg->snap || (cg->snap->ps.pm_flags & PMF_FOLLOW)) {
        return;
    }

    cg->weaponSelectTime = cg->time + 1000;
    sel = cg->weaponSelect;

    for (i = 0; i < WP_NUM_WEAPONS; i++) {
        sel++;
        if (sel == WP_NUM_WEAPONS) {
            sel = 0;
        }
        if (CG_WeaponSelectable(cg, sel)) {
            cg->weaponSelect = sel;
            break;
        }
    }
}

void CG_PrevWeapon_f(int localNum)
{
    cg_t *cg;
    int i, sel;

    cg = cgs.localCg[localNum];
    if (!cg->snap || (cg->snap->ps.pm_flags & PMF_FOLLOW)) {
        return;
    }

    cg->weaponSelectTime = cg->time + 1000;
    sel = cg->weaponSelect;

    for (i = 0; i < WP_NUM_WEAPONS; i++) {
        sel--;
        if (sel < 0) {
            sel = WP_NUM_WEAPONS - 1;
        }
        if (CG_WeaponSelectable(cg, sel)) {
            cg->weaponSelect = sel;
            break;
        }
    }
}

void CG_Weapon_f(int localNum, int num)
{
    cg_t *cg;

    cg = cgs.localCg[localNum];
    if (!cg->snap || (cg->snap->ps.pm_flags & PMF_FOLLOW)) {
        return;
    }

    if (num < 1 || num > WP_NUM_WEAPONS) {
        return;
    }

    cg->weaponSelectTime = cg->time + 1000;

    if (!(cg->snap->ps.stats[STAT_WEAPONS] & (1 << num))) {
        return;
    }

    cg->weaponSelect = num;
}
