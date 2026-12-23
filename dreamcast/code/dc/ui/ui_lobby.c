#include "ui_local.h"

// ui_lobby.c; the DC internet server list: master query, ping bursts, sorted list, map preview.

typedef struct {
    char adrstr[32];
    int start;
} pinglist_t;

typedef struct {
    char adrstr[32];
    char mapname[9];
    char hostname[19];
    short pingtime;
    short numclients;
    short maxclients;
    short gametype;
    int shader;
} servernode_t;

typedef struct {
    pinglist_t pinglist[10];
    servernode_t list[DC_GLOBAL_SERVERS];
    int order[DC_GLOBAL_SERVERS];
} lobby_t;

static int fn_8c0b3534(void *m, void *item, int down, int key);
static void fn_8c0b3a08(void *item, int focus);
static void fn_8c0b3260(void *item, int focus);
static int fn_8c0b405a(void *item, int key);
static void fn_8c0b4352(int event);
static void fn_8c0b4310(void);
static int fn_8c0b4260(int player, int key);

static lobby_t lobby;
static int g_8c5269b8;
static int g_8c5269bc;
static int g_8c5269c0;
static int g_8c5269c4;
static float g_8c5269c8;
static unsigned int g_8c5269cc;
static int g_8c5269d0;
static int g_8c5269d4;
static unsigned int g_8c5269d8;
static int g_8c5269dc;
static int g_8c5269e0;
static unsigned int g_8c5269e4;

static shaderinfo_t g_8c10e7d0[] = {
    { &g_8c525b2c, "ui/back_layer02a" },
    { &g_8c525b30, "ui/back_layer03a" },
    { &g_8c525b04, "bracket_left" },
    { &g_8c525b08, "bracket_right" },
    { &g_8c525b0c, "button3_left0" },
    { &g_8c525b10, "button3_left1" },
    { &g_8c525b1c, "button3_right0" },
    { &g_8c525b20, "button3_right1" },
    { &g_8c525b14, "button3_center0" },
    { &g_8c525b18, "button3_center1" },
    { NULL, NULL }
};
static rect_t g_8c10e828[] = {
    { 10, 34, 89, 411, 0xaf38, &g_8c525b2c },
    { 99, 77, 442, 280, 0xaf38, &g_8c525aa0 },
    { 541, 34, 89, 411, 0xaf38, &g_8c525b30 },
    { 45, 102, 550, 2, 0x707070ff, &g_8c525aa0 },
    { 20, 268, 600, 2, 0x707070ff, &g_8c525aa0 },
    { 10, 34, 89, 411, 0xffffffff, &g_8c525b04 },
    { 541, 34, 89, 411, 0xffffffff, &g_8c525b08 },
    { 0, 0, 0, 0, 0, NULL }
};
static item_t g_8c10e8e8 = { 105, 104, 0, 0, 0, NULL, fn_8c0b3534, fn_8c0b3a08 };
static helpbox_t g_8c10e908 = { { 102, 100, 0, 370, 16 }, NULL, 0, 26 };
static bitmap_t g_8c10e944 = { { 104, 101, 90, 400, 1, fn_8c0b405a, NULL, fn_8c0b3260 }, 171, 72, &g_8c525b0c, &g_8c525b10 };
static bitmap_t g_8c10e974 = { { 104, 102, 246, 395, 1, fn_8c0b405a, NULL, fn_8c0b3260 }, 147, 78, &g_8c525b14, &g_8c525b18 };
static bitmap_t g_8c10e9a4 = { { 104, 103, 379, 400, 1, fn_8c0b405a, NULL, fn_8c0b3260 }, 171, 72, &g_8c525b1c, &g_8c525b20 };
static void *g_8c10e9d4[] = { &g_8c10e8e8, &g_8c10e908, &g_8c10e944, &g_8c10e974, &g_8c10e9a4 };
static char *g_8c10e9e8[] = {
    "^/USE \002\003 TO SORT. PRESS ^3\022^/ OR SPACE TO RE-SCAN. PRESS ^1\023^/ OR ENTER TO SELECT. ",
    "^/PRESS ^3\022^/ TO STOP.",
    "^/PRESS ^3\022^/ TO RE-SCAN.",
    "^/RETURN TO PREVIOUS MENU. ",
    "^/ENTER SELECTED ARENA. ",
    "^/SPECIFY ALTERNATE OR UNLISTED SERVER. "
};
static char *g_8c10ea00[] = { "DEATH", "TOURNEY", "SINGLE", "TEAM DM", "CTF", "N/A" };
static menu_t g_8c10ea18 = { 1, 5, g_8c10e9d4, fn_8c0b4352, fn_8c0b4310, fn_8c0b4260 };

