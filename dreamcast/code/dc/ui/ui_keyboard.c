#include "ui_local.h"

// ui_keyboard.c; the DC on-screen keyboard: 75-key grid, shift/caps tables, slide-in, ENTER/CANCEL.

typedef struct {
    short ch;
    short key;
} kbkey_t;

static int fn_8c0b553a(void *m, void *item, int down, int key);
static void fn_8c0b5568(void *item, int focus);
static int fn_8c0b5dd2(void *item, int key);
static int fn_8c0b5dd6(int player, int key);
static void fn_8c0b616c(void);

int g_8c526afc;
static field_t *g_8c526b00;
static int g_8c526b04;
static int g_8c526b08;
static int g_8c526b0c;
static int g_8c526b10;
static kbkey_t *g_8c526b14;
static int g_8c526b18;
static char g_8c526b1c[128];
static void (*g_8c526b9c)(int key);
static int g_8c526ba0;

static shaderinfo_t g_8c10ed68[] = {
    { &g_8c525af0, "ui/keyboard01" },
    { &g_8c525af4, "ui/keyboardsel" },
    { &g_8c525af8, "ui/keyboardsel_2" },
    { NULL, NULL }
};
static item_t g_8c10ed88 = { 105, 100, 0, 0, 0, NULL, fn_8c0b553a, fn_8c0b5568 };
static menufield_t g_8c10eda8 = { { 103, 101, 88, 0, 1, fn_8c0b5dd2, NULL, fn_8c0b5568 }, { NULL, g_8c526b1c, 2, &g_8c10d708, 0, 0, 64, 24 } };
static kbkey_t g_8c10ee78[75] = {
    { 153, 149 }, { 154, 150 }, { 155, 151 }, { 156, 152 }, { 157, 153 },
    { 158, 154 }, { 159, 155 }, { 160, 156 }, { 161, 157 }, { 21, 138 },
    { 22, 139 }, { 29, 127 }, { 96, 96 }, { 49, 49 }, { 50, 50 },
    { 51, 51 }, { 52, 52 }, { 53, 53 }, { 54, 54 }, { 55, 55 },
    { 56, 56 }, { 57, 57 }, { 48, 48 }, { 45, 45 }, { 61, 61 },
    { 97, 97 }, { 98, 98 }, { 99, 99 }, { 100, 100 }, { 101, 101 },
    { 102, 102 }, { 103, 103 }, { 104, 104 }, { 105, 105 }, { 106, 106 },
    { 91, 91 }, { 93, 93 }, { 24, 128 }, { 107, 107 }, { 108, 108 },
    { 109, 109 }, { 110, 110 }, { 111, 111 }, { 112, 112 }, { 113, 113 },
    { 114, 114 }, { 115, 115 }, { 59, 59 }, { 39, 39 }, { 30, 13 },
    { 23, 137 }, { 116, 116 }, { 117, 117 }, { 118, 118 }, { 119, 119 },
    { 120, 120 }, { 121, 121 }, { 122, 122 }, { 44, 44 }, { 46, 46 },
    { 47, 47 }, { 92, 92 }, { 32, 27 }, { 32, 27 }, { 32, 27 },
    { 32, 27 }, { 2, 133 }, { 3, 134 }, { 32, 32 }, { 11, 131 },
    { 12, 132 }, { 32, 13 }, { 32, 13 }, { 32, 13 }, { 32, 13 }
};
static kbkey_t g_8c10efa4[75] = {
    { 153, 149 }, { 154, 150 }, { 155, 151 }, { 156, 152 }, { 157, 153 },
    { 158, 154 }, { 159, 155 }, { 160, 156 }, { 161, 157 }, { 21, 138 },
    { 22, 139 }, { 29, 127 }, { 126, 126 }, { 33, 33 }, { 64, 64 },
    { 35, 35 }, { 36, 36 }, { 37, 37 }, { 94, 94 }, { 38, 38 },
    { 42, 42 }, { 40, 40 }, { 41, 41 }, { 95, 95 }, { 43, 43 },
    { 65, 65 }, { 66, 66 }, { 67, 67 }, { 68, 68 }, { 69, 69 },
    { 70, 70 }, { 71, 71 }, { 72, 72 }, { 73, 73 }, { 74, 74 },
    { 123, 123 }, { 125, 125 }, { 24, 128 }, { 75, 75 }, { 76, 76 },
    { 77, 77 }, { 78, 78 }, { 79, 79 }, { 80, 80 }, { 81, 81 },
    { 82, 82 }, { 83, 83 }, { 58, 58 }, { 34, 34 }, { 30, 13 },
    { 23, 137 }, { 84, 84 }, { 85, 85 }, { 86, 86 }, { 87, 87 },
    { 88, 88 }, { 89, 89 }, { 90, 90 }, { 60, 60 }, { 62, 62 },
    { 63, 63 }, { 124, 124 }, { 32, 27 }, { 32, 27 }, { 32, 27 },
    { 32, 27 }, { 2, 133 }, { 3, 134 }, { 32, 32 }, { 11, 131 },
    { 12, 132 }, { 32, 13 }, { 32, 13 }, { 32, 13 }, { 32, 13 }
};
static void *g_8c10f0d8[] = { &g_8c10ed88 };
menu_t g_8c10f0dc = { 1, 1, g_8c10f0d8, NULL, fn_8c0b616c, fn_8c0b5dd6 };

