#include "cg_local.h"

int fn_8c03fb5a(void)
{
    if (!g_client->crosshairClientTime)
        return -1;
    return g_client->crosshairClientNum;
}

int fn_8c03fb72(void)
{
    if (!g_client->attackerTime)
        return -1;
    return g_client->snap->ps.persistant[PERS_ATTACKER];
}

void ErrorDrop(const char *fmt, ...)
{
    va_list args;
    char text[128];

    va_start(args, fmt);
    Q_vsnprintf(text, sizeof(text), fmt, args);
    va_end(args);
    Com_Error(ERR_DROP, "%s", text);
}

char *GetArg(int n)
{
    static char buffer[1024];

    trap_Argv(n, buffer, sizeof(buffer));
    return buffer;
}


void fn_8c03fc14(void)
{
    trap_CM_LoadMap(cgs.mapname);
    DC_LoadingStep();
    trap_R_ClearScene();
    trap_R_LoadWorldMap(cgs.mapname);
    DC_LoadingStep();
}

void CG_RegisterItemSounds(int itemNum)
{
    gitem_t *item;
    char data[MAX_QPATH];
    char *s, *start;
    int len;

    item = &bg_itemlist[itemNum];

    DC_RegisterSound(item->pickup_sound);

    s = item->sounds;
    if (!s || !s[0])
        return;

    while (*s) {
        start = s;
        while (*s && *s != ' ') {
            s++;
        }

        len = s - start;
        if (len >= MAX_QPATH || len < 5) {
            ErrorDrop("PrecacheItem: %s has bad precache string", item->classname);
            return;
        }
        memcpy(data, start, len);
        data[len] = 0;
        if (*s) {
            s++;
        }

        if (!Q_stricmp(data + len - 3, "adp")) {
            DC_RegisterSound(data);
        }
    }

    if (item->giType == IT_POWERUP) {
        switch (item->giTag) {
        case PW_FLIGHT:
            cgs.flightSound = DC_RegisterSound("sound/items/flight.adp");
            break;
        case PW_QUAD:
            cgs.quadSound = DC_RegisterSound("sound/items/damage3.adp");
            break;
        }
    } else if (item->giType == IT_HOLDABLE && item->giTag == HI_MEDKIT) {
        cgs.medkitSound = DC_RegisterSound("sound/items/use_medkit.adp");
    }
}

void CG_RegisterItemVisuals(int itemNum)
{
    itemInfo_t *itemInfo;
    gitem_t *item;

    if (!cgs.loading) {
        return;
    }

    itemInfo = &cg_items[itemNum];
    if (itemInfo->registered) {
        return;
    }

    item = &bg_itemlist[itemNum];

    itemInfo->models[0] = DC_RegisterModel(item->world_model[0], 2);

    itemInfo->icon = trap_R_RegisterShader(item->icon);

    if (item->giType == IT_WEAPON) {
        CG_RegisterWeapon(item->giTag);
    }

    if (item->giType == IT_POWERUP || item->giType == IT_HEALTH ||
        item->giType == IT_ARMOR || item->giType == IT_HOLDABLE) {
        if (item->world_model[1]) {
            itemInfo->models[1] = DC_RegisterModel(item->world_model[1], 1);
        }
    }

    if (item->giType == IT_POWERUP) {
        switch (item->giTag) {
        case PW_QUAD:
            cgs.quadShader = trap_R_RegisterShader("powerups/quad");
            cgs.quadWeaponShader = trap_R_RegisterShader("powerups/quadWeapon");
            break;
        case PW_BATTLESUIT:
            cgs.battleSuitShader = trap_R_RegisterShader("powerups/battleSuit");
            cgs.battleWeaponShader = trap_R_RegisterShader("powerups/battleWeapon");
            break;
        case PW_INVIS:
            cgs.invisShader = trap_R_RegisterShader("powerups/invisibility");
            break;
        case PW_REGEN:
            cgs.regenShader = trap_R_RegisterShader("powerups/regen");
            break;
        case PW_HASTE:
            cgs.hastePuffShader = trap_R_RegisterShader("hasteSmokePuff");
            break;
        }
    }

    itemInfo->registered = qtrue;
}

