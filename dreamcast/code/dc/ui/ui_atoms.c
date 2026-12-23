#include "ui_local.h"

// DC ui helper library: menu framework, menu stack, sounds, fonts, string and picture draws.

int g_8c525a88;
int g_8c525a8c;
int g_8c525a90;
int g_8c525a94;
int g_8c525a98;
int g_8c525a9c;
int g_8c525aa4;
int g_8c525aa8;
int g_8c525aac;
int g_8c525ab0;
int g_8c525ab4;
int g_8c525ab8;
int g_8c525abc;
int g_8c525ac0;
int g_8c525ac4;
int g_8c525ac8;
int g_8c525acc;
int g_8c525ad0;
int g_8c525ad4;
int g_8c525ad8;
int g_8c525adc;
int g_8c525ae0;
int g_8c525ae4;
int g_8c525ae8;
int g_8c525aec;
int g_8c525af0;
int g_8c525af4;
int g_8c525af8;
int g_8c525afc;
int g_8c525b00;
int g_8c525b04;
int g_8c525b08;
int g_8c525b0c;
int g_8c525b10;
int g_8c525b14;
int g_8c525b18;
int g_8c525b1c;
int g_8c525b20;
int g_8c525b24;
int g_8c525b28;
int g_8c525b2c;
int g_8c525b30;
int g_8c525b34;
int g_8c525b38;
int g_8c525b3c;
menu_t *g_8c525b44[10];
int g_8c525b6c;
int g_8c525b70;
int g_8c525b74;
int g_8c525b78;
int g_8c525b7c;
int g_8c525b80;
int g_8c525b84;
int g_8c525b88;
int g_8c525b8c;
int g_8c525b90;
int g_8c525b94;
int g_8c525b98;
int g_8c525b9c;
int g_8c525ba0;
int g_8c525ba4;
int g_8c525ba8;
int g_8c525bac;
int g_8c525bb0;
int g_8c525bb4;
int g_8c525bb8;
int g_8c525bbc;
int g_8c525bc0;
int g_8c525bc4;
int g_8c525bc8;
int g_8c525bcc;
int g_8c525bd0;
int g_8c525bd4;
int g_8c525bd8;
menu_t *g_8c525bdc;
int g_8c525be0;
int g_8c525be4;
int g_8c525be8;
int g_8c525bec;
int g_8c525bf0;
int g_8c525bf4;
int g_8c525bf8;
int g_8c525bfc;
int g_8c525c00[6];
int g_8c525c18[4];
int g_8c525c28;
int g_8c525c2c;
int g_8c525c30;
int g_8c525c34;
int g_8c525c38;
int g_8c525c3c;
int g_8c525c40;
int g_8c525c44;
int g_8c525c48;
int g_8c525c4c;
int g_8c525c50;
int g_8c525c54;
int g_8c525c58;
int g_8c525c5c;
int g_8c525c60;
int g_8c525c64;
int g_8c525c68;
int g_8c525c6c;
int g_8c525c70;
int g_8c525c74;
int g_8c525c78;
int g_8c525c7c;
int g_8c525c80;
int g_8c525c84;
int g_8c525c88;
int g_8c525c8c;
int g_8c525c90;
int g_8c525c94;
int g_8c525c98;
int g_8c525c9c;
int g_8c525cb0;
int g_8c525cb4;
int g_8c525cb8;
int g_8c525cbc;
int g_8c525cc0;
int g_8c525cc4;
int g_8c525cc8;
int g_8c525ccc;
int g_8c525cd0;
int g_8c525cd4;