static void fn_8c0b54ec(int key)
{
    if (key == 13) {
        fn_8c0ab086(g_8c526b00, 1, g_8c10eda8.field.buffer);
        g_8c526b00->cursor = g_8c10eda8.field.cursor;
    } else {
        fn_8c0ab086(g_8c526b00, 0, NULL);
    }
    g_8c526afc = 0;
    g_8c526b18 = -uis.realtime;
    g_8c526ba0 = key;
    fn_8c0ae612(g_8c525c78);
}

static int fn_8c0b553a(void *m, void *item, int down, int key)
{
    (void)m;
    (void)item;
    (void)down;
    (void)key;
    return 0;
}

static void fn_8c0b5568(void *item, int focus)
{
    char buf[2];
    int row;
    int i;
    int x;
    int y;
    int sel;
    int left;
    kbkey_t *e;
    unsigned int color;
    unsigned int c;

    (void)item;
    fn_8c0af296(62, g_8c526b04 + 102, 516, 276, -1, g_8c525af0);
    g_8c10eda8.generic.y = g_8c526b04 + 115;
    fn_8c0adcc8(&g_8c10eda8, focus);
    buf[1] = 0;
    e = g_8c526b14;
    x = 106;
    left = x;
    y = g_8c526b04 + 179;
    for (row = 0; row < 3; row++) {
        for (i = 0; i < 12; i++, e++, x += 37) {
            if (row == 0 && i <= 8) {
                buf[0] = e->ch;
                color = g_8c10d910[i & 7] & 0xffffff00;
                if (focus && e == &g_8c526b14[g_8c526b10]) {
                    c = fn_8c0aed34(sin(uis.realtime * 0.013333333f) * 0.25f + 0.75f, color, color | 255);
                    fn_8c0af296(x - 7, y - 5, 33, 33, c, g_8c525af8);
                } else {
                    fn_8c0af296(x - 7, y - 5, 33, 33, color | 255, g_8c525af8);
                }
                fn_8c0af296(x - 7, y - 5, 33, 33, 0xa0a0a0ff, g_8c525af4);
                fn_8c0aef24(x, y, &g_8c10d708, 255, 2, buf);
            } else {
                buf[0] = e->ch;
                if (focus && e == &g_8c526b14[g_8c526b10]) {
                    c = fn_8c0aed34(sin(uis.realtime * 0.013333333f) * 0.25f + 0.75f, 0xc0590000, 0xc05900ff);
                    fn_8c0af296(x - 7, y - 5, 33, 33, c, g_8c525af8);
                } else {
                    fn_8c0af296(x - 7, y - 5, 33, 33, 80, g_8c525af8);
                }
                fn_8c0af296(x - 7, y - 5, 33, 33, 0xa0a0a0ff, g_8c525af4);
                fn_8c0aef24(x, y, &g_8c10d708, 0xa0a0a0ff, 2, buf);
            }
        }
        x = left;
        y += 60;
        e += 13;
    }
    e = g_8c526b14 + 12;
    x = 88;
    left = x;
    y = g_8c526b04 + 209;
    for (row = 0; row < 3; row++) {
        for (i = 0; i < 13; i++, e++, x += 37) {
            if (row == 2 && (i < 4 || i > 8)) {
                continue;
            }
            buf[0] = e->ch;
            if (focus && e == &g_8c526b14[g_8c526b10]) {
                c = fn_8c0aed34(sin(uis.realtime * 0.013333333f) * 0.25f + 0.75f, 0xc0590000, 0xc05900ff);
                fn_8c0af296(x - 7, y - 5, 33, 33, c, g_8c525af8);
            } else {
                fn_8c0af296(x - 7, y - 5, 33, 33, 80, g_8c525af8);
            }
            fn_8c0af296(x - 7, y - 5, 33, 33, 0xa0a0a0ff, g_8c525af4);
            fn_8c0aef24(x, y, &g_8c10d708, 0xa0a0a0ff, 2, buf);
        }
        x = left;
        y = y + 60;
        e += 12;
    }
    sel = focus && g_8c526b10 >= 62 && g_8c526b10 <= 65;
    fn_8c0ae4ec(154, g_8c526b04 + 335, 6, 0x202020ff, sel, "CANCEL");
    sel = focus && g_8c526b10 >= 71 && g_8c526b10 <= 74;
    fn_8c0ae4ec(485, g_8c526b04 + 335, 6, 0x202020ff, sel, "ENTER\x1e");
}