static int fn_8c0b2b54(void)
{
    servernode_t *n;

    if (!g_8c5269c4) {
        return 0;
    }
    n = &lobby.list[lobby.order[g_8c5269bc]];
    if (n->numclients >= n->maxclients) {
        return 0;
    }
    if (g_8c5269d0) {
        return 0;
    }
    return 1;
}

static void fn_8c0b2b9c(int arg)
{
    DC_SetReturn(8);
    trap_Cmd_ExecuteText(EXEC_APPEND, va("connect %s\n", lobby.list[lobby.order[g_8c5269bc]].adrstr));
}

static int fn_8c0b2bd6(const void *a, const void *b)
{
    servernode_t *t1;
    servernode_t *t2;
    int r;

    t1 = &lobby.list[*(int *)a];
    t2 = &lobby.list[*(int *)b];
    switch (g_8c5269b8) {
    case 0:
        r = Q_stricmp(t1->mapname, t2->mapname);
        if (r) {
            return r;
        }
        if (t1->pingtime < t2->pingtime) {
            return -1;
        }
        if (t1->pingtime > t2->pingtime) {
            return 1;
        }
        break;
    case 1:
        r = Q_stricmp(g_8c10ea00[t1->gametype], g_8c10ea00[t2->gametype]);
        if (r) {
            return r;
        }
        if (t1->pingtime < t2->pingtime) {
            return -1;
        }
        if (t1->pingtime > t2->pingtime) {
            return 1;
        }
        break;
    case 2:
        if (t1->numclients < t2->numclients) {
            return -1;
        }
        if (t1->numclients > t2->numclients) {
            return 1;
        }
        if (t1->maxclients < t2->maxclients) {
            return -1;
        }
        if (t1->maxclients > t2->maxclients) {
            return 1;
        }
        if (t1->pingtime < t2->pingtime) {
            return -1;
        }
        if (t1->pingtime > t2->pingtime) {
            return 1;
        }
        break;
    case 3:
        if (t1->pingtime < t2->pingtime) {
            return -1;
        }
        if (t1->pingtime > t2->pingtime) {
            return 1;
        }
        return Q_stricmp(g_8c10ea00[t1->gametype], g_8c10ea00[t2->gametype]);
    }
    return 0;
}

void fn_8c0b2cf4(void)
{
    if (!g_8c5269c4) {
        return;
    }
    g_8c5269c0 = 0;
    g_8c5269bc = 0;
    g_8c5269cc = uis.realtime;
    qsort(lobby.order, g_8c5269c4, 4, fn_8c0b2bd6);
}