shaderinfo_t g_8c10c968[] = {
    { &g_8c525ca0, "font1" },
    { &g_8c525ca4, "font2" },
    { &g_8c525ca8, "font4" },
    { &g_8c525cac, "font4glow" },
    { &g_8c525aa0, "white" },
    { &g_8c525afc, "console" },
    { &g_8c525b00, "ui/console_frame" },
    { &g_8c525ae8, "ui/disconnectlayer01" },
    { &g_8c525aec, "dialog" },
    { &g_8c525be8, "fadelogo" },
    { NULL, NULL }
};
shaderinfo_t g_8c10c9c0[] = {
    { &g_8c525b8c, "ui/setup/bar" },
    { &g_8c525b90, "ui/setup/thumb" },
    { &g_8c525ba4, "ui/setup/preset_sel" },
    { &g_8c525af0, "ui/keyboard01" },
    { &g_8c525af4, "ui/keyboardsel" },
    { &g_8c525af8, "ui/keyboardsel_2" },
    { &g_8c525be0, "popup" },
    { NULL, NULL }
};

void fn_8c0ad958(text_t *t, int focus)
{
    int style;
    unsigned int color;

    if (focus && (t->generic.flags & 1)) {
        color = t->focuscolor;
        style = t->style | 16;
    } else {
        style = t->style;
        if (t->generic.flags & 4) {
            color = (t->color & 0xffffff00) | 0x70;
        } else {
            color = t->color;
        }
    }
    fn_8c0aef24(t->generic.x, t->generic.y, t->font, color, style, t->text);
}

void fn_8c0ad9a0(bitmap_t *b, int focus)
{
    unsigned int color;

    fn_8c0af296(b->generic.x, b->generic.y, b->w, b->h, -1, *b->shader);
    if (focus && (b->generic.flags & 1)) {
        color = (int)(191.0f + sin(uis.realtime * 0.013333333f) * 63.0f) | 0xffffff00;
        fn_8c0af296(b->generic.x, b->generic.y, b->w, b->h, color, *b->focusshader);
    }
}

void fn_8c0ada14(helpbox_t *box)
{
    char line[68];
    short buf[256];
    int n;

    if (box->text) {
        n = box->lines;
        if (n > 64) {
            n = 64;
        }
        memset(line, ' ', n);
        line[n + 1] = 0;
        box->scroll = -fn_8c0af67e(&g_8c10d6e0, line, 512);
        line[0] = ' ';
        line[1] = 0;
        box->charw = fn_8c0af67e(&g_8c10d6e0, line, 512);
        box->count = fn_8c0af7e4(box->text, 256, 1, buf);
        box->offset = 0;
    }
}

void fn_8c0adac8(helpbox_t *box)
{
    char line[68];
    char out[136];
    short buf[256];
    int n;
    int i;
    int x;
    int w;
    int len;
    char *p;
    short *src;

    if (!box->text) {
        return;
    }
    n = box->lines;
    if (n > 64) {
        n = 64;
    }
    if (!(box->flags & 1)) {
        line[0] = 8;
        for (i = 1; i < box->lines; i++) {
            line[i] = 9;
        }
        line[i] = 10;
        line[i + 1] = 0;
        fn_8c0aef24(320, box->generic.y, &g_8c10d7a8, 0x40a0, 8, line);
        line[0] = 5;
        for (i = 1; i < box->lines; i++) {
            line[i] = 6;
        }
        line[i] = 7;
        line[i + 1] = 0;
        fn_8c0aef24(320, box->generic.y, &g_8c10d7a8, 0x8888ffff, 8, line);
    }
    w = n * g_8c10d6e0.scaleX * g_8c10d6e0.width / 2.0f;
    fn_8c0af64c(x = 320 - w, 0, w * 2, 480);
    box->scroll += uis.frametime * 0.099999994f;
    if (box->scroll >= box->charw) {
        box->offset++;
        box->offset %= box->count;
        box->scroll -= box->charw;
    }
    fn_8c0af7e4(box->text, 256, 1, buf);
    n += 2;
    src = &buf[box->offset];
    len = box->count - box->offset;
    if (len >= n) {
        len = n;
    }
    p = out;
    memcpy(p, src, len * 2);
    n -= len;
    p += len * 2;
    while (n > 0) {
        len = n;
        if (len > box->count) {
            len = box->count;
        }
        memcpy(p, buf, len * 2);
        n -= len;
        p += len * 2;
    }
    *(short *)p = 0;
    fn_8c0aef24(x - box->scroll, box->generic.y + 2, &g_8c10d6e0, 0x8888ffff, 258, out);
    fn_8c0af64c(0, 0, 0, 0);
}