static int fn_8c0b5dd2(void *item, int key)
{
    (void)item;
    (void)key;
    return -1;
}

static int fn_8c0b5dd6(int player, int key)
{
    int sound;
    int k;

    if (g_8c526b18) {
        return 0;
    }
    sound = 0;
    switch (key) {
    case 195:
        fn_8c0adcbc(&g_8c10eda8, player, 127);
        sound = g_8c525c74;
        break;
    case 207:
    case 27:
    case 192:
    case 204:
        fn_8c0b54ec(27);
        break;
    case 13:
    case 174:
        fn_8c0b54ec(13);
        break;
    case 208:
    case 200:
    case 183:
        if (g_8c526b10 >= 62 && g_8c526b10 <= 65) {
            g_8c526b10 = 50;
        } else if (g_8c526b10 >= 71 && g_8c526b10 <= 74) {
            g_8c526b10 = 61;
        } else {
            if (!(g_8c526b10 >= 12 && g_8c526b10 <= 23) && !(g_8c526b10 >= 37 && g_8c526b10 <= 48) && !(g_8c526b10 >= 62 && g_8c526b10 <= 73)) {
                g_8c526b10--;
            }
            g_8c526b10 = (g_8c526b10 + 63) % 75;
        }
        sound = g_8c525c74;
        break;
    case 209:
    case 201:
    case 184:
        if (g_8c526b10 >= 62 && g_8c526b10 <= 65) {
            g_8c526b10 = 0;
        } else if (g_8c526b10 >= 71 && g_8c526b10 <= 74) {
            g_8c526b10 = 11;
        } else {
            if ((g_8c526b10 >= 12 && g_8c526b10 <= 23) || (g_8c526b10 >= 37 && g_8c526b10 <= 48) || (g_8c526b10 >= 62 && g_8c526b10 <= 73)) {
                g_8c526b10++;
            }
            g_8c526b10 = (g_8c526b10 + 12) % 75;
        }
        sound = g_8c525c74;
        break;
    case 210:
    case 202:
    case 185:
        if (g_8c526b10 == 0) {
            g_8c526b10 = 11;
        } else if (g_8c526b10 == 12) {
            g_8c526b10 = 24;
        } else if (g_8c526b10 == 25) {
            g_8c526b10 = 36;
        } else if (g_8c526b10 == 37) {
            g_8c526b10 = 49;
        } else if (g_8c526b10 == 50) {
            g_8c526b10 = 61;
        } else if (g_8c526b10 >= 62 && g_8c526b10 <= 65) {
            g_8c526b10 = 71;
        } else if (g_8c526b10 >= 71 && g_8c526b10 <= 74) {
            g_8c526b10 = 70;
        } else {
            g_8c526b10--;
        }
        sound = g_8c525c74;
        break;
    case 211:
    case 203:
    case 186:
        if (g_8c526b10 == 11) {
            g_8c526b10 = 0;
        } else if (g_8c526b10 == 24) {
            g_8c526b10 = 12;
        } else if (g_8c526b10 == 36) {
            g_8c526b10 = 25;
        } else if (g_8c526b10 == 49) {
            g_8c526b10 = 37;
        } else if (g_8c526b10 == 61) {
            g_8c526b10 = 50;
        } else if (g_8c526b10 >= 62 && g_8c526b10 <= 65) {
            g_8c526b10 = 66;
        } else if (g_8c526b10 >= 71 && g_8c526b10 <= 74) {
            g_8c526b10 = 65;
        } else {
            g_8c526b10++;
        }
        sound = g_8c525c74;
        break;
    case 205:
    case 191:
        k = g_8c526b14[g_8c526b10].key;
        key = k;
        switch (key) {
        case 128:
            g_8c526b08 ^= 1;
            if (!g_8c526b08) {
                g_8c526b14 = g_8c10ee78;
            } else {
                g_8c526b14 = g_8c10efa4;
            }
            sound = g_8c525c74;
            break;
        case 137:
            g_8c526b0c = 1;
            g_8c526b14 = g_8c10efa4;
            sound = g_8c525c74;
            break;
        case 27:
        case 13:
            fn_8c0b54ec(key);
            break;
        case 131:
        case 132:
            g_8c526b0c = 0;
            g_8c526b08 = 0;
            if (g_8c526b14 == g_8c10ee78) {
                g_8c526b14 = g_8c10efa4;
            } else if (g_8c526b14 == g_8c10efa4) {
                g_8c526b14 = g_8c10ee78;
            }
            sound = g_8c525c74;
            break;
        default:
            fn_8c0adcbc(&g_8c10eda8, player, key);
            if (g_8c526b0c) {
                g_8c526b0c = 0;
                g_8c526b14 = g_8c10ee78;
            }
            sound = g_8c525c74;
            break;
        }
        break;
    default:
        fn_8c0adcbc(&g_8c10eda8, player, key);
        break;
    }
    g_8c10eda8.field.blink = 0;
    return sound;
}