void fn_8c0b2d6c(char *adrstr, char *info, int pingtime)
{
    char map[32];
    servernode_t *n;
    int i;

    if (!*info) {
        return;
    }
    if (g_8c5269c4 >= DC_GLOBAL_SERVERS) {
        return;
    }
    Q_strncpyz(map, Info_ValueForKey(info, "mapname"), 32);
    if (!G_GetArenaInfoByMap(map)) {
        return;
    }
    if (!Q_stricmpn(map, "dc_ss", 5)) {
        return;
    }
    for (i = 0; i < g_8c5269c4; i++) {
        if (!strcmp(adrstr, lobby.list[i].adrstr)) {
            return;
        }
    }
    lobby.order[g_8c5269c4] = g_8c5269c4;
    n = &lobby.list[g_8c5269c4];
    g_8c5269c4++;
    Q_strncpyz(n->adrstr, adrstr, 32);
    fn_8c06bdd4(Info_ValueForKey(info, "hostname"), 19, n->hostname);
    fn_8c06bdd4(map, 9, n->mapname);
    Q_strupr(n->mapname);
    n->numclients = atoi(Info_ValueForKey(info, "clients"));
    n->maxclients = atoi(Info_ValueForKey(info, "sv_maxclients"));
    n->pingtime = pingtime;
    i = atoi(Info_ValueForKey(info, "gametype"));
    if (i < 0 || i > 5) {
        i = 5;
    }
    n->gametype = i;
    n->shader = 0;
}

void fn_8c0b2ef8(void)
{
    int i;

    g_8c5269c4 = 0;
    g_8c5269cc = 0;
    g_8c5269d0 = 1;
    g_8c5269d4 = 0;
    g_8c5269d8 = 0;
    g_8c5269dc = 0;
    g_8c5269e0 = 0;
    for (i = 0; i < 10; i++) {
        lobby.pinglist[i].adrstr[0] = 0;
        trap_LAN_ClearPing(i);
    }
    g_8c5269e4 = uis.realtime + 30000;
    DC_QueryMaster();
}

void fn_8c0b2f8a(void)
{
    g_8c5269d0 = 0;
    if (g_8c5269c4) {
        fn_8c0ae066(&g_8c10ea18, 104);
        g_8c10e908.text = g_8c10e9e8[0];
        fn_8c0ada14(&g_8c10e908);
    }
    fn_8c0b2cf4();
}

void fn_8c0b2fb6(void)
{
    char adrstr[32];
    int time;
    int count;
    char info[1024];
    int n;
    int i;
    int j;

    g_8c5269e0 = trap_LAN_GetServerCount(AS_GLOBAL);
    n = g_8c5269e0;
    if ((unsigned int)uis.realtime < g_8c5269e4 && n < 0) {
        return;
    }
    if (n < 0) {
        g_8c5269d4 = 1;
        fn_8c0b2f8a();
        fn_8c0ae612(g_8c525c7c);
        return;
    }
    if (n > DC_GLOBAL_SERVERS) {
        g_8c5269e0 = DC_GLOBAL_SERVERS;
    }
    if ((unsigned int)uis.realtime < g_8c5269d8) {
        return;
    }
    g_8c5269d8 = uis.realtime + 100;
    for (i = 0; i < 10; i++) {
        trap_LAN_GetPing(i, adrstr, 32, &time);
        if (!adrstr[0]) {
            continue;
        }
        for (j = 0; j < 10; j++) {
            if (!Q_stricmp(adrstr, lobby.pinglist[j].adrstr)) {
                break;
            }
        }
        if (j < 10) {
            if (!time) {
                time = uis.realtime - lobby.pinglist[j].start;
                if (time < 800) {
                    continue;
                }
            }
            if (time < 800) {
                trap_LAN_GetPingInfo(i, info, 1024);
                fn_8c0b2d6c(adrstr, info, time);
            }
            lobby.pinglist[j].adrstr[0] = 0;
        }
        trap_LAN_ClearPing(i);
    }
    for (count = 0; count < 10 && g_8c5269dc < g_8c5269e0; count++) {
        if (trap_LAN_GetPingQueueCount() >= 10) {
            break;
        }
        for (j = 0; j < 10; j++) {
            if (!lobby.pinglist[j].adrstr[0]) {
                break;
            }
        }
        if (j >= 10) {
            break;
        }
        trap_LAN_GetServerAddressString(AS_GLOBAL, g_8c5269dc, adrstr, 32);
        strcpy(lobby.pinglist[j].adrstr, adrstr);
        lobby.pinglist[j].start = uis.realtime;
        trap_Cmd_ExecuteText(EXEC_NOW, va("ping %s\n", adrstr));
        g_8c5269dc++;
    }
    if (!trap_LAN_GetPingQueueCount()) {
        fn_8c0b2f8a();
        fn_8c0ae612(g_8c525c70);
    }
}

