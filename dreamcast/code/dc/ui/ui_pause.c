#include "ui_local.h"

// ui_pause.c; the DC pause menu with the game over, vote, team and team orders lists.

static int GameOver_Event(listmenu_t *m);
static int Setup_Event(listmenu_t *m);
static int Orders_Event(listmenu_t *m);
static int CTFOrders_Event(listmenu_t *m);
static int Target_Event(listmenu_t *m);
static int Vote_Event(listmenu_t *m);
static int Restart_Event(listmenu_t *m);
static int Exit_Event(listmenu_t *m);
static int Team_Event(listmenu_t *m);
static int Pause_Event(listmenu_t *m);
static void Pause_Draw(void);
static void Pause_Key(void *item, int key);

static listitem_t targetItems[4];
static char targetNames[4][12];

static listitem_t gameOverItems[] = {
    { "CONTINUE", 0, 0 },
    { "PLAY AGAIN", 0, 0 },
    { "EXIT GAME", 0, 0 }
};
static listmenu_t gameOverMenu = { "GAME OVER", 3, gameOverItems, GameOver_Event };

static listitem_t setupItems[] = {
    { "CONTROLS", 0, 0 },
    { "PLAYER", 0, 0 },
    { "SOUND", 0, 0 },
    { "INTERNET", 0, 0 },
    { "CHEATS!", 0, 0 }
};
static listmenu_t setupMenu = { "SETUP", 5, setupItems, Setup_Event };

static char *ctfOrders[] = {
    "I am the leader",
    "I stop being the leader",
    "%s report",
    "%s cover me",
    "%s roam",
    "%s camp here",
    "%s wait for me",
    "%s where are you?",
    "%s lead the way",
    "%s get enemy flag",
    "%s defend the base",
    "%s go to base"
};

static char *teamOrders[] = {
    "I am the leader",
    "I stop being the leader",
    "%s report",
    "%s cover me",
    "%s roam",
    "%s camp here",
    "%s wait for me",
    "%s where are you?",
    "%s lead the way"
};

static listitem_t ordersItems[] = {
    { "I AM LEADER", 0, 0 },
    { "NOT LEADER", 0, 0 },
    { "REPORT", 0, 0 },
    { "COVER ME", 0, 0 },
    { "ROAM", 0, 0 },
    { "CAMP HERE", 0, 0 },
    { "WAIT FOR ME", 0, 0 },
    { "LOCATION?", 0, 0 },
    { "LEAD ON", 0, 0 }
};
static listmenu_t ordersMenu = { NULL, 9, ordersItems, Orders_Event };

static listitem_t ctfOrdersItems[] = {
    { "I AM LEADER", 0, 0 },
    { "NOT LEADER", 0, 0 },
    { "REPORT", 0, 0 },
    { "COVER ME", 0, 0 },
    { "ROAM", 0, 0 },
    { "CAMP HERE", 0, 0 },
    { "WAIT FOR ME", 0, 0 },
    { "LOCATION?", 0, 0 },
    { "LEAD ON", 0, 0 },
    { "GET FLAG", 0, 0 },
    { "DEFEND BASE", 0, 0 },
    { "GO TO BASE", 0, 0 }
};
static listmenu_t ctfOrdersMenu = { NULL, 12, ctfOrdersItems, CTFOrders_Event };

static listmenu_t targetMenu = { "TEAM ORDERS", 0, targetItems, Target_Event };

static listitem_t yesNoItems[] = {
    { "NO", 0, 0 },
    { "YES", 0, 0 }
};
static listmenu_t voteMenu = { "VOTE", 2, yesNoItems, Vote_Event };
static listmenu_t restartMenu = { "RESTART?", 2, yesNoItems, Restart_Event };
static listmenu_t exitMenu = { "EXIT GAME?", 2, yesNoItems, Exit_Event };

static listitem_t teamItems[] = {
    { "JOIN RED", 0, 0xa02020ff },
    { "JOIN BLUE", 0, 0x2020c0ff },
    { "JOIN GAME", 0, 0 },
    { "SPECTATE", 0, 0 }
};
static listmenu_t teamMenu = { "TEAM", 4, teamItems, Team_Event };

