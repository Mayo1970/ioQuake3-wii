#include "ui_local.h"

// ui_servers.c; the DC internet server menu: address field, server status scan, info panel, FIGHT/INFO.

typedef struct {
    int score;
    int ping;
    char name[32];
} serverplayer_t;

typedef struct {
    int time;
    int ping;
    int numplayers;
    int maxclients;
    char address[64];
    char mapname[9];
    char hostname[19];
    int gametype;
    int shader;
    serverplayer_t players[4];
} serverinfo_t;

static int fn_8c0b516c(item_t *item, int key);
static void fn_8c0b4af0(void *item, int focus);
static void fn_8c0b4c30(void *item, int focus);
static void fn_8c0b507e(void *item, int focus);
static void fn_8c0b5308(void);
static void fn_8c0b53de(int arg);
static void fn_8c0b53e6(void *m, int key);

static serverinfo_t g_8c526a04;

static shaderinfo_t g_8c10ead8[] = {
    { &g_8c525b2c, "ui/back_layer02a" },
    { &g_8c525b30, "ui/back_layer03a" },
    { &g_8c525b04, "bracket_left" },
    { &g_8c525b08, "bracket_right" },
    { &g_8c525cc4, "bracket1" },
    { &g_8c525cc8, "bracket2" },
    { &g_8c525c60, "ui/bracket1_layer" },
    { &g_8c525c64, "ui/bracket2_layer" },
    { &g_8c525b0c, "button3_left0" },
    { &g_8c525b10, "button3_left1" },
    { &g_8c525b1c, "button3_right0" },
    { &g_8c525b20, "button3_right1" },
    { &g_8c525b14, "button3_center0" },
    { &g_8c525b18, "button3_center1" },
    { &g_8c525bf0, "ui/mappix/dc_nomap" },
    { NULL, NULL }
};
static char *g_8c10eb58[] = {
    "^/ENTER THE SERVER'S DOMAIN NAME OR INTERNET ADDRESS. EXAMPLE: WWW.Q3SERVER.COM OR 192.246.40.125 ",
    "^/RETURN TO THE PREVIOUS MENU. ",
    "^/GET CURRENT SERVER INFORMATION. ",
    "^/ENTER SELECTED ARENA. "
};
static menufield_t g_8c10eb68 = { { 103, 100, 210, 130, 1, (itemEvent_t)fn_8c0b516c, NULL, fn_8c0b507e }, { "ADDRESS:", "", 2, &g_8c10d6e0, 0x707070ff, 0xa5c1ffff, 64, 20 } };
static item_t g_8c10ec38 = { 105, 101, 292, 160, 0, NULL, NULL, fn_8c0b4c30 };
static bitmap_t g_8c10ec58 = { { 104, 102, 90, 400, 1, (itemEvent_t)fn_8c0b516c, NULL, fn_8c0b4af0 }, 171, 72, &g_8c525b0c, &g_8c525b10 };
static bitmap_t g_8c10ec88 = { { 104, 103, 246, 395, 1, (itemEvent_t)fn_8c0b516c, NULL, fn_8c0b4af0 }, 147, 78, &g_8c525b14, &g_8c525b18 };
static bitmap_t g_8c10ecb8 = { { 104, 104, 379, 400, 1, (itemEvent_t)fn_8c0b516c, NULL, fn_8c0b4af0 }, 171, 72, &g_8c525b1c, &g_8c525b20 };
static helpbox_t g_8c10ece8 = { { 102, 105, 0, 370, 16 }, NULL, 0, 26 };
static void *g_8c10ed24[] = { &g_8c10eb68, &g_8c10ec38, &g_8c10ec58, &g_8c10ec88, &g_8c10ecb8, &g_8c10ece8 };
static menu_t g_8c10ed3c = { 1, 6, g_8c10ed24, fn_8c0b53de, fn_8c0b5308, NULL, fn_8c0b53e6 };

static int fn_8c0b474c(void)
{
    if (!g_8c526a04.ping) {
        return 0;
    }
    if (g_8c526a04.numplayers >= g_8c526a04.maxclients) {
        return 0;
    }
    if (!g_8c526a04.shader || g_8c526a04.shader == g_8c525bf0) {
        return 0;
    }
    return 1;
}

