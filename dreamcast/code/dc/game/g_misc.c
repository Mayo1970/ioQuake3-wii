/* g_misc.c; the DC portal surface has no swing-camera flag and there is no BFG shooter. */
#include "g_local.h"

void SP_info_camp(gentity_t *self) {
    G_SetOrigin(self, self->s.origin);
}

void SP_info_null(gentity_t *self) {
    G_FreeEntity(self);
}

void SP_info_notnull(gentity_t *self) {
    G_SetOrigin(self, self->s.origin);
}

void SP_light(gentity_t *self) {
    G_FreeEntity(self);
}

void TeleportPlayer(gentity_t *player, vec3_t origin, vec3_t angles) {
    gentity_t *tent;

    if (player->client->sess.sessionTeam != TEAM_SPECTATOR) {
        tent = G_TempEntity(player->client->ps.origin, EV_PLAYER_TELEPORT_OUT);
        tent->s.clientNum = player->s.clientNum;

        tent = G_TempEntity(origin, EV_PLAYER_TELEPORT_IN);
        tent->s.clientNum = player->s.clientNum;
    }

    trap_UnlinkEntity(player);

    VectorCopy(origin, player->client->ps.origin);
    player->client->ps.origin[2] += 1;

    AngleVectors(angles, player->client->ps.velocity, NULL, NULL);
    VectorScale(player->client->ps.velocity, 400, player->client->ps.velocity);
    player->client->ps.pm_time = 160;
    player->client->ps.pm_flags |= PMF_TIME_KNOCKBACK;

    player->client->ps.eFlags ^= EF_TELEPORT_BIT;

    SetClientViewAngle(player, angles);

    if (player->client->sess.sessionTeam != TEAM_SPECTATOR) {
        G_KillBox(player);
    }

    BG_PlayerStateToEntityState(&player->client->ps, &player->s, qtrue);

    VectorCopy(player->client->ps.origin, player->r.currentOrigin);

    if (player->client->sess.sessionTeam != TEAM_SPECTATOR) {
        trap_LinkEntity(player);
    }
}

void SP_misc_teleporter_dest(gentity_t *ent) {
    (void)ent;
}

void SP_misc_model(gentity_t *ent) {
    G_FreeEntity(ent);
}

void locateCamera(gentity_t *ent) {
    vec3_t dir;
    gentity_t *target;
    gentity_t *owner;

    owner = G_PickTarget(ent->target);
    if (!owner) {
        G_DPrintf("Couldn't find target for misc_partal_surface\n");
        G_FreeEntity(ent);
        return;
    }
    ent->r.ownerNum = owner->s.number;

    if (owner->spawnflags & 1) {
        ent->s.frame = 25;
    } else if (owner->spawnflags & 2) {
        ent->s.frame = 75;
    }

    ent->s.clientNum = owner->s.clientNum;

    VectorCopy(owner->s.origin, ent->s.origin2);

    target = G_PickTarget(owner->target);
    if (target) {
        VectorSubtract(target->s.origin, owner->s.origin, dir);
        VectorNormalize(dir);
    } else {
        G_SetMovedir(owner->s.angles, dir);
    }

    ent->s.eventParm = DirToByte(dir);
}

void SP_misc_portal_surface(gentity_t *ent) {
    VectorClear(ent->r.mins);
    VectorClear(ent->r.maxs);
    trap_LinkEntity(ent);

    ent->r.svFlags = SVF_PORTAL;
    ent->s.eType = ET_PORTAL;

    if (!ent->target) {
        VectorCopy(ent->s.origin, ent->s.origin2);
    } else {
        ent->think = locateCamera;
        ent->nextthink = level.time + 100;
    }
}

void SP_misc_portal_camera(gentity_t *ent) {
    float roll;

    VectorClear(ent->r.mins);
    VectorClear(ent->r.maxs);
    trap_LinkEntity(ent);

    G_SpawnFloat("roll", "0", &roll);

    ent->s.clientNum = roll / 360.0 * 256;
}

void Use_Shooter(gentity_t *ent, gentity_t *other, gentity_t *activator) {
    vec3_t dir;
    float deg;
    vec3_t up, right;

    if (ent->enemy) {
        VectorSubtract(ent->enemy->r.currentOrigin, ent->s.origin, dir);
        VectorNormalize(dir);
    } else {
        VectorCopy(ent->movedir, dir);
    }

    PerpendicularVector(up, dir);
    CrossProduct(up, dir, right);

    deg = crandom() * ent->random;
    VectorMA(dir, deg, up, dir);

    deg = crandom() * ent->random;
    VectorMA(dir, deg, right, dir);

    VectorNormalize(dir);

    switch (ent->s.weapon) {
    case WP_GRENADE_LAUNCHER:
        fire_grenade(ent, ent->s.origin, dir);
        break;
    case WP_ROCKET_LAUNCHER:
        fire_rocket(ent, ent->s.origin, dir);
        break;
    case WP_PLASMAGUN:
        fire_plasma(ent, ent->s.origin, dir);
        break;
    }

    G_AddEvent(ent, EV_FIRE_WEAPON, 0);
    (void)other;
    (void)activator;
}

static void InitShooter_Finish(gentity_t *ent) {
    ent->enemy = G_PickTarget(ent->target);
    ent->think = 0;
    ent->nextthink = 0;
}

void InitShooter(gentity_t *ent, int weapon) {
    ent->use = Use_Shooter;
    ent->s.weapon = weapon;

    RegisterItem(BG_FindItemForWeapon(weapon));

    G_SetMovedir(ent->s.angles, ent->movedir);

    if (!ent->random) {
        ent->random = 1.0;
    }
    ent->random = sin(M_PI * ent->random / 180);
    if (ent->target) {
        ent->think = InitShooter_Finish;
        ent->nextthink = level.time + 500;
    }
    trap_LinkEntity(ent);
}

void SP_shooter_rocket(gentity_t *ent) {
    InitShooter(ent, WP_ROCKET_LAUNCHER);
}

void SP_shooter_plasma(gentity_t *ent) {
    InitShooter(ent, WP_PLASMAGUN);
}

void SP_shooter_grenade(gentity_t *ent) {
    InitShooter(ent, WP_GRENADE_LAUNCHER);
}
