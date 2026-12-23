#include "ui_local.h"

// ui_controls.c; the DC controls setup menu: binds, toggles and sliders in five groups, with presets.

typedef struct {
    char *name;
    float min;
    float max;
    float value;
} cvarrec_t;

typedef struct {
    char *name;
    int id;
    int key1;
    int key2;
} bindrec_t;

typedef struct {
    char *name;
    int key;
} keyname_t;

typedef struct {
    int key1;
    int key2;
    float value;
    int type;
    void *rec;
} preset_t;

typedef struct {
    char *label;
    int type;
    void *rec;
} row_t;

#define CV(p) ((cvarrec_t *)(p)->rec)
#define BD(p) ((bindrec_t *)(p)->rec)

static int g_8c522e00;
static int g_8c522e04;
static int g_8c522e08;
static int g_8c522e0c;
static float g_8c522e10;
static int g_8c522e14;
static int g_8c522e18;
static int g_8c522e1c;
static int g_8c522e20;
static int g_8c522e24;
static int g_8c522e28;
static char g_8c522e2c[8];

static shaderinfo_t g_8c10a5b8[8];
static item_t g_8c10a638;
static item_t g_8c10a658;
static helpbox_t g_8c10a678;
static menu_t g_8c10a6c4;
static char *g_8c10a6f0[7];
static char *g_8c10abfc[5];
static row_t *g_8c10ac10[5];
static keyname_t g_8c10ac24[82];
static preset_t g_8c10bc24[43];
static preset_t *g_8c10bf80[5];

void fn_8c0a690c(int n)
{
    int i;
    preset_t *table;

    table = g_8c10bf80[n];
    for (i = 0; ; i++) {
        if (!table[i].rec) {
            break;
        }
        switch (table[i].type) {
        case 2:
        case 3:
        case 1:
            CV(&table[i])->value = table[i].value;
            break;
        case 0:
            BD(&table[i])->key1 = table[i].key1;
            BD(&table[i])->key2 = table[i].key2;
            break;
        }
    }
    g_8c522e1c = 0;
}

void fn_8c0a6972(void)
{
    int i;
    preset_t *table;

    table = g_8c10bc24;
    for (i = 0; ; i++) {
        if (!table[i].rec) {
            break;
        }
        switch (table[i].type) {
        case 2:
        case 3:
        case 1:
            table[i].value = CV(&table[i])->value;
            break;
        case 0:
            table[i].key1 = BD(&table[i])->key1;
            table[i].key2 = BD(&table[i])->key2;
            break;
        }
    }
}

void fn_8c0a69cc(void)
{
    char *help;
    row_t *item;

    help = NULL;
    if (g_8c522e14) {
        help = g_8c10a6f0[4];
    } else {
        item = &g_8c10ac10[g_8c522e00][g_8c522e08];
        if (item->type == 1) {
            help = g_8c10a6f0[2];
        } else if (item->type == 2 || item->type == 3) {
            help = g_8c10a6f0[1];
        } else if (item->type == 0) {
            help = g_8c10a6f0[3];
        }
    }
    if (help && g_8c10a678.text != help) {
        g_8c10a678.text = help;
        fn_8c0ada14(&g_8c10a678);
    }
}

static void fn_8c0a6a32(row_t *item)
{
    bindrec_t *b;

    b = item->rec;
    if (b->key1 == -1 && b->key2 == -1) {
        return;
    }
    if (b->key2 != -1) {
        b->key2 = -1;
    } else {
        b->key1 = -1;
    }
    fn_8c0ae612(g_8c525c74);
    g_8c522e1c = 1;
    g_8c522e18 = 4;
}

static void fn_8c0a6aa4(int key)
{
    row_t *item;
    bindrec_t *b;
    row_t **group;
    row_t *it;

    switch (key) {
    case 208:
    case 209:
    case 210:
    case 211:
        return;
    case 27:
    case 204:
        g_8c522e14 = 0;
        fn_8c0a69cc();
        fn_8c0ae612(g_8c525c78);
        return;
    }
    item = &g_8c10ac10[g_8c522e00][g_8c522e08];
    b = item->rec;
    if (key >= 'A' && key <= 'Z') {
        key += 32;
    }
    if (b->key1 == -1) {
        b->key1 = key;
    } else if (b->key1 != key && b->key2 == -1) {
        b->key2 = key;
    } else if (b->key1 != key && b->key2 != key) {
        b->key1 = b->key2;
        b->key2 = key;
    }
    for (group = g_8c10ac10; group < &g_8c10ac10[5]; ) {
        for (it = *group++; ; it++) {
            if (!it->label) {
                break;
            }
            if (it == item) {
                continue;
            }
            switch (it->type) {
            case 0:
                b = it->rec;
                if (b->key2 == key) {
                    b->key2 = -1;
                }
                if (b->key1 == key) {
                    b->key1 = b->key2;
                    b->key2 = -1;
                }
                break;
            }
        }
    }
    g_8c522e14 = 0;
    fn_8c0a69cc();
    fn_8c0ae612(g_8c525c74);
    g_8c522e1c = 1;
    g_8c522e18 = 4;
}

static void fn_8c0a6bd2(row_t *item, int dir)
{
    cvarrec_t *c;
    float step;

    c = item->rec;
    step = (c->max - c->min) / 25.0f;
    if (dir > 0) {
        if (c->value < c->max) {
            c->value += step;
            if (c->value > c->max) {
                c->value = c->max;
            }
            fn_8c0ae612(g_8c525c74);
        } else {
            fn_8c0ae612(g_8c525c7c);
        }
    } else if (dir < 0) {
        if (c->value > c->min) {
            c->value -= step;
            if (c->value < c->min) {
                c->value = c->min;
            }
            fn_8c0ae612(g_8c525c74);
        } else {
            fn_8c0ae612(g_8c525c7c);
        }
    }
    g_8c522e1c = 1;
    g_8c522e18 = 4;
}

static void fn_8c0a6c76(row_t *item)
{
    cvarrec_t *c;

    c = item->rec;
    if (c->value == c->min) {
        c->value = c->max;
    } else if (c->value == c->max) {
        c->value = c->min;
    }
    fn_8c0ae612(g_8c525c74);
    g_8c522e1c = 1;
    g_8c522e18 = 4;
}

