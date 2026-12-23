#include "cg_local.h"

void CG_PositionEntityOnTag(refEntity_t *entity, const refEntity_t *parent,
                            qhandle_t parentModel, char *tagName)
{
    int i;
    orientation_t lerped;

    trap_R_LerpTag(&lerped, parentModel, parent->oldframe, parent->frame,
                1.0 - parent->backlerp, tagName);

    VectorCopy(parent->origin, entity->origin);
    for (i = 0; i < 3; i++) {
        VectorMA(entity->origin, lerped.origin[i], parent->axis[i], entity->origin);
    }

    MatrixMultiply(lerped.axis, ((refEntity_t *)parent)->axis, entity->axis);
    entity->backlerp = parent->backlerp;
}

void CG_PositionRotatedEntityOnTag(refEntity_t *entity, const refEntity_t *parent,
                                   qhandle_t parentModel, char *tagName)
{
    int i;
    orientation_t lerped;
    vec3_t tempAxis[3];

    trap_R_LerpTag(&lerped, parentModel, parent->oldframe, parent->frame,
                1.0 - parent->backlerp, tagName);

    VectorCopy(parent->origin, entity->origin);
    for (i = 0; i < 3; i++) {
        VectorMA(entity->origin, lerped.origin[i], parent->axis[i], entity->origin);
    }

    MatrixMultiply(entity->axis, lerped.axis, tempAxis);
    MatrixMultiply(tempAxis, ((refEntity_t *)parent)->axis, entity->axis);
}

void CG_SetEntitySoundPosition(centity_t *cent)
{
    if (cent->currentState.solid == SOLID_BMODEL) {
        vec3_t origin;
        float *v;

        v = cgs.inlineModelMidpoints[cent->currentState.modelindex];
        VectorAdd(cent->lerpOrigin, v, origin);
        trap_S_UpdateEntityPosition(cent->currentState.number, origin);
    } else {
        trap_S_UpdateEntityPosition(cent->currentState.number, cent->lerpOrigin);
    }
}

static void CG_EntityEffects(centity_t *cent)
{
    CG_SetEntitySoundPosition(cent);

    if (cent->currentState.loopSound) {
        trap_S_AddLoopingSound(cent->currentState.number, cent->lerpOrigin, vec3_origin,
                               cgs.gameSounds[cent->currentState.loopSound]);
    }

    if (cent->currentState.constantLight) {
        int cl;
        int i, r, g, b;

        cl = cent->currentState.constantLight;
        r = cl & 255;
        g = (cl >> 8) & 255;
        b = (cl >> 16) & 255;
        i = ((cl >> 24) & 255) * 4;
        trap_R_AddLightToScene(cent->lerpOrigin, i, r, g, b);
    }
}

static void CG_General(centity_t *cent)
{
    refEntity_t ent;
    entityState_t *s1;

    s1 = &cent->currentState;

    if (!s1->modelindex) {
        return;
    }

    memset(&ent, 0, sizeof(ent));

    ent.frame = s1->frame;
    ent.oldframe = ent.frame;
    ent.backlerp = 0;

    VectorCopy(cent->lerpOrigin, ent.origin);
    VectorCopy(cent->lerpOrigin, ent.oldorigin);

    ent.hModel = cgs.gameModels[s1->modelindex];

    if (s1->number == g_client->snap->ps.clientNum) {
        ent.renderfx |= RF_THIRD_PERSON;
    }

    AnglesToAxis(cent->lerpAngles, ent.axis);

    trap_R_AddRefEntityToScene(&ent);
}

static void CG_Speaker(centity_t *cent)
{
    if (!cent->currentState.clientNum) {
        return;
    }

    if (g_client->time < cent->miscTime) {
        return;
    }

    trap_S_StartSound(NULL, cent->currentState.number, CHAN_ITEM, cgs.gameSounds[cent->currentState.eventParm]);

    cent->miscTime = g_client->time + cent->currentState.frame * 100 + cent->currentState.clientNum * 100 * crandom();
}

