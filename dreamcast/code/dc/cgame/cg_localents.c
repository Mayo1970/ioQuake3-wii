#include "cg_local.h"

static localEntity_t viewLocalEntities[MAX_SPLIT][MAX_LOCAL_ENTITIES];
static localEntity_t viewActive[MAX_SPLIT];
static localEntity_t *viewFree[MAX_SPLIT];
#define cg_localEntities viewLocalEntities[dc_view]
#define cg_activeLocalEntities viewActive[dc_view]
#define cg_freeLocalEntities viewFree[dc_view]

void CG_InitLocalEntities(void)
{
    int i;

    memset(cg_localEntities, 0, sizeof(cg_localEntities));
    cg_activeLocalEntities.next = &cg_activeLocalEntities;
    cg_activeLocalEntities.prev = &cg_activeLocalEntities;
    cg_freeLocalEntities = cg_localEntities;
    for (i = 0; i < MAX_LOCAL_ENTITIES - 1; i++) {
        cg_localEntities[i].next = &cg_localEntities[i + 1];
    }
}

void CG_FreeLocalEntity(localEntity_t *le)
{
    if (!le->prev) {
        ErrorDrop("CG_FreeLocalEntity: not active");
    }

    le->prev->next = le->next;
    le->next->prev = le->prev;

    le->next = cg_freeLocalEntities;
    cg_freeLocalEntities = le;
}

localEntity_t *CG_AllocLocalEntity(void)
{
    localEntity_t *le;

    if (!cg_freeLocalEntities) {
        CG_FreeLocalEntity(cg_activeLocalEntities.prev);
    }

    le = cg_freeLocalEntities;
    cg_freeLocalEntities = cg_freeLocalEntities->next;

    memset(le, 0, sizeof(*le));

    le->next = cg_activeLocalEntities.next;
    le->prev = &cg_activeLocalEntities;
    cg_activeLocalEntities.next->prev = le;
    cg_activeLocalEntities.next = le;
    return le;
}

void CG_BloodTrail(localEntity_t *le)
{
    int t;
    int t2;
    int step;
    vec3_t newOrigin;
    localEntity_t *blood;

    step = 150;
    t = step * ((g_client->time - g_client->frametime + step) / step);
    t2 = step * (g_client->time / step);

    for (; t <= t2; t += step) {
        BG_EvaluateTrajectory(&le->pos, t, newOrigin);

        blood = CG_SmokePuff(newOrigin, vec3_origin,
                            20,
                            1, 1, 1, 1,
                            2000,
                            t,
                            0,
                            cgs.bloodTrailShader);
        blood->leType = LE_FALL_SCALE_FADE;
        blood->pos.trDelta[2] = 40;
    }
}

void CG_FragmentBounceMark(localEntity_t *le, trace_t *trace)
{
    int radius;

    if (le->leMarkType == LEMT_BLOOD) {
        radius = 16 + (rand() & 31);
        CG_ImpactMark(cgs.bloodMarkShader, trace->endpos, trace->plane.normal, random() * 360,
                      1, 1, 1, 1, 1, radius, 0);
    }

    le->leMarkType = LEMT_NONE;
}

void CG_FragmentBounceSound(localEntity_t *le, trace_t *trace)
{
    if (le->leBounceSoundType == LEBS_BLOOD) {
        if (rand() & 1) {
            int r = rand() & 3;
            sfxHandle_t s;

            if (r < 2) {
                s = cgs.gibBounce1Sound;
            } else if (r == 2) {
                s = cgs.gibBounce2Sound;
            } else {
                s = cgs.gibBounce3Sound;
            }
            trap_S_StartSound(trace->endpos, ENTITYNUM_WORLD, CHAN_AUTO, s);
        }
    } else if (le->leBounceSoundType == LEBS_BRASS) {
    }

    le->leBounceSoundType = LEBS_NONE;
}

