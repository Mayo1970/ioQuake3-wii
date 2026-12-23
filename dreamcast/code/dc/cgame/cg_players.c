#include "cg_local.h"

char *cg_customSoundNames[MAX_CUSTOM_SOUNDS] = {
    "*death1",
    "*death2",
    "*death3",
    "*jump1",
    "*pain25_1",
    "*pain50_1",
    "*pain75_1",
    "*pain100_1",
    "*falling1",
    "*gasp",
    "*drown",
    "*fall1",
    "*taunt"
};

sfxHandle_t CG_CustomSound(int clientNum, int soundIndex)
{
    clientInfo_t *ci;

    if (clientNum < 0 || clientNum >= MAX_CLIENTS) {
        clientNum = 0;
    }
    ci = &cgs.clientinfo[clientNum];

    if (soundIndex < 0 || soundIndex >= MAX_CUSTOM_SOUNDS) {
        return 0;
    }
    return ci->sounds[soundIndex];
}

sfxHandle_t CG_CustomSoundName(int clientNum, const char *soundName)
{
    clientInfo_t *ci;
    int i;
    const char *s;
    int len;

    if (soundName[0] != '*') {
        return DC_RegisterSound(soundName);
    }

    if (clientNum < 0 || clientNum >= MAX_CLIENTS) {
        clientNum = 0;
    }
    ci = &cgs.clientinfo[clientNum];

    for (i = 0; i < MAX_CUSTOM_SOUNDS; i++) {
        s = cg_customSoundNames[i];
        len = strlen(s);
        if (!Q_strncmp(s, soundName, len)) {
            return ci->sounds[i];
        }
    }

    return 0;
}

static qboolean CG_ParseAnimationFile(const char *filename, clientInfo_t *ci)
{
    char *text_p, *prev;
    int len;
    int i;
    char *token;
    float fps;
    int skip;
    char *buffer;
    animation_t *animations;
    qboolean ret;

    ret = qfalse;

    len = DC_ReadFile(filename, (void **)&buffer);
    if (len <= 0) {
        return qfalse;
    }

    animations = ci->animations;

    text_p = buffer;
    skip = 0;

    ci->footsteps = FOOTSTEP_NORMAL;
    VectorClear(ci->headOffset);
    ci->gender = GENDER_MALE;

    while (1) {
        prev = text_p;
        token = COM_Parse(&text_p);
        if (!token) {
            break;
        }
        if (!Q_stricmp(token, "footsteps")) {
            token = COM_Parse(&text_p);
            if (!token) {
                break;
            }
            if (!Q_stricmp(token, "default") || !Q_stricmp(token, "normal")) {
                ci->footsteps = FOOTSTEP_NORMAL;
            } else if (!Q_stricmp(token, "boot")) {
                ci->footsteps = FOOTSTEP_BOOT;
            } else if (!Q_stricmp(token, "flesh")) {
                ci->footsteps = FOOTSTEP_FLESH;
            } else if (!Q_stricmp(token, "mech")) {
                ci->footsteps = FOOTSTEP_MECH;
            } else if (!Q_stricmp(token, "energy")) {
                ci->footsteps = FOOTSTEP_ENERGY;
            } else {
                Com_DPrintf("Bad footsteps parm in %s: %s\n", filename, token);
            }
            continue;
        } else if (!Q_stricmp(token, "headoffset")) {
            for (i = 0; i < 3; i++) {
                token = COM_Parse(&text_p);
                if (!token) {
                    break;
                }
                ci->headOffset[i] = atof(token);
            }
            continue;
        } else if (!Q_stricmp(token, "sex")) {
            token = COM_Parse(&text_p);
            if (!token) {
                break;
            }
            if (token[0] == 'f' || token[0] == 'F') {
                ci->gender = GENDER_FEMALE;
            } else if (token[0] == 'n' || token[0] == 'N') {
                ci->gender = GENDER_NEUTER;
            } else {
                ci->gender = GENDER_MALE;
            }
            continue;
        }

        if (token[0] >= '0' && token[0] <= '9') {
            text_p = prev;
            break;
        }
        Com_DPrintf("unknown token '%s' is %s\n", token, filename);
    }

    for (i = 0; i < MAX_ANIMATIONS; i++) {

        token = COM_Parse(&text_p);
        if (!token) {
            break;
        }
        animations[i].firstFrame = atoi(token);
        if (i == LEGS_WALKCR) {
            skip = animations[LEGS_WALKCR].firstFrame - animations[TORSO_GESTURE].firstFrame;
        }
        if (i >= LEGS_WALKCR) {
            animations[i].firstFrame -= skip;
        }

        token = COM_Parse(&text_p);
        if (!token) {
            break;
        }
        animations[i].numFrames = atoi(token);

        token = COM_Parse(&text_p);
        if (!token) {
            break;
        }
        animations[i].loopFrames = atoi(token);

        token = COM_Parse(&text_p);
        if (!token) {
            break;
        }
        fps = atof(token);
        if (fps == 0) {
            fps = 1;
        }
        animations[i].frameLerp = 1000 / fps;
        animations[i].initialLerp = 1000 / fps;
    }

    if (i != MAX_ANIMATIONS) {
        Com_DPrintf("Error parsing animation file: %s", filename);
    } else {
        ret = qtrue;
    }

    
    return ret;
}

