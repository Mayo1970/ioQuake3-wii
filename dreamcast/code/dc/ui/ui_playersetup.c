#include "ui_local.h"

// ui_playersetup.c; the DC player setup menu (name, effects colour, handicap, crosshair, model list with a 3D preview).

static void fn_8c0a4440(menufield_t *f, int focus);
static int fn_8c0a4570(void *m, void *item, int player, int key);
static void fn_8c0a45ee(item_t *item, int focus);
static int fn_8c0a47e8(void *m, void *item, int player, int key);
static void fn_8c0a4868(item_t *item, int focus);
static int fn_8c0a4994(void *m, void *item, int player, int key);
static void fn_8c0a4a12(item_t *item, int focus);
static int fn_8c0a4b36(void *m, void *item, int player, int key);
static void fn_8c0a4d40(item_t *item, int focus);
static void fn_8c0a4fd4(item_t *item, int focus);
static void fn_8c0a502c(void);
static int fn_8c0a55e4(item_t *item, int key);
static void fn_8c0a5564(void *m, int key);
static int fn_8c0a56e8(int player, int key);

int g_8c109ccc[7] = { 4, 2, 3, 0, 5, 1, 6 };
int g_8c109ce8[7] = { 4, 6, 2, 3, 1, 5, 7 };

static shaderinfo_t g_8c109d04[] = {
    { &g_8c525b24, "ui/back_layer02" },
    { &g_8c525b28, "ui/back_layer03" },
    { &g_8c525b04, "bracket_left" },
    { &g_8c525b08, "bracket_right" },
    { &g_8c525cc4, "bracket1" },
    { &g_8c525cc8, "bracket2" },
    { &g_8c525c60, "ui/bracket1_layer" },
    { &g_8c525c64, "ui/bracket2_layer" },
    { &g_8c525ba8, "select" },
    { NULL, NULL }
};