void CG_ReflectVelocity(localEntity_t *le, trace_t *trace)
{
    vec3_t velocity;
    float dot;
    int hitTime;

    hitTime = g_client->time - g_client->frametime + g_client->frametime * trace->fraction;
    BG_EvaluateTrajectoryDelta(&le->pos, hitTime, velocity);
    dot = DotProduct(velocity, trace->plane.normal);
    VectorMA(velocity, -2 * dot, trace->plane.normal, le->pos.trDelta);

    VectorScale(le->pos.trDelta, le->bounceFactor, le->pos.trDelta);

    VectorCopy(trace->endpos, le->pos.trBase);
    le->pos.trTime = g_client->time;

    if (trace->allsolid ||
        (trace->plane.normal[2] > 0 &&
         (le->pos.trDelta[2] < 40 || le->pos.trDelta[2] < -g_client->frametime * le->pos.trDelta[2]))) {
        le->pos.trType = TR_STATIONARY;
    } else {
    }
}

void CG_AddFragment(localEntity_t *le)
{
    vec3_t newOrigin;
    trace_t trace;

    if (le->pos.trType == TR_STATIONARY) {
        int t;
        float oldZ;

        t = le->endTime - g_client->time;
        if (t < SINK_TIME) {
            VectorCopy(le->refEntity.origin, le->refEntity.lightingOrigin);
            le->refEntity.renderfx |= RF_LIGHTING_ORIGIN;
            oldZ = le->refEntity.origin[2];
            le->refEntity.origin[2] -= 16 * (1.0 - (float)t / SINK_TIME);
            trap_R_AddRefEntityToScene(&le->refEntity);
            le->refEntity.origin[2] = oldZ;
        } else {
            trap_R_AddRefEntityToScene(&le->refEntity);
        }
        return;
    }

    BG_EvaluateTrajectory(&le->pos, g_client->time, newOrigin);

    CG_Trace(&trace, le->refEntity.origin, NULL, NULL, newOrigin, -1, CONTENTS_SOLID);
    if (trace.fraction == 1.0) {
        VectorCopy(newOrigin, le->refEntity.origin);

        if (le->leFlags & LEF_TUMBLE) {
            vec3_t angles;

            BG_EvaluateTrajectory(&le->angles, g_client->time, angles);
            AnglesToAxis(angles, le->refEntity.axis);
        }

        trap_R_AddRefEntityToScene(&le->refEntity);

        if (le->leBounceSoundType == LEBS_BLOOD) {
            CG_BloodTrail(le);
        }

        return;
    }

    if (trap_CM_PointContents(trace.endpos, 0) & CONTENTS_NODROP) {
        CG_FreeLocalEntity(le);
        return;
    }

    CG_FragmentBounceMark(le, &trace);
    CG_FragmentBounceSound(le, &trace);
    CG_ReflectVelocity(le, &trace);
    trap_R_AddRefEntityToScene(&le->refEntity);
}

void CG_AddFadeRGB(localEntity_t *le)
{
    refEntity_t *re;
    float c;

    re = &le->refEntity;

    c = (le->endTime - g_client->time) * le->lifeRate;
    c *= 0xff;

    re->shaderRGBA[0] = le->color[0] * c;
    re->shaderRGBA[1] = le->color[1] * c;
    re->shaderRGBA[2] = le->color[2] * c;
    re->shaderRGBA[3] = le->color[3] * c;

    trap_R_AddRefEntityToScene(re);
}

static void CG_AddMoveScaleFade(localEntity_t *le)
{
    refEntity_t *re;
    float c;
    vec3_t delta;
    float len;

    re = &le->refEntity;

    c = (le->endTime - g_client->time) * le->lifeRate;

    re->shaderRGBA[3] = 0xff * c * le->color[3];

    if (!(le->leFlags & LEF_PUFF_DONT_SCALE)) {
        re->radius = le->radius * (1.0 - c) + 8;
    }

    BG_EvaluateTrajectory(&le->pos, g_client->time, re->origin);

    VectorSubtract(re->origin, g_client->refdef.vieworg, delta);
    len = VectorLength(delta);
    if (len < le->radius) {
        CG_FreeLocalEntity(le);
        return;
    }

    trap_R_AddRefEntityToScene(re);
}