static qboolean CG_RegisterClientSkin(clientInfo_t *ci, const char *modelName, const char *skinName)
{
    char filename[MAX_QPATH];

    Com_sprintf(filename, sizeof(filename), "models/players/%s/lower_%s.skin", modelName, skinName);
    ci->legsSkin = trap_R_RegisterSkin(filename);

    Com_sprintf(filename, sizeof(filename), "models/players/%s/upper_%s.skin", modelName, skinName);
    ci->torsoSkin = trap_R_RegisterSkin(filename);

    Com_sprintf(filename, sizeof(filename), "models/players/%s/head_%s.skin", modelName, skinName);
    ci->headSkin = trap_R_RegisterSkin(filename);

    if (!ci->legsSkin || !ci->torsoSkin || !ci->headSkin) {
        return qfalse;
    }

    return qtrue;
}

static qboolean CG_RegisterClientModelname(clientInfo_t *ci, const char *modelName,
                                           const char *skinName, int lod)
{
    char zipName[MAX_QPATH];
    char filename[MAX_QPATH];
    qboolean ret;
    int i;
    const char *s;
    const char *name;

    ret = qfalse;

    Com_sprintf(zipName, sizeof(zipName), "models/players/%s/lod_%d.zip", modelName, lod);

    Com_sprintf(filename, sizeof(filename), "models/players/%s/icon_%s", modelName, skinName);
    ci->modelIcon = trap_R_RegisterShaderNoMip(filename);
    if (!ci->modelIcon) {
        goto done;
    }

    Com_sprintf(filename, sizeof(filename), "models/players/%s/lower.md3", modelName);
    ci->legsModel = DC_RegisterModel(filename, lod);
    if (!ci->legsModel) {
        goto done;
    }

    Com_sprintf(filename, sizeof(filename), "models/players/%s/upper.md3", modelName);
    ci->torsoModel = DC_RegisterModel(filename, lod);
    if (!ci->torsoModel) {
        goto done;
    }

    Com_sprintf(filename, sizeof(filename), "models/players/%s/head.md3", modelName);
    ci->headModel = DC_RegisterModel(filename, lod);
    if (!ci->headModel) {
        goto done;
    }

    if (!CG_RegisterClientSkin(ci, modelName, skinName)) {
        goto done;
    }

    Com_sprintf(filename, sizeof(filename), "models/players/%s/animation.cfg", modelName);
    if (!CG_ParseAnimationFile(filename, ci)) {
        goto done;
    }

    for (i = 0; i < MAX_CUSTOM_SOUNDS; i++) {
        s = cg_customSoundNames[i];
        if (!cgs.loading && !cgs.maxclients && i != 12) {
            ci->sounds[i] = 0;
            continue;
        }
        ci->sounds[i] = DC_RegisterSound(va("sound/player/%s/%s.adp", modelName, s + 1));
        if (!ci->sounds[i]) {
            ci->sounds[i] = DC_RegisterSound(va("sound/player/%s/%s.adp", DEFAULT_MODEL, s + 1));
        }
    }

    if (!Q_stricmp(skinName, "default") || !Q_stricmp(skinName, "red") || !Q_stricmp(skinName, "blue")) {
        name = modelName;
    } else {
        name = skinName;
    }

    ci->lcdIcon = DC_LoadLcdIcon(va("ui/lcd/%s.lcd", name), 0);
    if (!ci->lcdIcon) {
        goto done;
    }

    if ((!cgs.loading && !cgs.maxclients) || cgs.gametype == GT_SINGLE_PLAYER) {
        ci->announceSound = DC_RegisterSound(va("sound/player/announce/%s.adp", name));
        ci->winsSound = DC_RegisterSound(va("sound/player/announce/%s_wins.adp", name));
    }

    ret = qtrue;

done:
    if (!ret) {
        Com_DPrintf("Failure loading %s/%s\n", modelName, skinName);
    }
    return ret;
}

static void CG_ColorFromString(const char *v, vec3_t color)
{
    int val;

    VectorClear(color);

    val = atoi(v);

    if (val < 1 || val > 7) {
        VectorSet(color, 1, 1, 1);
        return;
    }

    if (val & 1) {
        color[2] = 1.0f;
    }
    if (val & 2) {
        color[1] = 1.0f;
    }
    if (val & 4) {
        color[0] = 1.0f;
    }
}

