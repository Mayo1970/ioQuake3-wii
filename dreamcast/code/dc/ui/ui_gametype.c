#include "ui_local.h"

// ui_gametype.c; the DC "SELECT GAME" menu (free for all, tournament, team, CTF) before player select.

static void fn_8c0a3d8c(item_t *item, int focus);
static int fn_8c0a3f24(item_t *item, int key);
static void fn_8c0a3f80(void);

static shaderinfo_t g_8c109b40[] = {
    { &g_8c525cc4, "bracket1" },
    { &g_8c525cc8, "bracket2" },
    { &g_8c525c60, "ui/bracket1_layer" },
    { &g_8c525c64, "ui/bracket2_layer" },
    { &g_8c525bac, "ui/icon_free_left" },
    { &g_8c525bb0, "ui/icon_free_right" },
    { &g_8c525bb4, "ui/icon_tou_left" },
    { &g_8c525bb8, "ui/icon_tou_right" },
    { &g_8c525bbc, "ui/icon_team_blue" },
    { &g_8c525bc0, "ui/icon_team_red" },
    { &g_8c525bc4, "ui/icon_ctf_blue" },
    { &g_8c525bc8, "ui/icon_ctf_red" },
    { NULL, NULL }
};

static item_t g_8c109ba8 = { 105, 100, 280, 140, 0, (itemEvent_t)fn_8c0a3f24, NULL, (itemDraw_t)fn_8c0a3d8c };
static item_t g_8c109bc8 = { 105, 101, 280, 220, 0, (itemEvent_t)fn_8c0a3f24, NULL, (itemDraw_t)fn_8c0a3d8c };
static item_t g_8c109be8 = { 105, 102, 280, 300, 0, (itemEvent_t)fn_8c0a3f24, NULL, (itemDraw_t)fn_8c0a3d8c };
static item_t g_8c109c08 = { 105, 103, 280, 380, 0, (itemEvent_t)fn_8c0a3f24, NULL, (itemDraw_t)fn_8c0a3d8c };
static text_t g_8c109c28 = { { 100, 104, 320, 425, 1, (itemEvent_t)fn_8c0a3f24, NULL, NULL }, "RETURN", 9, &g_8c10d1b8, 0x505050ff, 0xff7700ff };
static void *g_8c109c5c[] = { &g_8c109ba8, &g_8c109bc8, &g_8c109be8, &g_8c109c08, &g_8c109c28 };
static menu_t g_8c109c70 = { 1, 5, g_8c109c5c, NULL, fn_8c0a3f80 };
char *g_8c109c9c[] = { "FREE FOR ALL", "TOURNAMENT", "SINGLE PLAYER", "TEAM DEATHMATCH", "CAPTURE THE FLAG", "???" };
char *g_8c109cb4[] = { "ffa", "tourney", "single", "team", "ctf", "???" };

static void fn_8c0a3d8c(item_t *item, int focus)
{
    int y;
    unsigned int color;
    int style;
    char *text;

    y = item->y;
    fn_8c0ae34c(48, y - 40, 75, 60, 545, 8400);
    if (focus) {
        color = 0xffffffff;
    } else {
        color = 0x444444ff;
    }
    if (item == &g_8c109ba8) {
        fn_8c0af296(131, y - 40, 179, 60, color, g_8c525bac);
        fn_8c0af296(354, y - 40, 132, 60, color, g_8c525bb0);
        text = "FREE FOR ALL";
    } else if (item == &g_8c109bc8) {
        fn_8c0af296(123, y - 40, 155, 60, color, g_8c525bb4);
        fn_8c0af296(369, y - 40, 143, 60, color, g_8c525bb8);
        text = "TOURNAMENT";
    } else if (item == &g_8c109be8) {
        fn_8c0af296(126, y - 40, 148, 60, color, g_8c525bbc);
        fn_8c0af296(362, y - 40, 156, 60, color, g_8c525bc0);
        text = "TEAM";
    } else if (item == &g_8c109c08) {
        fn_8c0af296(130, y - 40, 141, 60, color, g_8c525bc4);
        fn_8c0af296(363, y - 40, 155, 60, color, g_8c525bc8);
        text = "CAPTURE THE FLAG";
    }
    if (focus) {
        color = 0x8888ffff;
        style = 24;
    } else {
        color = 0x303030ff;
        style = 8;
    }
    fn_8c0aef24(320, y - 26, &g_8c10d4d8, color, style, text);
    fn_8c0aef24(320, y - 26, &g_8c10d4b0, 255, 8, text);
}

static int fn_8c0a3f24(item_t *item, int key)
{
    if (key != 100) {
        return 0;
    }
    switch (item->id) {
    case 100:
        g_8c5219d8 = 0;
        fn_8c0a3c2c();
        break;
    case 101:
        g_8c5219d8 = 1;
        fn_8c0a3c2c();
        break;
    case 102:
        g_8c5219d8 = 3;
        fn_8c0a3c2c();
        break;
    case 103:
        g_8c5219d8 = 4;
        fn_8c0a3c2c();
        break;
    case 104:
        fn_8c0ae69c(0, -1);
        break;
    }
    return -1;
}

static void fn_8c0a3f80(void)
{
    fn_8c0b637c();
    fn_8c0adee0("SELECT GAME");
    fn_8c0adf18(&g_8c109c70);
}

void fn_8c0a3fe4(void)
{
    fn_8c0ae940(g_8c109b40);
    fn_8c0ae7a0(&g_8c109c70, 0);
}
