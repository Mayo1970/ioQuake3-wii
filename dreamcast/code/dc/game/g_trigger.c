/* g_trigger.c; the DC build loads .adp sounds and has no team checks on triggers. */
#include "g_local.h"

void InitTrigger(gentity_t *self)
{
    if (!VectorCompare(self->s.angles, vec3_origin))
        G_SetMovedir(self->s.angles, self->movedir);

    trap_SetBrushModel(self, self->model);
    self->r.contents = CONTENTS_TRIGGER;
    self->r.svFlags = SVF_NOCLIENT;
}

void multi_wait(gentity_t *ent)
{
    ent->nextthink = 0;
}

void multi_trigger(gentity_t *ent, gentity_t *activator)
{
    ent->activator = activator;
    if (ent->nextthink) {
        return;
    }

    G_UseTargets(ent, ent->activator);

    if (ent->wait > 0) {
        ent->think = multi_wait;
        ent->nextthink = level.time + (ent->wait + ent->random * crandom()) * 1000;
    } else {
        ent->touch = 0;
        ent->nextthink = level.time + FRAMETIME;
        ent->think = G_FreeEntity;
    }
}

void Use_Multi(gentity_t *ent, gentity_t *other, gentity_t *activator)
{
    (void)other;
    multi_trigger(ent, activator);
}

void Touch_Multi(gentity_t *self, gentity_t *other, trace_t *trace)
{
    (void)trace;
    if (!other->client) {
        return;
    }
    multi_trigger(self, other);
}

void SP_trigger_multiple(gentity_t *ent)
{
    G_SpawnFloat("wait", "0.5", &ent->wait);
    G_SpawnFloat("random", "0", &ent->random);

    if (ent->random >= ent->wait && ent->wait >= 0) {
        ent->random = ent->wait - FRAMETIME;
        G_DPrintf("trigger_multiple has random >= wait\n");
    }

    ent->touch = Touch_Multi;
    ent->use = Use_Multi;

    InitTrigger(ent);
    trap_LinkEntity(ent);
}

void trigger_always_think(gentity_t *ent)
{
    G_UseTargets(ent, ent);
    G_FreeEntity(ent);
}

void SP_trigger_always(gentity_t *ent)
{
    ent->nextthink = level.time + 300;
    ent->think = trigger_always_think;
}

void trigger_push_touch(gentity_t *self, gentity_t *other, trace_t *trace)
{
    (void)trace;
    if (!other->client) {
        return;
    }
    if (other->client->ps.pm_type != PM_NORMAL) {
        return;
    }
    if (other->client->ps.powerups[PW_FLIGHT]) {
        return;
    }
    if (other->client && other->client->hook) {
        Weapon_HookFree(other->client->hook);
    }
    if (other->client->ps.velocity[2] < 100) {
        G_AddPredictableEvent(other, EV_JUMP_PAD, 0);
    }
    VectorCopy(self->s.origin2, other->client->ps.velocity);
}

void AimAtTarget(gentity_t *self)
{
    gentity_t *ent;
    vec3_t origin;
    float height, gravity, time, forward;
    float dist;

    VectorAdd(self->r.absmin, self->r.absmax, origin);
    VectorScale(origin, 0.5, origin);

    ent = G_PickTarget(self->target);
    if (!ent) {
        G_FreeEntity(self);
        return;
    }

    height = ent->s.origin[2] - origin[2];
    gravity = g_gravity.value;
    time = sqrt(height / (.5 * gravity));
    if (!time) {
        G_FreeEntity(self);
        return;
    }

    VectorSubtract(ent->s.origin, origin, self->s.origin2);
    self->s.origin2[2] = 0;
    dist = VectorNormalize(self->s.origin2);

    forward = dist / time;
    VectorScale(self->s.origin2, forward, self->s.origin2);

    self->s.origin2[2] = time * gravity;
}

void SP_trigger_push(gentity_t *self)
{
    InitTrigger(self);

    self->r.svFlags &= ~SVF_NOCLIENT;

    G_SoundIndex("sound/world/jumppad.adp");

    self->s.eType = ET_PUSH_TRIGGER;
    self->touch = trigger_push_touch;
    self->think = AimAtTarget;
    self->nextthink = level.time + FRAMETIME;
    trap_LinkEntity(self);
}

