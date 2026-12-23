#include "ui_local.h"

// ui_sppostgame.c; the DC postgame shows a 3D podium in the ui .

// The podium stands at a fixed place before a camera at the origin, so no player view is necessary.
typedef struct {
    int starttime;
    int numAwards;
    int awardsEarned[6];
    int awardsLevels[6];
    int clientNums[4];
    int ranks[4];
    int scores[4];
    int numClients;
    int playerClientNum;
    int level;
    refEntity_t podium;
    char placeNames[3][32];
    sfxHandle_t winnerSound;
    sfxHandle_t awardSounds[6];
} postgameMenuInfo_t;

int g_8c51ef5c;
static postgameMenuInfo_t g_8c51ef60;

static void UI_SPPostgameMenu_MenuDraw(void);
static int UI_SPPostgameMenu_MenuKey(int player, int key);
static void UI_SPPostgameMenu_Frame(int arg);

static vec3_t firstOffset = {0, 0, 74};
static vec3_t secondOffset = {-10, 60, 54};
static vec3_t thirdOffset = {-19, -60, 45};

static int medalLocations[6] = {412, 108, 36, 484, 180, 556};

static int won;
static int medalShaders[6];
static char *medalNames[6] = { "accuracy", "impressive", "excellent", "gauntlet", "frags", "victory" };

static menu_t postgameMenu = { 0, 0, NULL, UI_SPPostgameMenu_Frame, UI_SPPostgameMenu_MenuDraw, UI_SPPostgameMenu_MenuKey };

static void UI_SPPostgameMenu_Init(void)
{
    vec3_t angles;
    vec3_t zero;
    char info[1024];
    vec3_t forward;
    vec3_t right;
    vec3_t up;

    memset(&g_8c5265d8, 0, sizeof(g_8c5265d8));
    g_8c5265d8.width = 640;
    g_8c5265d8.height = 480;
    g_8c5265d8.fov_x = 90;
    g_8c5265d8.fov_y = 73.74f;
    AxisClear(g_8c5265d8.viewaxis);
    g_8c5265d8.rdflags = RDF_NOWORLDMODEL;
    g_8c51ef60.podium.hModel = trap_R_RegisterModel("models/mapobjects/podium/podium4.md3");

    VectorSet(g_8c51ef60.podium.origin, 80, 0, -70);

    angles[0] = 0;
    angles[1] = 180;
    angles[2] = 0;
    AnglesToAxis(angles, g_8c51ef60.podium.axis);

    zero[0] = 0;
    zero[1] = 0;
    zero[2] = 0;

    memset(&g_8c525cd8, 0, sizeof(playerInfo_t));
    memset(&g_8c525fd8, 0, sizeof(playerInfo_t));
    memset(&g_8c5262d8, 0, sizeof(playerInfo_t));

    DC_GetConfigString(CS_PLAYERS + g_8c51ef60.clientNums[0], info, 1024);
    Q_strncpyz(g_8c51ef60.placeNames[0], Info_ValueForKey(info, "n"), 32);
    UI_PlayerInfo_SetModel(&g_8c525cd8, Info_ValueForKey(info, "model"));
    UI_PlayerInfo_SetInfo(&g_8c525cd8, 22, 11, angles, zero, 2, 0);
    UI_PlayerInfo_SetInfo(&g_8c525cd8, 22, 11, NULL, NULL, 2, 0);
    AngleVectors(angles, forward, right, up);
    VectorMA(g_8c51ef60.podium.origin, firstOffset[0], forward, g_8c525cd8.origin);
    VectorMA(g_8c525cd8.origin, firstOffset[1], right, g_8c525cd8.origin);
    VectorMA(g_8c525cd8.origin, firstOffset[2], up, g_8c525cd8.origin);

    DC_GetConfigString(CS_PLAYERS + g_8c51ef60.clientNums[1], info, 1024);
    Q_strncpyz(g_8c51ef60.placeNames[1], Info_ValueForKey(info, "n"), 32);
    UI_PlayerInfo_SetModel(&g_8c525fd8, Info_ValueForKey(info, "model"));
    UI_PlayerInfo_SetInfo(&g_8c525fd8, 22, 11, angles, zero, 2, 0);
    UI_PlayerInfo_SetInfo(&g_8c525fd8, 22, 11, NULL, NULL, 2, 0);
    AngleVectors(angles, forward, right, up);
    VectorMA(g_8c51ef60.podium.origin, secondOffset[0], forward, g_8c525fd8.origin);
    VectorMA(g_8c525fd8.origin, secondOffset[1], right, g_8c525fd8.origin);
    VectorMA(g_8c525fd8.origin, secondOffset[2], up, g_8c525fd8.origin);

    if (g_8c51ef60.ranks[2]) {
        DC_GetConfigString(CS_PLAYERS + g_8c51ef60.clientNums[2], info, 1024);
        Q_strncpyz(g_8c51ef60.placeNames[2], Info_ValueForKey(info, "n"), 32);
        UI_PlayerInfo_SetModel(&g_8c5262d8, Info_ValueForKey(info, "model"));
        UI_PlayerInfo_SetInfo(&g_8c5262d8, 22, 11, angles, zero, 2, 0);
        UI_PlayerInfo_SetInfo(&g_8c5262d8, 22, 11, NULL, NULL, 2, 0);
        AngleVectors(angles, forward, right, up);
        VectorMA(g_8c51ef60.podium.origin, thirdOffset[0], forward, g_8c5262d8.origin);
    VectorMA(g_8c5262d8.origin, thirdOffset[1], right, g_8c5262d8.origin);
    VectorMA(g_8c5262d8.origin, thirdOffset[2], up, g_8c5262d8.origin);
    } else {
        g_8c51ef60.placeNames[2][0] = 0;
    }

    g_8c525cd8.chat = 1;
    g_8c525fd8.chat = 1;
    g_8c5262d8.chat = 1;
}