static void fn_8c0b3260(void *self, int focus)
{
    bitmap_t *b;
    unsigned int color;
    unsigned int tcolor;
    int style;

    b = self;
    if (focus) {
        color = fn_8c0aed34(sin(uis.realtime * 0.013333333f) * 0.5f + 0.5f, 0x808080ff, -1);
        fn_8c0af296(b->generic.x, b->generic.y, b->w, b->h, color, *b->focusshader);
        tcolor = 0xff7700ff;
        style = 24;
    } else {
        tcolor = 255;
        style = 8;
    }
    if (b == &g_8c10e974 && !fn_8c0b2b54()) {
        color = 0xb04040ff;
    } else {
        color = -1;
    }
    fn_8c0af296(b->generic.x, b->generic.y, b->w, b->h, color, *b->shader);
    if (b == &g_8c10e944) {
        fn_8c0aef24(b->generic.x + 84, b->generic.y + 30, &g_8c10d0a0, tcolor, style, "BACK");
    } else if (b == &g_8c10e9a4) {
        fn_8c0aef24(b->generic.x + 96, b->generic.y + 30, &g_8c10d0a0, tcolor, style, "MORE");
    } else {
        fn_8c0aef24(b->generic.x + 76, b->generic.y + 30, &g_8c10d0a0, tcolor, style, "FIGHT");
    }
}

static void fn_8c0b3398(int x, int y, int ping, int sel)
{
    float f;
    unsigned int color;

    f = 1 - ping * 0.00125f;
    if (sel) {
        color = 0x808080ff;
    } else {
        color = 0x70707080;
    }
    g_8c10d8e8.scaleX = 3.75f;
    fn_8c0aef24(x, y - 3, &g_8c10d8e8, color, 2, "\004");
    if (f <= 0.3f) {
        color = 0xff000000;
    } else if (f <= 0.6f) {
        color = 0xff770000;
    } else {
        color = 0x00ff0000;
    }
    if (sel) {
        color |= 0xaa;
    } else {
        color |= 0x60;
    }
    g_8c10d8e8.scaleX = f * 60 / 16;
    fn_8c0aef24(x, y - 3, &g_8c10d8e8, color, 2, "\004");
}

static void fn_8c0b348a(int id, int key)
{
    int yes;

    yes = 0;
    switch (key) {
    case 100:
        if (id == 101) {
            yes = 1;
        }
        break;
    case 200:
        yes = 1;
        break;
    }
    if (yes) {
        fn_8c0b2f8a();
        fn_8c0ae69c(1, -1);
    }
}