static char *fn_8c0a6cbc(int key)
{
    keyname_t *kn;

    if (key > 32 && key <= 127) {
        if (key >= 'a' && key <= 'z') {
            key -= 32;
        }
        g_8c522e2c[0] = 'K';
        g_8c522e2c[1] = key;
        g_8c522e2c[2] = 0;
        return g_8c522e2c;
    }
    for (kn = g_8c10ac24; kn->name; kn++) {
        if (key == kn->key) {
            return kn->name;
        }
    }
    return "K???";
}

static void fn_8c0a6d30(int x, int y, float frac)
{
    int color;

    color = fn_8c0aed34(frac, 0xff000020, 0x00ff0070);
    fn_8c0af296(x + 10, y + 3, 165, 12, color, g_8c525aa0);
    fn_8c0af296(x, y, 185, 18, -1, g_8c525b8c);
    fn_8c0af296(x + 20 + frac * 138, y - 2, 9, 20, -1, g_8c525b90);
}

static void fn_8c0a6da8(int x, int y, int on)
{
    if (!on) {
        fn_8c0aef24(x, y, &g_8c10d6e0, -1, 2, "\215");
        fn_8c0aef24(x + 20, y, &g_8c10d6e0, 0x707070ff, 2, "OFF");
    } else {
        fn_8c0aef24(x, y, &g_8c10d6e0, -1, 2, "\214");
        fn_8c0aef24(x + 20, y, &g_8c10d6e0, 0x707070ff, 2, "ON");
    }
}

static int fn_8c0a6e00(int x, int y, int key, int blink)
{
    int w;
    char *name;
    unsigned int color;

    if (blink && g_8c522e14 && (uis.realtime / 150) & 1) {
        return 0;
    }
    if (key == -1) {
        fn_8c0aef24(x, y, &g_8c10d6e0, 0x707070ff, 2, "???");
        return 0;
    }
    name = fn_8c0a6cbc(key);
    switch (name[0]) {
    case 'K':
        w = strlen(name + 1);
        fn_8c0af296(x - 4, y - 2, w * 16 + 8, 20, 0x404040ff, g_8c525aa0);
        fn_8c0af4e6(x - 4, y - 2, w * 16 + 8, 20, 0xa0a0a0ff);
        fn_8c0aef24(x, y - 1, &g_8c10d6e0, 0xa0a0a0ff, 2, name + 1);
        x += w * 16;
        break;
    case 'J':
        switch ((unsigned char)name[1]) {
        case 19:
            color = 0x9c0c0cff;
            break;
        case 20:
            color = 0x3d4a85ff;
            break;
        case 18:
            color = 0xa49243ff;
            break;
        case 17:
            color = 0x3cb317ff;
            break;
        case 149:
        case 150:
        case 151:
            color = 0xd030d0ff;
            break;
        default:
            color = 0x707070ff;
            break;
        }
        fn_8c0aef24(x - 4, y - 4, &g_8c10d7f8, color, 2, name + 1);
        x += 16;
        break;
    case 'M':
        fn_8c0af296(x - 4, y - 4, 25, 25, 0xd030d0ff, g_8c525ba4);
        fn_8c0aef24(x, y - 1, &g_8c10d6e0, 0xd030d0ff, 2, name + 1);
        x += 16;
        break;
    }
    return x;
}

static void fn_8c0a6ff8(void)
{
    row_t *items;
    int n;

    items = g_8c10ac10[g_8c522e00];
    for (n = 0; ; n++) {
        if (!items[n].label) {
            break;
        }
    }
    g_8c522e04 = n;
    g_8c522e08 = 0;
    g_8c522e0c = 0;
    g_8c522e10 = 0;
}

static int fn_8c0a7030(void *a, void *b, int c, int key)
{
    int ret;

    (void)a;
    (void)b;
    (void)c;
    ret = 0;
    switch (key) {
    case 210:
    case 185:
    case 202:
    case 133:
    case 168:
        g_8c522e00--;
        if (g_8c522e00 < 0) {
            g_8c522e00 = 4;
        }
        fn_8c0a6ff8();
        ret = 1;
        fn_8c0ae612(g_8c525c74);
        break;
    case 211:
    case 186:
    case 203:
    case 134:
    case 170:
        g_8c522e00++;
        if (g_8c522e00 > 4) {
            g_8c522e00 = 0;
        }
        fn_8c0a6ff8();
        ret = 1;
        fn_8c0ae612(g_8c525c74);
        break;
    }
    return ret;
}

static void fn_8c0a7100(void *item, int focus)
{
    int x;
    unsigned int color;
    int style;

    (void)item;
    x = g_8c522e24 + 320;
    if (focus) {
        fn_8c0aef24(x, 88, &g_8c10d7d0, 0x7080d0ff, 24, "\002        \003");
        color = 0x7080d0ff;
        style = 24;
    } else {
        color = 0x7080d0b0;
        style = 8;
    }
    fn_8c0aef24(x, 98, &g_8c10d118, color, style, g_8c10abfc[g_8c522e00]);
}

