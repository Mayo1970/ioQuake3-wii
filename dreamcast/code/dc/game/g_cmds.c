/* g_cmds.c; the DC build has no give, where or vote commands and no chat log. */
#include "g_local.h"

void DeathmatchScoreboardMessage(gentity_t *ent) {
    char entry[1024];
    char string[1400];
    int stringlength;
    int i, j;
    gclient_t *cl;
    int numSorted;
    int scoreFlags;

    string[0] = 0;
    stringlength = 0;
    scoreFlags = 0;
    numSorted = level.numConnectedClients;
    if (numSorted > 32) {
        numSorted = 32;
    }
    for (i = 0; i < numSorted; i++) {
        int ping;

        cl = &level.clients[level.sortedClients[i]];
        if (cl->pers.connected == CON_CONNECTING) {
            ping = -1;
        } else {
            ping = cl->ps.ping < 999 ? cl->ps.ping : 999;
        }
        Com_sprintf(entry, sizeof(entry), " %i %i %i %i %i %i", level.sortedClients[i], cl->ps.persistant[PERS_SCORE], ping,
            (level.time - cl->pers.enterTime) / 60000, scoreFlags, g_entities[level.sortedClients[i]].s.powerups);
        j = strlen(entry);
        if (stringlength + j > 1024)
            break;
        strcpy(string + stringlength, entry);
        stringlength += j;
    }
    trap_SendServerCommand(ent - g_entities, va("scores %i %i %i%s", i, level.teamScores[TEAM_RED], level.teamScores[TEAM_BLUE], string));
}

void Cmd_Score_f(gentity_t *ent) {
    DeathmatchScoreboardMessage(ent);
}

qboolean CheatsOk(gentity_t *ent) {
    if (!g_cheats.integer) {
        trap_SendServerCommand(ent - g_entities, va("print \"Cheats are not enabled on this server.\n\""));
        return qfalse;
    }
    if (ent->health <= 0) {
        trap_SendServerCommand(ent - g_entities, va("print \"You must be alive to use this command.\n\""));
        return qfalse;
    }
    return qtrue;
}

char *ConcatArgs(int start) {
    int i, c, tlen;
    static char line[MAX_STRING_CHARS];
    int len;
    char arg[MAX_STRING_CHARS];

    len = 0;
    c = trap_Argc();
    for (i = start; i < c; i++) {
        trap_Argv(i, arg, sizeof(arg));
        tlen = strlen(arg);
        if (len + tlen >= MAX_STRING_CHARS - 1) {
            break;
        }
        memcpy(line + len, arg, tlen);
        len += tlen;
        if (i != c - 1) {
            line[len] = ' ';
            len++;
        }
    }
    line[len] = 0;
    return line;
}

void SanitizeString(char *in, char *out) {
    while (*in) {
        if (*in == '^') {
            in += 2;
            continue;
        }
        if (*in < ' ') {
            in++;
            continue;
        }
        *out++ = tolower(*in++);
    }
    *out = 0;
}

int ClientNumberFromString(gentity_t *to, char *s) {
    gclient_t *cl;
    int idnum;
    char s2[MAX_STRING_CHARS];
    char n2[MAX_STRING_CHARS];

    if (s[0] >= '0' && s[0] <= '9') {
        idnum = atoi(s);
        if (idnum < 0 || idnum >= level.maxclients) {
            trap_SendServerCommand(to - g_entities, va("print \"Bad client slot: %i\n\"", idnum));
            return -1;
        }
        cl = &level.clients[idnum];
        if (cl->pers.connected != CON_CONNECTED) {
            trap_SendServerCommand(to - g_entities, va("print \"Client %i is not active\n\"", idnum));
            return -1;
        }
        return idnum;
    }
    SanitizeString(s, s2);
    for (idnum = 0, cl = level.clients; idnum < level.maxclients; idnum++, cl++) {
        if (cl->pers.connected != CON_CONNECTED) {
            continue;
        }
        SanitizeString(cl->pers.netname, n2);
        if (!strcmp(n2, s2)) {
            return idnum;
        }
    }
    trap_SendServerCommand(to - g_entities, va("print \"User %s is not on the server\n\"", s));
    return -1;
}