static int fn_8c0b3534(void *m, void *item, int down, int key)
{
    int ret;

    (void)item;
    (void)down;
    ret = 0;
    if (g_8c5269cc) {
        return 1;
    }
    switch (key) {
    case 210:
    case 202:
    case 168:
    case 133:
    case 185:
        if (!g_8c5269d0 && g_8c5269c4) {
            g_8c5269b8--;
            if (g_8c5269b8 < 0) {
                g_8c5269b8 = 3;
            }
            fn_8c0b2cf4();
            ret = 1;
            fn_8c0ae612(g_8c525c74);
        }
        break;
    case 211:
    case 203:
    case 170:
    case 134:
    case 186:
        if (!g_8c5269d0 && g_8c5269c4) {
            g_8c5269b8++;
            if (g_8c5269b8 > 3) {
                g_8c5269b8 = 0;
            }
            fn_8c0b2cf4();
            ret = 1;
            fn_8c0ae612(g_8c525c74);
        }
        break;
    case 208:
    case 200:
    case 166:
    case 131:
    case 183:
    case 212:
        if (!g_8c5269d0 && g_8c5269c4) {
            if (g_8c5269bc > 0) {
                g_8c5269bc--;
                fn_8c0ae612(g_8c525c74);
            } else {
                fn_8c0ae612(g_8c525c7c);
            }
            if (g_8c5269c0 > g_8c5269bc) {
                g_8c5269c0 = g_8c5269bc;
                g_8c5269c8 = -20.0f;
            }
            ret = 1;
        }
        break;
    case 209:
    case 201:
    case 172:
    case 132:
    case 184:
    case 213:
        if (!g_8c5269d0 && g_8c5269c4) {
            if (g_8c5269bc < g_8c5269c4 - 1) {
                g_8c5269bc++;
                fn_8c0ae612(g_8c525c74);
            } else {
                fn_8c0ae612(g_8c525c7c);
            }
            if (g_8c5269c0 < g_8c5269bc - 7) {
                g_8c5269c0 = g_8c5269bc - 7;
                g_8c5269c8 = 20.0f;
            }
            ret = 1;
        }
        break;
    case 141:
    case 167:
    case 198:
        if (!g_8c5269d0 && g_8c5269c4) {
            if (g_8c5269bc > 0) {
                if (g_8c5269bc != g_8c5269c0) {
                    g_8c5269bc = g_8c5269c0;
                } else {
                    g_8c5269c0 -= 7;
                    if (g_8c5269c0 < 0) {
                        g_8c5269c0 = 0;
                    }
                    g_8c5269bc = g_8c5269c0;
                }
                fn_8c0ae612(g_8c525c74);
            } else {
                fn_8c0ae612(g_8c525c7c);
            }
            ret = 1;
        }
        break;
    case 140:
    case 173:
    case 199:
        if (!g_8c5269d0 && g_8c5269c4) {
            if (g_8c5269bc < g_8c5269c4 - 1) {
                if (g_8c5269bc != g_8c5269c0 + 7) {
                    g_8c5269bc = g_8c5269c0 + 7;
                } else {
                    g_8c5269c0 += 7;
                    g_8c5269bc = g_8c5269c0 + 7;
                    if (g_8c5269bc >= g_8c5269c4) {
                        g_8c5269bc = g_8c5269c4 - 1;
                        g_8c5269c0 = g_8c5269bc - 7;
                        if (g_8c5269c0 < 0) {
                            g_8c5269c0 = 0;
                        }
                    }
                }
                fn_8c0ae612(g_8c525c74);
            } else {
                fn_8c0ae612(g_8c525c7c);
            }
        }
        break;
    case 142:
    case 165:
        if (!g_8c5269d0 && g_8c5269c4) {
            if (g_8c5269bc > 0) {
                g_8c5269bc = 0;
                g_8c5269c0 = 0;
                fn_8c0ae612(g_8c525c74);
            } else {
                fn_8c0ae612(g_8c525c7c);
            }
            ret = 1;
        }
        break;
    case 143:
    case 171:
        if (!g_8c5269d0 && g_8c5269c4) {
            if (g_8c5269bc != g_8c5269c4 - 1) {
                g_8c5269bc = g_8c5269c4 - 1;
                g_8c5269c0 = g_8c5269bc - 7;
                if (g_8c5269c0 < 0) {
                    g_8c5269c0 = 0;
                }
                fn_8c0ae612(g_8c525c74);
            } else {
                fn_8c0ae612(g_8c525c7c);
            }
            ret = 1;
        }
        break;
    case 97:
    case 65:
    case 13:
    case 174:
    case 191:
    case 205:
    case 9:
        if (fn_8c0b2b54()) {
            fn_8c0ae066(m, 102);
            g_8c10e908.text = g_8c10e9e8[4];
        } else {
            fn_8c0ae066(m, 101);
            g_8c10e908.text = g_8c10e9e8[3];
        }
        fn_8c0ada14(&g_8c10e908);
        fn_8c0ae612(g_8c525c74);
        ret = 1;
        break;
    }
    return ret;
}

