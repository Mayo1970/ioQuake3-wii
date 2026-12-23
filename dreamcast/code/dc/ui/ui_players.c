#include "ui_local.h"

// DC player preview: 1.17 ui_players animation code, with models loaded with a short copy of the cgame loader.
#define UI_TIMER_GESTURE 4139
#define UI_TIMER_JUMP 1000
#define UI_TIMER_LAND 130
#define UI_TIMER_WEAPON_SWITCH 300
#define UI_TIMER_ATTACK 500
#define UI_TIMER_MUZZLE_FLASH 20
#define UI_TIMER_WEAPON_DELAY 250
#define JUMP_HEIGHT 56
#define SWINGSPEED 0.3
#define SPIN_SPEED 0.9
#define COAST_TIME 1000

static void UI_PlayerInfo_SetWeapon(playerInfo_t *pi, int weaponNum);

static void UI_ForceLegsAnim(playerInfo_t *pi, int anim)
{
    pi->legsAnim = ((pi->legsAnim & ANIM_TOGGLEBIT) ^ ANIM_TOGGLEBIT) | anim;

    if (anim == LEGS_JUMP) {
        pi->legsAnimationTimer = UI_TIMER_JUMP;
    }
}

static void UI_SetLegsAnim(playerInfo_t *pi, int anim)
{
    if (pi->pendingLegsAnim) {
        anim = pi->pendingLegsAnim;
        pi->pendingLegsAnim = 0;
    }
    UI_ForceLegsAnim(pi, anim);
}

static void UI_ForceTorsoAnim(playerInfo_t *pi, int anim)
{
    pi->torsoAnim = ((pi->torsoAnim & ANIM_TOGGLEBIT) ^ ANIM_TOGGLEBIT) | anim;

    if (anim == TORSO_GESTURE) {
        pi->torsoAnimationTimer = UI_TIMER_GESTURE;
    }

    if (anim == TORSO_ATTACK || anim == TORSO_ATTACK2) {
        pi->torsoAnimationTimer = UI_TIMER_ATTACK;
    }
}

static void UI_SetTorsoAnim(playerInfo_t *pi, int anim)
{
    if (pi->pendingTorsoAnim) {
        anim = pi->pendingTorsoAnim;
        pi->pendingTorsoAnim = 0;
    }

    UI_ForceTorsoAnim(pi, anim);
}

static void UI_TorsoSequencing(playerInfo_t *pi)
{
    int currentAnim;

    currentAnim = pi->torsoAnim & ~ANIM_TOGGLEBIT;

    if (pi->weapon != pi->currentWeapon) {
        if (currentAnim != TORSO_DROP) {
            pi->torsoAnimationTimer = UI_TIMER_WEAPON_SWITCH;
            UI_ForceTorsoAnim(pi, TORSO_DROP);
        }
    }

    if (pi->torsoAnimationTimer > 0) {
        return;
    }

    if (currentAnim == TORSO_GESTURE) {
        UI_SetTorsoAnim(pi, TORSO_STAND);
        return;
    }

    if (currentAnim == TORSO_ATTACK || currentAnim == TORSO_ATTACK2) {
        UI_SetTorsoAnim(pi, TORSO_STAND);
        return;
    }

    if (currentAnim == TORSO_DROP) {
        UI_PlayerInfo_SetWeapon(pi, pi->weapon);
        pi->torsoAnimationTimer = UI_TIMER_WEAPON_SWITCH;
        UI_ForceTorsoAnim(pi, TORSO_RAISE);
        return;
    }

    if (currentAnim == TORSO_RAISE) {
        UI_SetTorsoAnim(pi, TORSO_STAND);
        return;
    }
}

