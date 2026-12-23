#include "ui_local.h"

// ui_playersettings.c; the DC in-game player setup menu (name, effects colour, handicap, crosshair, view toggles).

static void fn_8c0a5944(menufield_t *item, int focus);
static int fn_8c0a598e(void *m, void *item, int down, int key);
static void fn_8c0a5a48(item_t *item, int focus);
static int fn_8c0a5bf0(void *m, void *item, int down, int key);
static void fn_8c0a5c76(item_t *item, int focus);
static int fn_8c0a5d4c(void *m, void *item, int down, int key);
static void fn_8c0a5e10(item_t *item, int focus);
static int fn_8c0a5eb2(void *m, void *item, int down, int key);
static void fn_8c0a5fba(item_t *item, int focus);
static void fn_8c0a60dc(item_t *item, int focus);
static void fn_8c0a6140(void);
static int fn_8c0a6726(item_t *item, int key);
static int fn_8c0a6800(int player, int key);

static menufield_t g_8c10a398 = { { 103, 100, 264, 143, 1, (itemEvent_t)fn_8c0a6726, NULL, (itemDraw_t)fn_8c0a5944 }, { "PLAYER NAME:", "", 0x202, &g_8c10d820, 0xa0a0a0ff, 0xa0a0a0ff, 64, 10 } };
static item_t g_8c10a468 = { 105, 101, 320, 175, 0, (itemEvent_t)fn_8c0a6726, fn_8c0a598e, (itemDraw_t)fn_8c0a5a48 };
static item_t g_8c10a488 = { 105, 103, 320, 200, 0, (itemEvent_t)fn_8c0a6726, fn_8c0a5bf0, (itemDraw_t)fn_8c0a5c76 };
static item_t g_8c10a4a8 = { 105, 102, 320, 225, 0, (itemEvent_t)fn_8c0a6726, fn_8c0a5d4c, (itemDraw_t)fn_8c0a5e10 };
static item_t g_8c10a4c8 = { 105, 105, 320, 250, 0, (itemEvent_t)fn_8c0a6726, fn_8c0a5eb2, (itemDraw_t)fn_8c0a5fba };
static item_t g_8c10a4e8 = { 105, 104, 320, 275, 0, (itemEvent_t)fn_8c0a6726, fn_8c0a5eb2, (itemDraw_t)fn_8c0a5fba };
static item_t g_8c10a508 = { 105, 106, 320, 300, 0, (itemEvent_t)fn_8c0a6726, fn_8c0a5eb2, (itemDraw_t)fn_8c0a5fba };
static item_t g_8c10a548 = { 105, 108, 320, 370, 0, (itemEvent_t)fn_8c0a6726, NULL, (itemDraw_t)fn_8c0a60dc };
static void *g_8c10a568[] = { &g_8c10a398, &g_8c10a468, &g_8c10a488, &g_8c10a4a8, &g_8c10a4c8, &g_8c10a4e8, &g_8c10a508, &g_8c10a548 };
static menu_t g_8c10a58c = { 1, 8, g_8c10a568, NULL, fn_8c0a6140, fn_8c0a6800 };

static int g_8c522dd4;
static int g_8c522dd8;
static int g_8c522ddc;
static int g_8c522de0;
static int g_8c522de4;
static int g_8c522de8;
static int g_8c522dec;
static int g_8c522df0;
static int g_8c522df4;
static playerInfo_t head;

static void fn_8c0a58a0(int x, int y, char *text, int focus)
{
    unsigned int color;
    int style;

    if (focus) {
        fn_8c0af39c(x - 200, y - 2, 120, 21, 0xff770000, 0xff770050, g_8c525aa0);
        fn_8c0af39c(x - 80, y - 2, 100, 21, 0xff770050, 0xff770000, g_8c525aa0);
        color = 0xff7700ff;
        style = 20;
    } else {
        color = 0x707070ff;
        style = 4;
    }
    fn_8c0aef24(x, y, &g_8c10d6e0, color, style, text);
}

static void fn_8c0a5944(menufield_t *item, int focus)
{
    int x;
    int y;

    x = item->generic.x;
    y = item->generic.y;
    item->generic.x += g_8c522df0;
    fn_8c0adcc8(item, focus);
    item->generic.x -= g_8c522df0;
    fn_8c0a58a0(g_8c522df0 + x + 192, y - 28, "PLAYER NAME:", focus);
}

