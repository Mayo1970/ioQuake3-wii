#include "ui_local.h"

typedef struct {
    int min;
    int max;
    int step;
    int unknown12;
    int cur;
} optdata_t;

typedef struct {
    char *name;
    char *label;
    int type;
    optdata_t *data;
} option_t;

static item_t g_8c1094e8;
static item_t g_8c109508;
static bitmap_t g_8c109528;
static bitmap_t g_8c109558;
static bitmap_t g_8c109588;
static menu_t g_8c1095d0;
static option_t g_8c1096c4[10];

static int g_8c51f118;
static int g_8c51f11c;
static int g_8c51f120;

static void fn_8c0a08b8(void)
{
    int i;
    option_t *o;

    for (i = 0, o = g_8c1096c4; i < 10; i++, o++) {
        o->data->cur = Com_Clamp(o->data->min, o->data->max, trap_Cvar_VariableValue(o->name));
    }
}

static void fn_8c0a0936(void)
{
    int i;
    option_t *o;

    for (i = 0, o = g_8c1096c4; i < 10; i++, o++) {
        trap_Cvar_SetValue(o->name, o->data->cur);
    }
}

static void fn_8c0a097a(void)
{
    int i;
    option_t *o;

    for (i = 0, o = g_8c1096c4; i < 10; i++, o++) {
        trap_Cvar_Reset(o->name);
    }
    fn_8c0a08b8();
}

static int fn_8c0a09aa(item_t *item, int key)
{
    int next;

    next = 0;
    switch (item->id) {
    case 101:
        if (key == 101) {
            next = 105;
        } else if (key == 102) {
            next = 102;
        }
        break;
    case 102:
        if (key == 101) {
            g_8c51f118 = g_8c51f11c + 5;
            next = 101;
        } else if (key == 102) {
            next = 105;
        } else if (key == 100) {
            fn_8c0ae612(g_8c525c74);
            fn_8c0a097a();
            next = -1;
        } else {
            next = -1;
        }
        break;
    case 105:
        if (key == 101) {
            next = 102;
        } else if (key == 102) {
            g_8c51f118 = g_8c51f11c;
            next = 101;
        } else if (key == 103) {
            next = 103;
        } else if (key == 104) {
            next = 104;
        } else if (key == 100) {
            fn_8c0a0936();
            fn_8c0ae612(g_8c525c70);
            fn_8c0a26a8();
            next = -1;
        }
        break;
    case 103:
        if (key == 101) {
            next = 102;
        } else if (key == 102) {
            g_8c51f118 = g_8c51f11c;
            next = 101;
        } else if (key == 103) {
            next = 104;
        } else if (key == 104) {
            next = 105;
        } else if (key == 100) {
            fn_8c0ae69c(0, -1);
            next = -1;
        }
        break;
    case 104:
        if (key == 101) {
            next = 102;
        } else if (key == 102) {
            g_8c51f118 = g_8c51f11c;
            next = 101;
        } else if (key == 103) {
            next = 105;
        } else if (key == 104) {
            next = 103;
        } else if (key == 100) {
            fn_8c0ae69c(0, -1);
            next = -1;
        }
        break;
    }
    return next;
}

static void fn_8c0a0af0(option_t *o, int dir)
{
    optdata_t *d;

    d = o->data;
    if (dir > 0) {
        if (d->cur < d->max) {
            d->cur += d->step;
            if (d->cur > d->max) {
                d->cur = d->max;
            }
            fn_8c0ae612(g_8c525c74);
        } else {
            fn_8c0ae612(g_8c525c7c);
        }
    } else if (dir < 0) {
        if (d->cur > d->min) {
            d->cur -= d->step;
            if (d->cur < d->min) {
                d->cur = d->min;
            }
            fn_8c0ae612(g_8c525c74);
        } else {
            fn_8c0ae612(g_8c525c7c);
        }
    }
}

static void fn_8c0a0b62(option_t *o, int dir)
{
    optdata_t *d;

    d = o->data;
    if (dir > 0) {
        if (d->cur == d->max) {
            d->cur = d->min;
        } else {
            d->cur += d->step;
            d->cur = d->cur / d->step * d->step;
            if (d->cur > d->max) {
                d->cur = d->max;
            }
        }
        fn_8c0ae612(g_8c525c74);
    } else if (dir < 0) {
        if (d->cur == d->min) {
            d->cur = d->max;
        } else {
            d->cur -= d->step;
            d->cur = d->cur / d->step * d->step;
            if (d->cur < d->min) {
                d->cur = d->min;
            }
        }
        fn_8c0ae612(g_8c525c74);
    }
}