static menufield_t g_8c109d54 = { { 103, 100, 314, 128, 1, (itemEvent_t)fn_8c0a55e4, NULL, (itemDraw_t)fn_8c0a4440 }, { "PLAYER NAME:", "", 0x202, &g_8c10d708, 0xa0a0a0ff, 0xa0a0a0ff, 64, 11 } };
static item_t g_8c109e24 = { 105, 101, 280, 165, 0, (itemEvent_t)fn_8c0a55e4, fn_8c0a4570, (itemDraw_t)fn_8c0a45ee };
static item_t g_8c109e44 = { 105, 103, 280, 200, 0, (itemEvent_t)fn_8c0a55e4, fn_8c0a47e8, (itemDraw_t)fn_8c0a4868 };
static item_t g_8c109e64 = { 105, 102, 280, 235, 0, (itemEvent_t)fn_8c0a55e4, fn_8c0a4994, (itemDraw_t)fn_8c0a4a12 };
static item_t g_8c109e84 = { 105, 105, 420, 280, 0, (itemEvent_t)fn_8c0a55e4, NULL, (itemDraw_t)fn_8c0a4fd4 };
static item_t g_8c109ea4 = { 105, 104, 0, 320, 0, (itemEvent_t)fn_8c0a55e4, fn_8c0a4b36, (itemDraw_t)fn_8c0a4d40 };
static helpbox_t g_8c109ec4 = { { 102, 106, 0, 415, 16 }, NULL, 0, 26 };
static void *g_8c109f00[] = { &g_8c109d54, &g_8c109e24, &g_8c109e44, &g_8c109e64, &g_8c109e84, &g_8c109ea4, &g_8c109ec4 };
static menu_t g_8c109f1c = { 1, 7, g_8c109f00, NULL, fn_8c0a502c, fn_8c0a56e8, fn_8c0a5564 };
char *g_8c109f48[3] = { "male", "female", "neutral" };
modelinfo_t g_8c109f54[23] = {
    { "anarki", 0, 1.0, 3, { "default", "red", "blue" } },
    { "biker", 0, 1.0, 7, { "default", "red", "blue", "cadavre", "hossman", "slammer", "stroggo" } },
    { "bitterman", 0, 1.0, 3, { "default", "red", "blue" } },
    { "bones", 0, 1.0, 4, { "default", "red", "blue", "bones" } },
    { "crash", 1, 1.0, 3, { "default", "red", "blue" } },
    { "doom", 0, 1.0, 4, { "default", "red", "blue", "phobos" } },
    { "grunt", 0, 1.0, 4, { "default", "red", "blue", "stripe" } },
    { "hunter", 1, 1.0, 4, { "default", "red", "blue", "harpy" } },
    { "keel", 0, 1.0, 3, { "default", "red", "blue" } },
    { "klesk", 2, 1.0, 4, { "default", "red", "blue", "flisk" } },
    { "lucy", 1, 1.0, 4, { "default", "red", "blue", "angel" } },
    { "major", 1, 1.0, 4, { "default", "red", "blue", "daemia" } },
    { "mynx", 1, 1.0, 3, { "default", "red", "blue" } },
    { "orbb", 2, 1.0, 3, { "default", "red", "blue" } },
    { "ranger", 0, 1.0, 4, { "default", "red", "blue", "wrack" } },
    { "razor", 0, 1.0, 5, { "default", "red", "blue", "id", "patriot" } },
    { "sarge", 0, 1.0, 5, { "default", "red", "blue", "krusade", "roderic" } },
    { "slash", 1, 1.0, 5, { "default", "red", "blue", "grrl", "yuriko" } },
    { "sorlag", 1, 1.2, 3, { "default", "red", "blue" } },
    { "tankjr", 0, 1.2, 3, { "default", "red", "blue" } },
    { "uriel", 0, 1.4, 4, { "default", "red", "blue", "zael" } },
    { "visor", 0, 1.0, 4, { "default", "red", "blue", "gorre" } },
    { "xaero", 0, 1.0, 3, { "default", "red", "blue" } }
};
fxcolor_t g_8c10a348[7] = {
    { 0xcc0000ff, 0x440000ff },
    { 0xcccc00ff, 0x444400ff },
    { 0x00cc00ff, 0x004400ff },
    { 0x00ccccff, 0x004444ff },
    { 0x0000ccff, 0x000044ff },
    { 0xcc00ccff, 0x440044ff },
    { 0xccccccff, 0x444444ff }
};
static char *g_8c10a380[6] = {
    "^/ENTER THE NAME FOR YOUR CHARACTER. ",
    "^/USE ^1\023^/ OR \002\003 TO SELECT AN EFFECTS COLOR. ",
    "^/USE ^1\023^/ OR \002\003 TO SET YOUR HANDICAP. A SMALLER VALUE DENOTES A MORE EXTREME HANDICAP. ",
    "^/USE ^1\023^/ OR \002\003 TO SELECT A CROSSHAIR. ",
    "^/RETURN TO PREVIOUS MENU. ",
    "^/USE \002\003 TO SCROLL THROUGH MODELS. USE ^1\023^/ OR ENTER TO CHOOSE. "
};

int g_8c5219dc[10];
refdef_t g_8c521a04;
playerInfo_t g_8c521b74;
static float g_8c521e74;
static int g_8c521e78;
static int g_8c521e7c;
static int g_8c521e80;
static char g_8c521e84[32];
static float g_8c521ea4;
static modelentry_t g_8c521ea8[161];
static int g_8c522dc0;
static int g_8c522dc4;
static int g_8c522dc8;
static float g_8c522dcc;
static int g_8c522dd0;

static void fn_8c0a4110(void)
{
    g_8c521ea4 = 0.5f;
    memset(&g_8c521a04, 0, sizeof(g_8c521a04));
    g_8c521a04.rdflags = 1;
    g_8c521a04.x = -140;
    g_8c521a04.y = 0;
    g_8c521a04.width = 640;
    g_8c521a04.height = 480;
    g_8c521a04.fov_x = 90;
    g_8c521a04.fov_y = 73.74f;
}