static int fn_8c0a7150(void *a, void *b, int c, int key)
{
    row_t *item;
    int ret;
    int i;

    (void)a;
    (void)b;
    (void)c;
    if (g_8c522e14) {
        fn_8c0a6aa4(g_8c525c80);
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
        if (!g_8c522e10) {
            if (g_8c522e08 > 0) {
            g_8c522e08--;
            fn_8c0ae612(g_8c525c74);
            if (g_8c522e0c > g_8c522e08) {
                g_8c522e0c = g_8c522e08;
                g_8c522e10 = -25.0f;
            }
            fn_8c0a69cc();
            } else {
                break;
            }
        }
one:
        ret = 1;
        break;
    case 209:
    case 184:
    case 201:
    case 132:
    case 172:
    case 213:
        if (!g_8c522e10) {
            if (g_8c522e08 < g_8c522e04 - 1) {
            g_8c522e08++;
            fn_8c0ae612(g_8c525c74);
            i = g_8c522e08 - 6;
            if (g_8c522e0c < i) {
                g_8c522e0c = i;
                g_8c522e10 = 25.0f;
            }
            fn_8c0a69cc();
                goto one;
            }
        } else {
            goto one;
        }
        break;
    case 210:
    case 185:
    case 202:
    case 133:
    case 168:
        item = &g_8c10ac10[g_8c522e00][g_8c522e08];
        if (item->type == 1) {
            fn_8c0a6bd2(item, -1);
        } else if (item->type == 2 || item->type == 3) {
            fn_8c0a6c76(item);
        }
        ret = 1;
        break;
    case 211:
    case 186:
    case 203:
    case 134:
    case 170:
        item = &g_8c10ac10[g_8c522e00][g_8c522e08];
        if (item->type == 1) {
            fn_8c0a6bd2(item, 1);
        } else if (item->type == 2 || item->type == 3) {
            fn_8c0a6c76(item);
        }
        ret = 1;
        break;
    case 205:
    case 191:
    case 13:
    case 174:
        item = &g_8c10ac10[g_8c522e00][g_8c522e08];
        if (item->type == 1) {
            fn_8c0a6bd2(item, 1);
            ret = 1;
        } else if (item->type == 2 || item->type == 3) {
            fn_8c0a6c76(item);
            ret = 1;
        } else if (item->type == 0) {
            g_8c522e14 = 1;
            fn_8c0a69cc();
            fn_8c0ae612(g_8c525c74);
            ret = 1;
        }
        break;
    case 195:
    case 127:
        item = &g_8c10ac10[g_8c522e00][g_8c522e08];
        if (item->type == 0) {
            fn_8c0a6a32(item);
            ret = 1;
        }
        break;
    }
    return ret;
}

static void fn_8c0a7470(void *self, int focus)
{
    int x;
    int y;
    int i;
    int n;
    int w;
    int key;
    int color;
    int style;
    float frac;
    row_t *items;

    (void)self;
    x = g_8c522e24;
    color = g_8c522e0c ? 0x7080d0ff : 0x606060ff;
    fn_8c0af39c(x + 100, 124, 220, 4, color & ~0xff, color, g_8c525aa0);
    fn_8c0af39c(x + 320, 124, 220, 4, color, color & ~0xff, g_8c525aa0);
    if (g_8c522e0c + 7 < g_8c522e04) {
        color = 0x7080d0ff;
    } else {
        color = 0x606060ff;
    }
    fn_8c0af39c(x + 100, 308, 220, 4, color & ~0xff, color, g_8c525aa0);
    fn_8c0af39c(x + 320, 308, 220, 4, color, color & ~0xff, g_8c525aa0);

    if (g_8c522e10 > 0) {
        g_8c522e10 -= uis.frametime * 0.11999999f;
        if (g_8c522e10 < 0) {
            g_8c522e10 = 0;
        }
    } else if (g_8c522e10 < 0) {
        g_8c522e10 += uis.frametime * 0.11999999f;
        if (g_8c522e10 > 0) {
            g_8c522e10 = 0;
        }
    }
    if (g_8c522e10) {
        fn_8c0af64c(x, 130, 640, 175);
    }
    if (g_8c522e04 > 7) {
        y = g_8c522e10 + 110.0f;
    } else {
        y = 197 - g_8c522e04 * 25 / 2;
    }
    items = g_8c10ac10[g_8c522e00];
    for (i = -1; i < 8; i++, y += 25) {
        if (!g_8c522e10) {
            if (i < 0 || i > 6) {
                continue;
            }
        }
        n = g_8c522e0c + i;
        if (n >= g_8c522e04) {
            break;
        }
        if (n < 0) {
            continue;
        }
        if (n == g_8c522e08 && !g_8c522e10 && focus) {
            color = 0xff7700ff;
            if (!g_8c522e14) {
                style = 16;
            } else {
                style = 0;
            }
            fn_8c0af39c(x + 80, y - 2, 160, 21, 0xff770000, 0xff770050, g_8c525aa0);
            fn_8c0af39c(x + 240, y - 2, 100, 21, 0xff770050, 0xff770000, g_8c525aa0);
        } else {
            color = 0x707070ff;
            style = 0;
        }
        fn_8c0aef24(x + 305, y, &g_8c10d6e0, color, style | 4, items[n].label);
        fn_8c0aef24(x + 320, y, &g_8c10d6e0, color, style | 8, "=");
        switch (items[n].type) {
        case 0:
            key = BD(&items[n])->key1;
            if ((w = fn_8c0a6e00(x + 340, y, key, n == g_8c522e08 && focus)) == 0) {
                break;
            }
            key = BD(&items[n])->key2;
            if (key == -1) {
                break;
            }
            fn_8c0aef24(w, y, &g_8c10d6e0, 0x707070ff, 2, " or ");
            fn_8c0a6e00(w + 64, y, key, n == g_8c522e08 && focus);
            break;
        case 2:
            fn_8c0a6da8(x + 340, y, CV(&items[n])->value == CV(&items[n])->max);
            break;
        case 3:
            fn_8c0a6da8(x + 340, y, CV(&items[n])->value == CV(&items[n])->min);
            break;
        case 1:
            frac = (CV(&items[n])->value - CV(&items[n])->min) / (CV(&items[n])->max - CV(&items[n])->min);
            fn_8c0a6d30(x + 340, y, frac);
            break;
        }
    }
    if (g_8c522e10) {
        fn_8c0af64c(x, 0, 0, 0);
    }
}

static void fn_8c0a783c(void *self, int focus)
{
    int x;
    unsigned int color;
    int style;

    (void)self;
    x = g_8c522e24 + 320;
    if (focus) {
        color = 0xc05900ff;
        style = 24;
    } else {
        color = 0x202020ff;
        style = 8;
    }
    fn_8c0aef24(x, g_8c10a658.y, &g_8c10d7a8, color, style, "\010\t\t\t\t\t\t\n");
    fn_8c0aef24(x, g_8c10a658.y, &g_8c10d7a8, 0xc0c0c0ff, 8, "\005\006\006\006\006\006\006\007");
    fn_8c0aef24(x, g_8c10a658.y + 2, &g_8c10d6e0, 0xc0c0c0ff, 8, "DONE");
}