static void fn_8c0b3a08(void *item, int focus)
{
    int y;
    unsigned int color;

    int flag;
    int i;
    int n;
    int t;
    servernode_t *node;

    if (!g_8c5269b8 && !g_8c5269d0 && g_8c5269c4) {
        if (focus) {
            fn_8c0aef24(138, 82, &g_8c10d6e0, 0xff7700ff, 24, "\002MAP\003");
        } else {
            fn_8c0aef24(138, 82, &g_8c10d6e0, 0xff7700ff, 8, "MAP");
        }
    } else {
        fn_8c0aef24(138, 82, &g_8c10d6e0, 0x8888ffff, 8, "MAP");
    }
    if (g_8c5269b8 == 1 && !g_8c5269d0 && g_8c5269c4) {
        if (focus) {
            fn_8c0aef24(280, 82, &g_8c10d6e0, 0xff7700ff, 24, "\002GAME\003");
        } else {
            fn_8c0aef24(280, 82, &g_8c10d6e0, 0xff7700ff, 8, "GAME");
        }
    } else {
        fn_8c0aef24(280, 82, &g_8c10d6e0, 0x8888ffff, 8, "GAME");
    }
    if (g_8c5269b8 == 2 && !g_8c5269d0 && g_8c5269c4) {
        if (focus) {
            fn_8c0aef24(410, 82, &g_8c10d6e0, 0xff7700ff, 24, "\002PLAYERS\003");
        } else {
            fn_8c0aef24(410, 82, &g_8c10d6e0, 0xff7700ff, 8, "PLAYERS");
        }
    } else {
        fn_8c0aef24(410, 82, &g_8c10d6e0, 0x8888ffff, 8, "PLAYERS");
    }
    if (g_8c5269b8 == 3 && !g_8c5269d0 && g_8c5269c4) {
        if (focus) {
            fn_8c0aef24(525, 82, &g_8c10d6e0, 0xff7700ff, 24, "\002SPEED\003");
        } else {
            fn_8c0aef24(525, 82, &g_8c10d6e0, 0xff7700ff, 8, "SPEED");
        }
    } else {
        fn_8c0aef24(525, 82, &g_8c10d6e0, 0x8888ffff, 8, "SPEED");
    }
    if (g_8c5269d0) {
        fn_8c0aef24(320, 162, &g_8c10d0f0, 0xff7700ff, 8, "SCANNING INTERNET...");
        if (g_8c5269e0 > 0) {
            fn_8c0aef24(320, 182, &g_8c10d0f0, 0x707070ff, 8, va("SCANNING: %d of %d", g_8c5269dc, g_8c5269e0));
            fn_8c0aef24(320, 202, &g_8c10d0f0, 0x707070ff, 8, va("FOUND: %d", g_8c5269c4));
        }
        fn_8c0aef24(320, 305, &g_8c10d708, 0x707070ff, 520, g_8c10e9e8[1]);
        return;
    } else if (g_8c5269d4) {
        fn_8c0aef24(320, 162, &g_8c10d0f0, 0xff7700ff, 8, "NO RESPONSE FROM");
        fn_8c0aef24(320, 182, &g_8c10d0f0, 0xff7700ff, 8, "MASTER SERVER.");
        fn_8c0aef24(320, 305, &g_8c10d708, 0x707070ff, 520, g_8c10e9e8[2]);
        return;
    } else if (!g_8c5269c4) {
        fn_8c0aef24(320, 162, &g_8c10d0f0, 0xff7700ff, 8, "NO SERVERS FOUND.");
        fn_8c0aef24(320, 305, &g_8c10d708, 0x707070ff, 520, g_8c10e9e8[2]);
        return;
    }
    if (g_8c5269c8 > 0) {
        g_8c5269c8 -= uis.frametime * 0.099999994f;
        if (g_8c5269c8 < 0) {
            g_8c5269c8 = 0;
        }
    } else if (g_8c5269c8 < 0) {
        g_8c5269c8 += uis.frametime * 0.099999994f;
        if (g_8c5269c8 > 0) {
            g_8c5269c8 = 0;
        }
    }
    if (g_8c5269c8) {
        fn_8c0af64c(0, 103, 640, 165);
    }
    if (focus && !g_8c5269cc) {
        fn_8c0aef24(320, (g_8c5269bc - g_8c5269c0) * 20 + 105, &g_8c10d7a8, 0xff770040, 8, "\010\011\011\011\011\011\011\011\011\011\011\011\011\011\011\011\011\011\011\011\011\011\011\011\011\011\011\011\011\011\011\012");
        fn_8c0aef24(320, (g_8c5269bc - g_8c5269c0) * 20 + 105, &g_8c10d7a8, 0xff7700ff, 8, "\005\006\006\006\006\006\006\006\006\006\006\006\006\006\006\006\006\006\006\006\006\006\006\006\006\006\006\006\006\006\006\007");
    }
    y = g_8c5269c8 + 87;
    for (i = -1; i < 9; i++, y += 20) {
        if (!g_8c5269c8 && (i < 0 || i > 7)) {
            continue;
        }
        n = g_8c5269c0 + i;
        if (n >= g_8c5269c4) {
            break;
        }
        if (n < 0) {
            continue;
        }
        if (g_8c5269cc) {
            t = (uis.realtime - g_8c5269cc) / 50 - 1;
            if (i >= t) {
                break;
            }
            if (t >= 8) {
                g_8c5269cc = 0;
            }
        }
        if (n == g_8c5269bc && !g_8c5269c8 && !g_8c5269cc) {
            color = 0xff7700ff;
            if (focus) {
                flag = 16;
            } else {
                flag = 0;
            }
        } else {
            color = 0x707070ff;
            flag = 0;
        }
        node = &lobby.list[lobby.order[n]];
        fn_8c0aef24(80, y, &g_8c10d758, color, flag | 2, node->mapname);
        fn_8c0aef24(280, y, &g_8c10d758, color, flag | 8, g_8c10ea00[node->gametype]);
        fn_8c0aef24(410, y, &g_8c10d758, color, flag | 8, va("%2d/%-2d", node->numclients, node->maxclients));
        fn_8c0b3398(496, y + 4, node->pingtime, color == 0xff7700ff);
    }
    if (g_8c5269c8) {
        fn_8c0af64c(0, 0, 0, 0);
    }
    node = &lobby.list[lobby.order[g_8c5269bc]];
    if (!node->shader) {
        if (!Q_strncmp("DC_", node->mapname, 3)) {
            node->shader = trap_R_RegisterShaderNoMip(va("ui/mappix/%s", node->mapname));
        }
        if (!node->shader) {
            node->shader = trap_R_RegisterShaderNoMip("ui/mappix/dc_nomap");
        }
    }
    if (node->shader > 0) {
        fn_8c0af296(80, 274, 96, 80, -1, node->shader);
    }
    fn_8c0aef24(295, 295, &g_8c10d780, 0x8888ffff, 4, "SERVER:");
    fn_8c0aef24(295, 315, &g_8c10d780, 0x8888ffff, 4, "ADDRESS:");
    fn_8c0aef24(300, 295, &g_8c10d780, 0x707070ff, 2, node->hostname);
    fn_8c0aef24(300, 315, &g_8c10d780, 0x707070ff, 2, node->adrstr);
    (void)item;

}