void CG_RegisterSounds(void)
{
    int i;
    char name[MAX_QPATH];
    DC_LoadingStep();

    if (cgs.timelimit) {
        cgs.oneMinuteSound = DC_RegisterSound("sound/feedback/1_minute.adp");
        cgs.fiveMinuteSound = DC_RegisterSound("sound/feedback/5_minute.adp");
        cgs.suddenDeathSound = DC_RegisterSound("sound/feedback/sudden_death.adp");
    }

    if (cgs.fraglimit) {
        cgs.oneFragSound = DC_RegisterSound("sound/feedback/1_frag.adp");
        cgs.twoFragSound = DC_RegisterSound("sound/feedback/2_frags.adp");
        cgs.threeFragSound = DC_RegisterSound("sound/feedback/3_frags.adp");
    }

    if (cgs.gametype == GT_SINGLE_PLAYER) {
        cgs.youWinSound = DC_RegisterSound("sound/player/announce/youwin.adp");
        cgs.accuracySound = DC_RegisterSound("sound/feedback/accuracy.adp");
        cgs.impressiveSound2 = DC_RegisterSound("sound/feedback/impressive_a.adp");
        cgs.excellentSound2 = DC_RegisterSound("sound/feedback/excellent_a.adp");
        cgs.gauntletSound = DC_RegisterSound("sound/feedback/gauntlet.adp");
        cgs.fragsSound = DC_RegisterSound("sound/feedback/frags.adp");
        cgs.perfectSound = DC_RegisterSound("sound/feedback/perfect.adp");
    } else if (cgs.gametype == GT_TOURNAMENT) {
        cgs.count3Sound = DC_RegisterSound("sound/feedback/three.adp");
        cgs.count2Sound = DC_RegisterSound("sound/feedback/two.adp");
        cgs.count1Sound = DC_RegisterSound("sound/feedback/one.adp");
        cgs.countFightSound = DC_RegisterSound("sound/feedback/fight.adp");
        cgs.countPrepareSound = DC_RegisterSound("sound/feedback/prepare.adp");
    } else if (cgs.gametype >= GT_TEAM) {
        cgs.redLeadsSound = DC_RegisterSound("sound/feedback/redleads.adp");
        cgs.blueLeadsSound = DC_RegisterSound("sound/feedback/blueleads.adp");
        cgs.teamsTiedSound = DC_RegisterSound("sound/feedback/teamstied.adp");
        cgs.hitTeamSound = DC_RegisterSound("sound/feedback/hit_teammate.adp");
    }

    cgs.tracerSound = DC_RegisterSound("sound/weapons/machinegun/buletby1.adp");
    cgs.selectSound = DC_RegisterSound("sound/weapons/change.adp");
    cgs.wearOffSound = DC_RegisterSound("sound/items/wearoff.adp");
    cgs.useNothingSound = DC_RegisterSound("sound/items/use_nothing.adp");
    cgs.gibSound = DC_RegisterSound("sound/player/gibsplt1.adp");
    cgs.gibBounce1Sound = DC_RegisterSound("sound/player/gibimp1.adp");
    cgs.gibBounce2Sound = DC_RegisterSound("sound/player/gibimp2.adp");
    cgs.gibBounce3Sound = DC_RegisterSound("sound/player/gibimp3.adp");

    cgs.teleInSound = DC_RegisterSound("sound/world/telein.adp");
    cgs.teleOutSound = DC_RegisterSound("sound/world/teleout.adp");
    cgs.respawnSound = DC_RegisterSound("sound/items/respawn1.adp");

    cgs.noAmmoSound = DC_RegisterSound("sound/weapons/noammo.adp");

    cgs.talkSound = DC_RegisterSound("sound/player/talk.adp");
    cgs.landSound = DC_RegisterSound("sound/player/land1.adp");

    cgs.hitSound = DC_RegisterSound("sound/feedback/hit.adp");

    cgs.impressiveSound = DC_RegisterSound("sound/feedback/impressive_a.adp");
    cgs.excellentSound = DC_RegisterSound("sound/feedback/excellent_a.adp");
    cgs.deniedSound = DC_RegisterSound("sound/feedback/denied.adp");
    cgs.humiliationSound = DC_RegisterSound("sound/feedback/humiliation.adp");

    cgs.takenLeadSound = DC_RegisterSound("sound/feedback/takenlead.adp");
    cgs.tiedLeadSound = DC_RegisterSound("sound/feedback/tiedlead.adp");
    cgs.lostLeadSound = DC_RegisterSound("sound/feedback/lostlead.adp");

    cgs.watrInSound = DC_RegisterSound("sound/player/watr_in.adp");
    cgs.watrOutSound = DC_RegisterSound("sound/player/watr_out.adp");
    cgs.watrUnSound = DC_RegisterSound("sound/player/watr_un.adp");

    cgs.jumpPadSound = DC_RegisterSound("sound/world/jumppad.adp");

    for (i = 0; i < 2; i++) {
        Com_sprintf(name, sizeof(name), "sound/player/footsteps/step%i.adp", i + 1);
        cgs.footsteps[FOOTSTEP_NORMAL][i] = DC_RegisterSound(name);

        Com_sprintf(name, sizeof(name), "sound/player/footsteps/boot%i.adp", i + 1);
        cgs.footsteps[FOOTSTEP_BOOT][i] = DC_RegisterSound(name);

        Com_sprintf(name, sizeof(name), "sound/player/footsteps/flesh%i.adp", i + 1);
        cgs.footsteps[FOOTSTEP_FLESH][i] = DC_RegisterSound(name);

        Com_sprintf(name, sizeof(name), "sound/player/footsteps/mech%i.adp", i + 1);
        cgs.footsteps[FOOTSTEP_MECH][i] = DC_RegisterSound(name);

        Com_sprintf(name, sizeof(name), "sound/player/footsteps/energy%i.adp", i + 1);
        cgs.footsteps[FOOTSTEP_ENERGY][i] = DC_RegisterSound(name);

        Com_sprintf(name, sizeof(name), "sound/player/footsteps/splash%i.adp", i + 1);
        cgs.footsteps[FOOTSTEP_SPLASH][i] = DC_RegisterSound(name);

        Com_sprintf(name, sizeof(name), "sound/player/footsteps/clank%i.adp", i + 1);
        cgs.footsteps[FOOTSTEP_METAL][i] = DC_RegisterSound(name);
    }

    DC_LoadingStep();
}