static void fn_8c0b616c(void)
{
    float f;

    if (g_8c10f0dc.depth > 0) {
        g_8c525b44[g_8c10f0dc.depth - 1]->draw();
    }
    if (g_8c526b18 > 0) {
        f = (uis.realtime - g_8c526b18) * 0.0015f;
        if (f > 1) {
            f = 1;
            g_8c526b18 = 0;
        }
    } else if (g_8c526b18 < 0) {
        f = 1 - (uis.realtime + g_8c526b18) * 0.0015f;
        if (f < 0) {
            f = 0;
            g_8c526b18 = 0;
            fn_8c0ae69c(1, -1);
            if (g_8c526b9c) {
                g_8c526b9c(g_8c526ba0);
            }
        }
    } else {
        f = 1;
    }
    g_8c526b04 = 378 - f * 378;
    fn_8c0af296(0, 0, 640, 480, (int)(f * 160) | 0x2000, g_8c525aa0);
    fn_8c0adf18(&g_8c10f0dc);
}

void fn_8c0b6270(field_t *src, void (*callback)(int key))
{
    unsigned int color;

    fn_8c0ae940(g_8c10ed68);
    if (src->label) {
        Com_sprintf(g_8c526b1c, 128, "^5ENTER CHARACTERS FOR \"%s\"", src->label);
    }
    g_8c10eda8.field.flags = src->flags & 0x7f240;
    g_8c10eda8.field.maxchars = src->maxchars;
    if (g_8c10eda8.field.maxchars > 64) {
        g_8c10eda8.field.maxchars = 64;
    }
    if (g_8c10eda8.field.flags & 512) {
        color = 0xa0a0a0ff;
    } else {
        g_8c10eda8.field.flags |= 1024;
        color = 0xa5c1ffff;
    }
    g_8c10eda8.field.color = color;
    g_8c10eda8.field.color2 = color;
    fn_8c0ab086(&g_8c10eda8.field, 1, src->buffer);
    g_8c10eda8.field.cursor = src->cursor;
    g_8c526b00 = src;
    g_8c526afc = 1;
    g_8c526b14 = g_8c10ee78;
    g_8c526b10 = 0;
    g_8c526b18 = uis.realtime;
    g_8c526b08 = 0;
    g_8c526b0c = 0;
    g_8c526b9c = callback;
    fn_8c0ae7a0(&g_8c10f0dc, 0);
}