static int fn_8c0b405a(void *self, int key)
{
    char *text;
    int next;
    char *adr;

    text = NULL;
    next = -1;
    switch (((item_t *)self)->id) {
    case 104:
        if (key == 102 || key == 101) {
            text = g_8c10e9e8[3];
            next = 101;
        }
        break;
    case 101:
        if (key == 102 || key == 101) {
            if (g_8c5269c4) {
                text = g_8c10e9e8[0];
                next = 104;
            } else {
                next = -1;
            }
        } else if (key == 103) {
            text = g_8c10e9e8[5];
            next = 103;
        } else if (key == 104) {
            if (fn_8c0b2b54()) {
                text = g_8c10e9e8[4];
                next = 102;
            } else {
                text = g_8c10e9e8[5];
                next = 103;
            }
        } else if (key == 100) {
            fn_8c0b348a(101, 100);
            next = -1;
        }
        break;
    case 102:
        if (key == 102 || key == 101) {
            if (g_8c5269c4) {
                text = g_8c10e9e8[0];
                next = 104;
            } else {
                next = -1;
            }
        } else if (key == 103) {
            text = g_8c10e9e8[3];
            next = 101;
        } else if (key == 104) {
            text = g_8c10e9e8[5];
            next = 103;
        } else if (key == 100) {
            if (fn_8c0b2b54()) {
                fn_8c0ae612(g_8c525c74);
                fn_8c0a8732(3, fn_8c0b2b9c, 0);
            }
            next = -1;
        }
        break;
    case 103:
        if (key == 102 || key == 101) {
            if (g_8c5269c4) {
                text = g_8c10e9e8[0];
                next = 104;
            } else {
                next = -1;
            }
        } else if (key == 103) {
            if (fn_8c0b2b54()) {
                text = g_8c10e9e8[4];
                next = 102;
            } else {
                text = g_8c10e9e8[3];
                next = 101;
            }
        } else if (key == 104) {
            text = g_8c10e9e8[3];
            next = 101;
        } else if (key == 100) {
            if (g_8c5269d0) {
                fn_8c0b2f8a();
                adr = "";
            } else if (g_8c5269c4) {
                adr = lobby.list[lobby.order[g_8c5269bc]].adrstr;
            } else {
                adr = "";
            }
            fn_8c0b5460(adr);
            next = -1;
        }
        break;
    }
    if (text) {
        g_8c10e908.text = text;
        fn_8c0ada14(&g_8c10e908);
    }
    return next;
}