static void CG_LoadClientInfo(clientInfo_t *ci)
{
    int i;
    int lod;
    int track;
    modelCache_t *cache;

    if (!cgs.loading) {
        track = DC_PlayingTrack();
        DC_StopMusic();
        trap_S_ClearLoopingSounds(qtrue);
    } else {
        track = 0;
    }

    if (cgs.maxclients == 1) {
        lod = 0;
    } else if (cgs.maxclients == 2 && dc_cl.numLocalClients == 1) {
        lod = 1;
    } else {
        lod = 2;
    }

    if (!CG_RegisterClientModelname(ci, ci->modelName, ci->skinName, lod)) {
        if (cgs.gametype >= GT_TEAM) {
            if (!CG_RegisterClientModelname(ci, DEFAULT_MODEL, ci->skinName, lod)) {
                ErrorDrop("DEFAULT_MODEL / skin (%s/%s) failed to register",
                          DEFAULT_MODEL, ci->skinName);
            }
        } else {
            if (!CG_RegisterClientModelname(ci, DEFAULT_MODEL, "default", lod)) {
                ErrorDrop("DEFAULT_MODEL (%s) failed to register", DEFAULT_MODEL);
            }
        }
    }

    ci->deferred = qfalse;

    cache = cgs.modelCache;
    for (i = 0; i < MAX_CLIENTS; i++, cache++) {
        if (cache->inUse) {
            continue;
        }
        strcpy(cache->modelName, ci->modelName);
        strcpy(cache->skinName, ci->skinName);
        VectorCopy(ci->headOffset, cache->headOffset);
        cache->footsteps = ci->footsteps;
        cache->gender = ci->gender;
        cache->modelIcon = ci->modelIcon;
        cache->lcdIcon = ci->lcdIcon;
        cache->legsModel = ci->legsModel;
        cache->legsSkin = ci->legsSkin;
        cache->torsoModel = ci->torsoModel;
        cache->torsoSkin = ci->torsoSkin;
        cache->headModel = ci->headModel;
        cache->headSkin = ci->headSkin;
        cache->announceSound = ci->announceSound;
        cache->winsSound = ci->winsSound;
        memcpy(cache->animations, ci->animations, sizeof(cache->animations));
        memcpy(cache->sounds, ci->sounds, sizeof(cache->sounds));
        cache->inUse = qtrue;
        break;
    }

    if (track) {
        DC_StartMusic(track);
    }
}

static void CG_CopyClientInfoModel(clientInfo_t *from, clientInfo_t *to)
{
    VectorCopy(from->headOffset, to->headOffset);
    to->footsteps = from->footsteps;
    to->gender = from->gender;
    to->modelIcon = from->modelIcon;
    to->lcdIcon = from->lcdIcon;

    to->legsModel = from->legsModel;
    to->legsSkin = from->legsSkin;
    to->torsoModel = from->torsoModel;
    to->torsoSkin = from->torsoSkin;
    to->headModel = from->headModel;
    to->headSkin = from->headSkin;
    to->announceSound = from->announceSound;
    to->winsSound = from->winsSound;

    memcpy(to->animations, from->animations, sizeof(to->animations));
    memcpy(to->sounds, from->sounds, sizeof(to->sounds));
}

static void CG_CopyCachedModel(modelCache_t *from, clientInfo_t *to)
{
    VectorCopy(from->headOffset, to->headOffset);
    to->footsteps = from->footsteps;
    to->gender = from->gender;
    to->modelIcon = from->modelIcon;
    to->lcdIcon = from->lcdIcon;

    to->legsModel = from->legsModel;
    to->legsSkin = from->legsSkin;
    to->torsoModel = from->torsoModel;
    to->torsoSkin = from->torsoSkin;
    to->headModel = from->headModel;
    to->headSkin = from->headSkin;
    to->announceSound = from->announceSound;
    to->winsSound = from->winsSound;

    memcpy(to->animations, from->animations, sizeof(to->animations));
    memcpy(to->sounds, from->sounds, sizeof(to->sounds));
}

static qboolean CG_ScanForExistingClientInfo(clientInfo_t *ci)
{
    int i;
    modelCache_t *match;

    for (match = cgs.modelCache, i = 0; i < cgs.maxclients; i++, match++) {
        if (!match->inUse) {
            continue;
        }
        if (!Q_stricmp(ci->modelName, match->modelName)
            && !Q_stricmp(ci->skinName, match->skinName)) {
            ci->deferred = qfalse;

            CG_CopyCachedModel(match, ci);

            return qtrue;
        }
    }

    return qfalse;
}

static void CG_SetDeferredClientInfo(clientInfo_t *ci)
{
    int i;
    modelCache_t *match;

    if (cgs.gametype >= GT_TEAM) {
        for (match = cgs.modelCache, i = 0; i < cgs.maxclients; i++, match++) {
            if (!match->inUse || Q_stricmp(ci->skinName, match->skinName)) {
                continue;
            }
            ci->deferred = qtrue;
            CG_CopyCachedModel(match, ci);
            return;
        }

        CG_LoadClientInfo(ci);
        return;
    }

    for (match = cgs.modelCache, i = 0; i < cgs.maxclients; i++, match++) {
        if (!match->inUse) {
            continue;
        }

        ci->deferred = qtrue;
        CG_CopyCachedModel(match, ci);
        return;
    }

    Com_DPrintf("CG_SetDeferredClientInfo: no valid clients!\n");

    CG_LoadClientInfo(ci);
}