static void fn_8c0a4150(void)
{
    int index;
    int skin;
    char model[64];
    modelentry_t *e;

    e = &g_8c521ea8[g_8c522dc4];
    sprintf(model, "%s/%s", e->model, e->skin);
    if (!Q_stricmp(model, g_8c521e84)) {
        return;
    }
    strcpy(g_8c521e84, model);
    fn_8c0a521a(model, &index, &skin);
    g_8c521e74 = g_8c109f54[index].scale;
    fn_8c0ac804();
    fn_8c0ac882(1);
    UI_PlayerInfo_SetModel(&g_8c521b74, model);
    UI_PlayerInfo_SetInfo(&g_8c521b74, 14, 11, 0, 0, 2, 0);
}

static void fn_8c0a4260(void)
{
    float angle;
    float dist;
    float angles[3];
    float org[3];

    if (uis.keyDown[201]) {
        g_8c521ea4 -= uis.frametime * 0.00125f;
        if (g_8c521ea4 < 0) {
            g_8c521ea4 = 0;
        }
    } else if (uis.keyDown[200]) {
        g_8c521ea4 += uis.frametime * 0.00125f;
        if (g_8c521ea4 > 1) {
            g_8c521ea4 = 1;
        }
    }
    g_8c5259f0 = uis.realtime * 0.4f;
    g_8c521a04.time = g_8c5259f0;
    angle = (uis.realtime - g_8c109f1c.time) * 0.0005f + 1.57f;
    dist = -(g_8c521e74 * 58);
    g_8c521a04.vieworg[0] = dist * cos(angle);
    g_8c521a04.vieworg[1] = dist * sin(angle);
    g_8c521a04.vieworg[2] = g_8c521ea4 * 55 + -15;
    angles[1] = angle * 57.2957802f;
    angles[0] = g_8c521ea4 * 45 + -15;
    angles[2] = 0;
    AnglesToAxis(angles, g_8c521a04.viewaxis);
    trap_R_ClearScene();
    UI_DrawPlayer(&g_8c521b74);
    org[0] = g_8c521a04.vieworg[0] * 2;
    org[1] = g_8c521a04.vieworg[1] * 2;
    org[2] = g_8c521a04.vieworg[2] * 5;
    trap_R_AddLightToScene(org, 800, 1, 1, 1);
    DC_RenderScene(&g_8c521a04);
}

static void fn_8c0a4440(menufield_t *f, int focus)
{
    int x;
    int y;
    int color;
    int style;
    char *name;
    modelentry_t *e;
    char buf[32];

    x = f->generic.x;
    y = f->generic.y;
    fn_8c0ae34c(x - 34, y - 6, 40, 32, 280, 0x40008020);
    if (focus) {
        color = 0xff7700ff;
        style = 18;
    } else {
        color = 0x707070ff;
        style = 2;
    }
    fn_8c0aef24(x + 12, y - 26, &g_8c10d6e0, color, style, "PLAYER NAME:");
    if (!focus && g_8c109f00[g_8c109f1c.cursor] == &g_8c109ea4) {
        e = &g_8c521ea8[g_8c522dc4];
        if (!Q_stricmp(e->skin, "default") || !Q_stricmp(e->skin, "red") || !Q_stricmp(e->skin, "blue")) {
            name = e->model;
        } else {
            name = e->skin;
        }
        strcpy(buf, name);
        Q_strupr(buf);
        fn_8c0aef24(x, y, &g_8c10d708, 0x8888ffff, 2, buf);
    } else {
        fn_8c0adcc8(f, focus);
    }
}

static int fn_8c0a4570(void *m, void *item, int player, int key)
{
    int ret;

    (void)m;
    (void)item;
    (void)player;
    ret = 0;
    switch (key) {
    case 210:
    case 185:
    case 133:
    case 168:
        g_8c521e80 = (g_8c521e80 + 6) % 7;
        ret = 1;
        fn_8c0ae612(g_8c525c74);
        break;
    case 205:
    case 211:
    case 186:
    case 134:
    case 170:
    case 191:
    case 13:
        g_8c521e80 = (g_8c521e80 + 1) % 7;
        ret = 1;
        fn_8c0ae612(g_8c525c74);
        break;
    }
    return ret;
}

