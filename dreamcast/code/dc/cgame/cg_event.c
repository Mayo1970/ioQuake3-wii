#include "cg_local.h"

const char *CG_PlaceString(int rank)
{
    static char str[32];
    char *s, *t;

    if (rank & RANK_TIED_FLAG) {
        rank &= ~RANK_TIED_FLAG;
        t = "Tied for ";
    } else {
        t = "";
    }

    if (rank == 1) {
        s = "1st";
    } else if (rank == 2) {
        s = "2nd";
    } else if (rank == 3) {
        s = "3rd";
    } else if (rank == 11) {
        s = "11th";
    } else if (rank == 12) {
        s = "12th";
    } else if (rank == 13) {
        s = "13th";
    } else if (rank % 10 == 1) {
        s = va("%ist", rank);
    } else if (rank % 10 == 2) {
        s = va("%ind", rank);
    } else if (rank % 10 == 3) {
        s = va("%ird", rank);
    } else {
        s = va("%ith", rank);
    }

    Com_sprintf(str, sizeof(str), "%s%s", t, s);
    return str;
}

static void CG_Obituary(entityState_t *ent)
{
    int mod;
    int target, attacker;
    char *message;
    char *message2;
    const char *targetInfo;
    const char *attackerInfo;
    char targetName[32];
    char attackerName[32];
    int gender;
    clientInfo_t *ci;

    target = ent->otherEntityNum;
    attacker = ent->otherEntityNum2;
    mod = ent->eventParm;

    if (target < 0 || target >= MAX_CLIENTS) {
        ErrorDrop("CG_Obituary: target out of range");
    }
    ci = &cgs.clientinfo[target];

    if (attacker < 0 || attacker >= MAX_CLIENTS) {
        attacker = ENTITYNUM_WORLD;
        attackerInfo = NULL;
    } else {
        attackerInfo = fn_8c040c34(CS_PLAYERS + attacker);
    }

    targetInfo = fn_8c040c34(CS_PLAYERS + target);
    if (!targetInfo) {
        return;
    }

    if (target == g_client->snap->ps.clientNum) {
        if (attacker != target && attackerInfo) {
            g_client->killer = attacker + 1;
        } else {
            g_client->killer = 0;
        }
        fn_8c0466a4(g_client);
    }

    fn_8c0af84c(Info_ValueForKey(targetInfo, "n"), sizeof(targetName), 11, targetName);

    switch (mod) {
    case MOD_SUICIDE:
        message = "suicides";
        break;
    case MOD_FALLING:
        message = "cratered";
        break;
    case MOD_CRUSH:
        message = "was squished";
        break;
    case MOD_WATER:
        message = "sank like a rock";
        break;
    case MOD_SLIME:
        message = "melted";
        break;
    case MOD_LAVA:
        message = "does a back flip into the lava";
        break;
    case MOD_TARGET_LASER:
        message = "saw the light";
        break;
    case MOD_TRIGGER_HURT:
        message = "was in the wrong place";
        break;
    default:
        message = NULL;
        break;
    }

    if (attacker == target) {
        gender = ci->gender;
        switch (mod) {
        case MOD_GRENADE_SPLASH:
            if (gender == GENDER_FEMALE)
                message = "tripped on her own grenade";
            else if (gender == GENDER_NEUTER)
                message = "tripped on its own grenade";
            else
                message = "tripped on his own grenade";
            break;
        case MOD_ROCKET_SPLASH:
            if (gender == GENDER_FEMALE)
                message = "blew herself up";
            else if (gender == GENDER_NEUTER)
                message = "blew itself up";
            else
                message = "blew himself up";
            break;
        case MOD_PLASMA_SPLASH:
            if (gender == GENDER_FEMALE)
                message = "melted herself";
            else if (gender == GENDER_NEUTER)
                message = "melted itself";
            else
                message = "melted himself";
            break;
        case MOD_BFG_SPLASH:
            message = "should have used a smaller gun";
            break;
        default:
            if (gender == GENDER_FEMALE)
                message = "killed herself";
            else if (gender == GENDER_NEUTER)
                message = "killed itself";
            else
                message = "killed himself";
            break;
        }
    }

    if (message) {
        CG_Print(va("%s^7 %s.\n", targetName, message));
        return;
    }

    if (attacker == g_client->snap->ps.clientNum) {
        char *s;

        if (cgs.gametype < GT_TEAM) {
            s = va("You fragged %s\n^7%s place with %i", targetName,
                   CG_PlaceString(g_client->snap->ps.persistant[PERS_RANK] + 1),
                   g_client->snap->ps.persistant[PERS_SCORE]);
        } else {
            s = va("You fragged %s", targetName);
        }
        fn_8c038ae4(s);
    }

    if (!attackerInfo) {
        attacker = ENTITYNUM_WORLD;
        strcpy(attackerName, "NONAME");
    } else {
        fn_8c0af84c(Info_ValueForKey(attackerInfo, "n"), sizeof(attackerName), 11, attackerName);
    }

    message2 = "";

    if (attacker != ENTITYNUM_WORLD) {
        switch (mod) {
        case MOD_GRAPPLE:
            message = "was caught by";
            break;
        case MOD_GAUNTLET:
            message = "was pummeled by";
            break;
        case MOD_MACHINEGUN:
            message = "was machinegunned by";
            break;
        case MOD_SHOTGUN:
            message = "was gunned down by";
            break;
        case MOD_GRENADE:
            message = "ate";
            message2 = "'s grenade";
            break;
        case MOD_GRENADE_SPLASH:
            message = "was shredded by";
            message2 = "'s shrapnel";
            break;
        case MOD_ROCKET:
            message = "ate";
            message2 = "'s rocket";
            break;
        case MOD_ROCKET_SPLASH:
            message = "almost dodged";
            message2 = "'s rocket";
            break;
        case MOD_PLASMA:
            message = "was melted by";
            message2 = "'s plasmagun";
            break;
        case MOD_PLASMA_SPLASH:
            message = "was melted by";
            message2 = "'s plasmagun";
            break;
        case MOD_RAILGUN:
            message = "was railed by";
            break;
        case MOD_LIGHTNING:
            message = "was electrocuted by";
            break;
        case MOD_BFG:
        case MOD_BFG_SPLASH:
            message = "was blasted by";
            message2 = "'s BFG";
            break;
        case MOD_TELEFRAG:
            message = "tried to invade";
            message2 = "'s personal space";
            break;
        default:
            message = "was killed by";
            break;
        }

        if (message) {
            CG_Print(va("%s^7 %s %s^7%s.\n", targetName, message, attackerName, message2));
            return;
        }
    }

    CG_Print(va("%s^7 died.\n", targetName));
}

