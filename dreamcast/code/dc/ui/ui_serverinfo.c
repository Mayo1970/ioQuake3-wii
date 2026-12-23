#include "ui_local.h"

// ui_serverinfo.c; the DC "Internet" server info panel that slides in over the pause screen.

static void ServerInfo_DrawDone(void *item, int focus);
static int ServerInfo_DoneKey(item_t *item, int key);
static void ServerInfo_Draw(void);
static int ServerInfo_Key(int player, int key);

static int g_8c51ec88;
static int g_8c51ec8c;
static char g_8c51ec90[9];
static char g_8c51ec99[35];
static int g_8c51ecbc;
static int g_8c51ecc0;
static int g_8c51ecc4;
static int g_8c51ecc8;
static int g_8c51eccc;

static item_t g_8c108e1c = { 105, 100, 320, 350, 0, (itemEvent_t)ServerInfo_DoneKey, 0, ServerInfo_DrawDone };
static void *g_8c108e3c[] = { &g_8c108e1c };
static menu_t g_8c108e40 = { 1, 1, g_8c108e3c, NULL, ServerInfo_Draw, ServerInfo_Key };

void fn_8c099c08(void)
{
    fn_8c0a029a();
    g_8c51ec88 = -uis.realtime;
}

static void ServerInfo_DrawDone(void *item, int focus)
{
    int x;
    int y;
    unsigned int color;
    int style;

    x = g_8c108e1c.x + g_8c51ec8c;
    y = g_8c108e1c.y;
    if (focus) {
        color = 0xc05900ff;
        style = 24;
    } else {
        color = 0x202020ff;
        style = 8;
    }
    fn_8c0aef24(x, y, &g_8c10d7a8, color, style, "\x08\t\t\t\t\t\t\n");
    fn_8c0aef24(x, y, &g_8c10d7a8, 0xc0c0c0ff, 8, "\x05\x06\x06\x06\x06\x06\x06\x07");
    fn_8c0aef24(x, y + 2, &g_8c10d6e0, 0xc0c0c0ff, 8, "DONE");
}

static int ServerInfo_DoneKey(item_t *item, int key)
{
    switch (item->id) {
    case 100:
        if (key == 100) {
            fn_8c099c08();
        }
        break;
    }
    return -1;
}