void CG_RegisterModels(void)
{
    DC_LoadingStep();

    cgs.armorModel = DC_RegisterModel("models/powerups/armor/armor_yel.md3", 2);

    cgs.machinegunBrassModel = DC_RegisterModel("models/weapons2/shells/m_shell.md3", 2);
    cgs.shotgunBrassModel = DC_RegisterModel("models/weapons2/shells/s_shell.md3", 2);

    cgs.gibAbdomen = DC_RegisterModel("models/gibs/abdomen.md3", 2);
    cgs.gibArm = DC_RegisterModel("models/gibs/arm.md3", 2);
    cgs.gibChest = DC_RegisterModel("models/gibs/chest.md3", 2);
    cgs.gibFist = DC_RegisterModel("models/gibs/fist.md3", 2);
    cgs.gibFoot = DC_RegisterModel("models/gibs/foot.md3", 2);
    cgs.gibForearm = DC_RegisterModel("models/gibs/forearm.md3", 2);
    cgs.gibIntestine = DC_RegisterModel("models/gibs/intestine.md3", 2);
    cgs.gibLeg = DC_RegisterModel("models/gibs/leg.md3", 2);
    cgs.gibSkull = DC_RegisterModel("models/gibs/skull.md3", 2);
    cgs.gibBrain = DC_RegisterModel("models/gibs/brain.md3", 2);

    cgs.bulletFlashModel = DC_RegisterModel("models/weaphits/bullet.md3", 2);
    cgs.ringFlashModel = DC_RegisterModel("models/weaphits/ring02.md3", 2);
    cgs.dishFlashModel = DC_RegisterModel("models/weaphits/boom01.md3", 2);
    cgs.teleportEffectModel = DC_RegisterModel("models/misc/telep.md3", 2);

    if (cgs.gametype == GT_SINGLE_PLAYER) {
        cgs.podiumModel = DC_RegisterModel("models/mapobjects/podium/podium4.md3", 2);
    }

    DC_LoadingStep();
}