static void UI_LegsSequencing(playerInfo_t *pi)
{
    int currentAnim;

    currentAnim = pi->legsAnim & ~ANIM_TOGGLEBIT;

    if (pi->legsAnimationTimer > 0) {
        if (currentAnim == LEGS_JUMP) {
            g_8c5259f4 = JUMP_HEIGHT * sin(M_PI * (UI_TIMER_JUMP - pi->legsAnimationTimer) / UI_TIMER_JUMP);
        }
        return;
    }

    if (currentAnim == LEGS_JUMP) {
        UI_ForceLegsAnim(pi, LEGS_LAND);
        pi->legsAnimationTimer = UI_TIMER_LAND;
        g_8c5259f4 = 0;
        return;
    }

    if (currentAnim == LEGS_LAND) {
        UI_SetLegsAnim(pi, LEGS_IDLE);
        return;
    }
}

static void UI_PositionEntityOnTag(refEntity_t *entity, const refEntity_t *parent,
                                   qhandle_t parentModel, char *tagName)
{
    int i;
    orientation_t lerped;

    trap_CM_LerpTag(&lerped, parentModel, parent->oldframe, parent->frame,
              1.0 - parent->backlerp, tagName);

    VectorCopy(parent->origin, entity->origin);
    for (i = 0; i < 3; i++) {
        VectorMA(entity->origin, lerped.origin[i], parent->axis[i], entity->origin);
    }

    MatrixMultiply(lerped.axis, ((refEntity_t *)parent)->axis, entity->axis);
    entity->backlerp = parent->backlerp;
}

static void UI_PositionRotatedEntityOnTag(refEntity_t *entity, const refEntity_t *parent,
                                          qhandle_t parentModel, char *tagName)
{
    int i;
    orientation_t lerped;
    vec3_t tempAxis[3];

    trap_CM_LerpTag(&lerped, parentModel, parent->oldframe, parent->frame,
              1.0 - parent->backlerp, tagName);

    VectorCopy(parent->origin, entity->origin);
    for (i = 0; i < 3; i++) {
        VectorMA(entity->origin, lerped.origin[i], parent->axis[i], entity->origin);
    }

    MatrixMultiply(entity->axis, ((refEntity_t *)parent)->axis, tempAxis);
    MatrixMultiply(lerped.axis, tempAxis, entity->axis);
}

static void UI_SetLerpFrameAnimation(playerInfo_t *ci, lerpFrame_t *lf, int newAnimation)
{
    animation_t *anim;

    lf->animationNumber = newAnimation;
    newAnimation &= ~ANIM_TOGGLEBIT;

    if (newAnimation < 0 || newAnimation >= MAX_ANIMATIONS) {
        Com_Error(0, va("Bad animation number: %i", newAnimation));
    }

    anim = &ci->animations[newAnimation];

    lf->animation = anim;
    lf->animationTime = lf->frameTime + anim->initialLerp;
}

static void UI_RunLerpFrame(playerInfo_t *ci, lerpFrame_t *lf, int newAnimation)
{
    int f;
    animation_t *anim;

    if (newAnimation != lf->animationNumber || !lf->animation) {
        UI_SetLerpFrameAnimation(ci, lf, newAnimation);
    }

    if (g_8c5259f0 >= lf->frameTime) {
        lf->oldFrame = lf->frame;
        lf->oldFrameTime = lf->frameTime;

        anim = lf->animation;
        if (g_8c5259f0 < lf->animationTime) {
            lf->frameTime = lf->animationTime;
        } else {
            lf->frameTime = lf->oldFrameTime + anim->frameLerp;
        }
        f = (lf->frameTime - lf->animationTime) / anim->frameLerp;
        if (f >= anim->numFrames) {
            f -= anim->numFrames;
            if (anim->loopFrames) {
                f %= anim->loopFrames;
                f += anim->numFrames - anim->loopFrames;
            } else {
                f = anim->numFrames - 1;
                lf->frameTime = g_8c5259f0;
            }
        }
        lf->frame = anim->firstFrame + f;
        if (g_8c5259f0 > lf->frameTime) {
            lf->frameTime = g_8c5259f0;
        }
    }

    if (lf->frameTime > g_8c5259f0 + 200) {
        lf->frameTime = g_8c5259f0;
    }

    if (lf->oldFrameTime > g_8c5259f0) {
        lf->oldFrameTime = g_8c5259f0;
    }
    if (lf->frameTime == lf->oldFrameTime) {
        lf->backlerp = 0;
    } else {
        lf->backlerp = 1.0 - (float)(g_8c5259f0 - lf->oldFrameTime) / (lf->frameTime - lf->oldFrameTime);
    }
}