void CG_NewClientInfo(int clientNum)
{
    clientInfo_t *ci;
    clientInfo_t newInfo;
    const char *configstring;
    const char *v;
    char *slash;
    int i;
    cg_t *cg;

    ci = &cgs.clientinfo[clientNum];

    configstring = fn_8c040c34(clientNum + CS_PLAYERS);
    if (!configstring[0]) {
        memset(ci, 0, sizeof(*ci));
        return;
    }

    memset(&newInfo, 0, sizeof(newInfo));

    v = Info_ValueForKey(configstring, "n");
    fn_8c0af84c(v, sizeof(newInfo.name), 11, newInfo.name);

    v = Info_ValueForKey(configstring, "c1");
    CG_ColorFromString(v, newInfo.color);

    v = Info_ValueForKey(configstring, "skill");
    newInfo.botSkill = atoi(v);

    v = Info_ValueForKey(configstring, "hc");
    newInfo.handicap = atoi(v);

    v = Info_ValueForKey(configstring, "w");
    newInfo.wins = atoi(v);

    v = Info_ValueForKey(configstring, "l");
    newInfo.losses = atoi(v);

    v = Info_ValueForKey(configstring, "t");
    newInfo.team = atoi(v);

    v = Info_ValueForKey(configstring, "model");
    Q_strncpyz(newInfo.modelName, v, sizeof(newInfo.modelName));

    slash = strchr(newInfo.modelName, '/');
    if (!slash) {
        Q_strncpyz(newInfo.skinName, "default", sizeof(newInfo.skinName));
    } else {
        Q_strncpyz(newInfo.skinName, slash + 1, sizeof(newInfo.skinName));
        *slash = 0;
    }

    if (!CG_ScanForExistingClientInfo(&newInfo)) {
        if (!cgs.loading) {
            if (ci->infoValid &&
                (cgs.gametype < GT_TEAM || !Q_stricmp(newInfo.skinName, ci->skinName))) {
                newInfo.deferred = qtrue;
                CG_CopyClientInfoModel(ci, &newInfo);
            } else {
                CG_SetDeferredClientInfo(&newInfo);
            }
        } else {
            CG_LoadClientInfo(&newInfo);
        }
    }

    newInfo.infoValid = qtrue;
    *ci = newInfo;

    for (i = 0; i < MAX_SPLIT * MAX_GENTITIES; i++) {
        centity_t *cent = &dc_viewEntities[i / MAX_GENTITIES][i % MAX_GENTITIES];

        if (cent->currentState.clientNum == clientNum && cent->currentState.eType == ET_PLAYER) {
            CG_ResetPlayerEntity(cent);
        }
    }

    for (i = 0; i < MAX_CLIENTS; i++) {
        cg = cgs.localCg[i];
        if (!cg) {
            continue;
        }
        if (cg->predictedPlayerEntity.currentState.clientNum == clientNum) {
            CG_ResetPlayerEntity(&cg->predictedPlayerEntity);
        }
    }
}

static void CG_SetLerpFrameAnimation(clientInfo_t *ci, lerpFrame_t *lf, int newAnimation)
{
    animation_t *anim;

    lf->animationNumber = newAnimation;
    newAnimation &= ~ANIM_TOGGLEBIT;

    if (newAnimation < 0 || newAnimation >= MAX_ANIMATIONS) {
        ErrorDrop("Bad animation number: %i", newAnimation);
    }

    anim = &ci->animations[newAnimation];

    lf->animation = anim;
    lf->animationTime = lf->frameTime + anim->initialLerp;
}

static void CG_RunLerpFrame(clientInfo_t *ci, lerpFrame_t *lf, int newAnimation, float speedScale)
{
    int f;
    animation_t *anim;

    if (newAnimation != lf->animationNumber || !lf->animation) {
        CG_SetLerpFrameAnimation(ci, lf, newAnimation);
    }

    if (g_client->time >= lf->frameTime) {
        lf->oldFrame = lf->frame;
        lf->oldFrameTime = lf->frameTime;

        anim = lf->animation;
        if (!anim->frameLerp) {
            return;
        }
        if (g_client->time < lf->animationTime) {
            lf->frameTime = lf->animationTime;
        } else {
            lf->frameTime = lf->oldFrameTime + anim->frameLerp;
        }
        f = (lf->frameTime - lf->animationTime) / anim->frameLerp;
        f *= speedScale;
        if (f >= anim->numFrames) {
            f -= anim->numFrames;
            if (anim->loopFrames) {
                f %= anim->loopFrames;
                f += anim->numFrames - anim->loopFrames;
            } else {
                f = anim->numFrames - 1;
                lf->frameTime = g_client->time;
            }
        }
        lf->frame = anim->firstFrame + f;
        if (g_client->time > lf->frameTime) {
            lf->frameTime = g_client->time;
        }
    }

    if (lf->frameTime > g_client->time + 200) {
        lf->frameTime = g_client->time;
    }

    if (lf->oldFrameTime > g_client->time) {
        lf->oldFrameTime = g_client->time;
    }
    if (lf->frameTime == lf->oldFrameTime) {
        lf->backlerp = 0;
    } else {
        lf->backlerp = 1.0 - (float)(g_client->time - lf->oldFrameTime) / (lf->frameTime - lf->oldFrameTime);
    }
}