void Cmd_God_f(gentity_t *ent) {
    char *msg;

    if (!CheatsOk(ent)) {
        return;
    }
    ent->flags ^= FL_GODMODE;
    if (!(ent->flags & FL_GODMODE))
        msg = "godmode OFF\n";
    else
        msg = "godmode ON\n";
    trap_SendServerCommand(ent - g_entities, va("print \"%s\"", msg));
}

void Cmd_Notarget_f(gentity_t *ent) {
    char *msg;

    if (!CheatsOk(ent)) {
        return;
    }
    ent->flags ^= FL_NOTARGET;
    if (!(ent->flags & FL_NOTARGET))
        msg = "notarget OFF\n";
    else
        msg = "notarget ON\n";
    trap_SendServerCommand(ent - g_entities, va("print \"%s\"", msg));
}

void Cmd_Noclip_f(gentity_t *ent) {
    char *msg;

    if (!CheatsOk(ent)) {
        return;
    }
    if (ent->client->noclip) {
        msg = "noclip OFF\n";
    } else {
        msg = "noclip ON\n";
    }
    ent->client->noclip = !ent->client->noclip;
    trap_SendServerCommand(ent - g_entities, va("print \"%s\"", msg));
}

void Cmd_Kill_f(gentity_t *ent) {
    if (ent->client->sess.sessionTeam == TEAM_SPECTATOR) {
        return;
    }
    ent->flags &= ~FL_GODMODE;
    ent->client->ps.stats[STAT_HEALTH] = ent->health = 0;
    player_die(ent, ent, ent, 100000, MOD_SUICIDE);
}

void SetTeam(gentity_t *ent, char *s) {
    int team, oldTeam;
    gclient_t *client;
    int clientNum;
    int specState;
    int specClient;

    client = ent->client;
    clientNum = client - level.clients;
    specClient = 0;
    specState = SPECTATOR_NOT;
    if (!Q_stricmp(s, "scoreboard") || !Q_stricmp(s, "score")) {
        team = TEAM_SPECTATOR;
        specState = SPECTATOR_SCOREBOARD;
    } else if (!Q_stricmp(s, "follow1")) {
        team = TEAM_SPECTATOR;
        specState = SPECTATOR_FOLLOW;
        specClient = -1;
    } else if (!Q_stricmp(s, "follow2")) {
        team = TEAM_SPECTATOR;
        specState = SPECTATOR_FOLLOW;
        specClient = -2;
    } else if (!Q_stricmp(s, "spectator") || !Q_stricmp(s, "s")) {
        team = TEAM_SPECTATOR;
        specState = SPECTATOR_FREE;
        specClient = clientNum;
    } else if (g_gametype.integer >= GT_TEAM) {
        specState = SPECTATOR_NOT;
        if (!Q_stricmp(s, "red") || !Q_stricmp(s, "r")) {
            team = TEAM_RED;
        } else if (!Q_stricmp(s, "blue") || !Q_stricmp(s, "b")) {
            team = TEAM_BLUE;
        } else {
            team = PickTeam(clientNum);
        }
    } else {
        team = TEAM_FREE;
    }
    if (g_gametype.integer == GT_TOURNAMENT && level.numNonSpectatorClients >= 2) {
        team = TEAM_SPECTATOR;
    } else if (g_maxGameClients.integer > 0 && level.numNonSpectatorClients >= g_maxGameClients.integer) {
        team = TEAM_SPECTATOR;
    }
    oldTeam = client->sess.sessionTeam;
    if (team == oldTeam && team != TEAM_SPECTATOR) {
        return;
    }
    client->pers.teamState.state = TEAM_BEGIN;
    if (oldTeam != TEAM_SPECTATOR) {
        ent->flags &= ~FL_GODMODE;
        ent->client->ps.stats[STAT_HEALTH] = ent->health = 0;
        player_die(ent, ent, ent, 100000, MOD_SUICIDE);
    }
    if (client->sess.spectatorState != SPECTATOR_FOLLOW && team == TEAM_SPECTATOR) {
        client->sess.spectatorTime = level.time;
    }
    client->sess.sessionTeam = team;
    client->sess.spectatorState = specState;
    client->sess.spectatorClient = specClient;
    if (team == TEAM_RED) {
        trap_SendServerCommand(-1, va("cp \"%s^7 joined the red team.\n\"", client->pers.netname));
    } else if (team == TEAM_BLUE) {
        trap_SendServerCommand(-1, va("cp \"%s^7 joined the blue team.\n\"", client->pers.netname));
    } else if (team == TEAM_SPECTATOR && oldTeam != TEAM_SPECTATOR) {
        trap_SendServerCommand(-1, va("cp \"%s^7 joined the spectators.\n\"", client->pers.netname));
    } else if (team == TEAM_FREE) {
        trap_SendServerCommand(-1, va("cp \"%s^7 joined the battle.\n\"", client->pers.netname));
    }
    ClientUserinfoChanged(clientNum);
    ClientBegin(clientNum);
}