static void UI_PlayerAnimation(playerInfo_t *pi, int *legsOld, int *legs, float *legsBackLerp,
                               int *torsoOld, int *torso, float *torsoBackLerp)
{
    pi->legsAnimationTimer -= uis.frametime;
    if (pi->legsAnimationTimer < 0) {
        pi->legsAnimationTimer = 0;
    }

    UI_LegsSequencing(pi);

    if (pi->legs.yawing && (pi->legsAnim & ~ANIM_TOGGLEBIT) == LEGS_IDLE) {
        UI_RunLerpFrame(pi, &pi->legs, LEGS_TURN);
    } else {
        UI_RunLerpFrame(pi, &pi->legs, pi->legsAnim);
    }
    *legsOld = pi->legs.oldFrame;
    *legs = pi->legs.frame;
    *legsBackLerp = pi->legs.backlerp;

    pi->torsoAnimationTimer -= uis.frametime;
    if (pi->torsoAnimationTimer < 0) {
        pi->torsoAnimationTimer = 0;
    }

    UI_TorsoSequencing(pi);

    UI_RunLerpFrame(pi, &pi->torso, pi->torsoAnim);
    *torsoOld = pi->torso.oldFrame;
    *torso = pi->torso.frame;
    *torsoBackLerp = pi->torso.backlerp;
}

static void UI_SwingAngles(float destination, float swingTolerance, float clampTolerance,
                           float speed, float *angle, qboolean *swinging)
{
    float swing;
    float move;
    float scale;

    if (!*swinging) {
        swing = AngleSubtract(*angle, destination);
        if (swing > swingTolerance || swing < -swingTolerance) {
            *swinging = qtrue;
        }
    }

    if (!*swinging) {
        return;
    }

    swing = AngleSubtract(destination, *angle);
    scale = fabs(swing);
    if (scale < swingTolerance * 0.5) {
        scale = 0.5;
    } else if (scale < swingTolerance) {
        scale = 1.0;
    } else {
        scale = 2.0;
    }

    if (swing >= 0) {
        move = uis.frametime * scale * speed;
        if (move >= swing) {
            move = swing;
            *swinging = qfalse;
        }
        *angle = AngleMod(*angle + move);
    } else if (swing < 0) {
        move = uis.frametime * scale * -speed;
        if (move <= swing) {
            move = swing;
            *swinging = qfalse;
        }
        *angle = AngleMod(*angle + move);
    }

    swing = AngleSubtract(destination, *angle);
    if (swing > clampTolerance) {
        *angle = AngleMod(destination - (clampTolerance - 1));
    } else if (swing < -clampTolerance) {
        *angle = AngleMod(destination + (clampTolerance - 1));
    }
}

static float UI_MovedirAdjustment(playerInfo_t *pi)
{
    vec3_t relativeAngles;
    vec3_t moveVector;

    VectorSubtract(pi->viewAngles, pi->moveAngles, relativeAngles);
    AngleVectors(relativeAngles, moveVector, NULL, NULL);
    if (fabs(moveVector[0]) < 0.01) {
        moveVector[0] = 0.0;
    }
    if (fabs(moveVector[1]) < 0.01) {
        moveVector[1] = 0.0;
    }

    if (moveVector[1] == 0 && moveVector[0] > 0) {
        return 0;
    }
    if (moveVector[1] < 0 && moveVector[0] > 0) {
        return 22;
    }
    if (moveVector[1] < 0 && moveVector[0] == 0) {
        return 45;
    }
    if (moveVector[1] < 0 && moveVector[0] < 0) {
        return -22;
    }
    if (moveVector[1] == 0 && moveVector[0] < 0) {
        return 0;
    }
    if (moveVector[1] > 0 && moveVector[0] < 0) {
        return 22;
    }
    if (moveVector[1] > 0 && moveVector[0] == 0) {
        return -45;
    }

    return -22;
}

