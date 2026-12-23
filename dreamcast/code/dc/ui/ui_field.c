#include "ui_local.h"

// DC text field: 16-bit characters (colour in the high byte), hint marquee, cursor and key editing.

int fn_8c0ab06c(short *s)
{
    int i;

    i = 0;
    while (s[i] & 0xff) {
        i++;
    }
    return i;
}

void fn_8c0ab086(field_t *f, int wide, void *text)
{
    int len;

    f->scroll = 0;
    f->cursor = 0;
    f->blink = 0;
    if (!text) {
        return;
    }
    if ((unsigned int)f->maxchars > 64) {
        f->maxchars = 64;
    }
    memset(f->buffer, 0, sizeof(f->buffer));
    if (wide) {
        len = fn_8c0ab06c(text) + 1;
        if (len > f->maxchars) {
            len = f->maxchars;
        }
        memcpy(f->buffer, text, (len - 1) * 2);
        f->buffer[len - 1] = 0;
    } else {
        fn_8c0af7e4(text, f->maxchars, f->flags & 0x200, f->buffer);
    }
    f->changed = 0;
}

void fn_8c0ab114(field_t *f)
{
    f->scroll = 0;
    f->cursor = 0;
    f->blink = 0;
    memset(f->buffer, 0, sizeof(f->buffer));
}

void fn_8c0ab132(int x, int y, field_t *f, int focus)
{
    short buf[64];
    int n;
    int w;
    int t;
    int style;
    unsigned int color;
    char *s;
    char *p;

    if (!focus) {
        f->cursor = 0;
        f->scroll = 0;
        f->blink = 0;
    } else if (!f->blink) {
        f->blink = uis.realtime + 4000;
    } else if (f->hint && f->blink < uis.realtime) {
        memset(buf, ' ', f->width);
        p = (char *)buf;
        p[f->width] = 0;
        w = fn_8c0af67e(f->font, p, 2);
        fn_8c0af64c(x, 0, w, 480);
        if (!*f->hint) {
            p = "^5PRESS ^1\x13^5 TO OPEN KEYBOARD.";
        } else {
            p = f->hint;
        }
        strcat((char *)buf, p);
        w = fn_8c0af67e(f->font, (char *)buf, 514);
        t = (uis.realtime - f->blink) * 0.1f;
        if (t > w) {
            f->blink = 0;
        } else {
            fn_8c0aef24(x - t, y, f->font, f->color, 514, (char *)buf);
        }
        fn_8c0af64c(0, 0, 0, 0);
        return;
    }
    n = f->width;
    if (n > f->maxchars) {
        n = f->maxchars;
    }
    memcpy(buf, f->buffer + f->scroll, n * 2);
    buf[n] = 0;
    style = f->flags;
    if (focus) {
        color = f->color2;
    } else {
        color = f->color;
    }
    if (!(style & 0x200)) {
        style |= 0x500;
    } else {
        style |= 0x100;
    }
    s = (char *)buf;
    fn_8c0aef24(x, y, f->font, color, style, (char *)buf);
    if (!focus) {
        return;
    }
    buf[f->cursor - f->scroll] = 0;
    w = fn_8c0af67e(f->font, s, style);
    if (style & 0x200) {
        buf[0] = ((g_8c10c734 & ~8) << 8) | '_';
        buf[1] = 0;
        if (!g_8c5259e8) {
            buf[0] |= 0x800;
        }
        style = 0x102;
        color = 0xff;
    } else {
        s[0] = '_';
        s[1] = 0;
        if (!g_8c5259e8) {
            style = 130;
        } else {
            style = 2;
        }
    }
    fn_8c0aef24(x + w, y + 4, f->font, color, style, s);
}