static void UI_SPPostgameMenu_MenuDraw(void)
{
    int n;
    int medal;
    int x;
    int color;
    int amount;
    float t;
    float timer;
    char buf[16];

    if (!g_8c51ef60.starttime) {
        g_8c51ef60.starttime = uis.realtime;
        DC_StartMusic(won ? 15 : 16);
    }

    g_8c5265d8.time = uis.realtime;
    trap_R_ClearScene();
    trap_R_AddRefEntityToScene(&g_8c51ef60.podium);
    g_8c5259f0 = uis.realtime * 0.7f;
    UI_DrawPlayer(&g_8c525cd8);
    UI_DrawPlayer(&g_8c525fd8);
    UI_DrawPlayer(&g_8c5262d8);
    trap_R_AddLightToScene(g_8c5265d8.vieworg, 500, 1, 1, 1);
    DC_RenderScene(&g_8c5265d8);

    fn_8c0aef24(320, 360, &g_8c10d2f8, 0xff7700ff, 0x619, g_8c51ef60.placeNames[0]);
    fn_8c0aef24(60, 415, &g_8c10d2f8, 0xa0a0a0ff, 0x203, g_8c51ef60.placeNames[1]);
    if (g_8c51ef60.placeNames[2][0]) {
        fn_8c0aef24(580, 420, &g_8c10d2f8, 0xa0a0a0ff, 0x205, g_8c51ef60.placeNames[2]);
    }

    t = uis.realtime - g_8c51ef60.starttime - 1000;
    if (t > 0 && g_8c51ef60.winnerSound) {
        trap_S_StartLocalSound(g_8c51ef60.winnerSound, CHAN_LOCAL_SOUND);
        g_8c51ef60.winnerSound = 0;
    }

    timer = (uis.realtime - g_8c51ef60.starttime - 5000) * 0.0005f;
    if (timer < 0) {
        return;
    }

    for (n = 0; n < g_8c51ef60.numAwards; n++) {
        t = timer - n;
        if (t <= 0) {
            break;
        }
        t *= 2;
        if (t > 1) {
            t = 1;
        }

        if (g_8c51ef60.awardSounds[n]) {
            trap_S_StartLocalSound(g_8c51ef60.awardSounds[n], CHAN_LOCAL_SOUND);
            g_8c51ef60.awardSounds[n] = 0;
        }

        medal = g_8c51ef60.awardsEarned[n];

        x = medalLocations[medal];
        fn_8c0af296(x, 90, 48, 48, (int)(t * 255) | 0xcccccc00, medalShaders[medal]);

        amount = g_8c51ef60.awardsLevels[n];
        if (medal == 0) {
            sprintf(buf, "%d%%", amount);
        } else {
            sprintf(buf, "%d", amount);
        }

        color = (int)(t * 255) | 0xa0a0a000;
        if (t < 1) {
            fn_8c0aef24(320, 180, &g_8c10d2f8, color, 9, ui_medalNames[medal]);
        }
        fn_8c0aef24(x + 24, 146, &g_8c10d0a0, color, 9, buf);
    }
}

static int UI_SPPostgameMenu_MenuKey(int player, int key)
{
    if (key) {
        fn_8c0a8e00();
    }
    return 0;
}

static void UI_SPPostgameMenu_Frame(int arg)
{
    int action;

    action = g_8c51ef5c;
    g_8c51ef5c = 0;
    switch (action) {
    case 1:
        fn_8c0a8732(3, fn_8c0a858c, 0);
        break;
    case 2:
        if (DC_IsLocalServer()) {
            trap_Cmd_ExecuteText(EXEC_APPEND, "map_restart\n");
        }
        fn_8c0aea14(0, 0);
        break;
    case 3:
        DC_SetReturn(0);
        fn_8c0a8732(3, fn_8c0a858c, 0);
        break;
    }
}