static void CG_Item(centity_t *cent)
{
    refEntity_t ent;
    entityState_t *es;
    gitem_t *item;
    int msec;
    float frac;
    float scale;

    es = &cent->currentState;
    if (es->modelindex >= bg_numItems) {
        ErrorDrop("Bad item index %i on entity", es->modelindex);
    }

    if (!es->modelindex || (es->eFlags & EF_NODRAW)) {
        return;
    }

    item = &bg_itemlist[es->modelindex];
    if (cg_simpleItems && item->giType != IT_TEAM) {
        memset(&ent, 0, sizeof(ent));
        ent.reType = RT_SPRITE;
        VectorCopy(cent->lerpOrigin, ent.origin);
        ent.radius = 14;
        ent.customShader = cg_items[es->modelindex].icon;
        ent.shaderRGBA[0] = 255;
        ent.shaderRGBA[1] = 255;
        ent.shaderRGBA[2] = 255;
        ent.shaderRGBA[3] = 255;
        trap_R_AddRefEntityToScene(&ent);
        return;
    }

    scale = 0.005 + cent->currentState.number * 0.00001;
    cent->lerpOrigin[2] += 4 + cos((g_client->time + 1000) * scale) * 4;

    memset(&ent, 0, sizeof(ent));

    if (item->giType == IT_HEALTH) {
        VectorCopy(g_client->autoAnglesFast, cent->lerpAngles);
        AxisCopy(g_client->autoAxisFast, ent.axis);
    } else {
        VectorCopy(g_client->autoAngles, cent->lerpAngles);
        AxisCopy(g_client->autoAxis, ent.axis);
    }

    if (item->giType == IT_WEAPON) {
        weaponInfo_t *wi;

        wi = &cg_weapons[item->giTag];
        cent->lerpOrigin[0] -=
            wi->weaponMidpoint[0] * ent.axis[0][0] +
            wi->weaponMidpoint[1] * ent.axis[1][0] +
            wi->weaponMidpoint[2] * ent.axis[2][0];
        cent->lerpOrigin[1] -=
            wi->weaponMidpoint[0] * ent.axis[0][1] +
            wi->weaponMidpoint[1] * ent.axis[1][1] +
            wi->weaponMidpoint[2] * ent.axis[2][1];
        cent->lerpOrigin[2] -=
            wi->weaponMidpoint[0] * ent.axis[0][2] +
            wi->weaponMidpoint[1] * ent.axis[1][2] +
            wi->weaponMidpoint[2] * ent.axis[2][2];

        cent->lerpOrigin[2] += 8;
    }

    ent.hModel = cg_items[es->modelindex].models[0];

    VectorCopy(cent->lerpOrigin, ent.origin);
    VectorCopy(cent->lerpOrigin, ent.oldorigin);

    ent.nonNormalizedAxes = qfalse;

    msec = g_client->time - cent->miscTime;
    if (msec >= 0 && msec < ITEM_SCALEUP_TIME) {
        frac = (float)msec / ITEM_SCALEUP_TIME;
        VectorScale(ent.axis[0], frac, ent.axis[0]);
        VectorScale(ent.axis[1], frac, ent.axis[1]);
        VectorScale(ent.axis[2], frac, ent.axis[2]);
        ent.nonNormalizedAxes = qtrue;
    } else {
        frac = 1.0;
    }

    if ((item->giType == IT_WEAPON) ||
        (item->giType == IT_ARMOR)) {
        ent.renderfx |= RF_MINLIGHT;
    }

    if (item->giType == IT_WEAPON) {
        VectorScale(ent.axis[0], 1.5, ent.axis[0]);
        VectorScale(ent.axis[1], 1.5, ent.axis[1]);
        VectorScale(ent.axis[2], 1.5, ent.axis[2]);
        ent.nonNormalizedAxes = qtrue;
    }

    trap_R_AddRefEntityToScene(&ent);

    if (!cg_simpleItems) {
        vec3_t spinAngles;

        VectorClear(spinAngles);

        if (item->giType == IT_HEALTH || item->giType == IT_POWERUP) {
            if ((ent.hModel = cg_items[es->modelindex].models[1]) != 0) {
                if (item->giType == IT_POWERUP) {
                    ent.origin[2] += 12;
                    spinAngles[1] = (g_client->time & 1023) * 360 / -1024.0f;
                }
                AnglesToAxis(spinAngles, ent.axis);

                if (frac != 1.0) {
                    VectorScale(ent.axis[0], frac, ent.axis[0]);
                    VectorScale(ent.axis[1], frac, ent.axis[1]);
                    VectorScale(ent.axis[2], frac, ent.axis[2]);
                    ent.nonNormalizedAxes = qtrue;
                }
                trap_R_AddRefEntityToScene(&ent);
            }
        }
    }
}

