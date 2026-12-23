#include "cg_local.h"

void CG_TargetCommand_f(void)
{
    int targetNum;
    char test[4];

    targetNum = fn_8c03fb5a();
    if (!targetNum) {
        return;
    }

    trap_Argv(1, test, 4);
    trap_SendConsoleCommand(va("gc %i %i", targetNum, atoi(test)));
}

void CG_TellTarget_f(void)
{
    int clientNum;
    char command[128];
    char message[128];
    int i, local;

    clientNum = fn_8c03fb5a();
    if (clientNum == -1) {
        return;
    }

    trap_Args(message, 128);
    Com_sprintf(command, 128, "tell %i %s", clientNum, message);
    local = 0;
    for (i = 0; i < MAX_SPLIT; i++) {
        if (dc_cl.local[i].state == CA_ACTIVE) {
            local = i;
            break;
        }
    }
    trap_SendClientCommand(command);
}

void CG_TellAttacker_f(void)
{
    int clientNum;
    char command[128];
    char message[128];
    int i, local;

    clientNum = fn_8c03fb72();
    if (clientNum == -1) {
        return;
    }

    trap_Args(message, 128);
    Com_sprintf(command, 128, "tell %i %s", clientNum, message);
    local = 0;
    for (i = 0; i < MAX_SPLIT; i++) {
        if (dc_cl.local[i].state == CA_ACTIVE) {
            local = i;
            break;
        }
    }
    trap_SendClientCommand(command);
}

void CG_Who_f(void)
{
    int i;
    char *name;

    for (i = 0; i < MAX_SPLIT; i++) {
        if (cgs.clientinfo[i].infoValid) {
            name = cgs.clientinfo[i].name;
        } else {
            name = "";
        }
        Com_Printf("^5Player %d: ^7%s\n", i + 1, name);
    }
}

void CG_SayTo_f(void)
{
    char *cmd;
    int clientNum;
    char command[128];
    char message[128];
    int i, local;

    cmd = GetArg(0);
    if (*cmd == '\\') {
        cmd++;
    }
    clientNum = cmd[3] - '1';
    if (clientNum < 0 || clientNum > 3 || cmd[4] != '\0') {
        return;
    }

    trap_Args(message, 128);
    Com_sprintf(command, 128, "tell %i %s", clientNum, message);
    local = 0;
    for (i = 0; i < MAX_SPLIT; i++) {
        if (dc_cl.local[i].state == CA_ACTIVE) {
            local = i;
            break;
        }
    }
    trap_SendClientCommand(command);
}

// On the console the client's input code called these directly.
static void WeapNext_f(void) { CG_NextWeapon_f(dc_viewClient[dc_view]); }
static void WeapPrev_f(void) { CG_PrevWeapon_f(dc_viewClient[dc_view]); }
static void Weapon_f(void) { CG_Weapon_f(dc_viewClient[dc_view], atoi(GetArg(1))); }
static void ZoomDown_f(void) { CG_ZoomDown_f(g_client); }
static void ZoomUp_f(void) { CG_ZoomUp_f(g_client); }
static void ScoresDown_f(void) { fn_8c0466a4(g_client); }
static void ScoresUp_f(void) { fn_8c0466e4(g_client); }

consoleCommand_t commands[] = {
    { "weapnext", WeapNext_f },
    { "weapprev", WeapPrev_f },
    { "weapon", Weapon_f },
    { "+zoom", ZoomDown_f },
    { "-zoom", ZoomUp_f },
    { "+scores", ScoresDown_f },
    { "-scores", ScoresUp_f },
    { "tell_target", CG_TellTarget_f },
    { "tell_attacker", CG_TellAttacker_f },
    { "say", NULL },
    { "say_team", NULL },
    { "who", CG_Who_f },
    { "say1", CG_SayTo_f },
    { "say2", CG_SayTo_f },
    { "say3", CG_SayTo_f },
    { "say4", CG_SayTo_f },
    { "tcmd", CG_TargetCommand_f },
    { "kill", NULL },
    { "give", NULL },
    { "god", NULL },
    { "notarget", NULL },
    { "noclip", NULL },
    { "team", NULL },
    { "follow", NULL },
    { "vote", NULL },
    { "callvote", NULL }
};

void CG_InitConsoleCommands(void)
{
    int i;

    for (i = 0; (unsigned int)i < sizeof(commands) / sizeof(commands[0]); i++) {
        trap_AddCommand(commands[i].cmd);
    }
}

qboolean DC_ConsoleCommand(void)
{
    int i;
    const char *cmd = GetArg(0);

    if (!g_client || !g_client->snap) {
        return qfalse;
    }
    for (i = 0; i < (int)ARRAY_LEN(commands); i++) {
        if (!Q_stricmp(cmd, commands[i].cmd)) {
            if (!commands[i].function) {
                return qfalse;
            }
            commands[i].function();
            return qtrue;
        }
    }
    return qfalse;
}