static void fn_8c0a45ee(item_t *item, int focus)
{
    int x;
    int y;
    int i;
    int cx;
    int color;
    int style;

    x = item->x;
    y = item->y;
    fn_8c0ae34c(x + 52, y, 30, 24, 228, 0x40008020);
    for (cx = x + 94, i = 0; i < 7; i++, cx += 21) {
        if (i == g_8c521e80) {
            color = g_8c10a348[i].on;
        } else {
            color = g_8c10a348[i].off;
        }
        fn_8c0af296(cx, y + 4, 18, 16, color, g_8c525aa0);
    }
    if (focus) {
        fn_8c0aef24(x + 70, y + 3, &g_8c10d708, 0xff7700ff, 18, "\002        \003");
        color = 0xff7700ff;
        style = 18;
    } else {
        color = 0x707070ff;
        style = 2;
    }
    fn_8c0aef24(x, y + 4, &g_8c10d6e0, color, style, "FX:");
}

static int fn_8c0a47e8(void *m, void *item, int player, int key)
{
    int ret;

    (void)m;
    (void)item;
    (void)player;
    ret = 0;
    switch (key) {
    case 210:
    case 185:
    case 133:
    case 168:
        g_8c521e7c = (g_8c521e7c + 95) % 100;
        ret = 1;
        fn_8c0ae612(g_8c525c74);
        break;
    case 205:
    case 211:
    case 186:
    case 134:
    case 170:
    case 191:
    case 13:
        g_8c521e7c = (g_8c521e7c + 5) % 100;
        ret = 1;
        fn_8c0ae612(g_8c525c74);
        break;
    }
    return ret;
}

static void fn_8c0a4868(item_t *item, int focus)
{
    int x;
    int y;
    int color;
    int style;

    x = item->x;
    y = item->y;
    fn_8c0ae34c(x + 148, y, 30, 24, 132, 0x40008020);
    if (focus) {
        color = 0xff7700ff;
    } else {
        color = 0x707070ff;
    }
    if (!g_8c521e7c || g_8c521e7c == 100) {
        fn_8c0aef24(x + 216, y + 3, &g_8c10d708, color, 8, "--");
    } else {
        fn_8c0aef24(x + 216, y + 3, &g_8c10d708, color, 8, va("%d", g_8c521e7c));
    }
    if (focus) {
        fn_8c0aef24(x + 168, y + 3, &g_8c10d708, 0xff7700ff, 18, "\002   \003");
        color = 0xff7700ff;
        style = 18;
    } else {
        color = 0x707070ff;
        style = 2;
    }
    fn_8c0aef24(x - 2, y + 4, &g_8c10d6e0, color, style, "HANDICAP:");
}

static int fn_8c0a4994(void *m, void *item, int player, int key)
{
    int ret;

    (void)m;
    (void)item;
    (void)player;
    ret = 0;
    switch (key) {
    case 210:
    case 185:
    case 133:
    case 168:
        g_8c521e78 = (g_8c521e78 + 10) % 11;
        ret = 1;
        fn_8c0ae612(g_8c525c74);
        break;
    case 205:
    case 211:
    case 186:
    case 134:
    case 170:
    case 191:
    case 13:
        g_8c521e78 = (g_8c521e78 + 1) % 11;
        ret = 1;
        fn_8c0ae612(g_8c525c74);
        break;
    }
    return ret;
}

static void fn_8c0a4a12(item_t *item, int focus)
{
    int x;
    int y;
    int color;
    int style;

    x = item->x;
    y = item->y;
    fn_8c0ae34c(x + 164, y, 30, 24, 116, 0x40008020);
    if (focus) {
        color = 0xff7700ff;
    } else {
        color = 0x707070ff;
    }
    if (!g_8c521e78) {
        fn_8c0aef24(x + 223, y + 3, &g_8c10d708, color, 8, "-");
    } else {
        fn_8c0aef24(x + 223, y + 3, &g_8c10d708, color, 8, va("%c", g_8c521e78 + 64));
        fn_8c0af296(152, 192, 48, 48, -1, g_8c5219dc[g_8c521e78 - 1]);
    }
    if (focus) {
        fn_8c0aef24(x + 186, y + 3, &g_8c10d708, 0xff7700ff, 18, "\002  \003");
        color = 0xff7700ff;
        style = 18;
    } else {
        color = 0x707070ff;
        style = 2;
    }
    fn_8c0aef24(x, y + 4, &g_8c10d6e0, color, style, "CROSSHAIR:");
}

