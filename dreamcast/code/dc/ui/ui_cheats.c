#include "ui_local.h"

// ui_cheats.c; the DC cheats panel (unlocked dmflags toggles) that slides in over the pause screen.

static int Cheats_Toggle(void *m, void *item, int a, int key);
static void Cheats_DrawItem(item_t *item, int focus);
static void Cheats_DrawDone(void *item, int focus);
static int Cheats_ItemKey(item_t *item, int key);
static void Cheats_Draw(void);
static int Cheats_Key(int player, int key);

static int g_8c51ec80;
static int g_8c51ec84;

static item_t g_8c108d18 = { 105, 100, 320, 165, 0, (itemEvent_t)Cheats_ItemKey, Cheats_Toggle, (itemDraw_t)Cheats_DrawItem };
static item_t g_8c108d38 = { 105, 101, 320, 190, 0, (itemEvent_t)Cheats_ItemKey, Cheats_Toggle, (itemDraw_t)Cheats_DrawItem };
static item_t g_8c108d58 = { 105, 102, 320, 215, 0, (itemEvent_t)Cheats_ItemKey, Cheats_Toggle, (itemDraw_t)Cheats_DrawItem };
static item_t g_8c108d78 = { 105, 103, 320, 240, 0, (itemEvent_t)Cheats_ItemKey, Cheats_Toggle, (itemDraw_t)Cheats_DrawItem };
static item_t g_8c108d98 = { 105, 104, 320, 265, 0, (itemEvent_t)Cheats_ItemKey, Cheats_Toggle, (itemDraw_t)Cheats_DrawItem };
static item_t g_8c108db8 = { 105, 105, 320, 310, 0, (itemEvent_t)Cheats_ItemKey, NULL, Cheats_DrawDone };
static void *g_8c108dd8[] = { &g_8c108d18, &g_8c108d38, &g_8c108d58, &g_8c108d78, &g_8c108d98, &g_8c108db8 };
static menu_t g_8c108df0 = { 1, 6, g_8c108dd8, NULL, Cheats_Draw, Cheats_Key };

void fn_8c09960c(void)
{
    fn_8c0a029a();
    g_8c51ec80 = -uis.realtime;
}

static int Cheats_Toggle(void *m, void *item, int a, int key)
{
    int bit;
    int ret;
    int flags;

    flags = dmflags.integer;
    ret = 0;
    if (item == &g_8c108d18) {
        bit = 0x10000;
    } else if (item == &g_8c108d38) {
        bit = 0x40000;
    } else if (item == &g_8c108d58) {
        bit = 0x20000;
    } else if (item == &g_8c108d78) {
        bit = 0x80000;
    } else if (item == &g_8c108d98) {
        bit = 0x100000;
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
        trap_Cvar_SetValue("dmflags", flags ^ bit);
        ret = 1;
        fn_8c0ae612(g_8c525c74);
        break;
    }
    return ret;
}

static void Cheats_DrawItem(item_t *item, int focus)
{
    int x;
    int y;
    char *label;
    int on;
    unsigned int color;
    int style;

    x = item->x + g_8c51ec84;
    y = item->y;
    if (item->flags & 4) {
        label = "LOCKED:";
        on = 0;
    } else if (item == &g_8c108d18) {
        label = "ARMOR:";
        on = dmflags.integer & 0x10000;
    } else if (item == &g_8c108d38) {
        label = "WEAPONS:";
        on = dmflags.integer & 0x40000;
    } else if (item == &g_8c108d58) {
        label = "HEALTH:";
        on = dmflags.integer & 0x20000;
    } else if (item == &g_8c108d78) {
        label = "POWERUPS:";
        on = dmflags.integer & 0x80000;
    } else if (item == &g_8c108d98) {
        label = "AMMO:";
        on = dmflags.integer & 0x100000;
    } else {
        return;
    }
    if (focus) {
        fn_8c0af39c(x - 210, y + 2, 120, 21, 0xff770000, 0xff770050, g_8c525aa0);
        fn_8c0af39c(x - 90, y + 2, 100, 21, 0xff770050, 0xff770000, g_8c525aa0);
        color = 0xff7700ff;
        style = 20;
    } else {
        color = 0x707070ff;
        style = 4;
    }
    fn_8c0aef24(x - 10, y + 4, &g_8c10d6e0, color, style, label);
    if (!on) {
        fn_8c0aef24(x + 14, y + 4, &g_8c10d6e0, 0xffffffff, 2, "\x8d");
        fn_8c0aef24(x + 34, y + 4, &g_8c10d6e0, color, 2, "OFF");
    } else {
        fn_8c0aef24(x + 14, y + 4, &g_8c10d6e0, 0xffffffff, 2, "\x8c");
        fn_8c0aef24(x + 34, y + 4, &g_8c10d6e0, color, 2, "ON");
    }
    if (focus) {
        fn_8c0aef24(x - 10, y + 3, &g_8c10d708, 0xff7700ff, 18, "\x02    \x03");
    }
}

static void Cheats_DrawDone(void *item, int focus)
{
    int x;
    int y;
    unsigned int color;
    int style;

    x = g_8c108db8.x + g_8c51ec84;
    y = g_8c108db8.y;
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

static int Cheats_ItemKey(item_t *item, int key)
{
    int ret;

    ret = 0;
    switch (item->id) {
    case 105:
        if (key == 100) {
            fn_8c09960c();
            ret = -1;
        } else if (key == 103 || key == 104) {
            ret = -1;
        }
        break;
    }
    return ret;
}

static void Cheats_Draw(void)
{
    float t;

    g_8c525b44[g_8c108df0.depth - 1]->draw();
    if (g_8c51ec80 > 0) {
        t = (uis.realtime - g_8c51ec80) * 0.003f;
        if (t > 1.0f) {
            t = 1.0f;
            g_8c51ec80 = 0;
        }
    } else if (g_8c51ec80 < 0) {
        t = 1 - (uis.realtime + g_8c51ec80) * 0.003f;
        if (t < 0) {
            g_8c51ec80 = 0;
            fn_8c0ae69c(1, -1);
            return;
        }
    } else {
        t = 1.0f;
    }
    g_8c51ec84 = 560 - t * 560;
    fn_8c09fecc(g_8c51ec84 + 90, 155, 460, 170, "CHEATS!");
    fn_8c0adf18(&g_8c108df0);
}

static int Cheats_Key(int player, int key)
{
    if (g_8c51ec80) {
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
        fn_8c09960c();
        return 0;
    }
    return fn_8c0ae092(&g_8c108df0, player, key);
}

void fn_8c099b14(void)
{
    g_8c108d18.flags = (cl_cheats.integer & 1) ? 0 : 4;
    g_8c108d38.flags = (cl_cheats.integer & 2) ? 0 : 4;
    g_8c108d58.flags = (cl_cheats.integer & 4) ? 0 : 4;
    g_8c108d78.flags = (cl_cheats.integer & 8) ? 0 : 4;
    g_8c108d98.flags = (cl_cheats.integer & 16) ? 0 : 4;
    fn_8c0a0202(0);
    g_8c51ec80 = uis.realtime;
    fn_8c0ae7a0(&g_8c108df0, 0);
    fn_8c0ae066(&g_8c108df0, 105);
    fn_8c0adfa0(&g_8c108df0, 102);
}
