#include "ui_local.h"

// ui_startserver.c; the DC arena select menu that starts a local game with the chosen bots.

static item_t g_8c10993c;
static item_t g_8c10995c;
static item_t g_8c10997c;
static bitmap_t g_8c10999c;
static bitmap_t g_8c1099fc;
static menu_t g_8c109a48;

int g_8c5207c0;
arena_t g_8c5207c4[38];
static int g_8c52098c;
static int g_8c520990;
static int g_8c520994;
static int g_8c520998;
static int g_8c52099c;
static int g_8c5209a0;
static float g_8c5209a4;

char *fn_8c0a2478(char *map)
{
    int i;

    for (i = 0; i < g_8c5209a0; i++) {
        if (!Q_stricmp(Info_ValueForKey(g_8c5207c4[i].info, "map"), map)) {
            return Info_ValueForKey(g_8c5207c4[(i + 1) % g_8c5209a0].info, "map");
        }
    }
    return map;
}

static void fn_8c0a250c(int arg)
{
    char *map;
    char buf[128];
    int i;
    slot_t *b;
    char *team;

    map = Info_ValueForKey(g_8c5207c4[g_8c5207c0].info, "map");
    DC_SetReturn(g_8c5219d8);
    trap_Cvar_SetValue("g_gameType", g_8c5219d8);
    trap_Cvar_SetValue("bot_enable", g_8c520990 > 0);
    trap_Cvar_SetValue("sv_maxclients", g_8c52098c + g_8c520990);
    trap_Cvar_SetValue("timelimit", g_8c520998);
    trap_Cvar_SetValue("fraglimit", g_8c520994);
    trap_Cvar_SetValue("capturelimit", g_8c52099c);
    trap_Cvar_Set("sv_hostname", "");
    trap_Cvar_SetValue("dedicated", 0);
    trap_Cvar_SetValue("sv_pure", 0);
    trap_Cmd_ExecuteText(EXEC_APPEND, va("map %s\n", map));
    for (i = 0, b = g_8c5209a8; i < 4; i++, b++) {
        if (!b->bot) {
            continue;
        }
        if (!Q_stricmp(b->name, "OFF")) {
            continue;
        }
        if (g_8c5219d8 >= 3) {
            team = b->skin;
        } else {
            team = "?";
        }
        sprintf(buf, "addbot %s %d %s %d\n", b->name, b->skill + 1, team, 0);
        trap_Cmd_ExecuteText(EXEC_APPEND, buf);
    }
}

void fn_8c0a26a8(void)
{
    fn_8c0a8732(3, fn_8c0a250c, 0);
}

static int fn_8c0a26cc(item_t *item, int key)
{
    int next;

    next = 0;
    switch (item->id) {
    case 100:
        if (key == 101) {
            next = 105;
        } else if (key == 102) {
            next = 101;
        } else if (key == 100) {
            fn_8c0ae612(g_8c525c70);
            fn_8c0a26a8();
            next = -1;
        }
        break;
    case 101:
        if (key == 101) {
            next = 100;
        } else if (key == 102) {
            next = 102;
        }
        break;
    case 102:
        if (key == 101) {
            next = 101;
        } else if (key == 102) {
            next = 105;
        }
        break;
    case 105:
        if (key == 101) {
            next = 102;
        } else if (key == 102) {
            next = 100;
        } else if (key == 103) {
            next = 103;
        } else if (key == 104) {
            next = 104;
        } else if (key == 100) {
            fn_8c0ae612(g_8c525c70);
            fn_8c0a26a8();
            next = -1;
        }
        break;
    case 103:
        if (key == 101) {
            next = 102;
        } else if (key == 102) {
            next = 100;
        } else if (key == 103) {
            next = 104;
        } else if (key == 104) {
            next = 105;
        } else if (key == 100) {
            fn_8c0ae69c(0, -1);
        }
        break;
    case 104:
        if (key == 101) {
            next = 102;
        } else if (key == 102) {
            next = 100;
        } else if (key == 103) {
            next = 105;
        } else if (key == 104) {
            next = 103;
        } else if (key == 100) {
            fn_8c0a14de();
        }
        break;
    }
    return next;
}

static int fn_8c0a2810(void *m, item_t *item, int down, int key)
{
    int step;
    int ret;
    int *value;
    int max;

    ret = 0;
    if (item == &g_8c10993c) {
        if (g_8c5209a4) {
            return 1;
        }
        step = 1;
        value = &g_8c5207c0;
        max = g_8c5209a0;
    } else {
        step = 5;
        if (item == &g_8c10995c) {
            if (g_8c5219d8 == 4) {
                value = &g_8c52099c;
            } else {
                value = &g_8c520994;
            }
            max = 105;
        } else if (item == &g_8c10997c) {
            value = &g_8c520998;
            max = 65;
        }
    }
    switch (key) {
    case 210:
    case 185:
    case 202:
    case 133:
    case 168:
        *value = (*value - step + max) % max;
        if (value == &g_8c5207c0) {
            g_8c5209a4 = -160.0f;
        }
        ret = 1;
        fn_8c0ae612(g_8c525c74);
        break;
    case 207:
    case 191:
    case 13:
    case 174:
        if (value == &g_8c5207c0) {
            break;
        }
    case 211:
    case 186:
    case 203:
    case 134:
    case 170:
        *value = (*value + step) % max;
        if (value == &g_8c5207c0) {
            g_8c5209a4 = 160.0f;
        }
        ret = 1;
        fn_8c0ae612(g_8c525c74);
        break;
    }
    return ret;
}