void StopFollowing(gentity_t *ent) {
    ent->client->ps.persistant[PERS_TEAM] = TEAM_SPECTATOR;
    ent->client->sess.sessionTeam = TEAM_SPECTATOR;
    ent->client->sess.spectatorState = SPECTATOR_FREE;
    ent->r.svFlags &= ~SVF_BOT;
    ent->client->ps.clientNum = ent - g_entities;
}

void Cmd_Team_f(gentity_t *ent) {
    int oldTeam;
    char s[MAX_TOKEN_CHARS];

    if (trap_Argc() != 2) {
        oldTeam = ent->client->sess.sessionTeam;
        switch (oldTeam) {
        case TEAM_BLUE:
            trap_SendServerCommand(ent - g_entities, "print \"Blue team\n\"");
            break;
        case TEAM_RED:
            trap_SendServerCommand(ent - g_entities, "print \"Red team\n\"");
            break;
        case TEAM_FREE:
            trap_SendServerCommand(ent - g_entities, "print \"Free team\n\"");
            break;
        case TEAM_SPECTATOR:
            trap_SendServerCommand(ent - g_entities, "print \"Spectator team\n\"");
            break;
        }
        return;
    }
    if (g_gametype.integer == GT_TOURNAMENT && ent->client->sess.sessionTeam == TEAM_FREE) {
        ent->client->sess.losses++;
    }
    trap_Argv(1, s, sizeof(s));
    SetTeam(ent, s);
}

void Cmd_Follow_f(gentity_t *ent) {
    int i;
    char arg[MAX_TOKEN_CHARS];

    if (trap_Argc() != 2) {
        if (ent->client->sess.spectatorState == SPECTATOR_FOLLOW) {
            StopFollowing(ent);
        }
        return;
    }
    trap_Argv(1, arg, sizeof(arg));
    i = ClientNumberFromString(ent, arg);
    if (i == -1) {
        return;
    }
    if (&level.clients[i] == ent->client) {
        return;
    }
    if (level.clients[i].sess.sessionTeam == TEAM_SPECTATOR) {
        return;
    }
    if (g_gametype.integer == GT_TOURNAMENT && ent->client->sess.sessionTeam == TEAM_FREE) {
        ent->client->sess.losses++;
    }
    if (ent->client->sess.sessionTeam != TEAM_SPECTATOR) {
        SetTeam(ent, "spectator");
    }
    ent->client->sess.spectatorState = SPECTATOR_FOLLOW;
    ent->client->sess.spectatorClient = i;
}