static void fn_8c0b4776(int arg)
{
    DC_SetReturn(8);
    trap_Cmd_ExecuteText(EXEC_APPEND, va("connect %s\n", g_8c526a04.address));
}

static void fn_8c0b478e(void)
{
    char info[8192];
    char buf[64];

    memset(&g_8c526a04, 0, sizeof(g_8c526a04));
    fn_8c0af764(g_8c10eb68.field.buffer, 64, 64, 0, buf);
    if (!buf[0]) {
        return;
    }
    Q_strncpyz(g_8c526a04.address, buf, sizeof(g_8c526a04.address));
    trap_LAN_ServerStatus(NULL, NULL, 0);
    trap_LAN_ServerStatus(g_8c526a04.address, info, sizeof(info));
    g_8c526a04.time = trap_Milliseconds();
}

static void fn_8c0b4810(void)
{
    g_8c526a04.time = 0;
    trap_LAN_ServerStatus(NULL, NULL, 0);
}

static void fn_8c0b487c(void)
{
    char info[8192];
    int ping;
    char *s;
    int i;
    char *tok;
    serverplayer_t *p;

    // The name resolution can take longer than the scan, so the clock is not the frame time.
    ping = trap_Milliseconds() - g_8c526a04.time;
    if (!trap_LAN_ServerStatus(g_8c526a04.address, info, sizeof(info))) {
        if (ping > 800) {
            fn_8c0b4810();
        }
        return;
    }
    if (ping < 1) {
        ping = 1;
    }
    // The engine returns the server info, two backslashes, and the player lines with one between them.
    s = strstr(info, "\\\\");
    if (s) {
        *s = 0;
        s += 2;
    }
    g_8c526a04.ping = ping;
    fn_8c06bdd4(Info_ValueForKey(info, "sv_hostname"), 19, g_8c526a04.hostname);
    fn_8c06bdd4(Info_ValueForKey(info, "mapname"), 9, g_8c526a04.mapname);
    Q_strupr(g_8c526a04.mapname);
    i = atoi(Info_ValueForKey(info, "g_gametype"));
    if (i < 0 || i > 5) {
        i = 5;
    }
    g_8c526a04.gametype = i;
    g_8c526a04.maxclients = atoi(Info_ValueForKey(info, "sv_maxclients"));
    if (!Q_stricmpn("dc_ss", g_8c526a04.mapname, 5)) {
        g_8c526a04.shader = 0;
    } else if (!Q_stricmpn("dc_", g_8c526a04.mapname, 3)) {
        g_8c526a04.shader = trap_R_RegisterShaderNoMip(va("ui/mappix/%s", g_8c526a04.mapname));
    }
    if (!g_8c526a04.shader) {
        g_8c526a04.shader = g_8c525bf0;
    }
    p = g_8c526a04.players;
    while (s && *s && *s != '\\' && g_8c526a04.numplayers < 4) {
        char *next = strchr(s, '\\');

        if (next) {
            *next++ = 0;
        }
        tok = COM_Parse(&s);
        p->score = Com_Clamp(0, 999, atoi(tok));
        tok = COM_Parse(&s);
        p->ping = Com_Clamp(0, 999, atoi(tok));
        tok = COM_Parse(&s);
        fn_8c0af84c(tok, 32, 11, p->name);
        g_8c526a04.numplayers++;
        p++;
        s = next;
    }
    g_8c526a04.time = 0;
}

static void fn_8c0b4af0(void *self, int focus)
{
    bitmap_t *b;
    int style;
    unsigned int color;

    b = self;
    if (focus) {
        color = fn_8c0aed34(sin(uis.realtime * 0.013333333f) * 0.5f + 0.5f, 0x808080ff, -1);
        fn_8c0af296(b->generic.x, b->generic.y, b->w, b->h, color, *b->focusshader);
    }
    if (b == &g_8c10ec88 && !fn_8c0b474c()) {
        color = 0xb04040ff;
    } else if (b == &g_8c10ecb8 && !g_8c10eb68.field.buffer[0]) {
        color = 0xb04040ff;
    } else {
        color = -1;
    }
    fn_8c0af296(b->generic.x, b->generic.y, b->w, b->h, color, *b->shader);
    if (focus) {
        color = 0xff7700ff;
        style = 24;
    } else {
        color = 255;
        style = 8;
    }
    if (b == &g_8c10ec58) {
        fn_8c0aef24(b->generic.x + 84, b->generic.y + 30, &g_8c10d0a0, color, style, "BACK");
    } else if (b == &g_8c10ecb8) {
        fn_8c0aef24(b->generic.x + 96, b->generic.y + 30, &g_8c10d0a0, color, style, "INFO");
    } else {
        fn_8c0aef24(b->generic.x + 76, b->generic.y + 30, &g_8c10d0a0, color, style, "FIGHT");
    }
}