int fn_8c0adcbc(menufield_t *f, int player, int key)
{
    return fn_8c0ab338(&f->field, player, key);
}

void fn_8c0adcc8(menufield_t *f, int focus)
{
    fn_8c0ab132(f->generic.x, f->generic.y, &f->field, focus);
}

void fn_8c0adce2(menufield_t *f, char *a)
{
    fn_8c0ab086(&f->field, 0, a);
}

int fn_8c0add18(slider_t *s, int player, int key)
{
    (void)player;
    switch (key) {
    case 210:
    case 202:
    case 185:
    case 133:
    case 168:
        if (s->value > s->min) {
            s->value -= s->step;
            if (s->value < s->min) {
                s->value = s->min;
            }
            if (s->generic.callback) {
                s->generic.callback(s, 100);
            }
            fn_8c0ae612(g_8c525c74);
        } else {
            fn_8c0ae612(g_8c525c7c);
        }
        return 1;
    case 211:
    case 203:
    case 186:
    case 134:
    case 170:
        if (s->value < s->max) {
            s->value += s->step;
            if (s->value > s->max) {
                s->value = s->max;
            }
            if (s->generic.callback) {
                s->generic.callback(s, 100);
            }
            fn_8c0ae612(g_8c525c74);
        } else {
            fn_8c0ae612(g_8c525c7c);
        }
        return 1;
    }
    return 0;
}

int fn_8c0ade32(radio_t *r, int player, int key)
{
    (void)player;
    switch (key) {
    case 202:
    case 203:
    case 205:
    case 210:
    case 211:
    case 185:
    case 133:
    case 168:
    case 186:
    case 134:
    case 170:
    case 191:
    case 13:
    case 174:
        r->value = !r->value;
        if (r->generic.callback) {
            r->generic.callback(r, 100);
        }
        fn_8c0ae612(g_8c525c74);
        return 1;
    }
    return 0;
}

void fn_8c0adee0(char *title)
{
    fn_8c0aef24(320, 35, &g_8c10d438, 0xc05900ff, 8, title);
    fn_8c0aef24(320, 35, &g_8c10d410, 0xff, 8, title);
}

void fn_8c0adf18(menu_t *m)
{
    int i;
    int focus;
    item_t *item;

    for (i = 0; i < m->count; i++) {
        item = m->items[i];
        focus = i == m->cursor;
        if (item->draw) {
            item->draw(item, focus);
            continue;
        }
        switch (item->type) {
        case 100:
            fn_8c0ad958((text_t *)item, focus);
            break;
        case 102:
            fn_8c0adac8((helpbox_t *)item);
            break;
        case 103:
            fn_8c0ab132(item->x, item->y, &((menufield_t *)item)->field, focus);
            break;
        case 104:
            fn_8c0ad9a0((bitmap_t *)item, focus);
            break;
        }
    }
}

int fn_8c0adfa0(menu_t *m, int dir)
{
    int old;
    int ret;
    item_t *item;

    if (m->count <= 1) {
        return 0;
    }
    old = m->cursor;
    item = m->items[m->cursor];
    if (item->callback) {
        ret = item->callback(item, dir);
        if (ret == -1) {
            return m->cursor != old;
        }
        if (ret) {
            fn_8c0ae066(m, ret);
            return m->cursor != old;
        }
    }
    if (dir == 101 || dir == 103) {
        dir = -1;
    } else {
        dir = 1;
    }
    do {
        m->cursor += dir;
        if (m->cursor < 0) {
            m->cursor = m->count - 1;
        } else if (m->cursor > m->count - 1) {
            m->cursor = 0;
        }
        item = m->items[m->cursor];
    } while (item->flags & 28);
    return m->cursor != old;
}