static void CG_AddScaleFade(localEntity_t *le)
{
    refEntity_t *re;
    float c;
    vec3_t delta;
    float len;

    re = &le->refEntity;

    c = (le->endTime - g_client->time) * le->lifeRate;

    re->shaderRGBA[3] = 0xff * c * le->color[3];
    re->radius = le->radius * (1.0 - c) + 8;

    VectorSubtract(re->origin, g_client->refdef.vieworg, delta);
    len = VectorLength(delta);
    if (len < le->radius) {
        CG_FreeLocalEntity(le);
        return;
    }

    trap_R_AddRefEntityToScene(re);
}

static void CG_AddFallScaleFade(localEntity_t *le)
{
    refEntity_t *re;
    float c;
    vec3_t delta;
    float len;

    re = &le->refEntity;

    c = (le->endTime - g_client->time) * le->lifeRate;

    re->shaderRGBA[3] = 0xff * c * le->color[3];

    re->origin[2] = le->pos.trBase[2] - (1.0 - c) * le->pos.trDelta[2];

    re->radius = le->radius * (1.0 - c) + 16;

    VectorSubtract(re->origin, g_client->refdef.vieworg, delta);
    len = VectorLength(delta);
    if (len < le->radius) {
        CG_FreeLocalEntity(le);
        return;
    }

    trap_R_AddRefEntityToScene(re);
}

static void CG_AddExplosion(localEntity_t *ex)
{
    refEntity_t *ent;

    ent = &ex->refEntity;

    trap_R_AddRefEntityToScene(ent);

    if (ex->light) {
        float light;

        light = (float)(g_client->time - ex->startTime) / (ex->endTime - ex->startTime);
        if (light < 0.5) {
            light = 1.0;
        } else {
            light = 1.0 - (light - 0.5) * 2;
        }
        light = ex->light * light;
        trap_R_AddLightToScene(ent->origin, light, ex->lightColor[0], ex->lightColor[1], ex->lightColor[2]);
    }
}

static void CG_AddSpriteExplosion(localEntity_t *le)
{
    refEntity_t re;
    float c;

    re = le->refEntity;

    c = (le->endTime - g_client->time) / (float)(le->endTime - le->startTime);
    if (c > 1) {
        c = 1.0;
    }

    re.shaderRGBA[0] = 0xff;
    re.shaderRGBA[1] = 0xff;
    re.shaderRGBA[2] = 0xff;
    re.shaderRGBA[3] = 0xff * c * 0.33;

    re.reType = RT_SPRITE;
    re.radius = 42 * (1.0 - c) + 30;

    trap_R_AddRefEntityToScene(&re);

    if (le->light) {
        float light;

        light = (float)(g_client->time - le->startTime) / (le->endTime - le->startTime);
        if (light < 0.5) {
            light = 1.0;
        } else {
            light = 1.0 - (light - 0.5) * 2;
        }
        light = le->light * light;
        trap_R_AddLightToScene(re.origin, light, le->lightColor[0], le->lightColor[1], le->lightColor[2]);
    }
}

void CG_AddLocalEntities(void)
{
    localEntity_t *le, *next;

    le = cg_activeLocalEntities.prev;
    for (; le != &cg_activeLocalEntities; le = next) {
        next = le->prev;

        if (g_client->time >= le->endTime) {
            CG_FreeLocalEntity(le);
            continue;
        }
        switch (le->leType) {
        default:
            ErrorDrop("Bad leType: %i", le->leType);
            break;

        case LE_MARK:
            break;

        case LE_SPRITE_EXPLOSION:
            CG_AddSpriteExplosion(le);
            break;

        case LE_EXPLOSION:
            CG_AddExplosion(le);
            break;

        case LE_FRAGMENT:
            CG_AddFragment(le);
            break;

        case LE_MOVE_SCALE_FADE:
            CG_AddMoveScaleFade(le);
            break;

        case LE_FADE_RGB:
            CG_AddFadeRGB(le);
            break;

        case LE_FALL_SCALE_FADE:
            CG_AddFallScaleFade(le);
            break;

        case LE_SCALE_FADE:
            CG_AddScaleFade(le);
            break;
        }
    }
}
