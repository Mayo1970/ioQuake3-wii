/* g_svcmds.c; the DC build keeps only entitylist, forceteam and addbot. */
#include "g_local.h"

void Svcmd_EntityList_f(void) {
    int e;
    gentity_t *check;

    check = g_entities + 1;
    for (e = 1; e < level.num_entities; e++, check++) {
        if (!check->inuse) {
            continue;
        }
        G_DPrintf("%3i:", e);
        switch (check->s.eType) {
        case ET_GENERAL:
            G_DPrintf("ET_GENERAL          ");
            break;
        case ET_PLAYER:
            G_DPrintf("ET_PLAYER           ");
            break;
        case ET_ITEM:
            G_DPrintf("ET_ITEM             ");
            break;
        case ET_MISSILE:
            G_DPrintf("ET_MISSILE          ");
            break;
        case ET_MOVER:
            G_DPrintf("ET_MOVER            ");
            break;
        case ET_BEAM:
            G_DPrintf("ET_BEAM             ");
            break;
        case ET_PORTAL:
            G_DPrintf("ET_PORTAL           ");
            break;
        case ET_SPEAKER:
            G_DPrintf("ET_SPEAKER          ");
            break;
        case ET_PUSH_TRIGGER:
            G_DPrintf("ET_PUSH_TRIGGER     ");
            break;
        case ET_TELEPORT_TRIGGER:
            G_DPrintf("ET_TELEPORT_TRIGGER ");
            break;
        case ET_INVISIBLE:
            G_DPrintf("ET_INVISIBLE        ");
            break;
        case ET_GRAPPLE:
            G_DPrintf("ET_GRAPPLE          ");
            break;
        default:
            G_DPrintf("%3i                 ", check->s.eType);
            break;
        }

        if (check->classname) {
            G_DPrintf("%s", check->classname);
        }
        G_DPrintf("\n");
    }
}

gclient_t *ClientForString(const char *s) {
    gclient_t *cl;
    int i;
    int idnum;

    if (s[0] >= '0' && s[0] <= '9') {
        idnum = atoi(s);
        if (idnum < 0 || idnum >= level.maxclients) {
            G_DPrintf("Bad client slot: %i\n", idnum);
            return NULL;
        }

        cl = &level.clients[idnum];
        if (cl->pers.connected == CON_DISCONNECTED) {
            G_DPrintf("Client %i is not connected\n", idnum);
            return NULL;
        }
        return cl;
    }

    for (i = 0; i < level.maxclients; i++) {
        cl = &level.clients[i];
        if (cl->pers.connected == CON_DISCONNECTED) {
            continue;
        }
        if (!Q_stricmp(cl->pers.netname, s)) {
            return cl;
        }
    }

    G_DPrintf("User %s is not on the server\n", s);

    return NULL;
}

void Svcmd_ForceTeam_f(void) {
    gclient_t *cl;
    char str[MAX_TOKEN_CHARS];

    trap_Argv(1, str, sizeof(str));
    cl = ClientForString(str);
    if (!cl) {
        return;
    }

    trap_Argv(2, str, sizeof(str));
    SetTeam(&g_entities[cl - level.clients], str);
}

qboolean ConsoleCommand(void) {
    char cmd[MAX_TOKEN_CHARS];

    trap_Argv(0, cmd, sizeof(cmd));

    if (Q_stricmp(cmd, "entitylist") == 0) {
        Svcmd_EntityList_f();
        return qtrue;
    }

    if (Q_stricmp(cmd, "forceteam") == 0) {
        Svcmd_ForceTeam_f();
        return qtrue;
    }

    if (Q_stricmp(cmd, "addbot") == 0) {
        Svcmd_AddBot_f();
        return qtrue;
    }

    return qfalse;
}