static int fn_8c0b4260(int player, int key)
{
    int ret;

    switch (key) {
    case 207:
    case 27:
    case 192:
        if (g_8c5269d0) {
            fn_8c0b2f8a();
            ret = g_8c525c74;
        } else {
            fn_8c0b348a(101, 100);
            ret = 0;
        }
        break;
    case 32:
    case 120:
    case 88:
    case 195:
        if (g_8c5269d0) {
            fn_8c0b2f8a();
        } else {
            fn_8c0b2ef8();
        }
        ret = g_8c525c74;
        break;
    default:
        ret = fn_8c0ae092(&g_8c10ea18, player, key);
        break;
    }
    return ret;
}

static void fn_8c0b4310(void)
{
    if (g_8c5269d0) {
        fn_8c0b2fb6();
    }
    fn_8c0b637c();
    fn_8c0ae31a(g_8c10e828);
    fn_8c0adee0("ARENAS");
    fn_8c0adf18(&g_8c10ea18);
}

static void fn_8c0b4352(int event)
{
    fn_8c0ada14(&g_8c10e908);
}

void fn_8c0b4384(void)
{
    fn_8c0ae940(g_8c10e7d0);
    memset(&lobby, 0, sizeof(lobby));
    g_8c10e908.text = NULL;
    fn_8c0ae7a0(&g_8c10ea18, 0);
    g_8c5269b8 = 3;
    fn_8c0b2ef8();
}
