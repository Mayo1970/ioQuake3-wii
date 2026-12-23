/* g_main.c; the DC build keeps cvar pointers, has no log file and no bot interbreeding. */
#include "g_local.h"


typedef struct {
    vmCvar_t *vmCvar;
    char *cvarName;
    char *defaultString;
    int cvarFlags;
} cvarTable_t;

vmCvar_t g_allowVote;
vmCvar_t g_blood;
vmCvar_t g_capturelimit;
vmCvar_t g_cheats;
vmCvar_t g_debugAlloc;
vmCvar_t g_debugDamage;
vmCvar_t g_debugMove;
vmCvar_t g_dmflags;
vmCvar_t g_forcerespawn;
vmCvar_t g_fraglimit;
vmCvar_t g_friendlyFire;
vmCvar_t g_gametype;
vmCvar_t g_gravity;
vmCvar_t g_inactivity;
vmCvar_t g_knockback;
vmCvar_t g_localClients;
vmCvar_t g_maxGameClients;
vmCvar_t g_maxclients;
vmCvar_t g_motd;
vmCvar_t g_password;
vmCvar_t g_quadfactor;
vmCvar_t g_restarted;
vmCvar_t g_spAwards;
vmCvar_t g_spScores1;
vmCvar_t g_spScores2;
vmCvar_t g_spScores3;
vmCvar_t g_spScores4;
vmCvar_t g_spScores5;
vmCvar_t g_spSkill;
vmCvar_t g_speed;
vmCvar_t g_synchronousClients;
vmCvar_t g_timelimit;
vmCvar_t g_warmup;
vmCvar_t g_weaponRespawn;
int g_warmupDone;
level_locals_t level;
gentity_t g_entities[MAX_GENTITIES];
gclient_t g_clients[MAX_CLIENTS];

static cvarTable_t gameCvarTable[] = {
    {&g_cheats, "sv_cheats", "", 0},
    {NULL, "gamename", "baseq3", 0x44},
    {&g_restarted, "g_restarted", "0", 0x40},
    {NULL, "mapname", "", 0x44},
    {&g_gametype, "g_gametype", "0", 0x24},
    {&g_maxclients, "sv_maxclients", "4", 0x24},
    {&g_maxGameClients, "g_maxGameClients", "0", 0x24},
    {&g_dmflags, "dmflags", "0", 0x4},
    {&g_fraglimit, "fraglimit", "20", 0x404},
    {&g_timelimit, "timelimit", "0", 0x404},
    {&g_capturelimit, "capturelimit", "8", 0x404},
    {&g_synchronousClients, "g_synchronousClients", "0", 0x8},
    {&g_friendlyFire, "g_friendlyFire", "0", 0},
    {&g_forcerespawn, "g_forcerespawn", "5", 0},
    {&g_warmup, "g_warmup", "20", 0},
    {&g_password, "g_password", "", 0x2},
    {&g_speed, "g_speed", "320", 0},
    {&g_gravity, "g_gravity", "800", 0},
    {&g_knockback, "g_knockback", "1000", 0},
    {&g_quadfactor, "g_quadfactor", "3", 0},
    {&g_weaponRespawn, "g_weaponrespawn", "5", 0},
    {&g_inactivity, "g_inactivity", "0", 0},
    {&g_debugMove, "g_debugMove", "0", 0},
    {&g_debugDamage, "g_debugDamage", "0", 0},
    {&g_debugAlloc, "g_debugAlloc", "0", 0},
    {&g_motd, "g_motd", "", 0},
    {&g_blood, "com_blood", "1", 0},
    {&g_allowVote, "g_allowVote", "1", 0},
    {&g_spSkill, "g_spSkill", "2", 0},
    {&g_spScores1, "g_spScores1", "", CVAR_ARCHIVE},
    {&g_spScores2, "g_spScores2", "", CVAR_ARCHIVE},
    {&g_spScores3, "g_spScores3", "", CVAR_ARCHIVE},
    {&g_spScores4, "g_spScores4", "", CVAR_ARCHIVE},
    {&g_spScores5, "g_spScores5", "", CVAR_ARCHIVE},
    {&g_spAwards, "g_spAwards", "", CVAR_ARCHIVE},
    {&g_localClients, "cl_localClients", "1", 0}
};