static listitem_t pauseItems[] = {
    { "SETUP", 0, 0 },
    { "CHOOSE TEAM", 0, 0 },
    { "TEAM ORDERS", 0, 0 },
    { "RESTART", 0, 0 },
    { "EXIT GAME", 0, 0 }
};
static listmenu_t pauseMenu = { "PAUSED", 5, pauseItems, Pause_Event };

static menu_t pauseScreen = { 1, 0, NULL, NULL, Pause_Draw, fn_8c0a0852, Pause_Key };

static void ShowOrders(void);
static void ShowCTFOrders(void);
static void ShowTargets(void);
static void ShowTeam(void);

static int GameOver_Event(listmenu_t *m)
{
    switch (m->cursor) {
    case 0:
        g_8c51ef5c = 1;
        fn_8c0a0348();
        break;
    case 1:
        g_8c51ef5c = 2;
        fn_8c0a0348();
        break;
    case 2:
        g_8c51ef5c = 3;
        fn_8c0a0348();
        break;
    }
    return 0;
}

static int Vote_Event(listmenu_t *m)
{
    switch (m->cursor) {
    case 0:
        DC_PlayerCommand("vote n\n");
        fn_8c0a029a();
        break;
    case 1:
        DC_PlayerCommand("vote y\n");
        fn_8c0a029a();
        break;
    }
    return 0;
}

static int Setup_Event(listmenu_t *m)
{
    switch (m->cursor) {
    case 0:
        fn_8c0a84e8(dc_menuPlayer);
        break;
    case 1:
        fn_8c0a6860(dc_menuPlayer);
        break;
    case 2:
        fn_8c0a9588();
        break;
    case 3:
        fn_8c09a114();
        break;
    case 4:
        fn_8c099b14();
        break;
    }
    return 0;
}

static int Restart_Event(listmenu_t *m)
{
    switch (m->cursor) {
    case 0:
        fn_8c0a0348();
        break;
    case 1:
        DC_StopMusic();
        if (DC_IsLocalServer()) {
            trap_Cmd_ExecuteText(EXEC_APPEND, "map_restart\n");
        }
        fn_8c0a0348();
        break;
    }
    return 0;
}

static int Exit_Event(listmenu_t *m)
{
    switch (m->cursor) {
    case 0:
        fn_8c0a0348();
        break;
    case 1:
        fn_8c0a0348();
        fn_8c0a8732(3, fn_8c0a858c, 0);
        break;
    }
    return 0;
}

static int CTFOrders_Event(listmenu_t *m)
{
    int id;
    char message[128];

    switch (m->cursor) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
        id = m->cursor;
        Com_sprintf(message, sizeof(message), ctfOrders[id], ctfOrdersMenu.title);
        DC_PlayerCommand(va("say_team \"%s\"\n", message));
        fn_8c0a0348();
        break;
    }
    return 0;
}

static int Orders_Event(listmenu_t *m)
{
    int id;
    char message[128];

    switch (m->cursor) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        id = m->cursor;
        Com_sprintf(message, sizeof(message), teamOrders[id], ordersMenu.title);
        DC_PlayerCommand(va("say_team \"%s\"\n", message));
        fn_8c0a0348();
        break;
    }
    return 0;
}

static int Target_Event(listmenu_t *m)
{
    switch (m->cursor) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        if (DC_GameType() == 4) {
            ShowCTFOrders();
        } else {
            ShowOrders();
        }
        break;
    }
    return 0;
}

static int Team_Event(listmenu_t *m)
{
    switch (m->cursor) {
    case 0:
        DC_PlayerCommand("team red\n");
        fn_8c0a0348();
        break;
    case 1:
        DC_PlayerCommand("team blue\n");
        fn_8c0a0348();
        break;
    case 2:
        DC_PlayerCommand("team free\n");
        fn_8c0a0348();
        break;
    case 3:
        DC_PlayerCommand("team spectator\n");
        fn_8c0a0348();
        break;
    }
    return 0;
}