static void UI_PlayerAngles(playerInfo_t *pi, vec3_t legs[3], vec3_t torso[3], vec3_t head[3])
{
    vec3_t legsAngles, torsoAngles, headAngles;
    float dest;
    float adjust;

    VectorCopy(pi->viewAngles, headAngles);
    headAngles[YAW] = AngleMod(headAngles[YAW]);
    VectorClear(legsAngles);
    VectorClear(torsoAngles);

    if ((pi->legsAnim & ~ANIM_TOGGLEBIT) != LEGS_IDLE
        || (pi->torsoAnim & ~ANIM_TOGGLEBIT) != TORSO_STAND) {
        pi->torso.yawing = qtrue;
        pi->torso.pitching = qtrue;
        pi->legs.yawing = qtrue;
    }

    adjust = UI_MovedirAdjustment(pi);
    legsAngles[YAW] = headAngles[YAW] + adjust;
    torsoAngles[YAW] = headAngles[YAW] + 0.25 * adjust;

    UI_SwingAngles(torsoAngles[YAW], 25, 90, SWINGSPEED, &pi->torso.yawAngle, &pi->torso.yawing);
    UI_SwingAngles(legsAngles[YAW], 40, 90, SWINGSPEED, &pi->legs.yawAngle, &pi->legs.yawing);

    torsoAngles[YAW] = pi->torso.yawAngle;
    legsAngles[YAW] = pi->legs.yawAngle;

    if (headAngles[PITCH] > 180) {
        dest = (-360 + headAngles[PITCH]) * 0.75;
    } else {
        dest = headAngles[PITCH] * 0.75;
    }
    UI_SwingAngles(dest, 15, 30, 0.1, &pi->torso.pitchAngle, &pi->torso.pitching);
    torsoAngles[PITCH] = pi->torso.pitchAngle;

    AnglesSubtract(headAngles, torsoAngles, headAngles);
    AnglesSubtract(torsoAngles, legsAngles, torsoAngles);
    AnglesToAxis(legsAngles, legs);
    AnglesToAxis(torsoAngles, torso);
    AnglesToAxis(headAngles, head);
}

float UI_MachinegunSpinAngle(playerInfo_t *pi)
{
    int delta;
    float angle;
    float speed;
    int torsoAnim;

    delta = g_8c5259f0 - pi->barrelTime;
    if (pi->barrelSpinning) {
        angle = pi->barrelAngle + delta * SPIN_SPEED;
    } else {
        if (delta > COAST_TIME) {
            delta = COAST_TIME;
        }

        speed = 0.5 * (SPIN_SPEED + (float)(COAST_TIME - delta) / COAST_TIME);
        angle = pi->barrelAngle + delta * speed;
    }

    torsoAnim = pi->torsoAnim & ~ANIM_TOGGLEBIT;
    if (torsoAnim == TORSO_ATTACK2) {
        torsoAnim = TORSO_ATTACK;
    }
    if (pi->barrelSpinning == !(torsoAnim == TORSO_ATTACK)) {
        pi->barrelTime = g_8c5259f0;
        pi->barrelAngle = AngleMod(angle);
        pi->barrelSpinning = !!(torsoAnim == TORSO_ATTACK);
    }

    return angle;
}