void Cmd_FollowCycle_f(gentity_t *ent, int dir) {
    int clientnum;
    int original;

    if (g_localClients.integer > 1) {
        SetTeam(ent, "s");
        return;
    }
    if (dir != 1 && dir != -1) {
        dir = 1;
    }
    if (g_gametype.integer == GT_TOURNAMENT && ent->client->sess.sessionTeam == TEAM_FREE) {
        ent->client->sess.losses++;
    }
    if (ent->client->sess.spectatorState == SPECTATOR_NOT) {
        SetTeam(ent, "spectator");
    }
    clientnum = ent->client->sess.spectatorClient;
    original = clientnum;
    do {
        clientnum += dir;
        if (clientnum >= level.maxclients) {
            clientnum = 0;
        }
        if (clientnum < 0) {
            clientnum = level.maxclients - 1;
        }
        if (clientnum == ent - g_entities) {
            SetTeam(ent, "s");
            break;
        }
        if (level.clients[clientnum].pers.connected != CON_CONNECTED) {
            continue;
        }
        if (level.clients[clientnum].sess.sessionTeam == TEAM_SPECTATOR) {
            continue;
        }
        ent->client->sess.spectatorClient = clientnum;
        ent->client->sess.spectatorState = SPECTATOR_FOLLOW;
        break;
    } while (clientnum != original);
}

void G_SayTo(gentity_t *ent, gentity_t *other, int mode, int color, const char *name, const char *message) {
    if (!other) {
        return;
    }
    if (!other->inuse) {
        return;
    }
    if (!other->client) {
        return;
    }
    if (mode == SAY_TEAM && !OnSameTeam(ent, other)) {
        return;
    }
    if (g_gametype.integer == GT_TOURNAMENT && other->client->sess.sessionTeam == TEAM_FREE && ent->client->sess.sessionTeam != TEAM_FREE) {
        return;
    }
    trap_SendServerCommand(other - g_entities, va("%s \"%s^%c%s\"", mode == SAY_TEAM ? "tchat" : "chat", name, color, message));
}

void G_Say(gentity_t *ent, gentity_t *target, int mode, const char *chatText) {
    int j;
    gentity_t *other;
    int color;
    char name[64];
    char text[MAX_SAY_TEXT];
    char location[64];

    if (g_gametype.integer < GT_TEAM && mode == SAY_TEAM) {
        mode = SAY_ALL;
    }
    switch (mode) {
    default:
    case SAY_ALL:
        Com_sprintf(name, sizeof(name), "^7%s^7: ", ent->client->pers.netname);
        color = '2';
        break;
    case SAY_TEAM:
        if (Team_GetLocationMsg(ent, location, sizeof(location)))
            Com_sprintf(name, sizeof(name), "^7(%s^7) (%s): ", ent->client->pers.netname, location);
        else
            Com_sprintf(name, sizeof(name), "^7(%s^7): ", ent->client->pers.netname);
        color = '5';
        break;
    case SAY_TELL:
        if (target && g_gametype.integer >= GT_TEAM && target->client->sess.sessionTeam == ent->client->sess.sessionTeam &&
            Team_GetLocationMsg(ent, location, sizeof(location)))
            Com_sprintf(name, sizeof(name), "^7[%s^7] (%s): ", ent->client->pers.netname, location);
        else
            Com_sprintf(name, sizeof(name), "^7[%s^7]: ", ent->client->pers.netname);
        color = '6';
        break;
    }
    Q_strncpyz(text, chatText, sizeof(text));
    if (target) {
        G_SayTo(ent, target, mode, color, name, text);
        return;
    }
    for (j = 0; j < level.maxclients; j++) {
        other = &g_entities[j];
        G_SayTo(ent, other, mode, color, name, text);
    }
}

