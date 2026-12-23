#include "cg_local.h"

static void CG_ParseScores(void)
{
    int i, j, powerups, stride;
    score_t *score;

    cg_scores.numScores = atoi(GetArg(1));
    if (cg_scores.numScores > MAX_CLIENTS) {
        cg_scores.numScores = MAX_CLIENTS;
    }

    cg_scores.teamScores[0] = atoi(GetArg(2));
    cg_scores.teamScores[1] = atoi(GetArg(3));

    // The console sends 6 fields per player, PC servers send 14.
    stride = cg_scores.numScores && trap_Argc() - 4 >= cg_scores.numScores * 14 ? 14 : 6;
    score = cg_scores.scores;
    j = 4;
    for (i = 0; i < cg_scores.numScores; i++, j += stride, score++) {
        score->client = atoi(GetArg(j));
        if (score->client < 0 || score->client >= MAX_CLIENTS) {
            score->client = 0;
        }
        score->score = atoi(GetArg(j + 1));
        score->ping = atoi(GetArg(j + 2));
        score->time = atoi(GetArg(j + 3));
        score->scoreFlags = atoi(GetArg(j + 4));
        powerups = atoi(GetArg(j + 5));

        cgs.clientinfo[score->client].score = score->score;
        cgs.clientinfo[score->client].powerups = powerups;
    }

    fn_8c046634(g_client);
}

void CG_ParseServerinfo(void)
{
    const char *info;
    char *mapname;

    info = fn_8c040c34(CS_SERVERINFO);
    cgs.gametype = atoi(Info_ValueForKey(info, "g_gametype"));
    cgs.dmflags = atoi(Info_ValueForKey(info, "dmflags"));
    cgs.teamflags = atoi(Info_ValueForKey(info, "teamflags"));
    cgs.fraglimit = atoi(Info_ValueForKey(info, "fraglimit"));
    cgs.capturelimit = atoi(Info_ValueForKey(info, "capturelimit"));
    cgs.timelimit = atoi(Info_ValueForKey(info, "timelimit"));
    cgs.maxclients = atoi(Info_ValueForKey(info, "sv_maxclients"));
    mapname = Info_ValueForKey(info, "mapname");
    Com_sprintf(cgs.mapname, sizeof(cgs.mapname), "maps/%s.bsp", mapname);
}

static void CG_ParseWarmup(void)
{
    const char *info;
    int warmup;

    info = fn_8c040c34(CS_WARMUP);

    warmup = atoi(info);
    g_client->warmupCount = -1;

    if (warmup == 0 && g_client->warmup) {

    } else if (warmup > 0 && g_client->warmup <= 0) {
        trap_S_StartLocalSound(cgs.countPrepareSound, CHAN_ANNOUNCER);
        g_client->f1a75c = g_client->time;
    }

    g_client->warmup = warmup;

    if (warmup == 0 && cgs.gametype == GT_TOURNAMENT) {
        trap_S_StartLocalSound(cgs.countFightSound, CHAN_ANNOUNCER);
        strcpy(g_client->centerPrint, "FIGHT!");
        g_client->centerPrintTime = g_client->time + 1000;
        g_client->centerPrintY = 120;
        g_client->centerPrintFont = &g_8c10d2a8;
        g_client->centerPrintLines = 1;
        g_client->centerPrintFlags = 1;
        g_client->centerPrintColor = 0xd0d000ff;
        g_client->centerPrintColor2 = 0xff000000;
    }
}

static void CG_ConfigStringModified(void)
{
    const char *str;
    int num;

    num = atoi(GetArg(1));

    str = fn_8c040c34(num);

    if (num == CS_MUSIC) {
        fn_8c040c68();
    } else if (num == CS_SERVERINFO) {
        CG_ParseServerinfo();
    } else if (num == CS_SCORES1) {
        cgs.scores1 = atoi(str);
    } else if (num == CS_SCORES2) {
        cgs.scores2 = atoi(str);
    } else if (num == CS_WARMUP) {
        CG_ParseWarmup();
    } else if (num == CS_LEVEL_START_TIME) {
        cgs.levelStartTime = atoi(str);
    } else if (num == CS_VOTE_TIME) {
        cgs.voteTime = atoi(str);
        cgs.voteModified = qtrue;
        if (cgs.voteTime && !dc_view) {
            trap_SendConsoleCommand("ui_dc_vote\n");
        }
    } else if (num == CS_VOTE_YES) {
        cgs.voteYes = atoi(str);
        cgs.voteModified = qtrue;
    } else if (num == CS_VOTE_NO) {
        cgs.voteNo = atoi(str);
        cgs.voteModified = qtrue;
    } else if (num == CS_VOTE_STRING) {
        Q_strncpyz(cgs.voteString, str, sizeof(cgs.voteString));
    } else if (num == CS_INTERMISSION) {
        g_client->intermissionStarted = atoi(str);
    } else if (num >= CS_MODELS && num < CS_MODELS + MAX_MODELS && cgs.loading) {
        cgs.gameModels[num - CS_MODELS] = DC_RegisterModel(str, 2);
    } else if (num >= CS_SOUNDS && num < CS_SOUNDS + MAX_MODELS) {
        if (str[0] != '*' && cgs.loading) {
            cgs.gameSounds[num - CS_SOUNDS] = DC_RegisterSound(str);
        }
    } else if (num >= CS_PLAYERS && num < CS_PLAYERS + MAX_CLIENTS && !dc_view) {
        CG_NewClientInfo(num - CS_PLAYERS);
    }
}