void UI_SPPostgameMenu_f(void)
{
    int playerGameRank;
    int n;
    int oldFrags, newFrags;
    const char *arena;
    int awardValues[6];
    char info[1024];
    char map[32];

    memset(&g_8c51ef60, 0, sizeof(g_8c51ef60));
    g_8c51ef5c = 0;
    playerGameRank = 4;

    g_8c51ef60.numClients = Com_Clamp(0, 4, atoi(Cmd_Argv(1)));
    g_8c51ef60.playerClientNum = atoi(Cmd_Argv(2));

    for (n = 0; n < 6; n++) {
        awardValues[n] = atoi(Cmd_Argv(n + 3));
    }

    for (n = 0; n < g_8c51ef60.numClients; n++) {
        g_8c51ef60.clientNums[n] = atoi(Cmd_Argv(n * 3 + 9));
        g_8c51ef60.ranks[n] = atoi(Cmd_Argv(n * 3 + 10));
        g_8c51ef60.scores[n] = atoi(Cmd_Argv(n * 3 + 11));

        if (g_8c51ef60.clientNums[n] == g_8c51ef60.playerClientNum) {
            playerGameRank = (g_8c51ef60.ranks[n] & ~RANK_TIED_FLAG) + 1;
        }
    }

    DC_GetConfigString(CS_SERVERINFO, info, sizeof(info));
    Q_strncpyz(map, Info_ValueForKey(info, "mapname"), sizeof(map));
    arena = G_GetArenaInfoByMap(map);
    if (!arena) {
        return;
    }
    g_8c51ef60.level = atoi(Info_ValueForKey(arena, "num"));

    UI_SetBestScore(g_8c51ef60.level, playerGameRank);

    if (awardValues[2]) {
        UI_LogAwardData(2, awardValues[2]);
        g_8c51ef60.awardsEarned[g_8c51ef60.numAwards] = 2;
        g_8c51ef60.awardsLevels[g_8c51ef60.numAwards] = awardValues[2];
        g_8c51ef60.awardSounds[g_8c51ef60.numAwards] = trap_S_RegisterSound("sound/feedback/excellent_a.adp", qfalse);
        g_8c51ef60.numAwards++;
    }

    if (awardValues[1]) {
        UI_LogAwardData(1, awardValues[1]);
        g_8c51ef60.awardsEarned[g_8c51ef60.numAwards] = 1;
        g_8c51ef60.awardsLevels[g_8c51ef60.numAwards] = awardValues[1];
        g_8c51ef60.awardSounds[g_8c51ef60.numAwards] = trap_S_RegisterSound("sound/feedback/impressive_a.adp", qfalse);
        g_8c51ef60.numAwards++;
    }

    oldFrags = UI_GetAwardLevel(4) / 100;
    UI_LogAwardData(4, awardValues[4]);
    newFrags = UI_GetAwardLevel(4) / 100;
    if (newFrags > oldFrags) {
        g_8c51ef60.awardsEarned[g_8c51ef60.numAwards] = 4;
        g_8c51ef60.awardsLevels[g_8c51ef60.numAwards] = newFrags * 100;
        g_8c51ef60.awardSounds[g_8c51ef60.numAwards] = trap_S_RegisterSound("sound/feedback/frags.adp", qfalse);
        g_8c51ef60.numAwards++;
    }

    if (awardValues[0] >= 50) {
        UI_LogAwardData(0, 1);
        g_8c51ef60.awardsEarned[g_8c51ef60.numAwards] = 0;
        g_8c51ef60.awardsLevels[g_8c51ef60.numAwards] = awardValues[0];
        g_8c51ef60.awardSounds[g_8c51ef60.numAwards] = trap_S_RegisterSound("sound/feedback/accuracy.adp", qfalse);
        g_8c51ef60.numAwards++;
    }

    if (awardValues[3]) {
        UI_LogAwardData(3, awardValues[3]);
        g_8c51ef60.awardsEarned[g_8c51ef60.numAwards] = 3;
        g_8c51ef60.awardsLevels[g_8c51ef60.numAwards] = awardValues[3];
        g_8c51ef60.awardSounds[g_8c51ef60.numAwards] = trap_S_RegisterSound("sound/feedback/gauntlet.adp", qfalse);
        g_8c51ef60.numAwards++;
    }

    if (awardValues[5]) {
        UI_LogAwardData(5, 1);
        g_8c51ef60.awardsEarned[g_8c51ef60.numAwards] = 5;
        g_8c51ef60.awardsLevels[g_8c51ef60.numAwards] = 1;
        g_8c51ef60.awardSounds[g_8c51ef60.numAwards] = trap_S_RegisterSound("sound/feedback/perfect.adp", qfalse);
        g_8c51ef60.numAwards++;
    }

    UI_SPPostgameMenu_Init();

    for (n = 0; n < 6; n++) {
        medalShaders[n] = trap_R_RegisterShaderNoMip(va("menu/medals/medal_%s", medalNames[n]));
    }

    won = playerGameRank == 1;
    if (won) {
        g_8c51ef60.winnerSound = trap_S_RegisterSound("sound/player/announce/youwin.adp", qfalse);
    } else {
        g_8c51ef60.winnerSound = g_8c525cd8.sounds[2];
    }

    fn_8c0ae7a0(&postgameMenu, 1);
}
