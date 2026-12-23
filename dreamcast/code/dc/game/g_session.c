/* g_session.c; the DC build saves six session fields and picks teams from the model name. */
#include "g_local.h"

void G_WriteClientSessionData(gclient_t *client) {
    const char *s;
    const char *var;

    s = va("%i %i %i %i %i %i",
           client->sess.sessionTeam,
           client->sess.spectatorTime,
           client->sess.spectatorState,
           client->sess.spectatorClient,
           client->sess.wins,
           client->sess.losses
          );

    var = va("session%i", client - level.clients);

    trap_Cvar_Set(var, s);
}

void G_ReadSessionData(gclient_t *client) {
    char s[MAX_STRING_CHARS];
    const char *var;

    var = va("session%i", client - level.clients);
    trap_Cvar_VariableStringBuffer(var, s, sizeof(s));

    sscanf(s, "%i %i %i %i %i %i",
           &client->sess.sessionTeam,
           &client->sess.spectatorTime,
           &client->sess.spectatorState,
           &client->sess.spectatorClient,
           &client->sess.wins,
           &client->sess.losses
          );
}

void G_InitSessionData(gclient_t *client, char *userinfo) {
    clientSession_t *sess;
    const char *value;
    char *p;

    sess = &client->sess;

    if (g_gametype.integer >= GT_TEAM) {
        value = Info_ValueForKey(userinfo, "team");
        if (value[0] == 'r') {
            sess->sessionTeam = TEAM_RED;
        } else if (value[0] == 'b') {
            sess->sessionTeam = TEAM_BLUE;
        } else {
            value = Info_ValueForKey(userinfo, "model");
            if ((p = strchr(value, '/')) != NULL) {
                if (!Q_stricmp(p + 1, "red")) {
                    sess->sessionTeam = TEAM_RED;
                } else if (!Q_stricmp(p + 1, "blue")) {
                    sess->sessionTeam = TEAM_BLUE;
                }
            } else {
                sess->sessionTeam = PickTeam(client - level.clients);
            }
        }
    } else {
        value = Info_ValueForKey(userinfo, "team");
        if (value[0] == 's') {
            sess->sessionTeam = TEAM_SPECTATOR;
        } else {
            switch (g_gametype.integer) {
            default:
            case GT_FFA:
            case GT_SINGLE_PLAYER:
                if (g_maxGameClients.integer > 0 &&
                    level.numNonSpectatorClients >= g_maxGameClients.integer) {
                    sess->sessionTeam = TEAM_SPECTATOR;
                } else {
                    sess->sessionTeam = TEAM_FREE;
                }
                break;
            case GT_TOURNAMENT:
                if (level.numNonSpectatorClients >= 2) {
                    sess->sessionTeam = TEAM_SPECTATOR;
                } else {
                    sess->sessionTeam = TEAM_FREE;
                }
                break;
            }
        }
    }

    sess->spectatorState = SPECTATOR_FREE;
    sess->spectatorTime = level.time;

    G_WriteClientSessionData(client);
}

void G_InitWorldSession(void) {
    char s[MAX_STRING_CHARS];
    int gt;

    trap_Cvar_VariableStringBuffer("session", s, sizeof(s));
    gt = atoi(s);

    if (g_gametype.integer != gt) {
        level.newSession = qtrue;
    }
}

void G_WriteSessionData(void) {
    int i;

    trap_Cvar_Set("session", va("%i", g_gametype.integer));

    for (i = 0; i < level.maxclients; i++) {
        if (level.clients[i].pers.connected == CON_CONNECTED) {
            G_WriteClientSessionData(&level.clients[i]);
        }
    }
}