static void fn_8c0b4c30(void *self, int focus)
{
    int x;
    int y;
    item_t *item;
    long i;
    serverplayer_t *p;
    int shader;
    char *s;

    item = self;
    x = item->x;
    y = item->y;
    if (g_8c526a04.time) {
        fn_8c0aef24(320, y + 35, &g_8c10d0f0, 0xff7700ff, 8, "SCANNING INTERNET...");
    } else {
        if (g_8c526a04.ping) {
            shader = g_8c526a04.shader;
        } else {
            shader = g_8c525bf0;
        }
        fn_8c0af296(x - 225, y - 2, 96, 80, -1, shader);
        fn_8c0aef24(x, y, &g_8c10d6e0, 0x8888ffff, 4, "MAP:");
        fn_8c0aef24(x, y + 20, &g_8c10d6e0, 0x8888ffff, 4, "GAME:");
        fn_8c0aef24(x, y + 40, &g_8c10d6e0, 0x8888ffff, 4, "SPEED:");
        fn_8c0aef24(x, y + 60, &g_8c10d6e0, 0x8888ffff, 4, "SERVER:");
        if (g_8c526a04.ping) {
            fn_8c0aef24(x, y, &g_8c10d6e0, 0x707070ff, 2, g_8c526a04.mapname);
            fn_8c0aef24(x, y + 20, &g_8c10d6e0, 0x707070ff, 2, g_8c109c9c[g_8c526a04.gametype]);
            fn_8c0aef24(x, y + 40, &g_8c10d6e0, 0x707070ff, 2, va("%d ms", g_8c526a04.ping));
            fn_8c0aef24(x, y + 60, &g_8c10d6e0, 0x707070ff, 2, g_8c526a04.hostname);
        } else {
            fn_8c0aef24(x, y, &g_8c10d6e0, 0x707070ff, 2, "???");
            fn_8c0aef24(x, y + 20, &g_8c10d6e0, 0x707070ff, 2, "???");
            fn_8c0aef24(x, y + 40, &g_8c10d6e0, 0x707070ff, 2, "???");
            fn_8c0aef24(x, y + 60, &g_8c10d6e0, 0x707070ff, 2, "???");
        }
    }
    fn_8c0aef24(118, y + 85, &g_8c10d6e0, 0x8888ffff, 8, "SCORE");
    fn_8c0aef24(215, y + 85, &g_8c10d6e0, 0x8888ffff, 8, "SPEED");
    fn_8c0aef24(275, y + 85, &g_8c10d6e0, 0x8888ffff, 2, "PLAYER");
    y += 110;
    p = g_8c526a04.players;
    for (i = 0; i < 4; i++) {
        if (i >= g_8c526a04.numplayers) s = "--"; else s = va("%d", p->score);
        fn_8c0aef24(118, y, &g_8c10d6e0, 0x707070ff, 8, s);
        if (i >= g_8c526a04.numplayers) s = "--"; else s = va("%d", p->ping);
        fn_8c0aef24(215, y, &g_8c10d6e0, 0x707070ff, 8, s);
        if (i >= g_8c526a04.numplayers) s = "--"; else s = p->name;
        fn_8c0aef24(275, y, &g_8c10d6e0, 0x707070ff, 514, s);
        y += 20;
        p++;
    }
}

static void fn_8c0b507e(void *self, int focus)
{
    menufield_t *f;
    unsigned int color;
    int style;
    int x;
    int y;

    f = self;
    x = f->generic.x;
    y = f->generic.y;
    fn_8c0ae34c(x - 25, y - 4, 31, 26, 381, 0x20b0);
    if (focus) {
        color = 0xff7700ff;
        style = 20;
    } else {
        color = 0x707070ff;
        style = 4;
    }
    fn_8c0aef24(x - 25, y, &g_8c10d6e0, color, style, f->field.label);
    fn_8c0adcc8(f, focus);
}