static void CG_Missile(centity_t *cent)
{
    refEntity_t ent;
    entityState_t *s1;
    const weaponInfo_t *weapon;

    s1 = &cent->currentState;
    if (s1->weapon > WP_NUM_WEAPONS) {
        s1->weapon = 0;
    }
    weapon = &cg_weapons[s1->weapon];

    VectorCopy(s1->angles, cent->lerpAngles);

    if (weapon->missileTrailFunc) {
        weapon->missileTrailFunc(cent, weapon);
    }

    if (weapon->missileDlight) {
        trap_R_AddLightToScene(cent->lerpOrigin, weapon->missileDlight,
                    weapon->missileDlightColor[0], weapon->missileDlightColor[1], weapon->missileDlightColor[2]);
    }

    if (weapon->missileSound) {
        trap_S_AddLoopingSound(cent->currentState.number, cent->lerpOrigin, vec3_origin, weapon->missileSound);
    }

    memset(&ent, 0, sizeof(ent));
    VectorCopy(cent->lerpOrigin, ent.origin);
    VectorCopy(cent->lerpOrigin, ent.oldorigin);

    if (cent->currentState.weapon == WP_PLASMAGUN) {
        ent.reType = RT_SPRITE;
        ent.radius = 16;
        ent.rotation = 0;
        ent.customShader = cgs.plasmaBallShader;
        trap_R_AddRefEntityToScene(&ent);
        return;
    }

    ent.skinNum = g_client->clientFrame & 1;
    ent.hModel = weapon->missileModel;
    ent.renderfx = weapon->missileRenderfx | RF_NOSHADOW;

    if (VectorNormalize2(s1->pos.trDelta, ent.axis[0]) == 0) {
        ent.axis[0][2] = 1;
    }

    if (s1->pos.trType != TR_STATIONARY) {
        RotateAroundDirection(ent.axis, g_client->time / 4);
    } else {
        RotateAroundDirection(ent.axis, s1->time);
    }

    CG_AddRefEntityWithPowerups(&ent, s1->powerups, TEAM_FREE);
}

static void CG_Grapple(centity_t *cent)
{
    refEntity_t ent;
    entityState_t *s1;
    const weaponInfo_t *weapon;

    s1 = &cent->currentState;
    if (s1->weapon > WP_NUM_WEAPONS) {
        s1->weapon = 0;
    }
    weapon = &cg_weapons[s1->weapon];

    VectorCopy(s1->angles, cent->lerpAngles);

    CG_GrappleTrail(cent, weapon);

    memset(&ent, 0, sizeof(ent));
    VectorCopy(cent->lerpOrigin, ent.origin);
    VectorCopy(cent->lerpOrigin, ent.oldorigin);

    ent.skinNum = g_client->clientFrame & 1;
    ent.hModel = weapon->missileModel;
    ent.renderfx = weapon->missileRenderfx | RF_NOSHADOW;

    if (VectorNormalize2(s1->pos.trDelta, ent.axis[0]) == 0) {
        ent.axis[0][2] = 1;
    }

    trap_R_AddRefEntityToScene(&ent);
}