static int fn_8c0a598e(void *m, void *item, int down, int key)
{
    int ret;

    (void)m;
    (void)item;
    (void)down;
    ret = 0;
    switch (key) {
    case 210:
    case 185:
    case 202:
    case 133:
    case 168:
        g_8c522dd4 = (g_8c522dd4 + 6) % 7;
        ret = 1;
        fn_8c0ae612(g_8c525c74);
        break;
    case 211:
    case 186:
    case 203:
    case 134:
    case 170:
    case 191:
    case 13:
        g_8c522dd4 = (g_8c522dd4 + 1) % 7;
        ret = 1;
        fn_8c0ae612(g_8c525c74);
        break;
    }
    return ret;
}

static void fn_8c0a5a48(item_t *item, int focus)
{
    int x;
    int y;
    int i;
    int cx;
    int color;

    x = item->x + g_8c522df0;
    y = item->y;
    fn_8c0a58a0(x - 10, y + 4, "FX:", focus);
    cx = x + 14;
    for (i = 0; i < 7; i++, cx += 21) {
        if (i == g_8c522dd4) {
            color = g_8c10a348[i].on;
        } else {
            color = g_8c10a348[i].off;
        }
        fn_8c0af296(cx, y + 4, 18, 16, color, g_8c525aa0);
    }
    if (focus) {
        fn_8c0aef24(x - 10, y + 3, &g_8c10d708, 0xff7700ff, 18, "\002        \003");
    }
}

static int fn_8c0a5bf0(void *m, void *item, int down, int key)
{
    int ret;

    (void)m;
    (void)item;
    (void)down;
    ret = 0;
    switch (key) {
    case 210:
    case 185:
    case 202:
    case 133:
    case 168:
        g_8c522dd8 = (g_8c522dd8 + 95) % 100;
        ret = 1;
        fn_8c0ae612(g_8c525c74);
        break;
    case 211:
    case 186:
    case 203:
    case 134:
    case 170:
    case 191:
    case 13:
        g_8c522dd8 = (g_8c522dd8 + 5) % 100;
        ret = 1;
        fn_8c0ae612(g_8c525c74);
        break;
    }
    return ret;
}

static void fn_8c0a5c76(item_t *item, int focus)
{
    int x;
    int y;
    unsigned int color;

    x = item->x + g_8c522df0;
    y = item->y;
    fn_8c0a58a0(x - 10, y + 4, "HANDICAP:", focus);
    if (focus) {
        color = 0xff7700ff;
    } else {
        color = 0x707070ff;
    }
    if (!g_8c522dd8 || g_8c522dd8 == 100) {
        fn_8c0aef24(x + 14, y + 3, &g_8c10d708, color, 2, "--");
    } else {
        fn_8c0aef24(x + 14, y + 3, &g_8c10d708, color, 2, va("%d", g_8c522dd8));
    }
    if (focus) {
        fn_8c0aef24(x - 10, y + 3, &g_8c10d708, 0xff7700ff, 18, "\002   \003");
    }
}

static int fn_8c0a5d4c(void *m, void *item, int down, int key)
{
    int ret;

    (void)m;
    (void)item;
    (void)down;
    ret = 0;
    switch (key) {
    case 210:
    case 185:
    case 202:
    case 133:
    case 168:
        g_8c522ddc = (g_8c522ddc + 10) % 11;
        ret = 1;
        fn_8c0ae612(g_8c525c74);
        break;
    case 211:
    case 186:
    case 203:
    case 134:
    case 170:
    case 191:
    case 13:
        g_8c522ddc = (g_8c522ddc + 1) % 11;
        ret = 1;
        fn_8c0ae612(g_8c525c74);
        break;
    }
    return ret;
}

static void fn_8c0a5e10(item_t *item, int focus)
{
    int x;
    int y;
    unsigned int color;

    x = item->x + g_8c522df0;
    y = item->y;
    fn_8c0a58a0(x - 10, y + 4, "CROSSHAIR:", focus);
    if (focus) {
        color = 0xff7700ff;
    } else {
        color = 0x707070ff;
    }
    if (!g_8c522ddc) {
        fn_8c0aef24(x + 14, y + 3, &g_8c10d708, color, 2, "-");
    } else {
        fn_8c0af296(x + 10, y, 24, 24, -1, g_8c5219dc[g_8c522ddc - 1]);
    }
    if (focus) {
        fn_8c0aef24(x - 10, y + 3, &g_8c10d708, 0xff7700ff, 18, "\002  \003");
    }
}