static int Pause_Event(listmenu_t *m)
{
    switch (m->cursor) {
    case 0:
        fn_8c0a0202(&setupMenu);
        break;
    case 1:
        ShowTeam();
        break;
    case 2:
        ShowTargets();
        break;
    case 3:
        fn_8c0a0202(&restartMenu);
        break;
    case 4:
        fn_8c0a0202(&exitMenu);
        break;
    }
    return 0;
}

static void Pause_Draw(void)
{
    if (pauseScreen.depth > 0) {
        g_8c525b44[pauseScreen.depth - 1]->draw();
    }
    fn_8c0a0832();
    if (!fn_8c0a0810() && pauseScreen.depth == g_8c525b6c - 1) {
        fn_8c0ae69c(1, -1);
    }
}

static void Pause_Key(void *item, int key)
{
    if (key == 200) {
        trap_Cvar_Set("cl_paused", "0");
    }
}

static void ShowOrders(void)
{
    ordersMenu.title = targetMenu.items[targetMenu.cursor].text;
    fn_8c0a0202(&ordersMenu);
}

static void ShowCTFOrders(void)
{
    ctfOrdersMenu.title = targetMenu.items[targetMenu.cursor].text;
    fn_8c0a0202(&ctfOrdersMenu);
}

static void ShowTargets(void)
{
    uiClientState_t cs;
    int maxclients;
    int playerTeam;
    int team;
    int n;
    int i;
    char info[1024];

    trap_GetClientState(&cs);
    strcpy(targetNames[0], "Everyone");
    n = 1;
    DC_GetConfigString(CS_SERVERINFO, info, sizeof(info));
    maxclients = atoi(Info_ValueForKey(info, "sv_maxclients"));
    DC_GetConfigString(cs.clientNum + CS_PLAYERS, info, sizeof(info));
    playerTeam = *Info_ValueForKey(info, "t");
    for (i = 0; i < maxclients && n < 4; i++) {
        DC_GetConfigString(i + CS_PLAYERS, info, sizeof(info));
        if (i == cs.clientNum) {
            continue;
        }
        team = *Info_ValueForKey(info, "t");
        if (team != playerTeam) {
            continue;
        }
        fn_8c06bdd4(Info_ValueForKey(info, "n"), 12, targetNames[n]);
        n++;
    }
    for (i = 0; i < n; i++) {
        targetMenu.items[i].text = targetNames[i];
    }
    targetMenu.count = n;
    fn_8c0a0202(&targetMenu);
}

static void ShowTeam(void)
{
    teamItems[0].disabled = DC_GameType() < 3;
    teamItems[1].disabled = DC_GameType() < 3;
    teamItems[2].disabled = DC_GameType() >= 3;
    fn_8c0a0202(&teamMenu);
}

void fn_8c0a8e00(void)
{
    fn_8c0a0202(&gameOverMenu);
    fn_8c0ae7a0(&pauseScreen, 0);
}

void fn_8c0a8e14(void)
{
    fn_8c0a0202(&voteMenu);
    if (!cl_paused.integer) {
        fn_8c0ae7a0(&pauseScreen, 0);
    }
}

void fn_8c0a8e78(void)
{
    uiClientState_t cs;
    char info[1024];
    int gametype;
    int local;

    trap_GetClientState(&cs);
    DC_GetConfigString(CS_PLAYERS + cs.clientNum, info, sizeof(info));
    gametype = DC_GameType();
    local = DC_IsLocalServer();
    trap_Cvar_Set("cl_paused", "1");
    g_8c51f0ec = 0;
    fn_8c0a0202(&pauseMenu);
    pauseItems[1].disabled = gametype == GT_TOURNAMENT || gametype == GT_SINGLE_PLAYER;
    pauseItems[2].disabled = gametype < GT_TEAM || atoi(Info_ValueForKey(info, "t")) == TEAM_SPECTATOR;
    pauseItems[3].disabled = !local;
    setupItems[3].disabled = local;
    setupItems[4].disabled = !local;
    fn_8c0ae7a0(&pauseScreen, 0);
}