static int fn_8c0b516c(item_t *item, int key)
{
    char *text;
    int next;

    text = NULL;
    next = -1;
    switch (item->id) {
    case 100:
        if (key == 101 || key == 102) {
            if (fn_8c0b474c()) {
                text = g_8c10eb58[3];
                next = 103;
            } else if (g_8c10eb68.field.buffer[0]) {
                text = g_8c10eb58[2];
                next = 104;
            } else {
                text = g_8c10eb58[1];
                next = 102;
            }
        }
        break;
    case 102:
        if (key == 101 || key == 102) {
            text = g_8c10eb58[0];
            next = 100;
        } else if (key == 103 && g_8c10eb68.field.buffer[0]) {
            text = g_8c10eb58[2];
            next = 104;
        } else if (key == 104) {
            if (fn_8c0b474c()) {
                text = g_8c10eb58[3];
                next = 103;
            } else if (g_8c10eb68.field.buffer[0]) {
                text = g_8c10eb58[2];
                next = 104;
            }
        } else if (key == 100) {
            fn_8c0ae69c(0, -1);
        }
        break;
    case 103:
        if (key == 101 || key == 102) {
            text = g_8c10eb58[0];
            next = 100;
        } else if (key == 103) {
            text = g_8c10eb58[1];
            next = 102;
        } else if (key == 104) {
            text = g_8c10eb58[2];
            next = 104;
        } else if (key == 100 && fn_8c0b474c()) {
            {
                fn_8c0ae612(g_8c525c74);
                fn_8c0a8732(3, fn_8c0b4776, 0);
            }
        }
        break;
    case 104:
        if (key == 101 || key == 102) {
            text = g_8c10eb58[0];
            next = 100;
        } else if (key == 103) {
            if (fn_8c0b474c()) {
                text = g_8c10eb58[3];
                next = 103;
            } else {
                text = g_8c10eb58[1];
                next = 102;
            }
        } else if (key == 104) {
            text = g_8c10eb58[1];
            next = 102;
        } else if (key == 100 && !g_8c526a04.time) {
            fn_8c0ae612(g_8c525c70);
            fn_8c0b478e();
        }
        break;
    }
    if (text) {
        g_8c10ece8.text = text;
        fn_8c0ada14(&g_8c10ece8);
    }
    return next;
}

static void fn_8c0b5308(void)
{
    if (g_8c526a04.time) {
        fn_8c0b487c();
    }
    fn_8c0b637c();
    fn_8c0af296(10, 34, 89, 411, 0xaf38, g_8c525b2c);
    fn_8c0af296(99, 77, 442, 280, 0xaf38, g_8c525aa0);
    fn_8c0af296(541, 34, 89, 411, 0xaf38, g_8c525b30);
    fn_8c0aef24(77, 88, &g_8c10d168, 0x7080d0c0, 2, "SPECIFY");
    fn_8c0af39c(39, 108, 350, 4, 0x7080d0ff, 0x7080d000, g_8c525aa0);
    fn_8c0af296(10, 34, 89, 411, -1, g_8c525b04);
    fn_8c0af296(541, 34, 89, 411, -1, g_8c525b08);
    fn_8c0adee0("ARENAS");
    fn_8c0adf18(&g_8c10ed3c);
}

static void fn_8c0b53de(int arg)
{
    fn_8c0ada14(&g_8c10ece8);
}

static void fn_8c0b53e6(void *m, int key)
{
    if (key == 200) {
        fn_8c0b4810();
    }
}

void fn_8c0b5460(char *address)
{
    fn_8c0ae940(g_8c10ead8);
    g_8c10ece8.text = g_8c10eb58[0];
    fn_8c0adce2(&g_8c10eb68, address);
    if (g_8c10eb68.field.buffer[0]) {
        fn_8c0b478e();
    } else {
        memset(&g_8c526a04, 0, sizeof(g_8c526a04));
    }
    fn_8c0ae7a0(&g_8c10ed3c, 0);
}