static void fn_8c0a0bec(option_t *o)
{
    optdata_t *d;

    d = o->data;
    if (d->cur == d->min) {
        d->cur = d->max;
    } else if (d->cur == d->max) {
        d->cur = d->min;
    }
    fn_8c0ae612(g_8c525c74);
}

static void fn_8c0a0c24(int x, int y, int focus, float frac)
{
    int color;

    (void)focus;
    color = fn_8c0aed34(frac, 0xff000020, 0x00ff0070);
    fn_8c0af296(x + 10, y + 3, 165, 12, color, g_8c525aa0);
    fn_8c0af296(x, y, 185, 18, -1, g_8c525b8c);
    fn_8c0af296(x + 20 + frac * 138, y - 2, 9, 20, -1, g_8c525b90);
}

static void fn_8c0a0c9c(int x, int y, int value, int focus)
{
    int color;

    if (focus) {
        color = 0xff7700ff;
    } else {
        color = 0x707070ff;
    }
    fn_8c0ae34c(x, y - 3, 30, 24, 115, 0x20b0);
    fn_8c0aef24(x + 58, y - 2, &g_8c10d708, color, 8, va("%d", value));
}

static void fn_8c0a0cf8(int x, int y, int on, int focus)
{
    int color;

    if (focus) {
        color = 0xff7700ff;
    } else {
        color = 0x707070ff;
    }
    if (!on) {
        fn_8c0aef24(x, y, &g_8c10d6e0, -1, 2, "\x8d");
        fn_8c0aef24(x + 20, y, &g_8c10d6e0, color, 2, "OFF");
    } else {
        fn_8c0aef24(x, y, &g_8c10d6e0, -1, 2, "\x8c");
        fn_8c0aef24(x + 20, y, &g_8c10d6e0, color, 2, "ON");
    }
}

static int fn_8c0a0dae(void *m, item_t *item, int down, int key)
{
    option_t *o;
    int ret;
    int n;

    (void)m;
    (void)item;
    (void)down;
    if (g_8c51f120) {
        return 1;
    }
    ret = 0;
    switch (key) {
    case 208:
    case 183:
    case 200:
    case 131:
    case 166:
    case 212:
        if (g_8c51f118 > 0) {
            g_8c51f118--;
            fn_8c0ae612(g_8c525c74);
            if (g_8c51f11c > g_8c51f118) {
                g_8c51f11c = g_8c51f118;
                g_8c51f120 = -28;
            }
            ret = 1;
        } else {
            break;
        }
        break;
    case 209:
    case 184:
    case 201:
    case 132:
    case 172:
    case 213:
        if (g_8c51f118 < 9) {
            g_8c51f118++;
            fn_8c0ae612(g_8c525c74);
            n = g_8c51f118 - 5;
            if (g_8c51f11c < n) {
                g_8c51f11c = n;
                g_8c51f120 = 28;
            }
            ret = 1;
        } else {
            break;
        }
        break;
    case 210:
    case 185:
    case 202:
    case 133:
    case 168:
        o = &g_8c1096c4[g_8c51f118];
        if (o->type == 2) {
            fn_8c0a0af0(o, -1);
            ret = 1;
        } else if (o->type == 3) {
            fn_8c0a0b62(o, -1);
            ret = 1;
        } else if (o->type == 0 || o->type == 1) {
            fn_8c0a0bec(o);
            ret = 1;
        }
        break;
    case 207:
    case 211:
    case 191:
    case 13:
    case 186:
    case 203:
    case 134:
    case 170:
        o = &g_8c1096c4[g_8c51f118];
        if (o->type == 2) {
            fn_8c0a0af0(o, 1);
            ret = 1;
        } else if (o->type == 3) {
            fn_8c0a0b62(o, 1);
            ret = 1;
        } else if (o->type == 0 || o->type == 1) {
            fn_8c0a0bec(o);
            ret = 1;
        }
        break;
    }
    return ret;
}