static qboolean ParseAnimations(playerInfo_t *pi, const char *filename)
{
    char *text, *p, *prev, *token;
    int i, k, skip = 0;
    float fps;

    if (UI_ReadFile(filename, &text) <= 0) {
        return qfalse;
    }
    p = text;
    for (;;) {
        prev = p;
        token = COM_Parse(&p);
        if (!token[0]) {
            return qfalse;
        }
        if (token[0] >= '0' && token[0] <= '9') {
            p = prev;
            break;
        }
        if (!Q_stricmp(token, "headoffset")) {
            for (k = 0; k < 3; k++) {
                pi->headOffset[k] = atof(COM_Parse(&p));
            }
        } else if (!Q_stricmp(token, "footsteps") || !Q_stricmp(token, "sex")) {
            COM_Parse(&p);
        }
    }
    for (i = 0; i < DC_ANIMATIONS; i++) {
        animation_t *a = &pi->animations[i];

        token = COM_Parse(&p);
        if (!token[0]) {
            return qfalse;
        }
        a->firstFrame = atoi(token);
        // The leg frames in the file count on from the torso-only frames.
        if (i == LEGS_WALKCR) {
            skip = a->firstFrame - pi->animations[TORSO_GESTURE].firstFrame;
        }
        if (i >= LEGS_WALKCR) {
            a->firstFrame -= skip;
        }
        a->numFrames = atoi(COM_Parse(&p));
        a->loopFrames = atoi(COM_Parse(&p));
        fps = atof(COM_Parse(&p));
        a->frameLerp = a->initialLerp = 1000 / (fps ? fps : 1);
    }
    return qtrue;
}

qboolean UI_RegisterClientModelname(playerInfo_t *pi, const char *modelSkinName)
{
    char model[MAX_QPATH];
    char skin[MAX_QPATH];
    char *slash;
    char *name;

    if (!modelSkinName[0]) {
        return qfalse;
    }
    Q_strncpyz(model, modelSkinName, sizeof(model));
    slash = strchr(model, '/');
    if (!slash) {
        Q_strncpyz(skin, "default", sizeof(skin));
    } else {
        Q_strncpyz(skin, slash + 1, sizeof(skin));
        *slash = 0;
    }
    pi->legsModel = trap_R_RegisterModel(va("models/players/%s/lower.md3", model));
    pi->torsoModel = trap_R_RegisterModel(va("models/players/%s/upper.md3", model));
    pi->headModel = trap_R_RegisterModel(va("models/players/%s/head.md3", model));
    pi->legsSkin = trap_R_RegisterSkin(va("models/players/%s/lower_%s.skin", model, skin));
    pi->torsoSkin = trap_R_RegisterSkin(va("models/players/%s/upper_%s.skin", model, skin));
    pi->headSkin = trap_R_RegisterSkin(va("models/players/%s/head_%s.skin", model, skin));
    if (!pi->legsModel || !pi->torsoModel || !pi->headModel) {
        return qfalse;
    }
    if (!ParseAnimations(pi, va("models/players/%s/animation.cfg", model))) {
        Com_DPrintf("Failure loading %s\n", modelSkinName);
        return qfalse;
    }
    if (!Q_stricmp(skin, "default") || !Q_stricmp(skin, "red") || !Q_stricmp(skin, "blue")) {
        name = model;
    } else {
        name = skin;
    }
    pi->sounds[0] = trap_S_RegisterSound(va("sound/player/%s/taunt.adp", model), qfalse);
    pi->sounds[1] = trap_S_RegisterSound(va("sound/player/announce/%s.adp", name), qfalse);
    pi->sounds[2] = trap_S_RegisterSound(va("sound/player/announce/%s_wins.adp", name), qfalse);
    return qtrue;
}