static int fn_8c0a78a0(void *a, void *b, int c, int key)
{
    int ret;

    (void)a;
    (void)b;
    (void)c;
    ret = 0;
    switch (key) {
    case 210:
    case 185:
    case 202:
    case 133:
    case 168:
        g_8c522e18--;
        if (g_8c522e18 < 0) {
            g_8c522e18 = 4;
        }
        if (g_8c522e1c) {
            fn_8c0a6972();
        }
        fn_8c0a690c(g_8c522e18);
        fn_8c0ae612(g_8c525c74);
        ret = 1;
        break;
    case 211:
    case 186:
    case 203:
    case 134:
    case 170:
        g_8c522e18++;
        if (g_8c522e18 > 4) {
            g_8c522e18 = 0;
        }
        if (g_8c522e1c) {
            fn_8c0a6972();
        }
        fn_8c0a690c(g_8c522e18);
        fn_8c0ae612(g_8c525c74);
        ret = 1;
        break;
    }
    return ret;
}

static void fn_8c0a7992(void *self, int focus)
{
    int x;
    int y;
    unsigned int color;
    int style;

    (void)self;
    x = g_8c522e24;
    y = g_8c10a638.y;
    fn_8c0aef24(x + 320, y, &g_8c10d7a8, 0x202050ff, 8, "\010\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\n");
    fn_8c0aef24(x + 320, y, &g_8c10d7a8, 0xc0c0c0ff, 8, "\005\006\006\006\006\006\006\006\006\006\006\006\006\006\006\006\006\007");
    style = 0;
    if (focus) {
        color = 0xff7700ff;
        style = 16;
    } else {
        color = 0xc0c0c0ff;
    }
    fn_8c0aef24(x + 190, y + 2, &g_8c10d6e0, color, style | 2, "PRESET");

    style = 0;
    if (g_8c522e18 == 0) {
        color = 0xff7700ff;
        if (focus) {
            style = 16;
        }
    } else {
        color = 0xc0c0c0ff;
    }
    fn_8c0af296(x + 306, y - 2, 25, 25, color, g_8c525ba4);
    fn_8c0aef24(x + 310, y + 2, &g_8c10d6e0, color, style | 2, "1");

    style = 0;
    if (g_8c522e18 == 1) {
        color = 0xff7700ff;
        if (focus) {
            style = 16;
        }
    } else {
        color = 0xc0c0c0ff;
    }
    fn_8c0af296(x + 336, y - 2, 25, 25, color, g_8c525ba4);
    fn_8c0aef24(x + 340, y + 2, &g_8c10d6e0, color, style | 2, "2");

    style = 0;
    if (g_8c522e18 == 2) {
        color = 0xff7700ff;
        if (focus) {
            style = 16;
        }
    } else {
        color = 0xc0c0c0ff;
    }
    fn_8c0af296(x + 366, y - 2, 25, 25, color, g_8c525ba4);
    fn_8c0aef24(x + 370, y + 2, &g_8c10d6e0, color, style | 2, "3");

    style = 0;
    if (g_8c522e18 == 3) {
        color = 0xff7700ff;
        if (focus) {
            style = 16;
        }
    } else {
        color = 0xc0c0c0ff;
    }
    fn_8c0af296(x + 396, y - 2, 25, 25, color, g_8c525ba4);
    fn_8c0aef24(x + 400, y + 2, &g_8c10d6e0, color, style | 2, "4");

    style = 0;
    if (g_8c522e18 == 4) {
        color = 0xff7700ff;
        if (focus) {
            style = 16;
        }
    } else {
        color = 0xc0c0c0ff;
    }
    fn_8c0af296(x + 426, y - 2, 25, 25, color, g_8c525ba4);
    fn_8c0aef24(x + 430, y + 2, &g_8c10d6e0, color, style | 2, "C");
}

static void fn_8c0a7c0a(void)
{
    float t;

    if (!cl_paused.integer) {
        fn_8c0b65a4();
        fn_8c0adee0(va("PLAYER %d", g_8c522e28 + 1));
        fn_8c0ae408(60, 80, 89, 320, 520, 90, NULL);
        fn_8c0adf18(&g_8c10a6c4);
        fn_8c0adac8(&g_8c10a678);
    } else {
        g_8c525b44[g_8c10a6c4.depth - 1]->draw();
        if (g_8c522e20 > 0) {
            t = (uis.realtime - g_8c522e20) * 0.003f;
            if (t > 1.0f) {
                t = 1.0f;
                g_8c522e20 = 0;
            }
        } else if (g_8c522e20 < 0) {
            t = 1 - (uis.realtime + g_8c522e20) * 0.003f;
            if (t < 0) {
                g_8c522e20 = 0;
                fn_8c0ae69c(1, -1);
                return;
            }
        } else {
            t = 1.0f;
        }
        g_8c522e24 = 560 - t * 560;
        fn_8c09fecc(g_8c522e24 + 80, 84, 480, 295, va("PLAYER %d", g_8c522e28 + 1));
        fn_8c0adf18(&g_8c10a6c4);
    }
}

static void fn_8c0a7d6e(int id, int *keys)
{
    int count;
    int j;
    int b;

    keys[0] = keys[1] = -1;
    count = 0;
    for (j = 0; j < 256; j++) {
        b = DC_GetBinding(g_8c522e28, j);
        if (!b) {
            continue;
        }
        if (b == id) {
            if (j >= 'A' && j <= 'Z') {
                keys[count] = j + 32;
            } else {
                keys[count] = j;
            }
            count++;
            if (count == 2) {
                break;
            }
        }
    }
    if (keys[0] == keys[1]) {
        keys[1] = -1;
    }
}