static void ServerInfo_Draw(void)
{
    float t;
    int left;
    int right;
    int y;
    int seconds;
    char *text;
    uiClientState_t cs;

    trap_GetClientState(&cs);
    g_8c525b44[g_8c108e40.depth - 1]->draw();
    if (g_8c51ec88 > 0) {
        t = (uis.realtime - g_8c51ec88) * 0.003f;
        if (t > 1.0f) {
            t = 1.0f;
            g_8c51ec88 = 0;
        }
    } else if (g_8c51ec88 < 0) {
        t = 1 - (uis.realtime + g_8c51ec88) * 0.003f;
        if (t < 0) {
            g_8c51ec88 = 0;
            fn_8c0ae69c(1, -1);
            return;
        }
    } else {
        t = 1.0f;
    }
    g_8c51ec8c = 595 - t * 595;
    fn_8c09fecc(g_8c51ec8c + 45, 112, 550, 255, "Internet");
    left = g_8c51ec8c + 315;
    right = g_8c51ec8c + 325;
    y = 125;
    fn_8c0aef24(g_8c51ec8c + 320, y, &g_8c10d6e0, 0x8888ffff, 8, "CONNECTED TO:");
    y += 20;
    fn_8c0aef24(g_8c51ec8c + 320, y, &g_8c10d6e0, 0x707070ff, 520, g_8c51ec99);
    y += 20;
    fn_8c0aef24(g_8c51ec8c + 320, y, &g_8c10d6e0, 0x707070ff, 8, va("%.24s", cs.servername));
    y += 30;
    fn_8c0aef24(left, y, &g_8c10d6e0, 0x8888ffff, 4, "MAP:");
    fn_8c0aef24(right, y, &g_8c10d6e0, 0x707070ff, 2, g_8c51ec90);
    y += 20;
    fn_8c0aef24(left, y, &g_8c10d6e0, 0x8888ffff, 4, "GAME TYPE:");
    fn_8c0aef24(right, y, &g_8c10d6e0, 0x707070ff, 2, g_8c109c9c[g_8c51eccc]);
    y += 20;
    fn_8c0aef24(left, y, &g_8c10d6e0, 0x8888ffff, 4, "MAX PLAYERS:");
    fn_8c0aef24(right, y, &g_8c10d6e0, 0x707070ff, 2, va("%d", g_8c51ecbc));
    y += 20;
    fn_8c0aef24(left, y, &g_8c10d6e0, 0x8888ffff, 4, "FRAG LIMIT:");
    if (!g_8c51ecc4) {
        text = "--";
    } else {
        text = va("%d", g_8c51ecc4);
    }
    fn_8c0aef24(right, y, &g_8c10d6e0, 0x707070ff, 2, text);
    y += 20;
    fn_8c0aef24(left, y, &g_8c10d6e0, 0x8888ffff, 4, "TIME LIMIT:");
    if (!g_8c51ecc0) {
        text = "--";
    } else {
        text = va("%d", g_8c51ecc0);
    }
    fn_8c0aef24(right, y, &g_8c10d6e0, 0x707070ff, 2, text);
    y += 20;
    fn_8c0aef24(left, y, &g_8c10d6e0, 0x8888ffff, 4, "CAPTURE LIMIT:");
    if (!g_8c51ecc8) {
        text = "--";
    } else {
        text = va("%d", g_8c51ecc8);
    }
    fn_8c0aef24(right, y, &g_8c10d6e0, 0x707070ff, 2, text);
    y += 20;
    seconds = (uis.realtime - uis.startTime) / 1000;
    fn_8c0aef24(left, y, &g_8c10d6e0, 0x8888ffff, 4, "TIME ONLINE:");
    fn_8c0aef24(right, y, &g_8c10d6e0, 0x707070ff, 2, va("%2.2d:%2.2d:%2.2d", seconds / 3600, seconds / 60 % 60, seconds % 60));
    fn_8c0adf18(&g_8c108e40);
}

static int ServerInfo_Key(int player, int key)
{
    if (g_8c51ec88) {
        return 0;
    }
    switch (key) {
    case 204:
        if (!cl_paused.integer) {
            break;
        }
    case 207:
    case 192:
    case 27:
        fn_8c099c08();
        return 0;
    }
    return fn_8c0ae092(&g_8c108e40, player, key);
}

void fn_8c09a114(void)
{
    char info[1024];

    fn_8c0a0202(0);
    g_8c51ec88 = uis.realtime;
    DC_GetConfigString(0, info, sizeof(info));
    fn_8c06bdd4(Info_ValueForKey(info, "mapname"), 9, g_8c51ec90);
    Q_strupr(g_8c51ec90);
    fn_8c0af84c(Info_ValueForKey(info, "sv_hostname"), 32, 25, g_8c51ec99);
    g_8c51eccc = Com_Clamp(0, 5, atoi(Info_ValueForKey(info, "g_gametype")));
    g_8c51ecbc = Com_Clamp(0, 64, atoi(Info_ValueForKey(info, "sv_maxclients")));
    g_8c51ecc0 = Com_Clamp(0, 999, atoi(Info_ValueForKey(info, "timelimit")));
    g_8c51ecc4 = Com_Clamp(0, 999, atoi(Info_ValueForKey(info, "fraglimit")));
    g_8c51ecc8 = Com_Clamp(0, 999, atoi(Info_ValueForKey(info, "capturelimit")));
    fn_8c0ae7a0(&g_8c108e40, 0);
}