void fn_8c0ae066(menu_t *m, int id)
{
    int i;

    for (i = 0; i < m->count; i++) {
        item_t *item = m->items[i];

        if (item->id == id && !(item->flags & 28)) {
            m->cursor = i;
            break;
        }
    }
}

int fn_8c0ae092(menu_t *m, int player, int key)
{
    item_t *item;
    int sound;
    int ret;
    int old;

    if (!m->items) {
        return 0;
    }
    item = m->items[m->cursor];
    sound = 0;
    if (item->key) {
        sound = item->key(m, item, player, key);
        if (sound) {
            return 0;
        }
    }
    switch (item->type) {
    case 103:
        sound = fn_8c0adcbc((menufield_t *)item, player, key);
        break;
    case 106:
        sound = fn_8c0add18((slider_t *)item, player, key);
        break;
    case 107:
        sound = fn_8c0ade32((radio_t *)item, player, key);
        break;
    }
    if (sound) {
        return 0;
    }
    switch (key) {
    case 208:
    case 183:
    case 200:
    case 131:
    case 166:
    case 212:
        sound = fn_8c0adfa0(m, 101);
        return sound ? g_8c525c74 : 0;
    case 210:
    case 185:
    case 202:
    case 133:
    case 168:
        sound = fn_8c0adfa0(m, 103);
        return sound ? g_8c525c74 : 0;
    case 9:
        sound = fn_8c0adfa0(m, uis.keyDown[137] ? 101 : 102);
        return sound ? g_8c525c74 : 0;
    case 209:
    case 184:
    case 201:
    case 132:
    case 172:
    case 213:
        sound = fn_8c0adfa0(m, 102);
        return sound ? g_8c525c74 : 0;
    case 211:
    case 186:
    case 203:
    case 134:
    case 170:
        sound = fn_8c0adfa0(m, 104);
        return sound ? g_8c525c74 : 0;
    case 205:
    case 191:
    case 13:
    case 174:
        if (item->callback) {
            ret = item->callback(item, 100);
            if (ret != -1 && ret) {
                old = m->cursor;
                fn_8c0ae066(m, ret);
                return m->cursor != old ? g_8c525c74 : 0;
            }
        }
        break;
    case 207:
    case 192:
    case 27:
        if (g_8c525b6c) {
            fn_8c0ae69c(0, -1);
        }
        break;
    }
    return 0;
}

void fn_8c0ae31a(rect_t *r)
{
    for (;;) {
        if (!r->shader) {
            break;
        }
        fn_8c0af296(r->x, r->y, r->w, r->h, r->color, *r->shader);
        r++;
    }
}

void fn_8c0ae34c(int x, int y, int w, int h, int width, unsigned int color)
{
    fn_8c0af296(x, y, w, h, color, g_8c525c60);
    fn_8c0af296(x + w, y, width - w * 2, h, color, g_8c525aa0);
    fn_8c0af296(x - w + width, y, w, h, color, g_8c525c64);
    fn_8c0af296(x, y, w, h, -1, g_8c525cc4);
    fn_8c0af296(x - w + width, y, w, h, -1, g_8c525cc8);
}

void fn_8c0ae408(int x, int y, int w, int h, int width, unsigned int color, char *text)
{
    fn_8c0af296(x, y, w, h, color, g_8c525b24);
    fn_8c0af296(x + w, y + 5, width - w * 2, h - 5, color, g_8c525aa0);
    fn_8c0af296(x - w + width, y, w, h, color, g_8c525b28);
    if (text) {
        fn_8c0aef24(x + 85, y + 15, &g_8c10d168, 0x7080d0c0, 2, text);
        fn_8c0af39c(x + 47, y + 35, 350, 4, 0x7080d0ff, 0x7080d000, g_8c525aa0);
    }
    fn_8c0af296(x + 1, y, w, h, -1, g_8c525b04);
    fn_8c0af296(x - w + width - 1, y, w, h, -1, g_8c525b08);
}