static int gameCvarTableSize = sizeof(gameCvarTable) / sizeof(gameCvarTable[0]);



void G_Error(const char *fmt, ...) {
    va_list argptr;
    char text[1024];

    va_start(argptr, fmt);
    Q_vsnprintf(text, sizeof(text), fmt, argptr);
    va_end(argptr);
    trap_Error(text);
}

void G_FindTeams(void) {
    gentity_t *e, *e2;
    int i, j;
    int c, c2;

    c = 0;
    c2 = 0;
    for (i = 1, e = g_entities + i; i < level.num_entities; i++, e++) {
        if (!e->inuse)
            continue;
        if (!e->team)
            continue;
        if (e->flags & FL_TEAMSLAVE)
            continue;
        e->teammaster = e;
        c++;
        c2++;
        for (j = i + 1, e2 = e + 1; j < level.num_entities; j++, e2++) {
            if (!e2->inuse)
                continue;
            if (!e2->team)
                continue;
            if (e2->flags & FL_TEAMSLAVE)
                continue;
            if (!strcmp(e->team, e2->team)) {
                c2++;
                e2->teamchain = e->teamchain;
                e->teamchain = e2;
                e2->teammaster = e;
                e2->flags |= FL_TEAMSLAVE;
                if (e2->targetname) {
                    e->targetname = e2->targetname;
                    e2->targetname = NULL;
                }
            }
        }
    }
    G_DPrintf("%i teams with %i entities\n", c, c2);
}

void G_RegisterCvars(void) {
    int i;
    cvarTable_t *cv;

    for (i = 0, cv = gameCvarTable; i < gameCvarTableSize; i++, cv++) {
        trap_Cvar_Register(cv->vmCvar, cv->cvarName, cv->defaultString, cv->cvarFlags);
    }
    if (g_gametype.integer < GT_FFA || g_gametype.integer > GT_CTF) {
        trap_Cvar_Set("g_gametype", "0");
        trap_Cvar_Update(&g_gametype);
    }
}

/* The Dreamcast read engine cvars through pointers; a module must poll its copies. */
void G_UpdateCvars(void) {
    int i;

    for (i = 0; i < gameCvarTableSize; i++) {
        if (gameCvarTable[i].vmCvar) {
            trap_Cvar_Update(gameCvarTable[i].vmCvar);
        }
    }
}

void G_InitGame(int levelTime, int randomSeed, int restart) {
    int i;

    srand(randomSeed);
    G_RegisterCvars();
    memset(&level, 0, sizeof(level));
    level.time = levelTime;
    level.startTime = levelTime;
    level.snd_fry = G_SoundIndex("sound/player/fry.adp");
    G_InitWorldSession();
    memset(g_entities, 0, MAX_GENTITIES * sizeof(g_entities[0]));
    level.gentities = g_entities;
    level.maxclients = g_maxclients.integer;
    memset(g_clients, 0, MAX_CLIENTS * sizeof(g_clients[0]));
    level.clients = g_clients;
    for (i = 0; i < level.maxclients; i++) {
        g_entities[i].client = level.clients + i;
    }
    level.num_entities = MAX_CLIENTS;
    trap_LocateGameData(level.gentities, level.num_entities, sizeof(gentity_t), &level.clients[0].ps, sizeof(level.clients[0]));
    InitBodyQue();
    ClearRegisteredItems();
    G_SpawnEntitiesFromString();
    G_FindTeams();
    G_CheckTeamItems();
    SaveRegisteredItems();
    if (trap_Cvar_VariableIntegerValue("bot_enable")) {
        BotAISetup(restart);
        BotAILoadMap(restart);
        G_InitBots(restart);
    }
}