static void fn_8c0a2964(item_t *item, int focus)
{
    int x;
    int y;
    char *label;
    int value;
    int color;
    int style;

    x = item->x;
    y = item->y;
    if (item == &g_8c10995c) {
        if (g_8c5219d8 == 4) {
            label = "CAPTURE LIMIT:";
            value = g_8c52099c;
        } else {
            label = "FRAG LIMIT:";
            value = g_8c520994;
        }
    } else {
        value = g_8c520998;
        label = "TIME LIMIT:";
    }
    fn_8c0ae34c(x, y - 7, 36, 28, 130, 8368);
    if (focus) {
        color = 0xff7700ff;
        style = 21;
    } else {
        color = 0x707070ff;
        style = 5;
    }
    fn_8c0aef24(x - 10, y, &g_8c10d0f0, color, style, label);
    if (!value) {
        fn_8c0aef24(x + 64, y, &g_8c10d0f0, color, 9, "--");
    } else {
        fn_8c0aef24(x + 64, y, &g_8c10d0f0, color, 9, va("%d", value));
    }
}

static void fn_8c0a2a7c(item_t *item, int focus)
{
    int x;
    int y;
    int cx;
    int i;
    int n;
    int color;
    char *map;

    x = item->x;
    y = item->y;
    if (g_8c5209a4 > 0) {
        g_8c5209a4 -= uis.frametime * 0.65f;
        if (g_8c5209a4 < 0) {
            g_8c5209a4 = 0;
        }
    } else if (g_8c5209a4 < 0) {
        g_8c5209a4 += uis.frametime * 0.65f;
        if (g_8c5209a4 > 0) {
            g_8c5209a4 = 0;
        }
    }
    if (!g_8c5209a4) {
        fn_8c0aef24(320, y + 125, &g_8c10d1e0, 0x7080d0ff, 9, Info_ValueForKey(g_8c5207c4[g_8c5207c0].info, "longname"));
    } else {
        fn_8c0af64c(x, 0, 464, 480);
    }
    cx = x + g_8c5209a4 - 160;
    for (i = -1; i < 4; i++, cx += 160) {
        if (!g_8c5209a4 && (i < 0 || i > 2)) {
            continue;
        }
        n = (g_8c5207c0 + g_8c5209a0 + i - 1) % g_8c5209a0;
        if (!g_8c5207c4[n].shader) {
            map = Info_ValueForKey(g_8c5207c4[n].info, "map");
            if (*map == '!') {
                map = "dc_nomap";
            }
            g_8c5207c4[n].shader = trap_R_RegisterShaderNoMip(va("ui/mappix/%s", map));
        }
        if (i == 1 && !g_8c5209a4) {
            color = -1;
        } else {
            color = 0x666666ff;
        }
        fn_8c0af296(cx, y, 144, 108, color, g_8c5207c4[n].shader);
    }
    if (g_8c5209a4) {
        fn_8c0af64c(0, 0, 0, 0);
    }
    if (focus && !g_8c5209a4) {
        color = fn_8c0aed34(sin(uis.realtime * 0.013333333f) * 0.15f + 0.85f, 0, 0x6666ddc0);
        fn_8c0af296(172, y + 11, 38, 85, color, g_8c525b84);
        fn_8c0af296(430, y + 11, 38, 85, color, g_8c525b88);
        fn_8c0af296(x + 138, y - 15, 188, 137, color, g_8c525ba8);
    }
}

static void fn_8c0a2d34(void *self, int focus)
{
    bitmap_t *b;
    int style;
    int color;

    b = self;
    if (focus) {
        color = fn_8c0aed34(sin(uis.realtime * 0.013333333f) * 0.5f + 0.5f, 0x808080ff, -1);
        fn_8c0af296(b->generic.x, b->generic.y, b->w, b->h, color, *b->focusshader);
    }
    color = -1;
    fn_8c0af296(b->generic.x, b->generic.y, b->w, b->h, color, *b->shader);
    if (focus) {
        color = 0xff7700ff;
        style = 24;
    } else {
        color = 255;
        style = 8;
    }
    if (b == &g_8c10999c) {
        fn_8c0aef24(b->generic.x + 84, b->generic.y + 30, &g_8c10d0a0, color, style, "BACK");
    } else if (b == &g_8c1099fc) {
        fn_8c0aef24(b->generic.x + 96, b->generic.y + 30, &g_8c10d0a0, color, style, "MORE");
    } else {
        fn_8c0aef24(b->generic.x + 76, b->generic.y + 30, &g_8c10d0a0, color, style, "FIGHT");
    }
}