static int fn_8c0a4b36(void *m, void *item, int player, int key)
{
    int ret;

    (void)m;
    (void)item;
    if (g_8c522dcc) {
        return 1;
    }
    ret = 0;
    switch (key) {
    case 210:
    case 185:
    case 133:
    case 168:
        g_8c522dc4 = (g_8c522dc0 + g_8c522dc4 - 1) % g_8c522dc0;
        if (g_8c522dc4 == (g_8c522dc0 + g_8c522dc8 - 1) % g_8c522dc0) {
            g_8c522dc8 = g_8c522dc4;
            g_8c522dcc = -50.0f;
        }
        fn_8c0ae612(g_8c525c74);
        ret = 1;
        break;
    case 211:
    case 186:
    case 134:
    case 170:
        g_8c522dc4 = (g_8c522dc4 + 1) % g_8c522dc0;
        if (g_8c522dc4 == (g_8c522dc8 + 7) % g_8c522dc0) {
            g_8c522dc8 = (g_8c522dc8 + 1) % g_8c522dc0;
            g_8c522dcc = 50.0f;
        }
        fn_8c0ae612(g_8c525c74);
        ret = 1;
        break;
    case 208:
    case 209:
    case 131:
    case 166:
    case 132:
    case 172:
    case 183:
    case 184:
    case 212:
    case 213:
        fn_8c0a4150();
        break;
    case 205:
    case 191:
    case 13:
        fn_8c0a4150();
        fn_8c0ae612(g_8c525c74);
        ret = 1;
        break;
    }
    return ret;
}

static void fn_8c0a4d40(item_t *item, int focus)
{
    int y;
    int cx;
    int i;
    int n;
    int color;
    float f;
    modelentry_t *e;

    if (g_8c522dcc > 0) {
        g_8c522dcc -= uis.frametime * 0.4f;
        if (g_8c522dcc < 0) {
            g_8c522dcc = 0;
        }
    } else if (g_8c522dcc < 0) {
        g_8c522dcc += uis.frametime * 0.4f;
        if (g_8c522dcc > 0) {
            g_8c522dcc = 0;
        }
    }
    y = item->y;
    fn_8c0ae34c(80, y, 64, 64, 480, 0x40008020);
    if (g_8c522dcc) {
        fn_8c0af64c(146, 0, 350, 480);
    }
    cx = g_8c522dcc + 96;
    for (i = -1; i < 8; i++, cx += 50) {
        if (!g_8c522dcc && (i < 0 || i > 6)) {
            continue;
        }
        n = (g_8c522dc0 + g_8c522dc8 + i) % g_8c522dc0;
        if (n == g_8c522dc4 && !g_8c522dcc) {
            color = -1;
        } else {
            color = 0x404040ff;
        }
        e = &g_8c521ea8[n];
        if (!e->icon) {
            e->icon = trap_R_RegisterShaderNoMip(va("models/players/%s/icon_%s", e->model, e->skin));
        }
        fn_8c0af296(cx, y + 8, 48, 48, color, e->icon);
    }
    if (g_8c522dcc) {
        fn_8c0af64c(0, 0, 0, 0);
    }
    if (focus) {
        fn_8c0aef24(110, y + 18, &g_8c10d7d0, 0x6666ddff, 18, "\002");
        fn_8c0aef24(500, y + 18, &g_8c10d7d0, 0x6666ddff, 18, "\003");
        f = sin(uis.realtime * 0.013333333f) * 0.15f + 0.85f;
        color = fn_8c0aed34(f, 0, 0x6666ddff);
    } else {
        color = 0x6666ddff;
    }
    if (!g_8c522dcc) {
        cx = (g_8c522dc0 + g_8c522dc4 - g_8c522dc8) % g_8c522dc0 * 50 + 146;
        fn_8c0af296(cx - 8, y, 64, 64, color, g_8c525ba8);
    }
}