static void CG_ClearLerpFrame(clientInfo_t *ci, lerpFrame_t *lf, int animationNumber, int time)
{
    lf->frameTime = lf->oldFrameTime = time;
    CG_SetLerpFrameAnimation(ci, lf, animationNumber);
    lf->oldFrame = lf->frame = lf->animation->firstFrame;
}

static void CG_PlayerAnimation(centity_t *cent, int *legsOld, int *legs, float *legsBackLerp,
                               int *torsoOld, int *torso, float *torsoBackLerp)
{
    clientInfo_t *ci;
    int clientNum;
    float speedScale;

    clientNum = cent->currentState.clientNum;

    if (cent->currentState.powerups & (1 << PW_HASTE)) {
        speedScale = 1.5;
    } else {
        speedScale = 1;
    }

    ci = &cgs.clientinfo[clientNum];

    if (cent->pe.legs.yawing && (cent->currentState.legsAnim & ~ANIM_TOGGLEBIT) == LEGS_IDLE) {
        CG_RunLerpFrame(ci, &cent->pe.legs, LEGS_TURN, speedScale);
    } else {
        CG_RunLerpFrame(ci, &cent->pe.legs, cent->currentState.legsAnim, speedScale);
    }

    *legsOld = cent->pe.legs.oldFrame;
    *legs = cent->pe.legs.frame;
    *legsBackLerp = cent->pe.legs.backlerp;

    CG_RunLerpFrame(ci, &cent->pe.torso, cent->currentState.torsoAnim, speedScale);

    *torsoOld = cent->pe.torso.oldFrame;
    *torso = cent->pe.torso.frame;
    *torsoBackLerp = cent->pe.torso.backlerp;
}