void Use_target_push(gentity_t *self, gentity_t *other, gentity_t *activator)
{
    (void)other;
    if (!activator->client) {
        return;
    }

    if (activator->client->ps.pm_type != PM_NORMAL) {
        return;
    }
    if (activator->client->ps.powerups[PW_FLIGHT]) {
        return;
    }

    VectorCopy(self->s.origin2, activator->client->ps.velocity);

    if (activator->fly_sound_debounce_time < level.time) {
        activator->fly_sound_debounce_time = level.time + 1500;
        G_Sound(activator, CHAN_AUTO, self->noise_index);
    }
}

void SP_target_push(gentity_t *self)
{
    if (!self->speed) {
        self->speed = 1000;
    }
    G_SetMovedir(self->s.angles, self->s.origin2);
    VectorScale(self->s.origin2, self->speed, self->s.origin2);

    if (self->spawnflags & 1) {
        self->noise_index = G_SoundIndex("sound/world/jumppad.adp");
    } else {
        self->noise_index = G_SoundIndex("sound/misc/windfly.adp");
    }
    if (self->target) {
        VectorCopy(self->s.origin, self->r.absmin);
        VectorCopy(self->s.origin, self->r.absmax);
        self->think = AimAtTarget;
        self->nextthink = level.time + FRAMETIME;
    }
    self->use = Use_target_push;
}

void trigger_teleporter_touch(gentity_t *self, gentity_t *other, trace_t *trace)
{
    gentity_t *dest;

    (void)trace;
    if (!other->client) {
        return;
    }
    if (other->client->ps.pm_type == PM_DEAD) {
        return;
    }

    dest = G_PickTarget(self->target);
    if (!dest) {
        G_DPrintf("Couldn't find teleporter destination\n");
        return;
    }

    TeleportPlayer(other, dest->s.origin, dest->s.angles);
}

void SP_trigger_teleport(gentity_t *self)
{
    InitTrigger(self);

    self->r.svFlags &= ~SVF_NOCLIENT;

    G_SoundIndex("sound/world/jumppad.adp");

    self->s.eType = ET_TELEPORT_TRIGGER;
    self->touch = trigger_teleporter_touch;

    trap_LinkEntity(self);
}

void hurt_use(gentity_t *self, gentity_t *other, gentity_t *activator)
{
    (void)other;
    (void)activator;
    if (self->r.linked) {
        trap_UnlinkEntity(self);
    } else {
        trap_LinkEntity(self);
    }
}

void hurt_touch(gentity_t *self, gentity_t *other, trace_t *trace)
{
    int dflags;

    (void)trace;
    if (!other->takedamage) {
        return;
    }

    if (self->timestamp > level.time) {
        return;
    }

    if (self->spawnflags & 16) {
        self->timestamp = level.time + 1000;
    } else {
        self->timestamp = level.time + FRAMETIME;
    }

    if (!(self->spawnflags & 4)) {
        G_Sound(other, CHAN_AUTO, self->noise_index);
    }

    if (self->spawnflags & 8)
        dflags = DAMAGE_NO_PROTECTION;
    else
        dflags = 0;
    G_Damage(other, self, self, NULL, NULL, self->damage, dflags, MOD_TRIGGER_HURT);
}

void SP_trigger_hurt(gentity_t *self)
{
    InitTrigger(self);

    self->noise_index = G_SoundIndex("sound/world/electro.adp");
    self->touch = hurt_touch;

    if (!self->damage) {
        self->damage = 5;
    }

    self->r.contents = CONTENTS_TRIGGER;

    if (self->spawnflags & 2) {
        self->use = hurt_use;
    }

    if (!(self->spawnflags & 1)) {
        trap_LinkEntity(self);
    }
}

void func_timer_think(gentity_t *self)
{
    G_UseTargets(self, self->activator);
    self->nextthink = level.time + 1000 * (self->wait + crandom() * self->random);
}

void func_timer_use(gentity_t *self, gentity_t *other, gentity_t *activator)
{
    (void)other;
    self->activator = activator;

    if (self->nextthink) {
        self->nextthink = 0;
        return;
    }

    func_timer_think(self);
}

void SP_func_timer(gentity_t *self)
{
    G_SpawnFloat("random", "1", &self->random);
    G_SpawnFloat("wait", "1", &self->wait);

    self->use = func_timer_use;
    self->think = func_timer_think;

    if (self->random >= self->wait) {
        self->random = self->wait - FRAMETIME;
        G_DPrintf("func_timer at %s has random >= wait\n", vtos(self->s.origin));
    }

    if (self->spawnflags & 1) {
        self->nextthink = level.time + FRAMETIME;
        self->activator = self;
    }

    self->r.svFlags = SVF_NOCLIENT;
}