static void fn_8c0a0fbc(item_t *item, int focus)
{
    int i;
    int idx;
    int color;
    int style;
    int sel;
    float fy;
    float frac;
    option_t *o;

    fn_8c0aef24(320, 115, &g_8c10d1e0, 0x7080d0ff, 9, Info_ValueForKey(g_8c5207c4[g_8c5207c0].info, "longname"));

    if (g_8c51f11c) {
        color = 0x7080d0ff;
    } else {
        color = 0x606060ff;
    }
    fn_8c0af39c(100, 149, 220, 4, color & ~0xff, color, g_8c525aa0);
    fn_8c0af39c(320, 149, 220, 4, color, color & ~0xff, g_8c525aa0);
    if (g_8c51f11c + 6 < 10) {
        color = 0x7080d0ff;
    } else {
        color = 0x606060ff;
    }
    fn_8c0af39c(100, 326, 220, 4, color & ~0xff, color, g_8c525aa0);
    fn_8c0af39c(320, 326, 220, 4, color, color & ~0xff, g_8c525aa0);

    if (g_8c51f120 > 0) {
        g_8c51f120 -= uis.frametime * 0.09999999f;
        if (g_8c51f120 < 0) {
            g_8c51f120 = 0;
        }
    } else if (g_8c51f120 < 0) {
        g_8c51f120 += uis.frametime * 0.09999999f;
        if (g_8c51f120 > 0) {
            g_8c51f120 = 0;
        }
    }
    if (g_8c51f120) {
        fn_8c0af64c(0, 155, 640, 170);
    }

    fy = item->y + g_8c51f120 - 28;
    for (i = -1; i < 7; i++, fy += 28) {
        if (!g_8c51f120 && (i < 0 || i > 5)) {
            continue;
        }
        idx = g_8c51f11c + i;
        if (idx >= 10) {
            break;
        }
        if (idx < 0) {
            continue;
        }
        if (idx == g_8c51f118 && !g_8c51f120 && focus) {
            color = 0xff7700ff;
            style = 16;
            sel = 1;
            fn_8c0af39c(40, fy - 2, 200, 21, 0xff770000, 0xff770050, g_8c525aa0);
            fn_8c0af39c(240, fy - 2, 100, 21, 0xff770050, 0xff770000, g_8c525aa0);
        } else {
            color = 0x707070ff;
            style = 0;
            sel = 0;
        }

        o = &g_8c1096c4[idx];
        fn_8c0aef24(305, fy, &g_8c10d6e0, color, style | 4, o->label);
        fn_8c0aef24(320, fy, &g_8c10d6e0, color, style | 8, "=");
        switch (o->type) {
        case 0:
            fn_8c0a0cf8(340, fy, o->data->cur == o->data->max, sel);
            break;
        case 1:
            fn_8c0a0cf8(340, fy, o->data->cur == o->data->min, sel);
            break;

        case 2:
            frac = (float)(o->data->cur - o->data->min) / (float)(o->data->max - o->data->min);
            fn_8c0a0c24(340, fy, sel, frac);

            break;
        case 3:
            fn_8c0a0c9c(340, fy, o->data->cur, sel);
            break;
        }
    }
    if (g_8c51f120) {
        fn_8c0af64c(0, 0, 0, 0);
    }
}

static void fn_8c0a1330(item_t *item, int focus)
{
    bitmap_t *b = (bitmap_t *)item;
    int color;
    int style;

    if (focus) {
        color = fn_8c0aed34(0.5f + 0.5f * sin(uis.realtime * 0.013333333f), 0x808080ff, -1);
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
    if (b == &g_8c109528) {
        fn_8c0aef24(b->generic.x + 84, b->generic.y + 30, &g_8c10d0a0, color, style, "BACK");
    } else if (b == &g_8c109588) {
        fn_8c0aef24(b->generic.x + 96, b->generic.y + 30, &g_8c10d0a0, color, style, "BACK");
    } else {
        fn_8c0aef24(b->generic.x + 76, b->generic.y + 30, &g_8c10d0a0, color, style, "FIGHT");
    }
}

static void fn_8c0a1404(item_t *item, int focus)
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
    fn_8c0aef24(320, g_8c109508.y, &g_8c10d7a8, color, style, "\x08\t\t\t\t\t\t\n");
    fn_8c0aef24(320, g_8c109508.y, &g_8c10d7a8, 0xc0c0c0ff, 8, "\x05\x06\x06\x06\x06\x06\x06\x07");
    fn_8c0aef24(320, g_8c109508.y + 2, &g_8c10d6e0, 0xc0c0c0ff, 8, "RESET");
}

static void fn_8c0a14a0(void)
{
    fn_8c0b637c();
    fn_8c0ae408(15, 90, 89, 360, 610, 0xaf38, NULL);
    fn_8c0adee0("ARENA OPTIONS");
    fn_8c0adf18(&g_8c1095d0);
}

static void fn_8c0a14d0(void *m, int key)
{
    (void)m;
    if (key == 200) {
        fn_8c0a0936();
    }
}