static void fn_8c0a4fd4(item_t *item, int focus)
{
    int color;
    int style;

    (void)item;
    if (focus) {
        color = 0xc05900ff;
        style = 24;
    } else {
        color = 0x202020ff;
        style = 8;
    }
    fn_8c0aef24(g_8c109e84.x, g_8c109e84.y, &g_8c10d7a8, color, style, "\b\t\t\t\t\t\t\n");
    fn_8c0aef24(g_8c109e84.x, g_8c109e84.y, &g_8c10d7a8, 0xc0c0c0ff, 8, "\005\006\006\006\006\006\006\007");
    fn_8c0aef24(g_8c109e84.x, g_8c109e84.y + 2, &g_8c10d6e0, 0xc0c0c0ff, 8, "DONE");
}

static void fn_8c0a502c(void)
{
    fn_8c0b65a4();
    fn_8c0ae408(15, 80, 89, 320, 610, 90, NULL);
    fn_8c0adee0(va("PLAYER %d", g_8c522dd0 + 1));
    fn_8c0a4260();
    fn_8c0adf18(&g_8c109f1c);
}

int fn_8c0a5072(char *model, modelentry_t *list, int count, int *out)
{
    char mdl[64];
    char skin[64];
    char *p;
    int i;
    modelentry_t *e;

    strcpy(mdl, model);
    p = strstr(mdl, "/");
    if (p) {
        *p++ = 0;
        strcpy(skin, p);
    } else {
        strcpy(skin, "default");
    }
    *out = -1;
    for (e = list, i = 0; i < count; i++, e++) {
        if (!Q_stricmp(e->model, mdl) && !Q_stricmp(e->skin, skin)) {
            *out = i;
            break;
        }
    }
    if (*out < 0) {
        for (e = list, i = 0; i < count; i++, e++) {
            if (!Q_stricmp(e->model, mdl)) {
                *out = i;
                break;
            }
        }
    }
    return *out >= 0;
}

int fn_8c0a51a0(modelentry_t *list, int mode)
{
    int i;
    int j;
    int n;
    modelinfo_t *m;

    n = 0;
    for (i = 0, m = g_8c109f54; i < 23; i++, m++) {
        for (j = 0; j < m->numSkins; j++) {
            if (mode == 1 && j != 1) {
                continue;
            }
            if (mode == 2 && j != 2) {
                continue;
            }
            if (mode == 3 && (j < 1 || j > 2)) {
                continue;
            }
            list->model = m->model;
            list->skin = m->skins[j];
            list->sex = m->sex;
            list->icon = 0;
            list++;
            n++;
        }
    }
    return n;
}

int fn_8c0a521a(char *name, int *index, int *skin)
{
    char mdl[64];
    char skn[64];
    char *p;
    int i;
    int j;
    modelinfo_t *m;

    strcpy(mdl, name);
    p = strstr(mdl, "/");
    if (p) {
        *p++ = 0;
        strcpy(skn, p);
    } else {
        strcpy(skn, "default");
    }
    for (m = g_8c109f54, i = 0; i < 23; i++, m++) {
        if (!Q_stricmp(mdl, m->model)) {
            break;
        }
    }
    if (i >= 23) {
        return 0;
    }
    for (j = 0; j < m->numSkins; j++) {
        if (!Q_stricmp(skn, m->skins[j])) {
            break;
        }
    }
    if (j >= m->numSkins) {
        return 0;
    }
    *index = i;
    *skin = j;
    return 1;
}

static void fn_8c0a5304(int player)
{
    char model[64];
    char name[64];
    modelentry_t *e;

    fn_8c0af764(g_8c109d54.field.buffer, 64, 11, 1, name);
    trap_Cvar_Set(va("name%d", player), name);
    trap_Cvar_SetValue(va("color%d", player), g_8c109ce8[g_8c521e80]);
    if (!g_8c521e7c) {
        g_8c521e7c = 100;
    }
    trap_Cvar_SetValue(va("handicap%d", player), g_8c521e7c);
    trap_Cvar_SetValue(va("crosshair%d", player), g_8c521e78);
    e = &g_8c521ea8[g_8c522dc4];
    sprintf(model, "%s/%s", e->model, e->skin);
    trap_Cvar_Set(va("model%d", player), model);
    trap_Cvar_Set(va("sex%d", player), g_8c109f48[e->sex]);
}