void fn_8c0ae4ec(int x, int y, unsigned int n, unsigned int color, int glow, char *text)
{
    char buf[32];
    int i;
    int style;

    if (n > 29) {
        n = 29;
    }
    buf[0] = 8;
    for (i = 1; i <= (int)n; i++) {
        buf[i] = 9;
    }
    buf[i] = 10;
    buf[i + 1] = 0;
    if (glow) {
        color = 0xc05900ff;
        style = 24;
    } else {
        style = 8;
    }
    if (color) {
        fn_8c0aef24(x, y, &g_8c10d7a8, color, style, buf);
    }
    buf[0] = 5;
    for (i = 1; i <= (int)n; i++) {
        buf[i] = 6;
    }
    buf[i] = 7;
    fn_8c0aef24(x, y, &g_8c10d7a8, 0xa0a0a0ff, 8, buf);
    fn_8c0aef24(x, y + 2, &g_8c10d6e0, 0xa0a0a0ff, 8, text);
}

int fn_8c0ae5e0(void)
{
    char *s;

    s = Cmd_Argv(0);
    if (*s == '\\') {
        s++;
    }
    if (!Q_stricmp(s, "postgame")) {
        fn_8c0aea14(11, 1);
        return 1;
    }
    return 0;
}

void fn_8c0ae612(int sfx)
{
    trap_S_StartLocalSound(sfx, CHAN_LOCAL_SOUND);
}

void fn_8c0ae618(int player, int key, int down)
{
    int sound;

    if (!g_8c525bdc) {
        return;
    }
    if (!(g_8c525a90 & (1 << player))) {
        return;
    }
    g_8c525c80 = down;
    if (g_8c525bdc->key) {
        sound = g_8c525bdc->key(player, key);
    } else {
        sound = fn_8c0ae092(g_8c525bdc, player, key);
    }
    if (sound > 0) {
        fn_8c0ae612(sound);
    }
}

void fn_8c0ae69c(int flags, int arg)
{
    menu_t *m;
    menu_t *prev;
    int depth;

    if (g_8c525b6c < 1) {
        Com_Error(0, "UI2_PopMenu: menu stack underflow");
    }
    m = g_8c525bdc;
    if (m == &g_8c10d9d0) {
        return;
    }
    depth = g_8c525b6c;
    if (m->close) {
        m->close(m, 200);
        if (g_8c525b6c > depth) {
            return;
        }
    }
    if (!(flags & 1)) {
        fn_8c0ae612(g_8c525c78);
    }
    g_8c525b6c--;
    if (g_8c525b6c) {
        prev = g_8c525bdc;
        g_8c525bdc = g_8c525b44[g_8c525b6c - 1];
        if (prev == &g_8c10eaac || prev == &g_8c10f0dc) {
            return;
        }
        g_8c525bdc->frames = 0;
        g_8c525bdc->time = uis.realtime;
        if (!(flags & 4) && g_8c525bdc->frame) {
            g_8c525bdc->frame(arg);
        }
    } else {
        fn_8c0aea14(0, 0);
    }
}

void fn_8c0ae7a0(menu_t *m, int flags)
{
    int i;
    item_t *item;

    if (g_8c525b6c >= 10) {
        Com_Error(0, "UI2_PushMenu: menu stack overflow");
    }
    m->depth = g_8c525b6c;
    g_8c525b44[g_8c525b6c++] = m;
    g_8c525bdc = m;
    m->cursor = 0;
    m->frames = 0;
    m->time = uis.realtime;
    if (!(flags & 4) && m->frame) {
        m->frame(0);
    }
    if (!m->cursor) {
        for (i = 0; i < m->count; i++) {
            item = m->items[i];
            if (!(item->flags & 28)) {
                m->cursor = i;
                break;
            }
        }
    }
    if (g_8c525b6c > 1 && !(flags & 1)) {
        fn_8c0ae612(g_8c525c70);
    }
}