static int fn_8c0a5eb2(void *m, void *item, int down, int key)
{
    int *p;
    int ret;

    (void)m;
    (void)down;
    ret = 0;
    if (item == &g_8c10a4c8) {
        p = &g_8c522de8;
    } else if (item == &g_8c10a4e8) {
        p = &g_8c522de0;
    } else if (item == &g_8c10a508) {
        p = &g_8c522de4;
    } else {
        return 0;
    }
    switch (key) {
    case 210:
    case 211:
    case 205:
    case 207:
    case 185:
    case 202:
    case 133:
    case 168:
    case 186:
    case 203:
    case 134:
    case 170:
    case 191:
    case 13:
        *p ^= 1;
        ret = 1;
        fn_8c0ae612(g_8c525c74);
        break;
    }
    return ret;
}

static void fn_8c0a5fba(item_t *item, int focus)
{
    int x;
    int y;
    unsigned int color;
    int v;
    char *label;

    x = item->x + g_8c522df0;
    y = item->y;
    if (focus) {
        color = 0xff7700ff;
    } else {
        color = 0x707070ff;
    }
    if (item == &g_8c10a4c8) {
        label = "BODY VIEW:";
        v = g_8c522de8;
    } else if (item == &g_8c10a4e8) {
        label = "STATUS BAR:";
        v = g_8c522de0;
    } else if (item == &g_8c10a508) {
        label = "MESSAGES:";
        v = g_8c522de4;
    } else {
        return;
    }
    fn_8c0a58a0(x - 10, y + 4, label, focus);
    if (!v) {
        fn_8c0aef24(x + 14, y + 4, &g_8c10d6e0, -1, 2, "\215");
        fn_8c0aef24(x + 34, y + 4, &g_8c10d6e0, color, 2, "OFF");
    } else {
        fn_8c0aef24(x + 14, y + 4, &g_8c10d6e0, -1, 2, "\214");
        fn_8c0aef24(x + 34, y + 4, &g_8c10d6e0, color, 2, "ON");
    }
    if (focus) {
        fn_8c0aef24(x - 10, y + 3, &g_8c10d708, 0xff7700ff, 18, "\002    \003");
    }
}

static void fn_8c0a60dc(item_t *item, int focus)
{
    int x;
    int y;
    unsigned int color;
    int style;

    x = item->x + g_8c522df0;
    y = item->y;
    if (focus) {
        color = 0xc05900ff;
        style = 24;
    } else {
        color = 0x202020ff;
        style = 8;
    }
    fn_8c0aef24(x, y, &g_8c10d7a8, color, style, "\010\011\011\011\011\011\011\012");
    fn_8c0aef24(x, y, &g_8c10d7a8, 0xc0c0c0ff, 8, "\005\006\006\006\006\006\006\007");
    fn_8c0aef24(x, y + 2, &g_8c10d6e0, 0xc0c0c0ff, 8, "DONE");
}

static void fn_8c0a6140(void)
{
    float t;
    float angles[3];
    float origin[3];
    float mins[3];
    float maxs[3];

    g_8c525b44[g_8c10a58c.depth - 1]->draw();
    if (g_8c522dec > 0) {
        t = (uis.realtime - g_8c522dec) * 0.003f;
        if (t > 1.0f) {
            t = 1.0f;
            g_8c522dec = 0;
        }
    } else if (g_8c522dec < 0) {
        t = 1 - (uis.realtime + g_8c522dec) * 0.003f;
        if (t < 0) {
            g_8c522dec = 0;
            fn_8c0ae69c(1, -1);
            return;
        }
    } else {
        t = 1.0f;
    }
    g_8c522df0 = 535 - t * 535;
    fn_8c09fecc(g_8c522df0 + 105, 95, 430, 290, va("PLAYER %d", g_8c522df4 + 1));
    if (head.headModel) {
        angles[1] = (uis.realtime - g_8c10a58c.time) * 0.02f + 180;
        angles[0] = 0;
        angles[2] = 0;
        trap_R_ModelBounds(head.headModel, mins, maxs);
        origin[0] = (maxs[2] - mins[2]) * 2.6119404f;
        origin[1] = 0.5f * (mins[1] + maxs[1]);
        origin[2] = -(0.5f * (mins[2] + maxs[2]));
        origin[0] = origin[0] + head.headOffset[0];
        origin[1] = origin[1] + head.headOffset[1];
        origin[2] = origin[2] + head.headOffset[2];
        DC_Draw3DModel(g_8c522df0 + 130, 100, 110, 110, head.headModel, head.headSkin, origin, angles);
    }
    fn_8c0adf18(&g_8c10a58c);
}