static void fn_8c0a7e28(void)
{
    row_t **group;
    row_t *it;
    preset_t *table;
    int keys[2];
    int k1;
    int k2;
    int match;
    int i;
    int j;

    for (group = g_8c10ac10; group < &g_8c10ac10[5]; ) {
        for (it = *group++; ; it++) {
            if (!it->label) {
                break;
            }
            switch (it->type) {
            case 0:
                fn_8c0a7d6e(BD(it)->id, keys);
                BD(it)->key1 = keys[0];
                BD(it)->key2 = keys[1];
                break;
            case 2:
            case 3:
            case 1:
                CV(it)->value = Com_Clamp(CV(it)->min, CV(it)->max, trap_Cvar_VariableValue(va(CV(it)->name, g_8c522e28)));
                break;
            }
        }
    }
    for (i = 0; i < 5; i++) {
        table = g_8c10bf80[i];
        match = 1;
        for (j = 0; ; j++) {
            if (!table[j].rec) {
                break;
            }
            switch (table[j].type) {
            case 2:
            case 3:
            case 1:
                if (table[j].value != CV(&table[j])->value) {
                    match = 0;
                }
                break;
            case 0:
                k1 = BD(&table[j])->key1;
                k2 = BD(&table[j])->key2;
                if (table[j].key1 == k1 && table[j].key2 == k2) {
                } else if (table[j].key1 == k2 && table[j].key2 == k1) {
                } else {
                    match = 0;
                }
                break;
            }
            if (!match) {
                break;
            }
        }
        if (match) {
            break;
        }
    }
    if (!match) {
        fn_8c0a6972();
        g_8c522e18 = 4;
    } else {
        g_8c522e18 = i;
    }
    g_8c522e1c = 0;
}

static void fn_8c0a7fa0(void)
{
    row_t **group;
    row_t *it;
    int j;

    for (j = 0; j < 256; j++) {
        DC_SetBinding(g_8c522e28, j, 0);
    }
    for (group = g_8c10ac10; group < &g_8c10ac10[5]; ) {
        for (it = *group++; ; it++) {
            if (!it->label) {
                break;
            }
            switch (it->type) {
            case 0:
                if (BD(it)->key1 != -1) {
                    DC_SetBinding(g_8c522e28, BD(it)->key1, BD(it)->id);
                    if (BD(it)->key2 != -1) {
                        DC_SetBinding(g_8c522e28, BD(it)->key2, BD(it)->id);
                    }
                }
                break;
            case 2:
            case 3:
            case 1:
                trap_Cvar_SetValue(va(CV(it)->name, g_8c522e28), CV(it)->value);
                break;
            }
        }
    }
    if (g_8c522e1c) {
        fn_8c0a6972();
    }
}

static void fn_8c0a8072(void)
{
    fn_8c0a7fa0();
    if (!cl_paused.integer) {
        fn_8c0ae69c(0, -1);
        return;
    }
    fn_8c0a029a();
    g_8c522e20 = -uis.realtime;
}

static int fn_8c0a80c8(item_t *item, int key)
{
    int next;
    char *help;

    help = NULL;
    next = 0;
    switch (item->id) {
    case 100:
        if (key == 101) {
            help = g_8c10a6f0[6];
            next = 103;
        } else if (key == 102) {
            g_8c522e08 = g_8c522e0c;
            fn_8c0a69cc();
            next = 101;
        }
        break;
    case 101:
        if (key == 101) {
            help = g_8c10a6f0[0];
            next = 100;
        } else if (key == 102) {
            help = g_8c10a6f0[5];
            next = 102;
        }
        break;
    case 102:
        if (key == 101) {
            g_8c522e08 = g_8c522e0c + 6;
            if (g_8c522e08 > g_8c522e04 - 1) {
                g_8c522e08 = g_8c522e04 - 1;
            }
            fn_8c0a69cc();
            next = 101;
        } else if (key == 102) {
            help = g_8c10a6f0[6];
            next = 103;
        }
        break;
    case 103:
        if (key == 101) {
            help = g_8c10a6f0[5];
            next = 102;
        } else if (key == 102) {
            help = g_8c10a6f0[0];
            next = 100;
        } else if (key == 100) {
            fn_8c0a8072();
        }
        break;
    }
    if (help) {
        g_8c10a678.text = help;
        fn_8c0ada14(&g_8c10a678);
    }
    return next;
}

static int fn_8c0a81b4(int player, int key)
{
    if (g_8c522e20) {
        return 0;
    }
    switch (key) {
    case 204:
        if (!cl_paused.integer) {
            break;
        }
        fn_8c0a8072();
        return 0;
    case 207:
    case 192:
    case 27:
        if (g_8c522e14) {
            break;
        }
        fn_8c0a8072();
        return 0;
    }
    return fn_8c0ae092(&g_8c10a6c4, player, key);
}