static void CG_UseItem(centity_t *cent)
{
    int itemNum;
    gitem_t *item;
    entityState_t *es;

    es = &cent->currentState;

    itemNum = es->event - EV_USE_ITEM0;
    if (itemNum < 0 || itemNum > HI_NUM_HOLDABLE) {
        itemNum = 0;
    }

    if (es->number == g_client->snap->ps.clientNum) {
        if (!itemNum) {
            fn_8c038ae4("No item to use");
        } else {
            item = BG_FindItemForHoldable(itemNum);
            fn_8c038ae4(va("Use %s", item->pickup_name));
        }
    }

    switch (itemNum) {
    default:
    case HI_NONE:
        trap_S_StartSound(NULL, es->number, CHAN_BODY, cgs.useNothingSound);
        break;

    case HI_TELEPORTER:
        break;

    case HI_MEDKIT:
        trap_S_StartSound(NULL, es->number, CHAN_BODY, cgs.medkitSound);
        break;
    }
}

static void CG_ItemPickup(int itemNum)
{
    g_client->itemPickup = itemNum;
    g_client->itemPickupTime = g_client->time + 3000;
    g_client->itemPickupBlendTime = g_client->time;
    if (bg_itemlist[itemNum].giType == IT_WEAPON) {
        if (g_client->autoswitch->integer && bg_itemlist[itemNum].giTag != WP_MACHINEGUN) {
            g_client->weaponSelectTime = g_client->time + 1000;
            g_client->weaponSelect = bg_itemlist[itemNum].giTag;
        }
    }
    fn_8c043764(g_client->snap->ps.clientNum, 9);
}

void CG_PainEvent(centity_t *cent, int health)
{
    int snd;

    if (g_client->time - cent->pe.painTime < 500) {
        return;
    }

    if (health < 25) {
        snd = SND_PAIN25;
    } else if (health < 50) {
        snd = SND_PAIN50;
    } else if (health < 75) {
        snd = SND_PAIN75;
    } else {
        snd = SND_PAIN100;
    }
    trap_S_StartSound(NULL, cent->currentState.number, CHAN_VOICE,
                CG_CustomSound(cent->currentState.number, snd));

    cent->pe.painTime = g_client->time;
    cent->pe.painDirection ^= 1;
}