static void CG_Mover(centity_t *cent)
{
    refEntity_t ent;
    entityState_t *s1;

    s1 = &cent->currentState;

    memset(&ent, 0, sizeof(ent));
    VectorCopy(cent->lerpOrigin, ent.origin);
    VectorCopy(cent->lerpOrigin, ent.oldorigin);
    AnglesToAxis(cent->lerpAngles, ent.axis);

    ent.renderfx = RF_NOSHADOW;

    ent.skinNum = (g_client->time >> 6) & 1;

    if (s1->solid == SOLID_BMODEL) {
        ent.hModel = cgs.inlineDrawModel[s1->modelindex];
    } else {
        ent.hModel = cgs.gameModels[s1->modelindex];
    }

    trap_R_AddRefEntityToScene(&ent);

    if (s1->modelindex2) {
        ent.skinNum = 0;
        ent.hModel = cgs.gameModels[s1->modelindex2];
        trap_R_AddRefEntityToScene(&ent);
    }
}

void CG_Beam(centity_t *cent)
{
    refEntity_t ent;
    entityState_t *s1;

    s1 = &cent->currentState;

    memset(&ent, 0, sizeof(ent));
    VectorCopy(s1->pos.trBase, ent.origin);
    VectorCopy(s1->origin2, ent.oldorigin);
    AxisClear(ent.axis);
    ent.reType = RT_BEAM;

    ent.renderfx = RF_NOSHADOW;

    trap_R_AddRefEntityToScene(&ent);
}

static void CG_Portal(centity_t *cent)
{
    refEntity_t ent;
    entityState_t *s1;

    s1 = &cent->currentState;

    memset(&ent, 0, sizeof(ent));
    VectorCopy(cent->lerpOrigin, ent.origin);
    VectorCopy(s1->origin2, ent.oldorigin);
    ByteToDir(s1->eventParm, ent.axis[0]);
    PerpendicularVector(ent.axis[1], ent.axis[0]);

    VectorSubtract(vec3_origin, ent.axis[1], ent.axis[1]);

    CrossProduct(ent.axis[0], ent.axis[1], ent.axis[2]);
    ent.reType = RT_PORTALSURFACE;
    ent.frame = s1->frame;
    ent.skinNum = s1->clientNum / 256.0 * 360;

    trap_R_AddRefEntityToScene(&ent);
}

void CG_AdjustPositionForMover(const vec3_t in, int moverNum, int fromTime, int toTime, vec3_t out)
{
    centity_t *cent;
    vec3_t oldOrigin, origin, deltaOrigin;
    vec3_t oldAngles, angles, deltaAngles;

    if (moverNum <= 0 || moverNum >= ENTITYNUM_MAX_NORMAL) {
        VectorCopy(in, out);
        return;
    }

    cent = &cg_entities[moverNum];
    if (cent->currentState.eType != ET_MOVER) {
        VectorCopy(in, out);
        return;
    }

    BG_EvaluateTrajectory(&cent->currentState.pos, fromTime, oldOrigin);
    BG_EvaluateTrajectory(&cent->currentState.apos, fromTime, oldAngles);

    BG_EvaluateTrajectory(&cent->currentState.pos, toTime, origin);
    BG_EvaluateTrajectory(&cent->currentState.apos, toTime, angles);

    VectorSubtract(origin, oldOrigin, deltaOrigin);
    VectorSubtract(angles, oldAngles, deltaAngles);

    VectorAdd(in, deltaOrigin, out);
}

static void CG_InterpolateEntityPosition(centity_t *cent)
{
    vec3_t current, next;
    float f;

    if (g_client->nextSnap == NULL) {
        ErrorDrop("CG_InterpoateEntityPosition: cg->nextSnap == NULL");
    }

    f = g_client->frameInterpolation;

    BG_EvaluateTrajectory(&cent->currentState.pos, g_client->snap->serverTime, current);
    BG_EvaluateTrajectory(&cent->nextState.pos, g_client->nextSnap->serverTime, next);

    cent->lerpOrigin[0] = current[0] + f * (next[0] - current[0]);
    cent->lerpOrigin[1] = current[1] + f * (next[1] - current[1]);
    cent->lerpOrigin[2] = current[2] + f * (next[2] - current[2]);

    BG_EvaluateTrajectory(&cent->currentState.apos, g_client->snap->serverTime, current);
    BG_EvaluateTrajectory(&cent->nextState.apos, g_client->nextSnap->serverTime, next);

    cent->lerpAngles[0] = LerpAngle(current[0], next[0], f);
    cent->lerpAngles[1] = LerpAngle(current[1], next[1], f);
    cent->lerpAngles[2] = LerpAngle(current[2], next[2], f);
}