void fn_8c0a821c(void)
{
    char *p;
    preset_t *table;
    int i;
    char *buf;
    char filename[64];
    char value[32];
    char name[32];
    cvarrec_t *cv;
    bindrec_t *bd;
    char *token;
    int found;
    int j;

    for (i = 0; i < 5; i++) {
        table = g_8c10bf80[i];
        for (j = 0; ; j++) {
            if (!table[j].rec) {
                break;
            }
            switch (table[j].type) {
            case 2:
            case 3:
            case 1:
                cv = CV(&table[j]);
                table[j].value = Com_Clamp(cv->min, cv->max, trap_Cvar_VariableValue(va(cv->name, g_8c522e28)));
                break;
            case 0:
                table[j].key1 = table[j].key2 = -1;
                break;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        sprintf(filename, "scripts/preset%d.txt", i + 1);
        UI_ReadFile(filename, &buf);
        if (!buf) {
            Com_DPrintf("UI2_LoadPresets: cannot find %s\n", filename);
            continue;
        }
        table = g_8c10bf80[i];
        p = buf;
        for (;;) {
            token = COM_Parse(&p);
            if (!p && !token[0]) {
                break;
            }
            Q_strncpyz(name, token, 32);
            token = COM_Parse(&p);
            if (!p && !token[0]) {
                break;
            }
            Q_strncpyz(value, token, 32);
            found = 0;
            for (j = 0; ; j++) {
                if (!table[j].rec || found) {
                    break;
                }
                switch (table[j].type) {
                case 2:
                case 3:
                case 1:
                    cv = CV(&table[j]);
                    if (!Q_stricmp(name, cv->name)) {
                        table[j].value = Com_Clamp(cv->min, cv->max, atof(value));
                        found = 1;
                    }
                    break;
                case 0:
                    bd = BD(&table[j]);
                    if (!Q_stricmp(name, bd->name)) {
                        if (table[j].key1 == -1) {
                            table[j].key1 = DC_StringToKeynum(value);
                        } else if (table[j].key2 == -1) {
                            table[j].key2 = DC_StringToKeynum(value);
                        }
                        found = 1;
                    }
                    break;
                }
            }
            if (!found) {
                Com_DPrintf("%s not found\n", name);
            }
        }
    }
}

void fn_8c0a84e8(int localClient)
{
    g_8c522e14 = 0;
    g_8c522e28 = localClient;
    fn_8c0a7e28();
    g_8c522e00 = 0;
    fn_8c0a6ff8();
    if (!cl_paused.integer) {
        fn_8c0ae940(g_8c10a5b8);
        g_8c522e20 = 0;
        g_8c522e24 = 0;
    } else {
        fn_8c0a0202(0);
        g_8c522e20 = uis.realtime;
    }
    fn_8c0ae7a0(&g_8c10a6c4, 0);
    fn_8c0ae066(&g_8c10a6c4, 101);
    fn_8c0a69cc();
}

static shaderinfo_t g_8c10a5b8[8] = {
    { &g_8c525b24, "ui/back_layer02" },
    { &g_8c525b28, "ui/back_layer03" },
    { &g_8c525b04, "bracket_left" },
    { &g_8c525b08, "bracket_right" },
    { &g_8c525b8c, "ui/setup/bar" },
    { &g_8c525b90, "ui/setup/thumb" },
    { &g_8c525ba4, "ui/setup/preset_sel" },
    { NULL, NULL }
};

static item_t g_8c10a5f8 = { 105, 100, 0, 0, 0, (itemEvent_t)fn_8c0a80c8, fn_8c0a7030, fn_8c0a7100 };
static item_t g_8c10a618 = { 105, 101, 0, 0, 0, (itemEvent_t)fn_8c0a80c8, fn_8c0a7150, fn_8c0a7470 };
static item_t g_8c10a638 = { 105, 102, 0, 328, 0, (itemEvent_t)fn_8c0a80c8, fn_8c0a78a0, fn_8c0a7992 };
static item_t g_8c10a658 = { 105, 103, 0, 363, 0, (itemEvent_t)fn_8c0a80c8, NULL, fn_8c0a783c };
static helpbox_t g_8c10a678 = { { 102, 104, 0, 415, 16 }, NULL, 0, 26 };
static void *g_8c10a6b4[] = { &g_8c10a5f8, &g_8c10a618, &g_8c10a638, &g_8c10a658 };
static menu_t g_8c10a6c4 = { 1, 4, g_8c10a6b4, NULL, fn_8c0a7c0a, fn_8c0a81b4 };
static char *g_8c10a6f0[7] = {
    "USE \002\003 TO CHANGE CONTROL GROUP. ",
    "USE \023 OR ENTER OR \002\003 TO TOGGLE. ",
    "USE \002\003 TO SLIDE THUMB. ",
    "PRESS \023 OR ENTER TO CHANGE. PRESS \022 OR BACKSPACE TO CLEAR. ",
    "PRESS THE KEY TO BE ASSIGNED. ",
    "USE \002\003 TO SELECT A PRESET. SELECT C FOR YOUR CUSTOM SETTINGS. ",
    "RETURN TO PREVIOUS MENU. "
};
static cvarrec_t g_8c10a70c[] = {
    { "run%d", 0.0f, 1.0f, 0.0f },
    { "lookspring%d", 0.0f, 1.0f, 0.0f },
    { "invertmouse%d", 0.0f, 1.0f, 0.0f },
    { "autoswitch%d", 0.0f, 1.0f, 0.0f },
    { "joystickx%d", 0.0f, 6.0f, 0.0f },
    { "joysticky%d", 0.0f, 6.0f, 0.0f },
    { "triggerl%d", 0.0f, 6.0f, 0.0f },
    { "triggerr%d", 0.0f, 6.0f, 0.0f },
    { "mousex%d", 0.0f, 100.0f, 0.0f },
    { "mousey%d", 0.0f, 100.0f, 0.0f },
};
static bindrec_t g_8c10a7ac[] = {
    { "speed", 13, -1, -1 },
    { "forward", 6, -1, -1 },
    { "back", 7, -1, -1 },
    { "moveleft", 11, -1, -1 },
    { "moveright", 12, -1, -1 },
    { "moveup", 2, -1, -1 },
    { "movedown", 3, -1, -1 },
    { "left", 4, -1, -1 },
    { "right", 5, -1, -1 },
    { "strafe", 10, -1, -1 },
    { "lookup", 8, -1, -1 },
    { "lookdown", 9, -1, -1 },
    { "centerview", 1, -1, -1 },
    { "zoom", 19, -1, -1 },
    { "attack", 14, -1, -1 },
    { "weapnext", 17, -1, -1 },
    { "weapprev", 18, -1, -1 },
    { "weapon 1", 20, -1, -1 },
    { "weapon 2", 21, -1, -1 },
    { "weapon 3", 22, -1, -1 },
    { "weapon 4", 23, -1, -1 },
    { "weapon 5", 24, -1, -1 },
    { "weapon 6", 25, -1, -1 },
    { "weapon 7", 26, -1, -1 },
    { "weapon 8", 27, -1, -1 },
    { "weapon 9", 28, -1, -1 },
    { "scores", 29, -1, -1 },
    { "button2", 15, -1, -1 },
    { "messagemode", 30, -1, -1 },
    { "messagemode2", 31, -1, -1 },
    { "messagemode3", 32, -1, -1 },
    { "messagemode4", 33, -1, -1 },
    { "gesture", 16, -1, -1 },
};
static row_t g_8c10a9bc[] = {
    { "ALWAYS RUN", 2, &g_8c10a70c[0] },
    { "RUN or WALK", 0, &g_8c10a7ac[0] },
    { "WALK FORWARD", 0, &g_8c10a7ac[1] },
    { "BACKPEDAL", 0, &g_8c10a7ac[2] },
    { "STEP LEFT", 0, &g_8c10a7ac[3] },
    { "STEP RIGHT", 0, &g_8c10a7ac[4] },
    { "JUMP", 0, &g_8c10a7ac[5] },
    { "CROUCH", 0, &g_8c10a7ac[6] },
    { "TURN LEFT", 0, &g_8c10a7ac[7] },
    { "TURN RIGHT", 0, &g_8c10a7ac[8] },
    { "SIDESTEP", 0, &g_8c10a7ac[9] },
    { NULL, 0, NULL }
};
static row_t g_8c10aa4c[] = {
    { "LOOK UP", 0, &g_8c10a7ac[10] },
    { "LOOK DOWN", 0, &g_8c10a7ac[11] },
    { "CENTER VIEW", 0, &g_8c10a7ac[12] },
    { "ZOOM VIEW", 0, &g_8c10a7ac[13] },
    { "INVERT MOUSE", 2, &g_8c10a70c[2] },
    { NULL, 0, NULL }
};
static row_t g_8c10aaa0[] = {
    { "ATTACK", 0, &g_8c10a7ac[14] },
    { "NEXT WEAPON", 0, &g_8c10a7ac[15] },
    { "PREV WEAPON", 0, &g_8c10a7ac[16] },
    { "AUTO SWITCH", 2, &g_8c10a70c[3] },
    { "GAUNTLET", 0, &g_8c10a7ac[17] },
    { "MACHINEGUN", 0, &g_8c10a7ac[18] },
    { "SHOTGUN", 0, &g_8c10a7ac[19] },
    { "G.LAUNCHER", 0, &g_8c10a7ac[20] },
    { "R.LAUNCHER", 0, &g_8c10a7ac[21] },
    { "LIGHTNING", 0, &g_8c10a7ac[22] },
    { "RAILGUN", 0, &g_8c10a7ac[23] },
    { "PLASMA GUN", 0, &g_8c10a7ac[24] },
    { "BFG", 0, &g_8c10a7ac[25] },
    { NULL, 0, NULL }
};
static row_t g_8c10ab48[] = {
    { "JOYSTICK X", 1, &g_8c10a70c[4] },
    { "JOYSTICK Y", 1, &g_8c10a70c[5] },
    { "MOUSE X", 1, &g_8c10a70c[8] },
    { "MOUSE Y", 1, &g_8c10a70c[9] },
    { NULL, 0, NULL }
};
static row_t g_8c10ab9c[] = {
    { "SHOW SCORES", 0, &g_8c10a7ac[26] },
    { "USE ITEM", 0, &g_8c10a7ac[27] },
    { "GESTURE", 0, &g_8c10a7ac[32] },
    { "CHAT", 0, &g_8c10a7ac[28] },
    { "TO: TEAM", 0, &g_8c10a7ac[29] },
    { "TO: TARGET", 0, &g_8c10a7ac[30] },
    { "TO: ATTACKER", 0, &g_8c10a7ac[31] },
    { NULL, 0, NULL }
};
static char *g_8c10abfc[5] = { "MOVEMENT", "LOOKING", "WEAPONS", "SENSITIVITY", "MISC" };
static row_t *g_8c10ac10[5] = { g_8c10a9bc, g_8c10aa4c, g_8c10aaa0, g_8c10ab48, g_8c10ab9c };
static keyname_t g_8c10ac24[82] = {
    { "KS1", 146 },
    { "KS2", 147 },
    { "KS3", 148 },
    { "KPAUS", 130 },
    { "KSCRL", 144 },
    { "KPRNT", 145 },
    { "KPAUS", 130 },
    { "KTAB", 9 },
    { "K\036", 13 },
    { "KESC", 27 },
    { "KSP", 32 },
    { "K\035", 127 },
    { "K\212", 131 },
    { "K\213", 132 },
    { "K\031", 133 },
    { "K\032", 134 },
    { "KALT", 135 },
    { "KCTRL", 136 },
    { "KSHFT", 137 },
    { "KCAPS", 128 },
    { "KF1", 149 },
    { "KF2", 150 },
    { "KF3", 151 },
    { "KF4", 152 },
    { "KF5", 153 },
    { "KF6", 154 },
    { "KF7", 155 },
    { "KF8", 156 },
    { "KF9", 157 },
    { "KF10", 158 },
    { "KF11", 159 },
    { "KF12", 160 },
    { "KINS", 138 },
    { "KDEL", 139 },
    { "KPGDN", 140 },
    { "KPGUP", 141 },
    { "KHOME", 142 },
    { "KEND", 143 },
    { "J\202", 183 },
    { "J\204", 184 },
    { "J\203", 185 },
    { "J\205", 186 },
    { "J\221", 187 },
    { "J\223", 188 },
    { "J\222", 189 },
    { "J\224", 190 },
    { "J\023", 191 },
    { "J\024", 192 },
    { "J\225", 193 },
    { "J\226", 194 },
    { "J\022", 195 },
    { "J\021", 196 },
    { "J\227", 197 },
    { "J\206", 200 },
    { "J\210", 201 },
    { "J\207", 202 },
    { "J\211", 203 },
    { "J\200", 198 },
    { "J\201", 199 },
    { "KNUM", 180 },
    { "KK7", 165 },
    { "KK8", 166 },
    { "KK9", 167 },
    { "KK4", 168 },
    { "KK5", 169 },
    { "KK6", 170 },
    { "KK1", 171 },
    { "KK2", 172 },
    { "KK3", 173 },
    { "KKENT", 174 },
    { "KK0", 175 },
    { "KK.", 176 },
    { "KK/", 177 },
    { "KK-", 178 },
    { "KK+", 179 },
    { "KK*", 181 },
    { "M1", 205 },
    { "M2", 206 },
    { "M3", 207 },
    { "M\013", 212 },
    { "M\014", 213 },
    { NULL, 0 }
};
static preset_t g_8c10aeb4[] = {
    { -1, -1, 0.0f, 2, &g_8c10a70c[0] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[0] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[1] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[2] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[3] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[4] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[5] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[6] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[7] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[8] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[9] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[10] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[11] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[12] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[13] },
    { -1, -1, 0.0f, 2, &g_8c10a70c[2] },
    { -1, -1, 0.0f, 2, &g_8c10a70c[1] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[14] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[15] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[16] },
    { -1, -1, 0.0f, 2, &g_8c10a70c[3] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[17] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[18] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[19] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[20] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[21] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[22] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[23] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[24] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[25] },
    { -1, -1, 0.0f, 1, &g_8c10a70c[4] },
    { -1, -1, 0.0f, 1, &g_8c10a70c[5] },
    { -1, -1, 0.0f, 1, &g_8c10a70c[6] },
    { -1, -1, 0.0f, 1, &g_8c10a70c[7] },
    { -1, -1, 0.0f, 1, &g_8c10a70c[8] },
    { -1, -1, 0.0f, 1, &g_8c10a70c[9] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[26] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[27] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[28] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[29] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[30] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[31] },
    { 0, 0, 0, 0, NULL }
};
static preset_t g_8c10b210[] = {
    { -1, -1, 0.0f, 2, &g_8c10a70c[0] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[0] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[1] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[2] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[3] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[4] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[5] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[6] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[7] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[8] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[9] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[10] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[11] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[12] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[13] },
    { -1, -1, 0.0f, 2, &g_8c10a70c[2] },
    { -1, -1, 0.0f, 2, &g_8c10a70c[1] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[14] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[15] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[16] },
    { -1, -1, 0.0f, 2, &g_8c10a70c[3] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[17] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[18] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[19] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[20] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[21] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[22] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[23] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[24] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[25] },
    { -1, -1, 0.0f, 1, &g_8c10a70c[4] },
    { -1, -1, 0.0f, 1, &g_8c10a70c[5] },
    { -1, -1, 0.0f, 1, &g_8c10a70c[6] },
    { -1, -1, 0.0f, 1, &g_8c10a70c[7] },
    { -1, -1, 0.0f, 1, &g_8c10a70c[8] },
    { -1, -1, 0.0f, 1, &g_8c10a70c[9] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[26] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[27] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[28] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[29] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[30] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[31] },
    { 0, 0, 0, 0, NULL }
};
static preset_t g_8c10b56c[] = {
    { -1, -1, 0.0f, 2, &g_8c10a70c[0] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[0] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[1] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[2] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[3] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[4] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[5] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[6] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[7] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[8] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[9] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[10] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[11] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[12] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[13] },
    { -1, -1, 0.0f, 2, &g_8c10a70c[2] },
    { -1, -1, 0.0f, 2, &g_8c10a70c[1] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[14] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[15] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[16] },
    { -1, -1, 0.0f, 2, &g_8c10a70c[3] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[17] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[18] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[19] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[20] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[21] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[22] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[23] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[24] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[25] },
    { -1, -1, 0.0f, 1, &g_8c10a70c[4] },
    { -1, -1, 0.0f, 1, &g_8c10a70c[5] },
    { -1, -1, 0.0f, 1, &g_8c10a70c[6] },
    { -1, -1, 0.0f, 1, &g_8c10a70c[7] },
    { -1, -1, 0.0f, 1, &g_8c10a70c[8] },
    { -1, -1, 0.0f, 1, &g_8c10a70c[9] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[26] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[27] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[28] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[29] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[30] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[31] },
    { 0, 0, 0, 0, NULL }
};
static preset_t g_8c10b8c8[] = {
    { -1, -1, 0.0f, 2, &g_8c10a70c[0] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[0] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[1] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[2] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[3] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[4] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[5] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[6] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[7] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[8] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[9] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[10] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[11] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[12] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[13] },
    { -1, -1, 0.0f, 2, &g_8c10a70c[2] },
    { -1, -1, 0.0f, 2, &g_8c10a70c[1] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[14] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[15] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[16] },
    { -1, -1, 0.0f, 2, &g_8c10a70c[3] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[17] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[18] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[19] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[20] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[21] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[22] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[23] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[24] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[25] },
    { -1, -1, 0.0f, 1, &g_8c10a70c[4] },
    { -1, -1, 0.0f, 1, &g_8c10a70c[5] },
    { -1, -1, 0.0f, 1, &g_8c10a70c[6] },
    { -1, -1, 0.0f, 1, &g_8c10a70c[7] },
    { -1, -1, 0.0f, 1, &g_8c10a70c[8] },
    { -1, -1, 0.0f, 1, &g_8c10a70c[9] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[26] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[27] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[28] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[29] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[30] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[31] },
    { 0, 0, 0, 0, NULL }
};
static preset_t g_8c10bc24[43] = {
    { -1, -1, 0.0f, 2, &g_8c10a70c[0] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[0] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[1] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[2] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[3] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[4] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[5] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[6] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[7] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[8] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[9] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[10] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[11] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[12] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[13] },
    { -1, -1, 0.0f, 2, &g_8c10a70c[2] },
    { -1, -1, 0.0f, 2, &g_8c10a70c[1] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[14] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[15] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[16] },
    { -1, -1, 0.0f, 2, &g_8c10a70c[3] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[17] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[18] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[19] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[20] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[21] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[22] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[23] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[24] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[25] },
    { -1, -1, 0.0f, 1, &g_8c10a70c[4] },
    { -1, -1, 0.0f, 1, &g_8c10a70c[5] },
    { -1, -1, 0.0f, 1, &g_8c10a70c[6] },
    { -1, -1, 0.0f, 1, &g_8c10a70c[7] },
    { -1, -1, 0.0f, 1, &g_8c10a70c[8] },
    { -1, -1, 0.0f, 1, &g_8c10a70c[9] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[26] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[27] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[28] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[29] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[30] },
    { -1, -1, 0.0f, 0, &g_8c10a7ac[31] },
    { 0, 0, 0, 0, NULL }
};
static preset_t *g_8c10bf80[5] = { g_8c10aeb4, g_8c10b210, g_8c10b56c, g_8c10b8c8, g_8c10bc24 };