void G_ShutdownGame(int restart) {
    G_WriteSessionData();
    if (trap_Cvar_VariableIntegerValue("bot_enable")) {
        BotAIShutdown(restart);
    }
    if (restart) {
        trap_SetConfigstring(CS_INTERMISSION, "0");
    }
}


void UpdateTournamentInfo(void) {
    int i;
    gentity_t *player;
    int playerClientNum;
    int n, accuracy, perfect, msglen, buflen;
    char buf[32];
    char msg[256];

    player = NULL;
    for (i = 0; i < level.maxclients; i++) {
        player = &g_entities[i];
        if (!player->inuse)
            continue;
        if (!(player->r.svFlags & SVF_BOT))
            break;
    }
    if (!player || i == level.maxclients)
        return;
    playerClientNum = i;
    CalculateRanks();
    if (level.clients[playerClientNum].sess.sessionTeam == TEAM_SPECTATOR) {
        Com_sprintf(msg, sizeof(msg), "wait 5 ; postgame %i %i 0 0 0 0 0 0", level.numNonSpectatorClients, playerClientNum);
    } else {
        if (player->client->ps.persistant[PERS_ACCURACY_SHOTS]) {
            accuracy = player->client->ps.persistant[PERS_ACCURACY_HITS] * 100 / player->client->ps.persistant[PERS_ACCURACY_SHOTS];
        } else {
            accuracy = 0;
        }
        perfect = (level.clients[playerClientNum].ps.persistant[PERS_RANK] == 0 && player->client->ps.persistant[PERS_KILLED] == 0) ? 1 : 0;
        Com_sprintf(msg, sizeof(msg), "wait 5 ; postgame %i %i %i %i %i %i %i %i", level.numNonSpectatorClients, playerClientNum, accuracy,
            player->client->ps.persistant[PERS_IMPRESSIVE_COUNT], player->client->ps.persistant[PERS_EXCELLENT_COUNT],
            player->client->ps.persistant[PERS_GAUNTLET_FRAG_COUNT], player->client->ps.persistant[PERS_SCORE], perfect);
    }
    msglen = strlen(msg);
    for (i = 0; i < level.numNonSpectatorClients; i++) {
        n = level.sortedClients[i];
        Com_sprintf(buf, sizeof(buf), " %i %i %i", n, level.clients[n].ps.persistant[PERS_RANK], level.clients[n].ps.persistant[PERS_SCORE]);
        buflen = strlen(buf);
        if ((unsigned long)(msglen + buflen + 1) >= sizeof(msg))
            break;
        strcat(msg, buf);
    }
    Cbuf_AddText(msg);
    Cbuf_AddText("\n");
}

void AddTournamentPlayer(void) {
    int i;
    gclient_t *client;
    gclient_t *nextInLine;

    for (i = 0; i < level.maxclients; i++) {
        if (level.clients[i].pers.connected == CON_CONNECTED) {
            if (!(g_entities[i].r.svFlags & SVF_BOT))
                break;
        }
    }
    if (i >= level.maxclients)
        return;
    nextInLine = NULL;
    for (i = 0; i < level.maxclients; i++) {
        client = &level.clients[i];
        if (client->pers.connected != CON_CONNECTED)
            continue;
        if (client->sess.sessionTeam != TEAM_SPECTATOR)
            continue;
        if (client->sess.spectatorState == SPECTATOR_SCOREBOARD || client->sess.spectatorClient < 0)
            continue;
        if (!nextInLine || client->sess.spectatorTime < nextInLine->sess.spectatorTime)
            nextInLine = client;
    }
    if (!nextInLine)
        return;
    level.warmupTime = -1;
    SetTeam(&g_entities[nextInLine - level.clients], "f");
}