static void CG_SwingAngles(float destination, float swingTolerance, float clampTolerance,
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
        move = g_client->frametime * scale * speed;
        if (move >= swing) {
            move = swing;
            *swinging = qfalse;
        }
        *angle = AngleMod(*angle + move);
    } else if (swing < 0) {
        move = g_client->frametime * scale * -speed;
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

static void CG_AddPainTwitch(centity_t *cent, vec3_t torsoAngles)
{
    int t;
    float f;

    t = g_client->time - cent->pe.painTime;
    if (t >= PAIN_TWITCH_TIME) {
        return;
    }

    f = 1.0 - (float)t / PAIN_TWITCH_TIME;

    if (cent->pe.painDirection) {
        torsoAngles[ROLL] += 20 * f;
    } else {
        torsoAngles[ROLL] -= 20 * f;
    }
}

static void CG_PlayerAngles(centity_t *cent, vec3_t legs[3], vec3_t torso[3], vec3_t head[3])
{
    vec3_t legsAngles, torsoAngles, headAngles;
    float dest;
    static int movementOffsets[8] = { 0, 22, 45, -22, 0, 22, -45, -22 };
    vec3_t velocity;
    float speed;
    int dir;

    VectorCopy(cent->lerpAngles, headAngles);
    headAngles[YAW] = AngleMod(headAngles[YAW]);
    VectorClear(legsAngles);
    VectorClear(torsoAngles);

    if ((cent->currentState.legsAnim & ~ANIM_TOGGLEBIT) != LEGS_IDLE
        || (cent->currentState.torsoAnim & ~ANIM_TOGGLEBIT) != TORSO_STAND) {
        cent->pe.torso.yawing = qtrue;
        cent->pe.torso.pitching = qtrue;
        cent->pe.legs.yawing = qtrue;
    }

    if (cent->currentState.eFlags & EF_DEAD) {
        dir = 0;
    } else {
        dir = cent->currentState.angles2[YAW];
        if (dir < 0 || dir > 7) {
            ErrorDrop("Bad player movement angle");
        }
    }
    legsAngles[YAW] = headAngles[YAW] + movementOffsets[dir];
    torsoAngles[YAW] = headAngles[YAW] + 0.25 * movementOffsets[dir];

    CG_SwingAngles(torsoAngles[YAW], 25, 90, 0.3, &cent->pe.torso.yawAngle, &cent->pe.torso.yawing);
    CG_SwingAngles(legsAngles[YAW], 40, 90, 0.3, &cent->pe.legs.yawAngle, &cent->pe.legs.yawing);

    torsoAngles[YAW] = cent->pe.torso.yawAngle;
    legsAngles[YAW] = cent->pe.legs.yawAngle;

    if (headAngles[PITCH] > 180) {
        dest = (-360 + headAngles[PITCH]) * 0.75;
    } else {
        dest = headAngles[PITCH] * 0.75;
    }
    CG_SwingAngles(dest, 15, 30, 0.1, &cent->pe.torso.pitchAngle, &cent->pe.torso.pitching);
    torsoAngles[PITCH] = cent->pe.torso.pitchAngle;

    VectorCopy(cent->currentState.pos.trDelta, velocity);
    speed = VectorNormalize(velocity);
    if (speed) {
        vec3_t axis[3];
        float side;

        speed *= 0.05;

        AnglesToAxis(legsAngles, axis);
        side = speed * DotProduct(velocity, axis[1]);
        legsAngles[ROLL] -= side;

        side = speed * DotProduct(velocity, axis[0]);
        legsAngles[PITCH] += side;
    }

    CG_AddPainTwitch(cent, torsoAngles);

    AnglesSubtract(headAngles, torsoAngles, headAngles);
    AnglesSubtract(torsoAngles, legsAngles, torsoAngles);
    AnglesToAxis(legsAngles, legs);
    AnglesToAxis(torsoAngles, torso);
    AnglesToAxis(headAngles, head);
}

static void CG_HasteTrail(centity_t *cent)
{
    localEntity_t *smoke;
    vec3_t origin;
    int anim;

    if (cent->trailTime > g_client->time) {
        return;
    }
    anim = cent->pe.legs.animationNumber & ~ANIM_TOGGLEBIT;
    if (anim != LEGS_RUN && anim != LEGS_BACK) {
        return;
    }

    cent->trailTime += 100;
    if (cent->trailTime < g_client->time) {
        cent->trailTime = g_client->time;
    }

    VectorCopy(cent->lerpOrigin, origin);
    origin[2] -= 16;

    smoke = CG_SmokePuff(origin, vec3_origin,
                         8,
                         1, 1, 1, 1,
                         500,
                         g_client->time,
                         0,
                         cgs.hastePuffShader);

    smoke->leType = LE_SCALE_FADE;
}

static void CG_TrailItem(centity_t *cent, qhandle_t hModel)
{
    refEntity_t ent;
    vec3_t angles;
    vec3_t axis[3];

    VectorCopy(cent->lerpAngles, angles);
    angles[PITCH] = 0;
    angles[ROLL] = 0;
    AnglesToAxis(angles, axis);

    memset(&ent, 0, sizeof(ent));
    VectorMA(cent->lerpOrigin, -24, axis[0], ent.origin);
    ent.origin[2] += 20;
    VectorScale(g_client->autoAxis[0], 0.75, ent.axis[0]);
    VectorScale(g_client->autoAxis[1], 0.75, ent.axis[1]);
    VectorScale(g_client->autoAxis[2], 0.75, ent.axis[2]);

    ent.hModel = hModel;
    trap_R_AddRefEntityToScene(&ent);
}

static void CG_PlayerPowerups(centity_t *cent)
{
    int powerups;

    powerups = cent->currentState.powerups;
    if (!powerups) {
        return;
    }

    if (powerups & (1 << PW_QUAD)) {
        trap_R_AddLightToScene(cent->lerpOrigin, 200 + (rand() & 31), 0.2, 0.2, 1);
    }

    if (powerups & (1 << PW_FLIGHT)) {
        trap_S_AddLoopingSound(cent->currentState.number, cent->lerpOrigin, vec3_origin, cgs.flightSound);
    }

    if (powerups & (1 << PW_REDFLAG)) {
        CG_TrailItem(cent, cgs.redFlagModel);
        trap_R_AddLightToScene(cent->lerpOrigin, 200 + (rand() & 31), 1, 0.2, 0.2);
    }

    if (powerups & (1 << PW_BLUEFLAG)) {
        CG_TrailItem(cent, cgs.blueFlagModel);
        trap_R_AddLightToScene(cent->lerpOrigin, 200 + (rand() & 31), 0.2, 0.2, 1);
    }

    if (powerups & (1 << PW_HASTE)) {
        CG_HasteTrail(cent);
    }
}

static void CG_PlayerFloatSprite(centity_t *cent, qhandle_t shader)
{
    int rf;
    refEntity_t ent;

    if (cent->currentState.number == g_client->snap->ps.clientNum) {
        if (g_client->renderingThirdPerson) {
            return;
        }
        rf = RF_THIRD_PERSON;
    } else {
        rf = 0;
    }

    memset(&ent, 0, sizeof(ent));
    VectorCopy(cent->lerpOrigin, ent.origin);
    ent.origin[2] += 48;
    ent.reType = RT_SPRITE;
    ent.customShader = shader;
    ent.radius = 10;
    ent.renderfx = rf;
    ent.shaderRGBA[0] = 255;
    ent.shaderRGBA[1] = 255;
    ent.shaderRGBA[2] = 255;
    ent.shaderRGBA[3] = 255;
    trap_R_AddRefEntityToScene(&ent);
}

static void CG_PlayerSprites(centity_t *cent)
{
    if (cent->currentState.eFlags & EF_CONNECTION) {
        CG_PlayerFloatSprite(cent, cgs.connectionShader);
        return;
    }

    if ((cent->currentState.eFlags & EF_TALK) && !dc_cl.demoPlayback) {
        CG_PlayerFloatSprite(cent, cgs.balloonShader);
        return;
    }

    if (cent->currentState.eFlags & EF_AWARD_IMPRESSIVE) {
        CG_PlayerFloatSprite(cent, cgs.medalImpressive);
        return;
    }

    if (cent->currentState.eFlags & EF_AWARD_EXCELLENT) {
        CG_PlayerFloatSprite(cent, cgs.medalExcellent);
        return;
    }

    if (cent->currentState.eFlags & EF_AWARD_GAUNTLET) {
        CG_PlayerFloatSprite(cent, cgs.medalGauntlet);
        return;
    }

    if (cgs.gametype >= GT_TEAM && !(cent->currentState.eFlags & EF_DEAD) &&
        g_client->snap->ps.persistant[PERS_TEAM] == cgs.clientinfo[cent->currentState.clientNum].team) {
        CG_PlayerFloatSprite(cent, cgs.friendShader);
        return;
    }
}

static qboolean CG_PlayerShadow(centity_t *cent, float *shadowPlane)
{
    vec3_t end;
    trace_t trace;
    float alpha;

    *shadowPlane = 0;

    if (cg_shadowsOn == 0) {
        return qfalse;
    }

    if (cent->currentState.powerups & (1 << PW_INVIS)) {
        return qfalse;
    }

    VectorCopy(cent->lerpOrigin, end);
    end[2] -= SHADOW_DISTANCE;

    trap_CM_BoxTrace(&trace, cent->lerpOrigin, end, NULL, NULL, 0, MASK_PLAYERSOLID);

    if (trace.fraction == 1.0) {
        return qfalse;
    }

    *shadowPlane = trace.endpos[2] + 1;

    alpha = 1.0 - trace.fraction;

    CG_ImpactMark(cgs.shadowMarkShader, trace.endpos, trace.plane.normal,
                  cent->pe.legs.yawAngle, alpha, alpha, alpha, 1, qfalse, 24, qtrue);

    return qtrue;
}

static void CG_PlayerSplash(centity_t *cent)
{
    vec3_t start, end;
    trace_t trace;
    int contents;
    polyVert_t verts[4];

    if (!cg_shadowsOn) {
        return;
    }

    VectorCopy(cent->lerpOrigin, end);
    end[2] -= 24;

    contents = trap_CM_PointContents(end, 0);
    if (!(contents & (CONTENTS_WATER | CONTENTS_SLIME | CONTENTS_LAVA))) {
        return;
    }

    VectorCopy(cent->lerpOrigin, start);
    start[2] += 32;

    contents = trap_CM_PointContents(start, 0);
    if (contents & (CONTENTS_SOLID | CONTENTS_WATER | CONTENTS_SLIME | CONTENTS_LAVA)) {
        return;
    }

    trap_CM_BoxTrace(&trace, start, end, NULL, NULL, 0, (CONTENTS_WATER | CONTENTS_SLIME | CONTENTS_LAVA));

    if (trace.fraction == 1.0) {
        return;
    }

    VectorCopy(trace.endpos, verts[0].xyz);
    verts[0].xyz[0] -= 32;
    verts[0].xyz[1] -= 32;
    verts[0].st[0] = 0;
    verts[0].st[1] = 0;
    verts[0].modulate[0] = 255;
    verts[0].modulate[1] = 255;
    verts[0].modulate[2] = 255;
    verts[0].modulate[3] = 255;

    VectorCopy(trace.endpos, verts[1].xyz);
    verts[1].xyz[0] -= 32;
    verts[1].xyz[1] += 32;
    verts[1].st[0] = 0;
    verts[1].st[1] = 1;
    verts[1].modulate[0] = 255;
    verts[1].modulate[1] = 255;
    verts[1].modulate[2] = 255;
    verts[1].modulate[3] = 255;

    VectorCopy(trace.endpos, verts[2].xyz);
    verts[2].xyz[0] += 32;
    verts[2].xyz[1] += 32;
    verts[2].st[0] = 1;
    verts[2].st[1] = 1;
    verts[2].modulate[0] = 255;
    verts[2].modulate[1] = 255;
    verts[2].modulate[2] = 255;
    verts[2].modulate[3] = 255;

    VectorCopy(trace.endpos, verts[3].xyz);
    verts[3].xyz[0] += 32;
    verts[3].xyz[1] -= 32;
    verts[3].st[0] = 1;
    verts[3].st[1] = 0;
    verts[3].modulate[0] = 255;
    verts[3].modulate[1] = 255;
    verts[3].modulate[2] = 255;
    verts[3].modulate[3] = 255;

    trap_R_AddPolyToScene(cgs.wakeMarkShader, 4, verts);
}

void CG_AddRefEntityWithPowerups(refEntity_t *ent, int powerups, int team)
{

    if (powerups & (1 << PW_INVIS)) {
        ent->customShader = cgs.invisShader;
        trap_R_AddRefEntityToScene(ent);
    } else {
        trap_R_AddRefEntityToScene(ent);

        if (powerups & (1 << PW_QUAD))
        {
            if (team == TEAM_RED)
                ent->customShader = cgs.redQuadShader;
            else
                ent->customShader = cgs.quadShader;
            trap_R_AddRefEntityToScene(ent);
        }
        if (powerups & (1 << PW_REGEN)) {
            if (((g_client->time / 100) % 10) == 1) {
                ent->customShader = cgs.regenShader;
                trap_R_AddRefEntityToScene(ent);
            }
        }
        if (powerups & (1 << PW_BATTLESUIT)) {
            ent->customShader = cgs.battleSuitShader;
            trap_R_AddRefEntityToScene(ent);
        }
    }
}

void CG_Player(centity_t *cent)
{
    clientInfo_t *ci;
    refEntity_t legs;
    refEntity_t torso;
    refEntity_t head;
    int clientNum;
    int renderfx;
    qboolean shadow;
    float shadowPlane;

    clientNum = cent->currentState.clientNum;
    if (clientNum < 0 || clientNum >= MAX_CLIENTS) {
        ErrorDrop("Bad clientNum on player entity");
    }
    ci = &cgs.clientinfo[clientNum];

    if (!ci->infoValid) {
        return;
    }

    memset(&legs, 0, sizeof(legs));
    memset(&torso, 0, sizeof(torso));
    memset(&head, 0, sizeof(head));

    CG_PlayerAngles(cent, legs.axis, torso.axis, head.axis);

    CG_PlayerAnimation(cent, &legs.oldframe, &legs.frame, &legs.backlerp,
                       &torso.oldframe, &torso.frame, &torso.backlerp);

    CG_PlayerPowerups(cent);

    CG_PlayerSprites(cent);

    shadow = CG_PlayerShadow(cent, &shadowPlane);

    CG_PlayerSplash(cent);

    renderfx = 0;
    if (cent->currentState.number == g_client->snap->ps.clientNum && !g_client->renderingThirdPerson) {
        renderfx = RF_THIRD_PERSON;
    }
    renderfx |= RF_LIGHTING_ORIGIN;

    legs.hModel = ci->legsModel;
    legs.customSkin = ci->legsSkin;

    VectorCopy(cent->lerpOrigin, legs.origin);

    VectorCopy(cent->lerpOrigin, legs.lightingOrigin);
    legs.shadowPlane = shadowPlane;
    legs.renderfx = renderfx;
    VectorCopy(legs.origin, legs.oldorigin);

    CG_AddRefEntityWithPowerups(&legs, cent->currentState.powerups, ci->team);

    if (!legs.hModel) {
        return;
    }

    torso.hModel = ci->torsoModel;
    if (!torso.hModel) {
        return;
    }

    torso.customSkin = ci->torsoSkin;

    VectorCopy(cent->lerpOrigin, torso.lightingOrigin);

    CG_PositionRotatedEntityOnTag(&torso, &legs, ci->legsModel, "tag_torso");

    torso.shadowPlane = shadowPlane;
    torso.renderfx = renderfx;

    CG_AddRefEntityWithPowerups(&torso, cent->currentState.powerups, ci->team);

    head.hModel = ci->headModel;
    if (!head.hModel) {
        return;
    }
    head.customSkin = ci->headSkin;

    VectorCopy(cent->lerpOrigin, head.lightingOrigin);

    CG_PositionRotatedEntityOnTag(&head, &torso, ci->torsoModel, "tag_head");

    head.shadowPlane = shadowPlane;
    head.renderfx = renderfx;

    CG_AddRefEntityWithPowerups(&head, cent->currentState.powerups, ci->team);

    CG_AddPlayerWeapon(&torso, NULL, cent);
}

void CG_ResetPlayerEntity(centity_t *cent)
{
    int time;
    int clientNum;

    if (g_client) {
        time = g_client->time;
    } else {
        time = 0;
    }

    cent->errorTime = -99999;
    cent->extrapolated = qfalse;

    clientNum = cent->currentState.clientNum;
    CG_ClearLerpFrame(&cgs.clientinfo[clientNum], &cent->pe.legs, cent->currentState.legsAnim, time);
    CG_ClearLerpFrame(&cgs.clientinfo[clientNum], &cent->pe.torso, cent->currentState.torsoAnim, time);

    BG_EvaluateTrajectory(&cent->currentState.pos, time, cent->lerpOrigin);
    BG_EvaluateTrajectory(&cent->currentState.apos, time, cent->lerpAngles);

    VectorCopy(cent->lerpOrigin, cent->rawOrigin);
    VectorCopy(cent->lerpAngles, cent->rawAngles);

    memset(&cent->pe.legs, 0, sizeof(cent->pe.legs));
    cent->pe.legs.yawAngle = cent->rawAngles[YAW];
    cent->pe.legs.yawing = qfalse;
    cent->pe.legs.pitchAngle = 0;
    cent->pe.legs.pitching = qfalse;

    memset(&cent->pe.torso, 0, sizeof(cent->pe.legs));
    cent->pe.torso.yawAngle = cent->rawAngles[YAW];
    cent->pe.torso.yawing = qfalse;
    cent->pe.torso.pitchAngle = cent->rawAngles[PITCH];
    cent->pe.torso.pitching = qfalse;
}