static shaderinfo_t g_8c109460[] = {
    { &g_8c525b24, "ui/back_layer02" },
    { &g_8c525b28, "ui/back_layer03" },
    { &g_8c525b04, "bracket_left" },
    { &g_8c525b08, "bracket_right" },
    { &g_8c525b0c, "button3_left0" },
    { &g_8c525b10, "button3_left1" },
    { &g_8c525b1c, "button3_right0" },
    { &g_8c525b20, "button3_right1" },
    { &g_8c525b14, "button3_center0" },
    { &g_8c525b18, "button3_center1" },
    { &g_8c525b8c, "ui/setup/bar" },
    { &g_8c525b90, "ui/setup/thumb" },
    { &g_8c525cc4, "bracket1" },
    { &g_8c525cc8, "bracket2" },
    { &g_8c525c60, "ui/bracket1_layer" },
    { &g_8c525c64, "ui/bracket2_layer" },
    { NULL, NULL }
};

static item_t g_8c1094e8 = { 105, 101, 0, 160, 0, (itemEvent_t)fn_8c0a09aa, (itemKey_t)fn_8c0a0dae, (itemDraw_t)fn_8c0a0fbc };
static item_t g_8c109508 = { 105, 102, 0, 345, 0, (itemEvent_t)fn_8c0a09aa, 0, (itemDraw_t)fn_8c0a1404 };
static bitmap_t g_8c109528 = { { 104, 103, 90, 375, 1, (itemEvent_t)fn_8c0a09aa, 0, (itemDraw_t)fn_8c0a1330 }, 171, 72, &g_8c525b0c, &g_8c525b10 };
static bitmap_t g_8c109558 = { { 104, 105, 246, 370, 1, (itemEvent_t)fn_8c0a09aa, 0, (itemDraw_t)fn_8c0a1330 }, 147, 78, &g_8c525b14, &g_8c525b18 };
static bitmap_t g_8c109588 = { { 104, 104, 379, 375, 1, (itemEvent_t)fn_8c0a09aa, 0, (itemDraw_t)fn_8c0a1330 }, 171, 72, &g_8c525b1c, &g_8c525b20 };
static void *g_8c1095b8[6] = { &g_8c1094e8, &g_8c109508, &g_8c109528, &g_8c109558, &g_8c109588 };
static menu_t g_8c1095d0 = { 1, 5, g_8c1095b8, NULL, fn_8c0a14a0, NULL, fn_8c0a14d0 };

static optdata_t g_8c1095fc = { 0, 1, 1, 0, 0 };
static optdata_t g_8c109610 = { 100, 500, 20, 0, 0 };
static optdata_t g_8c109624 = { 100, 800, 20, 0, 0 };
static optdata_t g_8c109638 = { 0, 2000, 100, 0, 0 };
static optdata_t g_8c10964c = { 1, 5, 1, 0, 0 };
static optdata_t g_8c109660 = { 1, 60, 5, 0, 0 };
static optdata_t g_8c109674 = { 1, 60, 5, 0, 0 };
static optdata_t g_8c109688 = { 0, 1, 1, 0, 0 };
static optdata_t g_8c10969c = { 0, 120, 10, 0, 0 };
static optdata_t g_8c1096b0 = { 0, 1, 1, 0, 0 };

static option_t g_8c1096c4[10] = {
    { "com_blood", "BLOOD", 0, &g_8c109688 },
    { "sv_cyclemap", "CYCLE ARENA", 0, &g_8c1096b0 },
    { "g_friendlyfire", "FRIENDLY FIRE", 0, &g_8c1095fc },
    { "g_warmup", "WARMUP TIME", 3, &g_8c10969c },
    { "g_weaponrespawn", "WEAPON RESPAWN", 3, &g_8c109660 },
    { "g_forcerespawn", "PLAYER RESPAWN", 3, &g_8c109674 },
    { "g_speed", "SPEED", 2, &g_8c109610 },
    { "g_gravity", "GRAVITY", 2, &g_8c109624 },
    { "g_knockback", "KNOCKBACK", 2, &g_8c109638 },
    { "g_quadfactor", "QUAD FACTOR", 2, &g_8c10964c }
};

void fn_8c0a14de(void)
{
    fn_8c0ae940(g_8c109460);
    fn_8c0a08b8();
    g_8c51f118 = 0;
    g_8c51f11c = 0;
    g_8c51f120 = 0;
    fn_8c0ae7a0(&g_8c1095d0, 0);
}