static void CG_CalcEntityLerpPositions(centity_t *cent)
{
    if (cent->interpolate && cent->currentState.pos.trType == TR_INTERPOLATE) {
        CG_InterpolateEntityPosition(cent);
        return;
    }

    BG_EvaluateTrajectory(&cent->currentState.pos, g_client->time, cent->lerpOrigin);
    BG_EvaluateTrajectory(&cent->currentState.apos, g_client->time, cent->lerpAngles);

    if (cent != &g_client->predictedPlayerEntity) {
        CG_AdjustPositionForMover(cent->lerpOrigin, cent->currentState.groundEntityNum,
                                  g_client->snap->serverTime, g_client->time, cent->lerpOrigin);
    }
}

static void CG_AddCEntity(centity_t *cent)
{
    if (cent->currentState.eType >= ET_EVENTS) {
        return;
    }

    CG_CalcEntityLerpPositions(cent);

    CG_EntityEffects(cent);

    switch (cent->currentState.eType) {
    default:
        ErrorDrop("Bad entity type: %i\n", cent->currentState.eType);
        break;
    case ET_INVISIBLE:
    case ET_PUSH_TRIGGER:
    case ET_TELEPORT_TRIGGER:
        break;
    case ET_GENERAL:
        CG_General(cent);
        break;
    case ET_PLAYER:
        CG_Player(cent);
        break;
    case ET_ITEM:
        CG_Item(cent);
        break;
    case ET_MISSILE:
        CG_Missile(cent);
        break;
    case ET_MOVER:
        CG_Mover(cent);
        break;
    case ET_BEAM:
        CG_Beam(cent);
        break;
    case ET_PORTAL:
        CG_Portal(cent);
        break;
    case ET_SPEAKER:
        CG_Speaker(cent);
        break;
    case ET_GRAPPLE:
        CG_Grapple(cent);
        break;
    }
}

void CG_AddPacketEntities(void)
{
    int num;
    int number;
    playerState_t *ps;

    if (g_client->nextSnap) {
        int delta;

        delta = (g_client->nextSnap->serverTime - g_client->snap->serverTime);
        if (delta == 0) {
            g_client->frameInterpolation = 0;
        } else {
            g_client->frameInterpolation = (float)(g_client->time - g_client->snap->serverTime) / delta;
        }
    } else {
        g_client->frameInterpolation = 0;
    }

    g_client->autoAngles[0] = 0;
    g_client->autoAngles[1] = (g_client->time & 2047) * 360 / 2048.0;
    g_client->autoAngles[2] = 0;

    g_client->autoAnglesFast[0] = 0;
    g_client->autoAnglesFast[1] = (g_client->time & 1023) * 360 / 1024.0f;
    g_client->autoAnglesFast[2] = 0;

    AnglesToAxis(g_client->autoAngles, g_client->autoAxis);
    AnglesToAxis(g_client->autoAnglesFast, g_client->autoAxisFast);

    ps = &g_client->predictedPlayerState;
    BG_PlayerStateToEntityState(ps, &g_client->predictedPlayerEntity.currentState, qfalse);
    CG_AddCEntity(&g_client->predictedPlayerEntity);

    CG_CalcEntityLerpPositions(&cg_entities[g_client->snap->ps.clientNum]);

    for (num = 0; num < g_client->snap->numEntities; num++) {
        number = g_client->snap->entities[num].number;
        if (number == g_client->snap->ps.clientNum) {
            continue;
        }
        CG_AddCEntity(&cg_entities[number]);
    }
}