void RemoveTournamentLoser(void) {
    int clientNum;

    if (level.numPlayingClients != 2)
        return;
    clientNum = level.sortedClients[1];
    if (level.clients[clientNum].pers.connected != CON_CONNECTED)
        return;
    SetTeam(&g_entities[clientNum], "s");
}

void AdjustTournamentScores(void) {
    int clientNum;

    clientNum = level.sortedClients[0];
    if (level.clients[clientNum].pers.connected == CON_CONNECTED) {
        level.clients[clientNum].sess.wins++;
        ClientUserinfoChanged(clientNum);
    }
    clientNum = level.sortedClients[1];
    if (level.clients[clientNum].pers.connected == CON_CONNECTED) {
        level.clients[clientNum].sess.losses++;
        ClientUserinfoChanged(clientNum);
    }
}

int SortRanks(const void *a, const void *b) {
    gclient_t *ca, *cb;

    ca = &level.clients[*(int *)a];
    cb = &level.clients[*(int *)b];
    if (ca->sess.spectatorState == SPECTATOR_SCOREBOARD || ca->sess.spectatorClient < 0)
        return 1;
    if (cb->sess.spectatorState == SPECTATOR_SCOREBOARD || cb->sess.spectatorClient < 0)
        return -1;
    if (ca->pers.connected == CON_CONNECTING)
        return 1;
    if (cb->pers.connected == CON_CONNECTING)
        return -1;
    if (ca->sess.sessionTeam == TEAM_SPECTATOR && cb->sess.sessionTeam == TEAM_SPECTATOR) {
        if (ca->sess.spectatorTime < cb->sess.spectatorTime)
            return -1;
        if (ca->sess.spectatorTime > cb->sess.spectatorTime)
            return 1;
        return 0;
    }
    if (ca->sess.sessionTeam == TEAM_SPECTATOR)
        return 1;
    if (cb->sess.sessionTeam == TEAM_SPECTATOR)
        return -1;
    if (ca->ps.persistant[PERS_SCORE] > cb->ps.persistant[PERS_SCORE])
        return -1;
    if (ca->ps.persistant[PERS_SCORE] < cb->ps.persistant[PERS_SCORE])
        return 1;
    return 0;
}