static void UI_PlayerInfo_SetWeapon(playerInfo_t *pi, int weaponNum)
{
    gitem_t *item;
    char path[MAX_QPATH];

tryagain:
    pi->lastWeapon = weaponNum;
    pi->weapon = weaponNum;
    pi->currentWeapon = weaponNum;
    pi->realWeapon = weaponNum;
    pi->pendingWeapon = -1;
    pi->weaponTimer = 0;
    pi->weaponModel = 0;
    pi->barrelModel = 0;
    pi->flashModel = 0;

    if (weaponNum == WP_NONE) {
        return;
    }

    for (item = bg_itemlist + 1; item->classname; item++) {
        if (item->giType != IT_WEAPON) {
            continue;
        }
        if (item->giTag == weaponNum) {
            break;
        }
    }

    if (item->classname) {
        pi->weaponModel = trap_R_RegisterModel(item->world_model[0]);
    }

    if (pi->weaponModel == 0) {
        if (weaponNum == WP_MACHINEGUN) {
            weaponNum = WP_NONE;
            goto tryagain;
        }
        weaponNum = WP_MACHINEGUN;
        goto tryagain;
    }

    if (weaponNum == WP_MACHINEGUN || weaponNum == WP_GAUNTLET || weaponNum == WP_BFG) {
        strcpy(path, item->world_model[0]);
        COM_StripExtension(path, path, sizeof(path));
        strcat(path, "_barrel.md3");
        pi->barrelModel = trap_R_RegisterModel(path);
    }

    strcpy(path, item->world_model[0]);
    COM_StripExtension(path, path, sizeof(path));
    strcat(path, "_flash.md3");
    pi->flashModel = trap_R_RegisterModel(path);

    switch (weaponNum) {
    case WP_GAUNTLET:
        MAKERGB(pi->flashDlightColor, 0.6, 0.6, 1);
        break;

    case WP_MACHINEGUN:
        MAKERGB(pi->flashDlightColor, 1, 1, 0);
        break;

    case WP_SHOTGUN:
        MAKERGB(pi->flashDlightColor, 1, 1, 0);
        break;

    case WP_GRENADE_LAUNCHER:
        MAKERGB(pi->flashDlightColor, 1, 0.7, 0.5);
        break;

    case WP_ROCKET_LAUNCHER:
        MAKERGB(pi->flashDlightColor, 1, 0.75, 0);
        break;

    case WP_LIGHTNING:
        MAKERGB(pi->flashDlightColor, 0.6, 0.6, 1);
        break;

    case WP_RAILGUN:
        MAKERGB(pi->flashDlightColor, 1, 0.5, 0);
        break;

    case WP_PLASMAGUN:
        MAKERGB(pi->flashDlightColor, 0.6, 0.6, 1);
        break;

    case WP_BFG:
        MAKERGB(pi->flashDlightColor, 1, 0.7, 1);
        break;

    case WP_GRAPPLING_HOOK:
        MAKERGB(pi->flashDlightColor, 0.6, 0.6, 1);
        break;

    default:
        MAKERGB(pi->flashDlightColor, 1, 1, 1);
        break;
    }
}

void UI_PlayerInfo_SetModel(playerInfo_t *pi, const char *model)
{

    memset(pi, 0, sizeof(*pi));
    UI_RegisterClientModelname(pi, model);
    pi->weapon = WP_NONE;
    pi->currentWeapon = WP_NONE;
    pi->lastWeapon = WP_NONE;
    pi->pendingWeapon = -1;
    pi->newModel = qtrue;
    pi->id = g_8c10c738;
}