void fn_8c0ae846(void)
{
    menu_t *m;

    m = g_8c525bdc;
    if (!m) {
        return;
    }
    if (m->frames < 2) {
        m->time = uis.realtime;
    }
    m->draw();
    m->frames++;
}

void fn_8c0ae940(shaderinfo_t *t)
{
    int h;

    for (;;) {
        if (!t->handle && !t->name) {
            break;
        }
        h = trap_R_RegisterShaderNoMip(t->name);
        if (t->handle) {
            *t->handle = h;
        }
        t++;
    }
}

void fn_8c0ae972(void)
{
    // The console engine registers this first table, before the menus start.
    fn_8c0ae940(g_8c10c968);
    fn_8c0ae940(g_8c10c9c0);
    g_8c525c70 = trap_S_RegisterSound("sound/misc/menu1.adp", qfalse);
    g_8c525c74 = trap_S_RegisterSound("sound/misc/menu2.adp", qfalse);
    g_8c525c78 = trap_S_RegisterSound("sound/misc/menu3.adp", qfalse);
    g_8c525c7c = trap_S_RegisterSound("sound/misc/menu4.adp", qfalse);
}

void fn_8c0ae9b4(int mask)
{
    g_8c525a90 = mask;
}

void fn_8c0aea14(int menu, int mask)
{
    int page;

    if (g_8c525be4 == menu) {
        return;
    }
    g_8c525a90 = mask;
    g_8c525be4 = menu;
    trap_Key_ClearStates();
    if (menu) {
        trap_Key_SetCatcher(KEYCATCH_UI);
    }
    switch (menu) {
    case 0:
        g_8c525b6c = 0;
        g_8c525bdc = NULL;
        fn_8c0a089a();
        // The engine leaves the pause and the key catcher to the module.
        trap_Key_SetCatcher(trap_Key_GetCatcher() & ~KEYCATCH_UI);
        trap_Cvar_Set("cl_paused", "0");
        break;
    case 1:
        g_8c525a8c++;
        g_8c525c70 = trap_S_RegisterSound("sound/misc/menu1.adp", qfalse);
        g_8c525c74 = trap_S_RegisterSound("sound/misc/menu2.adp", qfalse);
        g_8c525c78 = trap_S_RegisterSound("sound/misc/menu3.adp", qfalse);
        g_8c525c7c = trap_S_RegisterSound("sound/misc/menu4.adp", qfalse);
        fn_8c0b6666();
        g_8c525b6c = 0;
        g_8c525a90 = -1;
        fn_8c0a089a();
        if (g_8c2e1310 == 8 || g_8c5219d8 == 2 || !g_8c525cd4) {
            page = 5;
        } else {
            page = 1;
        }
        fn_8c0b0d74(page);
        if (g_8c2e1310 == 8) {
            fn_8c0b4384();
        } else if (g_8c5219d8 == 2) {
            fn_8c09e6f2();
        } else if (!g_8c525cd4) {
            fn_8c0b0dea();
        }
        break;
    case 2:
        fn_8c0a8e78();
        break;
    case 10:
        fn_8c0a8e14();
        break;
    case 5:
        g_8c525b6c = 0;
        break;
    case 6:
    case 7:
    case 8:
    case 14:
        g_8c525b6c = 0;
        g_8c525a90 = -1;
        fn_8c09fea0();
        break;
    case 9:
        fn_8c0a8732(3, fn_8c0a858c, 0);
        break;
    case 11:
        UI_SPPostgameMenu_f();
        break;
    }
}