void CalculateRanks(void) {
    int i;
    int rank;
    int score;
    int newScore;
    gclient_t *cl;

    level.follow1 = -1;
    level.follow2 = -1;
    level.numConnectedClients = 0;
    level.numNonSpectatorClients = 0;
    level.numPlayingClients = 0;
    level.numVotingClients = 0;
    for (i = 0; i < level.maxclients; i++) {
        if (level.clients[i].pers.connected != CON_DISCONNECTED) {
            level.sortedClients[level.numConnectedClients] = i;
            level.numConnectedClients++;
            if (level.clients[i].sess.sessionTeam != TEAM_SPECTATOR) {
                level.numNonSpectatorClients++;
                if (level.clients[i].pers.connected == CON_CONNECTED) {
                    level.numPlayingClients++;
                    if (!(g_entities[i].r.svFlags & SVF_BOT)) {
                        level.numVotingClients++;
                    }
                    if (level.follow1 == -1) {
                        level.follow1 = i;
                    } else if (level.follow2 == -1) {
                        level.follow2 = i;
                    }
                }
            }
        }
    }
    qsort(level.sortedClients, level.numConnectedClients, sizeof(level.sortedClients[0]), SortRanks);
    if (g_gametype.integer >= GT_TEAM) {
        for (i = 0; i < level.numConnectedClients; i++) {
            cl = &level.clients[level.sortedClients[i]];
            if (level.teamScores[TEAM_RED] == level.teamScores[TEAM_BLUE]) {
                cl->ps.persistant[PERS_RANK] = 2;
            } else if (level.teamScores[TEAM_RED] > level.teamScores[TEAM_BLUE]) {
                cl->ps.persistant[PERS_RANK] = 0;
            } else {
                cl->ps.persistant[PERS_RANK] = 1;
            }
        }
    } else {
        rank = -1;
        score = 0;
        for (i = 0; i < level.numPlayingClients; i++) {
            cl = &level.clients[level.sortedClients[i]];
            newScore = cl->ps.persistant[PERS_SCORE];
            if (i == 0 || newScore != score) {
                rank = i;
                level.clients[level.sortedClients[i]].ps.persistant[PERS_RANK] = rank;
            } else {
                level.clients[level.sortedClients[i - 1]].ps.persistant[PERS_RANK] = rank | RANK_TIED_FLAG;
                level.clients[level.sortedClients[i]].ps.persistant[PERS_RANK] = rank | RANK_TIED_FLAG;
            }
            score = newScore;
            if (g_gametype.integer == GT_SINGLE_PLAYER && level.numPlayingClients == 1) {
                level.clients[level.sortedClients[i]].ps.persistant[PERS_RANK] = rank | RANK_TIED_FLAG;
            }
        }
    }
    if (g_gametype.integer >= GT_TEAM) {
        trap_SetConfigstring(CS_SCORES1, va("%i", level.teamScores[TEAM_RED]));
        trap_SetConfigstring(CS_SCORES2, va("%i", level.teamScores[TEAM_BLUE]));
    } else {
        if (level.numConnectedClients == 0) {
            trap_SetConfigstring(CS_SCORES1, va("%i", SCORE_NOT_PRESENT));
            trap_SetConfigstring(CS_SCORES2, va("%i", SCORE_NOT_PRESENT));
        } else if (level.numConnectedClients == 1) {
            trap_SetConfigstring(CS_SCORES1, va("%i", level.clients[level.sortedClients[0]].ps.persistant[PERS_SCORE]));
            trap_SetConfigstring(CS_SCORES2, va("%i", SCORE_NOT_PRESENT));
        } else {
            trap_SetConfigstring(CS_SCORES1, va("%i", level.clients[level.sortedClients[0]].ps.persistant[PERS_SCORE]));
            trap_SetConfigstring(CS_SCORES2, va("%i", level.clients[level.sortedClients[1]].ps.persistant[PERS_SCORE]));
        }
    }
    CheckExitRules();
    if (level.intermissiontime) {
        SendScoreboardMessageToAllClients();
    }
}

void SendScoreboardMessageToAllClients(void) {
    int i;

    for (i = 0; i < level.maxclients; i++) {
        if (level.clients[i].pers.connected == CON_CONNECTED) {
            DeathmatchScoreboardMessage(g_entities + i);
        }
    }
}

void MoveClientToIntermission(gentity_t *ent) {
    if (ent->client->sess.spectatorState == SPECTATOR_FOLLOW) {
        StopFollowing(ent);
    }
    VectorCopy(level.intermission_origin, ent->s.origin);
    VectorCopy(level.intermission_origin, ent->client->ps.origin);
    VectorCopy(level.intermission_angle, ent->client->ps.viewangles);
    ent->client->ps.pm_type = PM_INTERMISSION;
    memset(ent->client->ps.powerups, 0, sizeof(ent->client->ps.powerups));
    ent->client->ps.eFlags = 0;
    ent->s.eFlags = 0;
    ent->s.eType = ET_GENERAL;
    ent->s.modelindex = 0;
    ent->s.loopSound = 0;
    ent->s.event = 0;
    ent->r.contents = 0;
}

void FindIntermissionPoint(void) {
    gentity_t *ent, *target;
    vec3_t dir;

    ent = G_Find(NULL, FOFS(classname), "info_player_intermission");
    if (!ent) {
        SelectSpawnPoint(vec3_origin, level.intermission_origin, level.intermission_angle);
    } else {
        VectorCopy(ent->s.origin, level.intermission_origin);
        VectorCopy(ent->s.angles, level.intermission_angle);
        if (ent->target) {
            target = G_PickTarget(ent->target);
            if (target) {
                VectorSubtract(target->s.origin, level.intermission_origin, dir);
                vectoangles(dir, level.intermission_angle);
            }
        }
    }
}