void UI_PlayerInfo_SetInfo(playerInfo_t *pi, int legsAnim, int torsoAnim, vec3_t viewAngles,
                           vec3_t moveAngles, int weaponNumber, qboolean chat)
{
    int currentAnim;
    int weaponNum;

    if (viewAngles) {
        VectorCopy(viewAngles, pi->viewAngles);
    }

    if (moveAngles) {
        VectorCopy(moveAngles, pi->moveAngles);
    }

    if (pi->newModel) {
        pi->newModel = qfalse;

        g_8c5259f4 = 0;
        pi->pendingLegsAnim = 0;
        UI_ForceLegsAnim(pi, legsAnim);
        pi->legs.yawAngle = pi->viewAngles[YAW];
        pi->legs.yawing = qfalse;

        pi->pendingTorsoAnim = 0;
        UI_ForceTorsoAnim(pi, torsoAnim);
        pi->torso.yawAngle = pi->viewAngles[YAW];
        pi->torso.yawing = qfalse;

        if (weaponNumber != -1) {
            UI_PlayerInfo_SetWeapon(pi, weaponNumber);
        }

        return;
    }

    if (weaponNumber == -1) {
        pi->pendingWeapon = -1;
        pi->weaponTimer = 0;
    } else if (weaponNumber != WP_NONE) {
        pi->pendingWeapon = weaponNumber;
        pi->weaponTimer = g_8c5259f0 + UI_TIMER_WEAPON_DELAY;
    }
    weaponNum = pi->lastWeapon;
    pi->weapon = weaponNum;

    if (torsoAnim == BOTH_DEATH1 || legsAnim == BOTH_DEATH1) {
        torsoAnim = legsAnim = BOTH_DEATH1;
        pi->weapon = pi->currentWeapon = WP_NONE;
        UI_PlayerInfo_SetWeapon(pi, pi->weapon);

        g_8c5259f4 = 0;
        pi->pendingLegsAnim = 0;
        UI_ForceLegsAnim(pi, legsAnim);

        pi->pendingTorsoAnim = 0;
        UI_ForceTorsoAnim(pi, torsoAnim);

        return;
    }

    currentAnim = pi->legsAnim & ~ANIM_TOGGLEBIT;
    if (legsAnim != LEGS_JUMP && (currentAnim == LEGS_JUMP || currentAnim == LEGS_LAND)) {
        pi->pendingLegsAnim = legsAnim;
    } else if (legsAnim != currentAnim) {
        g_8c5259f4 = 0;
        pi->pendingLegsAnim = 0;
        UI_ForceLegsAnim(pi, legsAnim);
    }

    if (torsoAnim == TORSO_STAND || torsoAnim == TORSO_STAND2) {
        if (weaponNum == WP_NONE || weaponNum == WP_GAUNTLET) {
            torsoAnim = TORSO_STAND2;
        } else {
            torsoAnim = TORSO_STAND;
        }
    }

    if (torsoAnim == TORSO_ATTACK || torsoAnim == TORSO_ATTACK2) {
        if (weaponNum == WP_NONE || weaponNum == WP_GAUNTLET) {
            torsoAnim = TORSO_ATTACK2;
        } else {
            torsoAnim = TORSO_ATTACK;
        }
        pi->muzzleFlashTime = g_8c5259f0 + UI_TIMER_MUZZLE_FLASH;
    }

    currentAnim = pi->torsoAnim & ~ANIM_TOGGLEBIT;

    if (weaponNum != pi->currentWeapon || currentAnim == TORSO_RAISE || currentAnim == TORSO_DROP) {
        pi->pendingTorsoAnim = torsoAnim;
    } else if ((currentAnim == TORSO_GESTURE || currentAnim == TORSO_ATTACK) && (torsoAnim != currentAnim)) {
        pi->pendingTorsoAnim = torsoAnim;
    } else if (torsoAnim != currentAnim) {
        pi->pendingTorsoAnim = 0;
        UI_ForceTorsoAnim(pi, torsoAnim);
    }
}

// Loads every weapon model once per UI session so the player previews do not stall.
qboolean fn_8c0ac804(void)
{
    playerInfo_t pi;
    int i;

    if (g_8c5259f8 == g_8c525a8c) {
        return qfalse;
    }
    memset(&pi, 0, sizeof(pi));
    for (i = WP_MACHINEGUN; i <= WP_BFG; i++) {
        UI_PlayerInfo_SetWeapon(&pi, i);
    }
    g_8c5259ec = trap_S_RegisterSound("sound/weapons/change.adp", qfalse);
    g_8c5259f8 = g_8c525a8c;
    return qtrue;
}

int fn_8c0ac882(int next)
{
    if (next) {
        g_8c10c738++;
    }
    return g_8c10c738;
}