static void fn_8c0a2e08(void)
{
    fn_8c0b637c();
    fn_8c0ae408(15, 90, 89, 360, 610, 0xaf38, NULL);
    fn_8c0adee0("SELECT ARENA");
    fn_8c0adf18(&g_8c109a48);
}

static shaderinfo_t g_8c1098ac[] = {
    { &g_8c525b24, "ui/back_layer02" },
    { &g_8c525b28, "ui/back_layer03" },
    { &g_8c525b04, "bracket_left" },
    { &g_8c525b08, "bracket_right" },
    { &g_8c525ba8, "select" },
    { &g_8c525b84, "ui/setup/arrow_left" },
    { &g_8c525b88, "ui/setup/arrow_right" },
    { &g_8c525b0c, "button3_left0" },
    { &g_8c525b10, "button3_left1" },
    { &g_8c525b1c, "button3_right0" },
    { &g_8c525b20, "button3_right1" },
    { &g_8c525b14, "button3_center0" },
    { &g_8c525b18, "button3_center1" },
    { &g_8c525cc4, "bracket1" },
    { &g_8c525cc8, "bracket2" },
    { &g_8c525c60, "ui/bracket1_layer" },
    { &g_8c525c64, "ui/bracket2_layer" },
    { NULL, NULL }
};

static item_t g_8c10993c = { 105, 100, 88, 120, 0, (itemEvent_t)fn_8c0a26cc, (itemKey_t)fn_8c0a2810, (itemDraw_t)fn_8c0a2a7c };
static item_t g_8c10995c = { 105, 101, 375, 295, 0, (itemEvent_t)fn_8c0a26cc, (itemKey_t)fn_8c0a2810, (itemDraw_t)fn_8c0a2964 };
static item_t g_8c10997c = { 105, 102, 375, 330, 0, (itemEvent_t)fn_8c0a26cc, (itemKey_t)fn_8c0a2810, (itemDraw_t)fn_8c0a2964 };
static bitmap_t g_8c10999c = { { 104, 103, 90, 375, 1, (itemEvent_t)fn_8c0a26cc, NULL, fn_8c0a2d34 }, 171, 72, &g_8c525b0c, &g_8c525b10 };
static bitmap_t g_8c1099cc = { { 104, 105, 246, 370, 1, (itemEvent_t)fn_8c0a26cc, NULL, fn_8c0a2d34 }, 147, 78, &g_8c525b14, &g_8c525b18 };
static bitmap_t g_8c1099fc = { { 104, 104, 379, 375, 1, (itemEvent_t)fn_8c0a26cc, NULL, fn_8c0a2d34 }, 171, 72, &g_8c525b1c, &g_8c525b20 };
static void *g_8c109a2c[7] = { &g_8c10993c, &g_8c10995c, &g_8c10997c, &g_8c10999c, &g_8c1099cc, &g_8c1099fc, NULL };
static menu_t g_8c109a48 = { 1, 6, g_8c109a2c, NULL, fn_8c0a2e08 };

void fn_8c0a2e98(void)
{
    int i;
    slot_t *b;
    char *type;

    fn_8c0ae940(g_8c1098ac);
    g_8c520990 = 0;
    g_8c52098c = 0;
    for (i = 0, b = g_8c5209a8; i < 4; i++, b++) {
        if (b->bot) {
            if (!Q_stricmp(b->name, "OFF")) {
                continue;
            }
            g_8c520990++;
        } else {
            g_8c52098c++;
        }
    }
    g_8c5209a0 = 0;
    for (i = 0; i < 38; i++) {
        type = Info_ValueForKey(dc_arenaInfos[i], "type");
        if (!strstr(type, g_8c109cb4[g_8c5219d8])) {
            continue;
        }
        if (g_8c52098c > 1) {
            if (g_8c52098c == 2 && !strstr(type, "ss2")) {
                continue;
            }
            if (g_8c52098c >= 3 && !strstr(type, "ss4")) {
                continue;
            }
        } else if (strstr(type, "ss2") && !strstr(type, "ss4")) {
            continue;
        }
        g_8c5207c4[g_8c5209a0].info = dc_arenaInfos[i];
        g_8c5207c4[g_8c5209a0].shader = 0;
        g_8c5209a0++;
    }
    g_8c5209a4 = 0;
    g_8c5207c0 = 0;
    g_8c520994 = 0;
    g_8c520998 = 0;
    g_8c52099c = 0;
    switch (g_8c5219d8) {
    case 0:
        g_8c520994 = 20;
        break;
    case 1:
        g_8c520998 = 15;
        break;
    case 3:
        g_8c520998 = 20;
        break;
    case 4:
        g_8c520998 = 30;
        g_8c52099c = 5;
        break;
    }
    fn_8c0ae7a0(&g_8c109a48, 0);
}