static void fn_8c0a5454(int player)
{
    int c;
    int found;
    char model[64];

    fn_8c0adce2(&g_8c109d54, Cvar_VariableString(va("name%d", player)));
    c = trap_Cvar_VariableValue(va("color%d", player)) - 1;
    if (c < 0 || c > 6) {
        c = 6;
    }
    g_8c521e80 = g_8c109ccc[c];
    g_8c521e78 = Com_Clamp(0, 11, trap_Cvar_VariableValue(va("crosshair%d", player)));
    g_8c521e7c = (int)Com_Clamp(0, 100, trap_Cvar_VariableValue(va("handicap%d", player))) % 100;
    trap_Cvar_VariableStringBuffer(va("model%d", player), model, 64);
    found = fn_8c0a5072(model, g_8c521ea8, g_8c522dc0, &g_8c522dc4);
    if (!found) {
        g_8c522dc4 = 0;
    }
    g_8c522dc8 = (g_8c522dc0 + g_8c522dc4 - 3) % g_8c522dc0;
    g_8c521e84[0] = 0;
    fn_8c0a4150();
}

static void fn_8c0a5564(void *m, int key)
{
    (void)m;
    if (key == 200) {
        fn_8c0a5304(g_8c522dd0);
    }
}

static int fn_8c0a55e4(item_t *item, int key)
{
    char *help;
    int next;

    help = NULL;
    next = 0;
    switch (item->id) {
    case 100:
        if (key == 101) {
            help = g_8c10a380[5];
            next = 104;
        } else if (key == 102) {
            help = g_8c10a380[1];
            next = 101;
        } else if (key == 103 || key == 104) {
            next = -1;
        }
        break;
    case 101:
        if (key == 101) {
            help = g_8c10a380[0];
            next = 100;
        } else if (key == 102) {
            help = g_8c10a380[2];
            next = 103;
        }
        break;
    case 103:
        if (key == 101) {
            help = g_8c10a380[1];
            next = 101;
        } else if (key == 102) {
            help = g_8c10a380[3];
            next = 102;
        }
        break;
    case 102:
        if (key == 101) {
            help = g_8c10a380[2];
            next = 103;
        } else if (key == 102) {
            help = g_8c10a380[4];
            next = 105;
        }
        break;
    case 105:
        if (key == 101) {
            help = g_8c10a380[3];
            next = 102;
        } else if (key == 102) {
            help = g_8c10a380[5];
            next = 104;
        } else if (key == 103 || key == 104) {
            next = -1;
        } else if (key == 100) {
            fn_8c0ae69c(0, -1);
            next = -1;
        }
        break;
    case 104:
        if (key == 101) {
            help = g_8c10a380[4];
            next = 105;
        } else if (key == 102) {
            help = g_8c10a380[0];
            next = 100;
        }
        break;
    }
    if (help) {
        g_8c109ec4.text = help;
        fn_8c0ada14(&g_8c109ec4);
    }
    return next;
}

static int fn_8c0a56e8(int player, int key)
{
    switch (key) {
    case 202:
    case 203:
    case 201:
    case 200:
        return 0;
    }
    return fn_8c0ae092(&g_8c109f1c, player, key);
}

void fn_8c0a5722(int player, int mode)
{
    int i;

    g_8c522dd0 = player;
    fn_8c0ae940(g_8c109d04);
    for (i = 0; i < 10; i++) {
        g_8c5219dc[i] = trap_R_RegisterShaderNoMip(va("gfx/2d/crosshair%c", 'a' + i));
    }
    g_8c522dc0 = fn_8c0a51a0(g_8c521ea8, mode);
    fn_8c0a5454(player);
    g_8c109ec4.text = g_8c10a380[0];
    fn_8c0ada14(&g_8c109ec4);
    fn_8c0a4110();
    g_8c522dcc = 0;
    fn_8c0ae7a0(&g_8c109f1c, 0);
}