void BeginIntermission(void) {
    int i;
    gentity_t *client;

    if (level.intermissiontime)
        return;
    if (g_gametype.integer == GT_TOURNAMENT)
        AdjustTournamentScores();
    level.intermissiontime = level.time;
    FindIntermissionPoint();
    for (i = 0; i < level.maxclients; i++) {
        client = g_entities + i;
        if (!client->inuse)
            continue;
        if (client->health <= 0) {
            respawn(client);
        }
        MoveClientToIntermission(client);
    }
    SendScoreboardMessageToAllClients();
    trap_SetConfigstring(CS_INTERMISSION, "2");
}

void ExitLevel(void) {
    int i;
    char *nextmap;

    if (g_gametype.integer == GT_TOURNAMENT) {
        if (!level.restarted) {
            RemoveTournamentLoser();
            Cbuf_AddText("map_restart\n");
            level.restarted = qtrue;
            level.changemap = NULL;
            level.intermissiontime = 0;
        }
        return;
    }
    level.changemap = NULL;
    level.intermissiontime = 0;
    nextmap = Cvar_VariableString("nextmap");
    if (!Q_stricmp(nextmap, Cvar_VariableString("mapname"))) {
        Cbuf_AddText("map_restart\n");
        level.restarted = qtrue;
        return;
    }
    Cbuf_AddText(va("map %s\n", nextmap));
    G_WriteSessionData();
    for (i = 0; i < g_maxclients.integer; i++) {
        if (level.clients[i].pers.connected == CON_CONNECTED) {
            level.clients[i].pers.connected = CON_CONNECTING;
        }
    }
}

void G_LogPrintf(const char *fmt, ...) {
    (void)fmt;
}

void LogExit(void) {
    trap_SetConfigstring(CS_INTERMISSION, "1");
    level.intermissionQueued = level.time;
}

void CheckIntermissionExit(void) {
    int ready, notReady;
    int i;
    gclient_t *cl;
    int readyMask;

    if (g_gametype.integer == GT_SINGLE_PLAYER)
        return;
    ready = 0;
    notReady = 0;
    readyMask = 0;
    for (i = 0; i < g_maxclients.integer; i++) {
        cl = level.clients + i;
        /* The DC code keeps this compare but not its continue. */
        if (cl->pers.connected != CON_CONNECTED) {
        }
        if (g_entities[cl->ps.clientNum].r.svFlags & SVF_BOT)
            continue;
        if (cl->readyToExit) {
            ready++;
            if (i < 16)
                readyMask |= 1 << i;
        } else {
            notReady++;
        }
    }
    for (i = 0; i < g_maxclients.integer; i++) {
        cl = level.clients + i;
        if (cl->pers.connected != CON_CONNECTED)
            continue;
        cl->ps.stats[STAT_CLIENTS_READY] = readyMask;
    }
    if (level.time < level.intermissiontime + 5000)
        return;
    if (!ready) {
        level.readyToExit = qfalse;
        return;
    }
    if (!notReady) {
        ExitLevel();
        return;
    }
    if (!level.readyToExit) {
        level.readyToExit = qtrue;
        level.exitTime = level.time;
    }
    if (level.time < level.exitTime + 10000)
        return;
    ExitLevel();
}

qboolean ScoreIsTied(void) {
    int a, b;

    if (level.numPlayingClients < 2)
        return qfalse;
    if (g_gametype.integer >= GT_TEAM) {
        return level.teamScores[TEAM_RED] == level.teamScores[TEAM_BLUE];
    }
    a = level.clients[level.sortedClients[0]].ps.persistant[PERS_SCORE];
    b = level.clients[level.sortedClients[1]].ps.persistant[PERS_SCORE];
    return a == b;
}

