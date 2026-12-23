/* g_bot.c; the DC build has built-in bot and arena tables and no minimum-player or bot list commands. */
#include "g_local.h"
#include "../shared/dc_info.h"

#define BOT_BEGIN_DELAY_BASE 2000
#define BOT_BEGIN_DELAY_INCREMENT 1500
#define BOT_SPAWN_QUEUE_DEPTH 4

typedef struct {
    int clientNum;
    int spawnTime;
} botSpawnQueue_t;

static int botBeginDelay;
static botSpawnQueue_t botSpawnQueue[BOT_SPAWN_QUEUE_DEPTH];

static void PlayerIntroSound(const char *modelAndSkin) {
    char model[MAX_QPATH];
    char *skin;

    Q_strncpyz(model, modelAndSkin, sizeof(model));
    skin = strrchr(model, '/');
    if (skin) {
        *skin++ = '\0';
    } else {
        skin = model;
    }

    if (Q_stricmp(skin, "default") == 0) {
        skin = model;
    }

    trap_SendConsoleCommand(EXEC_APPEND, va("play sound/player/announce/%s.adp\n", skin));
}

void G_CheckBotSpawn(void) {
    int n;
    char userinfo[MAX_INFO_STRING];

    for (n = 0; n < BOT_SPAWN_QUEUE_DEPTH; n++) {
        if (!botSpawnQueue[n].spawnTime) {
            continue;
        }
        if (botSpawnQueue[n].spawnTime > level.time) {
            continue;
        }
        ClientBegin(botSpawnQueue[n].clientNum);
        botSpawnQueue[n].spawnTime = 0;

        if (g_gametype.integer == GT_SINGLE_PLAYER) {
            trap_GetUserinfo(botSpawnQueue[n].clientNum, userinfo, sizeof(userinfo));
            PlayerIntroSound(Info_ValueForKey(userinfo, "model"));
        }
    }
}

static void AddBotToSpawnQueue(int clientNum, int delay) {
    int n;

    for (n = 0; n < BOT_SPAWN_QUEUE_DEPTH; n++) {
        if (!botSpawnQueue[n].spawnTime) {
            botSpawnQueue[n].spawnTime = level.time + delay;
            botSpawnQueue[n].clientNum = clientNum;
            return;
        }
    }

    ClientBegin(clientNum);
}

void G_QueueBotBegin(int clientNum) {
    AddBotToSpawnQueue(clientNum, botBeginDelay);
    botBeginDelay += BOT_BEGIN_DELAY_INCREMENT;
}

qboolean G_BotConnect(int clientNum, qboolean restart) {
    bot_settings_t settings;
    char userinfo[MAX_INFO_STRING];

    trap_GetUserinfo(clientNum, userinfo, sizeof(userinfo));

    Q_strncpyz(settings.characterfile, Info_ValueForKey(userinfo, "characterfile"), sizeof(settings.characterfile));
    settings.skill = atoi(Info_ValueForKey(userinfo, "skill"));
    Q_strncpyz(settings.team, Info_ValueForKey(userinfo, "team"), sizeof(settings.team));

    if (!BotAISetupClient(clientNum, &settings)) {
        trap_DropClient(clientNum, "BotAISetupClient failed");
        return qfalse;
    }

    if (restart && g_gametype.integer == GT_SINGLE_PLAYER) {
        g_entities[clientNum].botDelayBegin = qtrue;
    } else {
        g_entities[clientNum].botDelayBegin = qfalse;
    }

    return qtrue;
}

static void G_AddBot(const char *name, int skill, const char *team, int delay) {
    int clientNum;
    char *botinfo;
    gentity_t *bot;
    char *key;
    char *s;
    char *botname;
    char *model;
    char userinfo[MAX_INFO_STRING];

    botinfo = G_GetBotInfoByName(name);
    if (!botinfo) {
        G_DPrintf("Error: Bot '%s' not defined\n", name);
        return;
    }

    clientNum = trap_BotAllocateClient();
    if (clientNum == -1) {
        return;
    }

    if (!team || !*team) {
        if (g_gametype.integer == GT_TEAM || g_gametype.integer == GT_CTF) {
            if (PickTeam(clientNum) == TEAM_RED) {
                team = "red";
            } else {
                team = "blue";
            }
        } else {
            team = "red";
        }
    }
    if (g_gametype.integer == GT_TOURNAMENT) {
        team = "s";
    }

    userinfo[0] = '\0';

    botname = Info_ValueForKey(botinfo, "funname");
    if (!botname[0]) {
        botname = Info_ValueForKey(botinfo, "name");
    }
    Info_SetValueForKey(userinfo, "name", botname);
    Info_SetValueForKey(userinfo, "rate", "25000");
    Info_SetValueForKey(userinfo, "snaps", "20");
    Info_SetValueForKey(userinfo, "skill", va("%i", skill));

    if (skill == 1) {
        Info_SetValueForKey(userinfo, "handicap", "50");
    } else if (skill == 2) {
        Info_SetValueForKey(userinfo, "handicap", "70");
    } else if (skill == 3) {
        Info_SetValueForKey(userinfo, "handicap", "90");
    }

    key = "model";
    model = Info_ValueForKey(botinfo, key);
    if (!*model) {
        model = "visor/default";
    }
    Info_SetValueForKey(userinfo, key, model);

    key = "gender";
    s = Info_ValueForKey(botinfo, key);
    if (!*s) {
        s = "male";
    }
    Info_SetValueForKey(userinfo, "sex", s);

    key = "color";
    s = Info_ValueForKey(botinfo, key);
    if (!*s) {
        s = "4";
    }
    Info_SetValueForKey(userinfo, key, s);

    s = Info_ValueForKey(botinfo, "aifile");
    if (!*s) {
        return;
    }

    Info_SetValueForKey(userinfo, "characterfile", Info_ValueForKey(botinfo, "aifile"));
    Info_SetValueForKey(userinfo, "skill", va("%i", skill));
    Info_SetValueForKey(userinfo, "team", team);

    bot = &g_entities[clientNum];
    bot->r.svFlags |= SVF_BOT;
    bot->inuse = qtrue;

    trap_SetUserinfo(clientNum, userinfo);

    if (ClientConnect(clientNum, qtrue, qtrue)) {
        return;
    }

    if (delay == 0) {
        ClientBegin(clientNum);
        return;
    }

    AddBotToSpawnQueue(clientNum, delay);
}