static void CG_MapRestart(void)
{
    int i, count;

    CG_InitLocalEntities();
    CG_InitMarkPolys();

    g_client->fraglimitWarnings = 0;
    g_client->timelimitWarnings = 0;
    g_client->intermissionStarted = qfalse;
    g_client->centerPrintTime = 0;
    g_client->stepTime = 0;
    g_client->duckTime = 0;
    g_client->landTime = 0;
    g_client->zoomTime = 0;
    g_client->lowAmmoWarning = 0;
    g_client->f1a72c = 0;
    g_client->crosshairClientTime = 0;
    g_client->powerupTime = 0;
    g_client->attackerTime = 0;
    g_client->rewardTime = 0;
    g_client->itemPickupTime = 0;
    g_client->itemPickupBlendTime = 0;
    g_client->weaponSelectTime = 0;
    g_client->f1a774 = 0;
    g_client->damageTime = 0;
    g_client->headEndTime = 0;
    g_client->headStartTime = 0;
    g_client->v_dmg_time = 0;
    fn_8c046740(g_client);

    count = 0;
    for (i = 0; i < MAX_SPLIT; i++) {
        if (dc_cl.local[i].state == CA_ACTIVE && *dc_cl.local[i].ptr == dc_cl.serverId) {
            count++;
        }
    }
    if (count >= dc_cl.numLocalClients) {
        fn_8c040c68();
    }
}

// The server sends most messages to each local player, but one line is enough.
void CG_Print(const char *text)
{
    static struct { char text[128]; int view, time; } recent[16];
    static int next;
    int i;

    for (i = 0; i < (int)ARRAY_LEN(recent); i++) {
        if (recent[i].view != dc_view && abs(dc_cl.time - recent[i].time) < 500
            && !strncmp(text, recent[i].text, sizeof(recent[i].text) - 1)) {
            return;
        }
    }
    Com_Printf("%s", text);
    Q_strncpyz(recent[next].text, text, sizeof(recent[next].text));
    recent[next].view = dc_view;
    recent[next].time = dc_cl.time;
    next = (next + 1) % ARRAY_LEN(recent);
}

static void CG_ServerCommand(void)
{
    const char *cmd;

    cmd = GetArg(0);

    if (!cmd[0]) {
        return;
    }

    if (!strcmp(cmd, "cp")) {
        fn_8c038ae4(GetArg(1));
        return;
    }

    if (!strcmp(cmd, "cs")) {
        CG_ConfigStringModified();
        return;
    }

    if (!strcmp(cmd, "print")) {
        CG_Print(GetArg(1));
        return;
    }

    if (!strcmp(cmd, "chat")) {
        if (dc_cl.numLocalClients == 1) {
            trap_S_StartLocalSound(cgs.talkSound, CHAN_LOCAL_SOUND);
            Com_Printf("%s\n", GetArg(1));
        }
        return;
    }

    if (!strcmp(cmd, "tchat")) {
        if (dc_cl.numLocalClients == 1) {
            trap_S_StartLocalSound(cgs.talkSound, CHAN_LOCAL_SOUND);
            Com_Printf("%s\n", GetArg(1));
        }
        return;
    }

    if (!strcmp(cmd, "scores")) {
        CG_ParseScores();
        return;
    }

    if (!strcmp(cmd, "map_restart")) {
        CG_MapRestart();
        return;
    }
}

void CG_ExecuteNewServerCommands(int latestSequence)
{
    while (g_client->serverCommandSequence < latestSequence) {
        if (DC_GetServerCommand(++g_client->serverCommandSequence)) {
            CG_ServerCommand();
        }
    }
}