static void fn_8c0a63b0(int n)
{
    char buf[64];
    int model;
    int skin;
    int c;
    float min;

    fn_8c0adce2(&g_8c10a398, Cvar_VariableString(va("name%d", n)));
    min = 0;
    c = Com_Clamp(min, 6.0f, trap_Cvar_VariableValue(va("color%d", n)) - 1);
    g_8c522dd4 = g_8c109ccc[c];
    g_8c522ddc = Com_Clamp(min, 11.0f, trap_Cvar_VariableValue(va("crosshair%d", n)));
    g_8c522dd8 = (int)Com_Clamp(min, 100.0f, trap_Cvar_VariableValue(va("handicap%d", n))) % 100;
    g_8c522de0 = trap_Cvar_VariableValue(va("statusbar%d", n));
    g_8c522de4 = trap_Cvar_VariableValue(va("messages%d", n));
    g_8c522de8 = trap_Cvar_VariableValue(va("thirdperson%d", n));
    trap_Cvar_VariableStringBuffer(va("model%d", n), buf, 64);
    if (!fn_8c0a521a(buf, &model, &skin)) {
        strcpy(buf, "sarge/default");
    }
    memset(&head, 0, sizeof(head));
    UI_RegisterClientModelname(&head, buf);
}

static void fn_8c0a6600(int n)
{
    char buf[64];

    fn_8c0af764(g_8c10a398.field.buffer, 64, 11, 1, buf);
    trap_Cvar_Set(va("name%d", n), buf);
    trap_Cvar_SetValue(va("color%d", n), g_8c109ce8[g_8c522dd4]);
    if (!g_8c522dd8) {
        g_8c522dd8 = 100;
    }
    trap_Cvar_SetValue(va("handicap%d", n), g_8c522dd8);
    trap_Cvar_SetValue(va("crosshair%d", n), g_8c522ddc);
    trap_Cvar_SetValue(va("thirdperson%d", n), g_8c522de8);
    trap_Cvar_SetValue(va("statusbar%d", n), g_8c522de0);
    trap_Cvar_SetValue(va("messages%d", n), g_8c522de4);
}

void fn_8c0a670a(void)
{
    fn_8c0a6600(g_8c522df4);
    fn_8c0a029a();
    g_8c522dec = -uis.realtime;
}

static int fn_8c0a6726(item_t *item, int key)
{
    int ret;

    ret = 0;
    switch (item->id) {
    case 100:
        if (key == 103 || key == 104) {
            ret = -1;
        }
        break;
    case 108:
        if (key == 100) {
            fn_8c0a670a();
            ret = -1;
        } else if (key == 103 || key == 104) {
            ret = -1;
        }
        break;
    }
    return ret;
}

static int fn_8c0a6800(int player, int key)
{
    if (g_8c522dec) {
        return 0;
    }
    switch (key) {
    case 207:
    case 204:
    case 192:
    case 27:
        fn_8c0a670a();
        return 0;
    }
    return fn_8c0ae092(&g_8c10a58c, player, key);
}

void fn_8c0a6860(int n)
{
    int i;

    g_8c522df4 = n;
    fn_8c0a63b0(n);
    for (i = 0; i < 10; i++) {
        g_8c5219dc[i] = trap_R_RegisterShaderNoMip(va("gfx/2d/crosshair%c", 'a' + i));
    }
    fn_8c0a0202(0);
    g_8c522dec = uis.realtime;
    fn_8c0ae7a0(&g_8c10a58c, 1);
}