void Svcmd_AddBot_f(void) {
    int skill;
    int delay;
    char name[MAX_TOKEN_CHARS];
    char string[MAX_TOKEN_CHARS];
    char team[MAX_TOKEN_CHARS];

    if (!trap_Cvar_VariableIntegerValue("bot_enable")) {
        return;
    }

    trap_Argv(1, name, sizeof(name));
    if (!name[0]) {
        return;
    }
    Q_StripColors(name, sizeof(name), name);

    trap_Argv(2, string, sizeof(string));
    if (!string[0]) {
        skill = 4;
    } else {
        skill = atoi(string);
    }

    trap_Argv(3, team, sizeof(team));
    if (team[0] == '?' && team[1] == 0) {
        team[0] = 0;
    }

    trap_Argv(4, string, sizeof(string));
    if (!string[0]) {
        delay = 0;
    } else {
        delay = atoi(string);
    }

    G_AddBot(name, skill, team, delay);

    if (level.time - level.startTime > 1000 && trap_Cvar_VariableIntegerValue("cl_running")) {
        trap_SendServerCommand(-1, "loaddefered\n");
    }
}

static void G_SpawnBots(char *botList, int baseDelay) {
    char *bot;
    char *p;
    int skill;
    int delay;
    char bots[MAX_INFO_STRING];

    skill = trap_Cvar_VariableIntegerValue("g_spSkill");
    if (skill < 1 || skill > 5) {
        skill = 2;
    }

    Q_strncpyz(bots, botList, sizeof(bots));
    p = &bots[0];
    delay = baseDelay;
    while (*p) {
        while (*p && *p == ' ') {
            p++;
        }
        if (!p) {
            break;
        }

        bot = p;

        while (*p && *p != ' ') {
            p++;
        }
        if (*p) {
            *p++ = 0;
        }

        trap_SendConsoleCommand(EXEC_INSERT, va("addbot %s %i free %i\n", bot, skill, delay));

        delay += BOT_BEGIN_DELAY_INCREMENT;
    }
}

void G_InitBots(qboolean restart) {
    int fragLimit;
    int timeLimit;
    const char *arenainfo;
    char *strValue;
    int basedelay;
    char map[MAX_QPATH];
    char serverinfo[MAX_INFO_STRING];

    botBeginDelay = BOT_BEGIN_DELAY_BASE;
    memset(botSpawnQueue, 0, sizeof(botSpawnQueue));

    if (g_gametype.integer == GT_SINGLE_PLAYER) {
        trap_GetServerinfo(serverinfo, sizeof(serverinfo));

        Q_strncpyz(map, Info_ValueForKey(serverinfo, "mapname"), sizeof(map));
        arenainfo = G_GetArenaInfoByMap(map);
        if (!arenainfo) {
            return;
        }

        strValue = Info_ValueForKey(arenainfo, "fraglimit");
        fragLimit = atoi(strValue);
        Cvar_SetValue("fraglimit", fragLimit);

        strValue = Info_ValueForKey(arenainfo, "timelimit");
        timeLimit = atoi(strValue);
        Cvar_SetValue("timelimit", timeLimit);

        if (!fragLimit && !timeLimit) {
            Cvar_SetValue("fraglimit", 10);
            Cvar_SetValue("timelimit", 0);
        }

        basedelay = BOT_BEGIN_DELAY_BASE;
        strValue = Info_ValueForKey(arenainfo, "special");
        if (Q_stricmp(strValue, "training") == 0) {
            basedelay += 10000;
        }

        if (!restart) {
            G_SpawnBots(Info_ValueForKey(arenainfo, "bots"), basedelay);
        } else {
            botBeginDelay = basedelay;
        }
    }
}