void CheckExitRules(void) {
    int i;
    gclient_t *cl;

    if (level.intermissiontime) {
        CheckIntermissionExit();
        return;
    }
    if (level.intermissionQueued) {
        if (level.time - level.intermissionQueued >= INTERMISSION_DELAY_TIME) {
            level.intermissionQueued = 0;
            if (g_gametype.integer == GT_SINGLE_PLAYER) {
                UpdateTournamentInfo();
            }
            BeginIntermission();
        }
        return;
    }
    if (g_timelimit.integer && !level.warmupTime) {
        if (level.time - level.startTime >= g_timelimit.integer * 60000) {
            if (g_gametype.integer != GT_CTF && ScoreIsTied())
                return;
            trap_SendServerCommand(-1, "print \"Timelimit hit.\n\"");
            LogExit();
            return;
        }
    }
    if (level.numPlayingClients < 2)
        return;
    if (g_gametype.integer != GT_CTF && g_fraglimit.integer) {
        if (level.teamScores[TEAM_RED] >= g_fraglimit.integer) {
            trap_SendServerCommand(-1, "print \"Red hit the fraglimit.\n\"");
            LogExit();
            return;
        }
        if (level.teamScores[TEAM_BLUE] >= g_fraglimit.integer) {
            trap_SendServerCommand(-1, "print \"Blue hit the fraglimit.\n\"");
            LogExit();
            return;
        }
        for (i = 0; i < g_maxclients.integer; i++) {
            cl = level.clients + i;
            if (cl->pers.connected != CON_CONNECTED)
                continue;
            if (cl->sess.sessionTeam != TEAM_FREE)
                continue;
            if (cl->ps.persistant[PERS_SCORE] >= g_fraglimit.integer) {
                LogExit();
                trap_SendServerCommand(-1, va("print \"%s^7 hit the fraglimit.\n\"", cl->pers.netname));
                return;
            }
        }
    }
    if (g_gametype.integer == GT_CTF && g_capturelimit.integer) {
        if (level.teamScores[TEAM_RED] >= g_capturelimit.integer) {
            trap_SendServerCommand(-1, "print \"Red hit the capturelimit.\n\"");
            LogExit();
            return;
        }
        if (level.teamScores[TEAM_BLUE] >= g_capturelimit.integer) {
            trap_SendServerCommand(-1, "print \"Blue hit the capturelimit.\n\"");
            LogExit();
            return;
        }
    }
}

void CheckTournament(void) {
    if (g_gametype.integer != GT_TOURNAMENT)
        return;
    if (level.numConnectedClients == 0)
        return;
    if (level.intermissiontime)
        return;
    if (level.numPlayingClients < 2) {
        AddTournamentPlayer();
    }
    if (level.numPlayingClients != 2) {
        if (level.warmupTime != -1) {
            trap_SetConfigstring(CS_WARMUP, va("%i", level.warmupTime = -1));
        }
        return;
    }
    if (level.warmupTime != -1 && !g_warmupDone) {
        trap_SetConfigstring(CS_WARMUP, va("%i", level.warmupTime = -1));
        return;
    }
    if (level.warmupTime == 0)
        return;
    if (level.warmupTime == -1) {
        if (level.numPlayingClients == 2) {
            if (g_warmup.integer) {
                level.warmupTime = level.time + g_warmup.integer * 1000;
            } else {
                level.warmupTime = 0;
            }
            trap_SetConfigstring(CS_WARMUP, va("%i", level.warmupTime));
            g_warmupDone = 1;
        }
        return;
    }
    if (level.time > level.warmupTime) {
        level.warmupTime += 10000;
        trap_Cvar_Set("g_restarted", "1");
        trap_SendConsoleCommand(EXEC_APPEND, "map_restart\n");
        level.restarted = qtrue;
    }
}