int fn_8c0ab338(field_t *f, int local, int key)
{
    int locked;
    int len;
    int ctrl;

    locked = f->flags & 0x800;
    f->blink = 0;
    if (!locked && (key == 191 || key == 205)) {
        if (g_8c526afc) {
            return 0;
        }
        fn_8c0b6270(f, 0);
        return 1;
    }
    len = fn_8c0ab06c(f->buffer);
    ctrl = uis.keyDown[136];
    if (ctrl && key >= 'A' && key <= 'Z') {
        key += 32;
    }
    if (!locked && (key == 139 || key == 176)) {
        if (f->cursor < len) {
            memmove(f->buffer + f->cursor, f->buffer + f->cursor + 1, (len - f->cursor) * 2);
            f->changed = 1;
        }
        return 1;
    }
    if (!locked && (key == 138 || key == 175)) {
        g_8c5259e8 ^= 1;
        return 1;
    }
    if (key == 186 || key == 203 || key == 134 || key == 170 || key == 199) {
        if (f->cursor < len) {
            f->cursor++;
        }
        if (f->cursor >= f->scroll + f->width && f->cursor <= len) {
            f->scroll++;
        }
        return 1;
    }
    if (key == 185 || key == 202 || key == 133 || key == 168 || key == 198) {
        if (f->cursor > 0) {
            f->cursor--;
        }
        if (f->cursor < f->scroll) {
            f->scroll--;
        }
        return 1;
    }
    if (key == 142 || key == 165 || (ctrl && key == 'a')) {
        f->cursor = 0;
        f->scroll = 0;
        return 1;
    }
    if (key == 143 || key == 171 || (ctrl && key == 'e')) {
        f->cursor = len;
        f->scroll = len - f->width + 1;
        if (f->scroll < 0) {
            f->scroll = 0;
        }
        return 1;
    }
    if (!locked && ctrl && key == 'c') {
        fn_8c0ab114(f);
        f->changed = 1;
        return 1;
    }
    if (!locked && (key == 127 || (ctrl && key == 'h'))) {
        if (f->cursor > 0) {
            memmove(f->buffer + f->cursor - 1, f->buffer + f->cursor, (len - f->cursor + 1) * 2);
            f->cursor--;
            if (f->cursor < f->scroll) {
                f->scroll--;
            }
            f->changed = 1;
        }
        return 1;
    }
    if (!locked && key >= 149 && key <= 156) {
        g_8c10c734 &= 8;
        g_8c10c734 |= key - 149;
        return 1;
    }
    if (!locked && key == 157) {
        g_8c10c734 ^= 8;
        return 1;
    }
    if (key < 32 || key > 126) {
        return 0;
    }
    if (locked) {
        return 1;
    }
    if (f->flags & 0x1000) {
        if (key >= 'A' && key <= 'Z') {
            key += 32;
        }
    } else if (f->flags & 0x4000) {
        if (key >= 'a' && key <= 'z') {
            key -= 32;
        }
    }
    if (f->flags & 0x2000) {
        if (!((key >= 'A' && key <= 'Z') || (key >= 'a' && key <= 'z') || (key >= '0' && key <= '9'))) {
            return 1;
        }
    } else if (f->flags & 0x8000) {
        if (!((key >= 'A' && key <= 'Z') || (key >= 'a' && key <= 'z'))) {
            return 1;
        }
    } else if (f->flags & 0x10000) {
        if (!(key >= '0' && key <= '9')) {
            return 1;
        }
    } else if (f->flags & 0x20000) {
        if (!((key >= '0' && key <= '9') || key == '*' || key == '#' || key == ',')) {
            return 1;
        }
    } else if (f->flags & 0x40000) {
        if (!((key >= '0' && key <= '9') || key == '.')) {
            return 1;
        }
    }
    if (!g_8c5259e8) {
        if (f->cursor >= f->maxchars - 1) {
            return 1;
        }
    } else {
        if (len >= f->maxchars - 1) {
            return 1;
        }
        memmove(f->buffer + f->cursor + 1, f->buffer + f->cursor, (len - f->cursor + 1) * 2);
    }
    f->buffer[f->cursor] = (g_8c10c734 << 8) | key;
    f->cursor++;
    if (f->cursor - f->scroll >= f->width) {
        f->scroll++;
    }
    f->changed = 1;
    return 1;
}