void CG_RegisterGraphics(void)
{
    int i;
    DC_LoadingStep();

    cgs.viewBloodShader = trap_R_RegisterShader("viewBloodBlend");

    cgs.smokePuffShader = trap_R_RegisterShader("smokePuff");
    cgs.shotgunSmokePuffShader = trap_R_RegisterShader("shotgunSmokePuff");
    cgs.plasmaBallShader = trap_R_RegisterShader("sprites/plasma1");
    cgs.bloodTrailShader = trap_R_RegisterShader("bloodTrail");
    cgs.connectionShader = trap_R_RegisterShader("disconnected");

    cgs.waterBubbleShader = trap_R_RegisterShader("waterBubble");

    cgs.tracerShader = trap_R_RegisterShader("gfx/misc/tracer");
    cgs.selectShader = trap_R_RegisterShader("gfx/2d/select");

    cgs.noammoShader = trap_R_RegisterShader("icons/noammo");

    cgs.balloonShader = trap_R_RegisterShader("sprites/balloon3");

    cgs.bloodExplosionShader = trap_R_RegisterShader("bloodExplosion");

    cgs.teleportEffectShader = trap_R_RegisterShader("teleportEffect");

    cgs.medalImpressive = trap_R_RegisterShaderNoMip("medal_impressive");
    cgs.medalExcellent = trap_R_RegisterShaderNoMip("medal_excellent");
    cgs.medalGauntlet = trap_R_RegisterShaderNoMip("medal_gauntlet");

    cgs.bulletMarkShader = trap_R_RegisterShader("gfx/damage/bullet_mrk");
    cgs.burnMarkShader = trap_R_RegisterShader("gfx/damage/burn_med_mrk");
    cgs.holeMarkShader = trap_R_RegisterShader("gfx/damage/hole_lg_mrk");
    cgs.energyMarkShader = trap_R_RegisterShader("gfx/damage/plasma_mrk");
    cgs.shadowMarkShader = trap_R_RegisterShader("markShadow");
    cgs.wakeMarkShader = trap_R_RegisterShader("wake");
    cgs.bloodMarkShader = trap_R_RegisterShader("bloodMark");

    cgs.armorIcon = trap_R_RegisterShader("icons/iconr_yellow");

    cgs.lcdImpressive = DC_LoadLcdIcon("ui/lcd/impressive.lcd", 0);
    cgs.lcdExcellent = DC_LoadLcdIcon("ui/lcd/excellent.lcd", 0);
    cgs.lcdGauntlet = DC_LoadLcdIcon("ui/lcd/gauntlet.lcd", 0);

    for (i = 0; i < NUM_CROSSHAIRS; i++) {
        cgs.crosshairShader[i] = trap_R_RegisterShader(va("gfx/2d/crosshair%c", 'a' + i));
    }

    if (cgs.gametype == GT_SINGLE_PLAYER) {
        cgs.medalAccuracy = trap_R_RegisterShaderNoMip("menu/medals/medal_accuracy");
        cgs.medalImpressive2 = trap_R_RegisterShaderNoMip("menu/medals/medal_impressive");
        cgs.medalExcellent2 = trap_R_RegisterShaderNoMip("menu/medals/medal_excellent");
        cgs.medalGauntlet2 = trap_R_RegisterShaderNoMip("menu/medals/medal_gauntlet");
        cgs.medalFrags = trap_R_RegisterShaderNoMip("menu/medals/medal_frags");
        cgs.medalVictory = trap_R_RegisterShaderNoMip("menu/medals/medal_victory");
    } else if (cgs.gametype >= GT_TEAM) {
        cgs.friendShader = trap_R_RegisterShader("sprites/foe");
        cgs.redQuadShader = trap_R_RegisterShader("powerups/blueflag");
        cgs.redFlagShader = trap_R_RegisterShader("icons/iconf_red");
        cgs.blueFlagShader = trap_R_RegisterShader("icons/iconf_blu");
    }

    if (dc_cl.numLocalClients == 1) {
        cgs.statusShader = trap_R_RegisterShaderNoMip("gfx/hud/stat3.tga");
    } else if (dc_cl.numLocalClients >= 3) {
        cgs.evilFaceShader = trap_R_RegisterShaderNoMip("gfx/hud/evilface");
    }

    DC_LoadingStep();
}

void CG_RegisterMedia(void)
{
    int i;
    char zipName[MAX_QPATH];
    char items[MAX_ITEMS + 1];

    cgs.numInlineModels = trap_CM_NumInlineModels();
    for (i = 1; i < cgs.numInlineModels; i++) {
        char name[MAX_QPATH];
        vec3_t mins, maxs;
        int j;

        Com_sprintf(name, sizeof(name), "*%i", i);
        cgs.inlineDrawModel[i] = DC_RegisterModel(name, 2);
        trap_R_ModelBounds(cgs.inlineDrawModel[i], mins, maxs);
        for (j = 0; j < 3; j++) {
            cgs.inlineModelMidpoints[i][j] = mins[j] + 0.5f * (maxs[j] - mins[j]);
        }
    }

    DC_LoadingStep();

    strcpy(items, fn_8c040c34(CS_ITEMS));

    for (i = 1; i < bg_numItems; i++) {
        if (items[i] == '1') {
            CG_RegisterItemSounds(i);
            CG_RegisterItemVisuals(i);
        }
    }
    DC_LoadingStep();

    for (i = 1; i < MAX_SOUNDS; i++) {
        const char *soundName;

        soundName = fn_8c040c34(CS_SOUNDS + i);
        if (!soundName[0]) {
            break;
        }
        if (soundName[0] == '*') {
            continue;
        }
        cgs.gameSounds[i] = DC_RegisterSound(soundName);
    }
    DC_LoadingStep();

    for (i = 1; i < MAX_MODELS; i++) {
        const char *modelName;

        modelName = fn_8c040c34(CS_MODELS + i);
        if (!modelName[0]) {
            break;
        }
        cgs.gameModels[i] = DC_RegisterModel(modelName, 2);
    }

    if (cgs.gametype == GT_CTF) {
        cgs.redFlagModel = DC_RegisterModel("models/flags/r_flag.md3", 2);
        cgs.blueFlagModel = DC_RegisterModel("models/flags/b_flag.md3", 2);
    }

    DC_LoadingStep();
}