void Cmd_Say_f(gentity_t *ent, int mode, qboolean arg0) {
    char *p;

    if (trap_Argc() < 2 && !arg0) {
        return;
    }
    if (arg0) {
        p = ConcatArgs(0);
    } else {
        p = ConcatArgs(1);
    }
    G_Say(ent, NULL, mode, p);
}

void Cmd_Tell_f(gentity_t *ent) {
    int targetNum;
    gentity_t *target;
    char *p;
    char arg[MAX_TOKEN_CHARS];

    if (trap_Argc() < 2) {
        return;
    }
    trap_Argv(1, arg, sizeof(arg));
    targetNum = atoi(arg);
    if (targetNum < 0 || targetNum >= level.maxclients) {
        return;
    }
    target = &g_entities[targetNum];
    if (!target || !target->inuse || !target->client) {
        return;
    }
    p = ConcatArgs(2);
    G_LogPrintf("tell: %s to %s: %s\n", ent->client->pers.netname, target->client->pers.netname, p);
    G_Say(ent, target, SAY_TELL, p);
    G_Say(ent, ent, SAY_TELL, p);
}

static char *gc_orders[] = {
    "hold your position",
    "hold this position",
    "come here",
    "cover me",
    "guard location",
    "search and destroy",
    "report"
};

void Cmd_GameCommand_f(gentity_t *ent) {
    int player;
    int order;
    char str[MAX_TOKEN_CHARS];

    trap_Argv(1, str, sizeof(str));
    player = atoi(str);
    trap_Argv(2, str, sizeof(str));
    order = atoi(str);
    if (player < 0 || player >= MAX_CLIENTS) {
        return;
    }
    if (order < 0 || (unsigned)order >= sizeof(gc_orders) / sizeof(char *)) {
        return;
    }
    G_Say(ent, &g_entities[player], SAY_TELL, gc_orders[order]);
    G_Say(ent, ent, SAY_TELL, gc_orders[order]);
}

void ClientCommand(int clientNum) {
    gentity_t *ent;
    char cmd[MAX_TOKEN_CHARS];

    ent = g_entities + clientNum;
    if (!ent->client) {
        return;
    }
    trap_Argv(0, cmd, sizeof(cmd));
    if (Q_stricmp(cmd, "say") == 0) {
        Cmd_Say_f(ent, SAY_ALL, qfalse);
        return;
    }
    if (Q_stricmp(cmd, "say_team") == 0) {
        Cmd_Say_f(ent, SAY_TEAM, qfalse);
        return;
    }
    if (Q_stricmp(cmd, "tell") == 0) {
        Cmd_Tell_f(ent);
        return;
    }
    if (Q_stricmp(cmd, "score") == 0) {
        Cmd_Score_f(ent);
        return;
    }
    if (level.intermissiontime) {
        return;
    }
    if (Q_stricmp(cmd, "god") == 0)
        Cmd_God_f(ent);
    else if (Q_stricmp(cmd, "notarget") == 0)
        Cmd_Notarget_f(ent);
    else if (Q_stricmp(cmd, "noclip") == 0)
        Cmd_Noclip_f(ent);
    else if (Q_stricmp(cmd, "kill") == 0)
        Cmd_Kill_f(ent);
    else if (Q_stricmp(cmd, "follow") == 0)
        Cmd_Follow_f(ent);
    else if (Q_stricmp(cmd, "follownext") == 0)
        Cmd_FollowCycle_f(ent, 1);
    else if (Q_stricmp(cmd, "followprev") == 0)
        Cmd_FollowCycle_f(ent, -1);
    else if (Q_stricmp(cmd, "team") == 0)
        Cmd_Team_f(ent);
    else if (Q_stricmp(cmd, "gc") == 0)
        Cmd_GameCommand_f(ent);
    /* A constant-false branch, likely a compiled-out command; without it SHC swaps R2 and R3 below. */
    else if (0)
        ;
    else
        trap_SendServerCommand(clientNum, va("print \"unknown cmd %s\n\"", cmd));
}