void CG_EntityEvent(centity_t *cent, vec3_t position)
{
    entityState_t *es;
    int event;
    vec3_t dir;
    const char *s;
    int clientNum;
    clientInfo_t *ci;

    es = &cent->currentState;
    event = es->event & ~EV_EVENT_BITS;

    if (cg_debugEvents->integer) {
        Com_DPrintf("ent:%3i  event:%3i ", es->number, event);
    }

    if (!event) {
        DEBUGNAME("ZEROEVENT");
        return;
    }

    clientNum = es->clientNum;
    if (clientNum < 0 || clientNum >= MAX_CLIENTS) {
        clientNum = 0;
    }
    ci = &cgs.clientinfo[clientNum];

    switch (event) {
    case EV_FOOTSTEP:
        DEBUGNAME("EV_FOOTSTEP");
        if (cg_flag5c) {
            trap_S_StartSound(NULL, es->number, CHAN_BODY,
                        cgs.footsteps[ci->footsteps][rand() & 1]);
        }
        break;
    case EV_FOOTSTEP_METAL:
        DEBUGNAME("EV_FOOTSTEP_METAL");
        if (cg_flag5c) {
            trap_S_StartSound(NULL, es->number, CHAN_BODY,
                        cgs.footsteps[FOOTSTEP_METAL][rand() & 1]);
        }
        break;
    case EV_FOOTSPLASH:
        DEBUGNAME("EV_FOOTSPLASH");
        if (cg_flag5c) {
            trap_S_StartSound(NULL, es->number, CHAN_BODY,
                        cgs.footsteps[FOOTSTEP_SPLASH][rand() & 1]);
        }
        break;
    case EV_FOOTWADE:
        DEBUGNAME("EV_FOOTWADE");
        if (cg_flag5c) {
            trap_S_StartSound(NULL, es->number, CHAN_BODY,
                        cgs.footsteps[FOOTSTEP_SPLASH][rand() & 1]);
        }
        break;
    case EV_SWIM:
        DEBUGNAME("EV_SWIM");
        if (cg_flag5c) {
            trap_S_StartSound(NULL, es->number, CHAN_BODY,
                        cgs.footsteps[FOOTSTEP_SPLASH][rand() & 1]);
        }
        break;

    case EV_FALL_SHORT:
        DEBUGNAME("EV_FALL_SHORT");
        trap_S_StartSound(NULL, es->number, CHAN_AUTO, cgs.landSound);
        if (clientNum == g_client->predictedPlayerState.clientNum) {
            g_client->landChange = -8;
            g_client->landTime = g_client->time;
        }
        break;
    case EV_FALL_MEDIUM:
        DEBUGNAME("EV_FALL_MEDIUM");
        if (clientNum == g_client->predictedPlayerState.clientNum) {
            g_client->landChange = -16;
            g_client->landTime = g_client->time;
        }
        break;
    case EV_FALL_FAR:
        DEBUGNAME("EV_FALL_FAR");
        trap_S_StartSound(NULL, es->number, CHAN_AUTO, CG_CustomSound(es->number, SND_FALL1));
        cent->pe.painTime = g_client->time;
        if (clientNum == g_client->predictedPlayerState.clientNum) {
            g_client->landChange = -24;
            g_client->landTime = g_client->time;
        }
        break;

    case EV_STEP_4:
    case EV_STEP_8:
    case EV_STEP_12:
    case EV_STEP_16:
        DEBUGNAME("EV_STEP");
    {
        float oldStep;
        int delta;
        int step;

        if (clientNum != g_client->predictedPlayerState.clientNum) {
            break;
        }
        if (dc_cl.demoPlayback || (g_client->snap->ps.pm_flags & PMF_FOLLOW) ||
            cg_nopredict->integer || cg_synchronousClients->integer) {
            break;
        }
        delta = g_client->time - g_client->stepTime;
        if (delta < STEP_TIME) {
            oldStep = g_client->stepChange * (STEP_TIME - delta) / STEP_TIME;
        } else {
            oldStep = 0;
        }

        step = 4 * (event - EV_STEP_4 + 1);
        g_client->stepChange = oldStep + step;
        if (g_client->stepChange > MAX_STEP_CHANGE) {
            g_client->stepChange = MAX_STEP_CHANGE;
        }
        g_client->stepTime = g_client->time;
        break;
    }

    case EV_JUMP_PAD:
        DEBUGNAME("EV_JUMP_PAD");
        trap_S_StartSound(cent->lerpOrigin, -1, CHAN_VOICE, cgs.jumpPadSound);
        trap_S_StartSound(NULL, es->number, CHAN_VOICE, CG_CustomSound(es->number, SND_JUMP1));
        break;

    case EV_JUMP:
        DEBUGNAME("EV_JUMP");
        trap_S_StartSound(NULL, es->number, CHAN_VOICE, CG_CustomSound(es->number, SND_JUMP1));
        break;
    case EV_TAUNT:
        DEBUGNAME("EV_TAUNT");
        trap_S_StartSound(NULL, es->number, CHAN_VOICE, CG_CustomSound(es->number, SND_TAUNT));
        break;
    case EV_WATER_TOUCH:
        DEBUGNAME("EV_WATER_TOUCH");
        trap_S_StartSound(NULL, es->number, CHAN_AUTO, cgs.watrInSound);
        break;
    case EV_WATER_LEAVE:
        DEBUGNAME("EV_WATER_LEAVE");
        trap_S_StartSound(NULL, es->number, CHAN_AUTO, cgs.watrOutSound);
        break;
    case EV_WATER_UNDER:
        DEBUGNAME("EV_WATER_UNDER");
        trap_S_StartSound(NULL, es->number, CHAN_AUTO, cgs.watrUnSound);
        break;
    case EV_WATER_CLEAR:
        DEBUGNAME("EV_WATER_CLEAR");
        trap_S_StartSound(NULL, es->number, CHAN_AUTO, CG_CustomSound(es->number, SND_GASP));
        break;

    case EV_ITEM_PICKUP:
        DEBUGNAME("EV_ITEM_PICKUP");
        {
            gitem_t *item;
            int index;

            index = es->eventParm;

            if (index < 1 || index >= bg_numItems) {
                break;
            }
            item = &bg_itemlist[index];

            if (item->giType == IT_POWERUP || item->giType == IT_TEAM) {
                trap_S_StartSound(NULL, es->number, CHAN_AUTO, DC_RegisterSound("sound/items/n_health.adp"));
            } else {
                trap_S_StartSound(NULL, es->number, CHAN_AUTO, DC_RegisterSound(item->pickup_sound));
            }

            if (es->number == g_client->snap->ps.clientNum) {
                CG_ItemPickup(index);
            }
        }
        break;

    case EV_GLOBAL_ITEM_PICKUP:
        DEBUGNAME("EV_GLOBAL_ITEM_PICKUP");
        {
            gitem_t *item;
            int index;

            index = es->eventParm;

            if (index < 1 || index >= bg_numItems) {
                break;
            }
            item = &bg_itemlist[index];
            trap_S_StartSound(NULL, g_client->snap->ps.clientNum, CHAN_AUTO, DC_RegisterSound(item->pickup_sound));

            if (es->number == g_client->snap->ps.clientNum) {
                CG_ItemPickup(index);
            }
        }
        break;

    case EV_NOAMMO:
        DEBUGNAME("EV_NOAMMO");
        trap_S_StartSound(NULL, es->number, CHAN_AUTO, cgs.noAmmoSound);
        if (es->number == g_client->snap->ps.clientNum) {
            CG_OutOfAmmoChange();
        }
        break;
    case EV_CHANGE_WEAPON:
        DEBUGNAME("EV_CHANGE_WEAPON");
        trap_S_StartSound(NULL, es->number, CHAN_AUTO, cgs.selectSound);
        break;
    case EV_FIRE_WEAPON:
        DEBUGNAME("EV_FIRE_WEAPON");
        CG_FireWeapon(cent);
        break;

    case EV_USE_ITEM0:
        DEBUGNAME("EV_USE_ITEM0");
        CG_UseItem(cent);
        break;
    case EV_USE_ITEM1:
        DEBUGNAME("EV_USE_ITEM1");
        CG_UseItem(cent);
        break;
    case EV_USE_ITEM2:
        DEBUGNAME("EV_USE_ITEM2");
        CG_UseItem(cent);
        break;
    case EV_USE_ITEM3:
        DEBUGNAME("EV_USE_ITEM3");
        CG_UseItem(cent);
        break;
    case EV_USE_ITEM4:
        DEBUGNAME("EV_USE_ITEM4");
        CG_UseItem(cent);
        break;
    case EV_USE_ITEM5:
        DEBUGNAME("EV_USE_ITEM5");
        CG_UseItem(cent);
        break;
    case EV_USE_ITEM6:
        DEBUGNAME("EV_USE_ITEM6");
        CG_UseItem(cent);
        break;
    case EV_USE_ITEM7:
        DEBUGNAME("EV_USE_ITEM7");
        CG_UseItem(cent);
        break;
    case EV_USE_ITEM8:
        DEBUGNAME("EV_USE_ITEM8");
        CG_UseItem(cent);
        break;
    case EV_USE_ITEM9:
        DEBUGNAME("EV_USE_ITEM9");
        CG_UseItem(cent);
        break;
    case EV_USE_ITEM10:
        DEBUGNAME("EV_USE_ITEM10");
        CG_UseItem(cent);
        break;
    case EV_USE_ITEM11:
        DEBUGNAME("EV_USE_ITEM11");
        CG_UseItem(cent);
        break;
    case EV_USE_ITEM12:
        DEBUGNAME("EV_USE_ITEM12");
        CG_UseItem(cent);
        break;
    case EV_USE_ITEM13:
        DEBUGNAME("EV_USE_ITEM13");
        CG_UseItem(cent);
        break;
    case EV_USE_ITEM14:
        DEBUGNAME("EV_USE_ITEM14");
        CG_UseItem(cent);
        break;

    case EV_PLAYER_TELEPORT_IN:
        DEBUGNAME("EV_PLAYER_TELEPORT_IN");
        if (dc_cl.numLocalClients == 1) {
            if (clientNum == g_client->snap->ps.clientNum) {
                fn_8c0466e4(g_client);
            }
        } else {
            cg_t *lcg = cgs.localCg[clientNum];

            if (lcg) {
                fn_8c0466e4(lcg);
            }
        }
        trap_S_StartSound(NULL, es->number, CHAN_AUTO, cgs.teleInSound);
        CG_SpawnEffect(position);
        break;

    case EV_PLAYER_TELEPORT_OUT:
        DEBUGNAME("EV_PLAYER_TELEPORT_OUT");
        trap_S_StartSound(NULL, es->number, CHAN_AUTO, cgs.teleOutSound);
        CG_SpawnEffect(position);
        break;

    case EV_ITEM_POP:
        DEBUGNAME("EV_ITEM_POP");
        trap_S_StartSound(NULL, es->number, CHAN_AUTO, cgs.respawnSound);
        break;
    case EV_ITEM_RESPAWN:
        DEBUGNAME("EV_ITEM_RESPAWN");
        cent->miscTime = g_client->time;
        trap_S_StartSound(NULL, es->number, CHAN_AUTO, cgs.respawnSound);
        break;

    case EV_GRENADE_BOUNCE:
        DEBUGNAME("EV_GRENADE_BOUNCE");
        if (rand() & 1) {
            trap_S_StartSound(NULL, es->number, CHAN_AUTO, DC_RegisterSound("sound/weapons/grenade/hgrenb1a.adp"));
        } else {
            trap_S_StartSound(NULL, es->number, CHAN_AUTO, DC_RegisterSound("sound/weapons/grenade/hgrenb2a.adp"));
        }
        break;

    case EV_MISSILE_HIT:
        DEBUGNAME("EV_MISSILE_HIT");
        ByteToDir(es->eventParm, dir);
        CG_MissileHitPlayer(es->weapon, position, dir, es->otherEntityNum);
        break;

    case EV_MISSILE_MISS:
        DEBUGNAME("EV_MISSILE_MISS");
        ByteToDir(es->eventParm, dir);
        CG_MissileHitWall(es->weapon, 0, position, dir);
        break;

    case EV_RAILTRAIL:
        DEBUGNAME("EV_RAILTRAIL");
        cent->currentState.weapon = WP_RAILGUN;
        if (es->eventParm != 255) {
            ByteToDir(es->eventParm, dir);
            CG_MissileHitWall(es->weapon, es->clientNum, position, dir);
        }
        CG_RailTrail(ci, es->origin2, es->pos.trBase);
        break;

    case EV_BULLET_HIT_WALL:
        DEBUGNAME("EV_BULLET_HIT_WALL");
        ByteToDir(es->eventParm, dir);
        CG_Bullet(es->pos.trBase, es->otherEntityNum, dir, 0, ENTITYNUM_WORLD);
        break;

    case EV_BULLET_HIT_FLESH:
        DEBUGNAME("EV_BULLET_HIT_FLESH");
        CG_Bullet(es->pos.trBase, es->otherEntityNum, dir, 1, es->eventParm);
        break;

    case EV_SHOTGUN:
        DEBUGNAME("EV_SHOTGUN");
        CG_ShotgunFire(es);
        break;

    case EV_GENERAL_SOUND:
        DEBUGNAME("EV_GENERAL_SOUND");
        if (cgs.gameSounds[es->eventParm]) {
            trap_S_StartSound(NULL, es->number, CHAN_VOICE, cgs.gameSounds[es->eventParm]);
        } else {
            s = fn_8c040c34(CS_SOUNDS + es->eventParm);
            trap_S_StartSound(NULL, es->number, CHAN_VOICE, CG_CustomSoundName(es->number, s));
        }
        break;

    case EV_GLOBAL_SOUND:
        DEBUGNAME("EV_GLOBAL_SOUND");
        if (cgs.gameSounds[es->eventParm]) {
            trap_S_StartSound(NULL, g_client->snap->ps.clientNum, CHAN_AUTO, cgs.gameSounds[es->eventParm]);
        } else {
            s = fn_8c040c34(CS_SOUNDS + es->eventParm);
            trap_S_StartSound(NULL, g_client->snap->ps.clientNum, CHAN_AUTO, CG_CustomSoundName(es->number, s));
        }
        break;

    case EV_PAIN:
        DEBUGNAME("EV_PAIN");
        if (cent->currentState.number != g_client->snap->ps.clientNum) {
            CG_PainEvent(cent, es->eventParm);
        }
        break;

    case EV_DEATH1:
    case EV_DEATH2:
    case EV_DEATH3:
        DEBUGNAME("EV_DEATHx");
        trap_S_StartSound(NULL, es->number, CHAN_VOICE, CG_CustomSound(es->number, event - EV_DEATH1));
        break;

    case EV_OBITUARY:
        DEBUGNAME("EV_OBITUARY");
        CG_Obituary(es);
        break;

    case EV_POWERUP_QUAD:
        DEBUGNAME("EV_POWERUP_QUAD");
        if (es->number == g_client->snap->ps.clientNum) {
            g_client->powerupActive = PW_QUAD;
            g_client->powerupTime = g_client->time;
        }
        trap_S_StartSound(NULL, es->number, CHAN_ITEM, cgs.quadSound);
        break;
    case EV_POWERUP_BATTLESUIT:
        DEBUGNAME("EV_POWERUP_BATTLESUIT");
        if (es->number == g_client->snap->ps.clientNum) {
            g_client->powerupActive = PW_BATTLESUIT;
            g_client->powerupTime = g_client->time;
        }
        trap_S_StartSound(NULL, es->number, CHAN_ITEM, DC_RegisterSound("sound/items/protect3.adp"));
        break;
    case EV_POWERUP_REGEN:
        DEBUGNAME("EV_POWERUP_REGEN");
        if (es->number == g_client->snap->ps.clientNum) {
            g_client->powerupActive = PW_REGEN;
            g_client->powerupTime = g_client->time;
        }
        trap_S_StartSound(NULL, es->number, CHAN_ITEM, DC_RegisterSound("sound/items/regen.adp"));
        break;

    case EV_GIB_PLAYER:
        DEBUGNAME("EV_GIB_PLAYER");
        trap_S_StartSound(NULL, es->number, CHAN_BODY, cgs.gibSound);
        CG_GibPlayer(cent->lerpOrigin);
        break;

    case EV_DEBUG_LINE:
        DEBUGNAME("EV_DEBUG_LINE");
        CG_Beam(cent);
        break;

    default:
        DEBUGNAME("UNKNOWN");
        ErrorDrop("Unknown event: %i", event);
        break;
    }
}

void CG_CheckEvents(centity_t *cent)
{
    if (cent->currentState.eType > ET_EVENTS) {
        if (cent->previousEvent) {
            return;
        }
        cent->previousEvent = 1;

        cent->currentState.event = cent->currentState.eType - ET_EVENTS;
    } else {
        if (cent->currentState.event == cent->previousEvent) {
            return;
        }
        cent->previousEvent = cent->currentState.event;
        if ((cent->currentState.event & ~EV_EVENT_BITS) == 0) {
            return;
        }
    }

    BG_EvaluateTrajectory(&cent->currentState.pos, g_client->snap->serverTime, cent->lerpOrigin);
    CG_SetEntitySoundPosition(cent);

    CG_EntityEvent(cent, cent->lerpOrigin);
}