void CG_RegisterClients(void)
{
    int i;

    if (!dc_cl.splitScreen) {
        cgs.localCg[0] = DC_Alloc(sizeof(cg_t));
        DC_BindClient(dc_cl.localNums[0], 0, cgs.localCg[0]);
    }

    // The console reads the "client" key here, but remote players can send that key too.
    for (i = 0; dc_cl.splitScreen && i < dc_cl.numLocalClients; i++) {
        cg_t *cg = DC_Alloc(sizeof(cg_t));

        cg->weaponSelect = WP_MACHINEGUN;
        cgs.localCg[dc_viewClient[i]] = cg;
        DC_BindClient(dc_cl.localNums[i], dc_viewClient[i], cg);
    }

    for (i = 0; i < MAX_CLIENTS; i++) {
        const char *clientInfo;

        clientInfo = fn_8c040c34(CS_PLAYERS + i);
        if (!clientInfo[0]) {
            continue;
        }
        if (cgs.localCg[i]) {
            cgs.localCg[i]->weaponSelect = WP_MACHINEGUN;
        }
        CG_NewClientInfo(i);
    }

    DC_LoadingStep();
}

const char *fn_8c040c34(int index)
{
    if (index < 0 || index >= MAX_CONFIGSTRINGS) {
        ErrorDrop("CG_ConfigString: bad index: %i", index);
    }
    return dc_cl.gameState.stringData + dc_cl.gameState.stringOffsets[index];
}

void fn_8c040c68(void)
{
    const char *s;
    int track;

    s = fn_8c040c34(CS_MUSIC);
    if (dc_cl.demoPlayback) {
        track = 1;
    } else if (cgs.musicTrack > 0) {
        track = cgs.musicTrack - 1;
    } else if (!Q_stricmpn(s, "music/track", 11)) {
        track = atoi(s + 11);
    } else {
        track = 0;
    }
    DC_StartMusic(track);
}

void CG_Init(void)
{
    const char *s;

    memset(&cgs, 0, sizeof(cgs));
    memset(dc_viewEntities, 0, sizeof(dc_viewEntities));
    dc_view = 0;
    g_client = NULL;
    memset(cg_weapons, 0, sizeof(cg_weapons));
    memset(cg_items, 0, sizeof(cg_items));
    memset(&cg_scores, 0, sizeof(cg_scores));

    cg_addMarks = dc_cl.numLocalClients == 1;
    cg_shadowsOn = dc_cl.numLocalClients == 1;
    cg_flag54 = dc_cl.numLocalClients == 1;
    cg_simpleItems = dc_cl.numLocalClients >= 2;
    cg_flag5c = dc_cl.numLocalClients == 1;
    cg_flag60 = dc_cl.numLocalClients == 1;

    cgs.loading = qtrue;
    DC_LoadingStep();

    CG_InitConsoleCommands();

    s = fn_8c040c34(CS_GAME_VERSION);
    if (strcmp(s, GAME_VERSION)) {
        ErrorDrop("Client/Server game mismatch: %s/%s", GAME_VERSION, s);
    }

    s = fn_8c040c34(CS_LEVEL_START_TIME);
    cgs.levelStartTime = atoi(s);

    CG_ParseServerinfo();

    fn_8c03fc14();

    CG_RegisterModels();
    CG_RegisterGraphics();
    CG_RegisterSounds();
    CG_RegisterMedia();
    CG_RegisterClients();

    for (dc_view = 0; dc_view < MAX_SPLIT; dc_view++) {
        CG_InitLocalEntities();
    }
    dc_view = 0;

    CG_InitMarkPolys();

    cgs.loading = qfalse;
}

void fn_8c040e78(int clientNum, int serverMessageNum, int serverCommandSequence)
{
    cgs.localCg[clientNum]->processedSnapshotNum = serverMessageNum;
    cgs.localCg[clientNum]->serverCommandSequence = serverCommandSequence;
    cgs.localCg[clientNum]->warmup = atoi(fn_8c040c34(CS_WARMUP));
}