void UI_DrawPlayer(playerInfo_t *pi)
{
    refEntity_t legs;
    refEntity_t torso;
    refEntity_t head;
    refEntity_t gun;
    refEntity_t barrel;
    refEntity_t flash;
    vec3_t angles;
    int renderfx;

    if (!pi->legsModel || !pi->torsoModel || !pi->headModel || !pi->animations[0].numFrames) {
        return;
    }

    if (pi->pendingWeapon != -1 && g_8c5259f0 > pi->weaponTimer) {
        pi->weapon = pi->pendingWeapon;
        pi->lastWeapon = pi->pendingWeapon;
        pi->pendingWeapon = -1;
        pi->weaponTimer = 0;
        if (pi->currentWeapon != pi->weapon && !pi->chat) {
            trap_S_StartLocalSound(g_8c5259ec, CHAN_LOCAL_SOUND);
        }
    }

    memset(&legs, 0, sizeof(legs));
    memset(&torso, 0, sizeof(torso));
    memset(&head, 0, sizeof(head));

    UI_PlayerAngles(pi, legs.axis, torso.axis, head.axis);

    UI_PlayerAnimation(pi, &legs.oldframe, &legs.frame, &legs.backlerp,
                       &torso.oldframe, &torso.frame, &torso.backlerp);

    renderfx = RF_LIGHTING_ORIGIN | RF_NOSHADOW;

    legs.hModel = pi->legsModel;
    legs.customSkin = pi->legsSkin;

    VectorCopy(pi->origin, legs.origin);

    VectorCopy(pi->origin, legs.lightingOrigin);
    legs.renderfx = renderfx;
    VectorCopy(legs.origin, legs.oldorigin);

    trap_R_AddRefEntityToScene(&legs);

    torso.hModel = pi->torsoModel;
    torso.customSkin = pi->torsoSkin;

    VectorCopy(pi->origin, torso.lightingOrigin);

    UI_PositionRotatedEntityOnTag(&torso, &legs, pi->legsModel, "tag_torso");

    torso.renderfx = renderfx;

    trap_R_AddRefEntityToScene(&torso);

    head.hModel = pi->headModel;
    head.customSkin = pi->headSkin;

    VectorCopy(pi->origin, head.lightingOrigin);

    UI_PositionRotatedEntityOnTag(&head, &torso, pi->torsoModel, "tag_head");

    head.renderfx = renderfx;

    trap_R_AddRefEntityToScene(&head);

    if (pi->currentWeapon != WP_NONE) {
        memset(&gun, 0, sizeof(gun));
        gun.hModel = pi->weaponModel;
        VectorCopy(pi->origin, gun.lightingOrigin);
        UI_PositionEntityOnTag(&gun, &torso, pi->torsoModel, "tag_weapon");
        gun.renderfx = renderfx;
        trap_R_AddRefEntityToScene(&gun);
    }

    if (pi->realWeapon == WP_MACHINEGUN || pi->realWeapon == WP_GAUNTLET || pi->realWeapon == WP_BFG) {
        memset(&barrel, 0, sizeof(barrel));
        VectorCopy(pi->origin, barrel.lightingOrigin);
        barrel.renderfx = renderfx;

        barrel.hModel = pi->barrelModel;
        angles[YAW] = 0;
        angles[PITCH] = 0;
        angles[ROLL] = UI_MachinegunSpinAngle(pi);
        if (pi->realWeapon == WP_GAUNTLET || pi->realWeapon == WP_BFG) {
            angles[PITCH] = angles[ROLL];
            angles[ROLL] = 0;
        }
        AnglesToAxis(angles, barrel.axis);

        UI_PositionRotatedEntityOnTag(&barrel, &gun, pi->weaponModel, "tag_barrel");

        trap_R_AddRefEntityToScene(&barrel);
    }

    if (g_8c5259f0 <= pi->muzzleFlashTime) {
        if (pi->flashModel) {
            memset(&flash, 0, sizeof(flash));
            flash.hModel = pi->flashModel;
            VectorCopy(pi->origin, flash.lightingOrigin);
            UI_PositionEntityOnTag(&flash, &gun, pi->weaponModel, "tag_flash");
            flash.renderfx = renderfx;
            trap_R_AddRefEntityToScene(&flash);
        }

        if (pi->flashDlightColor[0] || pi->flashDlightColor[1] || pi->flashDlightColor[2]) {
            trap_R_AddLightToScene(flash.origin, 200 + (rand() & 31), pi->flashDlightColor[0],
                                      pi->flashDlightColor[1], pi->flashDlightColor[2]);
        }
    }
}