void CheckVote(void) {
    if (!level.voteTime)
        return;
    if (level.time - level.voteTime >= VOTE_TIME) {
        trap_SendServerCommand(-1, "print \"Vote failed.\n\"");
    } else {
        if (level.voteYes > level.numVotingClients / 2) {
            trap_SendServerCommand(-1, "print \"Vote passed.\n\"");
            trap_SendConsoleCommand(EXEC_APPEND, va("%s\n", level.voteString));
        } else if (level.voteNo >= level.numVotingClients / 2) {
            trap_SendServerCommand(-1, "print \"Vote failed.\n\"");
        } else {
            return;
        }
    }
    level.voteTime = 0;
    trap_SetConfigstring(CS_VOTE_TIME, "");
}

void G_RunThink(gentity_t *ent) {
    float thinktime;

    thinktime = ent->nextthink;
    if (thinktime <= 0)
        return;
    if (thinktime > level.time)
        return;
    ent->nextthink = 0;
    if (!ent->think)
        G_Error("NULL ent->think");
    ent->think(ent);
}

void G_RunFrame(int levelTime) {
    int i;
    gentity_t *ent;

    if (level.restarted)
        return;
    level.framenum++;
    level.previousTime = level.time;
    level.time = levelTime;
    G_UpdateCvars();
    ent = &g_entities[0];
    for (i = 0; i < level.num_entities; i++, ent++) {
        if (!ent->inuse)
            continue;
        if (level.time - ent->eventTime > EVENT_VALID_MSEC) {
            if (ent->s.event) {
                ent->s.event = 0;
                if (ent->client) {
                    ent->client->ps.externalEvent = 0;
                    ent->client->ps.events[0] = 0;
                    ent->client->ps.events[1] = 0;
                }
            }
            if (ent->freeAfterEvent) {
                G_FreeEntity(ent);
                continue;
            } else if (ent->unlinkAfterEvent) {
                ent->unlinkAfterEvent = qfalse;
                trap_UnlinkEntity(ent);
            }
        }
        if (ent->freeAfterEvent)
            continue;
        if (!ent->r.linked && ent->neverFree)
            continue;
        if (ent->s.eType == ET_MISSILE) {
            G_RunMissile(ent);
            continue;
        }
        if (ent->s.eType == ET_ITEM || ent->physicsObject) {
            G_RunItem(ent);
            continue;
        }
        if (ent->s.eType == ET_MOVER) {
            G_RunMover(ent);
            continue;
        }
        if (i < MAX_CLIENTS) {
            G_RunClient(ent);
            continue;
        }
        G_RunThink(ent);
    }
    ent = &g_entities[0];
    for (i = 0; i < level.maxclients; i++, ent++) {
        if (ent->inuse) {
            ClientEndFrame(ent);
        }
    }
    CheckTournament();
    CheckExitRules();
    CheckTeamStatus();
    CheckVote();
}

Q_EXPORT intptr_t vmMain(int command, int arg0, int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8, int arg9, int arg10, int arg11) {
    switch (command) {
    case GAME_INIT:
        G_InitGame(arg0, arg1, arg2);
        return 0;
    case GAME_SHUTDOWN:
        G_ShutdownGame(arg0);
        return 0;
    case GAME_CLIENT_CONNECT:
        return (intptr_t)ClientConnect(arg0, arg1, arg2);
    case GAME_CLIENT_THINK:
        ClientThink(arg0);
        return 0;
    case GAME_CLIENT_USERINFO_CHANGED:
        ClientUserinfoChanged(arg0);
        return 0;
    case GAME_CLIENT_DISCONNECT:
        ClientDisconnect(arg0);
        return 0;
    case GAME_CLIENT_BEGIN:
        ClientBegin(arg0);
        return 0;
    case GAME_CLIENT_COMMAND:
        ClientCommand(arg0);
        return 0;
    case GAME_RUN_FRAME:
        G_RunFrame(arg0);
        return 0;
    case GAME_CONSOLE_COMMAND:
        return ConsoleCommand();
    case BOTAI_START_FRAME:
        return BotAIStartFrame(arg0);
    }
    return -1;
}
