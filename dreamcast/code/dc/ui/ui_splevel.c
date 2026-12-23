#include "ui_local.h"

// ui_splevel.c; the DC level menu: a scrolling strip of 20 arenas in tiers of 4, the player card and awards.

typedef struct {
    char *info;
    int shader;
    int state;
} level_t;

static void UI_SPLevelMenu_DrawLevels(void *ptr, int focus);
static void UI_SPLevelMenu_DrawPlayer(void *ptr, int focus);
static void UI_SPLevelMenu_DrawButton(void *ptr, int focus);
static int UI_SPLevelMenu_LevelKey(void *ptr, void *a, int b, int key);
static int UI_SPLevelMenu_Event(void *ptr, int event);
static void UI_SPLevelMenu_Draw(void);
static void UI_SPLevelMenu_Init(int arg);

static level_t levels[21];
static int selectedLevel;
static int scrollX;
static int scrollY;
static char botNames[4][16];
static int unused;
static int firstLevel;
static int numLevels;
static int levelLocked;
static char playerName[32];
static int playerIcon;
static int awardLevels[6];

static shaderinfo_t levelShaders[] = {
    { &g_8c525c4c, "ui/frame01" },
    { &g_8c525c50, "ui/frame02" },
    { &g_8c525ba8, "select" },
    { &g_8c525b84, "ui/setup/arrow_left" },
    { &g_8c525b88, "ui/setup/arrow_right" },
    { &g_8c525c54, "ui/sp/navbar" },
    { &g_8c525c58, "ui/sp/navbar_left" },
    { &g_8c525bf4, "ui/mappix/dc_locked" },
    { &g_8c525bf8, "ui/mappix/dc_played" },
    { &g_8c525bfc, "ui/mappix/dc_boss" },
    { &g_8c525bec, "ui/mappix/dc_end" },
    { &g_8c525c00[0], "menu/medals/medal_accuracy" },
    { &g_8c525c00[1], "menu/medals/medal_impressive" },
    { &g_8c525c00[2], "menu/medals/medal_excellent" },
    { &g_8c525c00[3], "menu/medals/medal_gauntlet" },
    { &g_8c525c00[4], "menu/medals/medal_frags" },
    { &g_8c525c00[5], "menu/medals/medal_victory" },
    { NULL, NULL }
};

static item_t levelStrip = { 105, 101, 92, 125, 0, UI_SPLevelMenu_Event, UI_SPLevelMenu_LevelKey, UI_SPLevelMenu_DrawLevels };
static item_t levelPlayer = { 105, 102, 0, 319, 0, UI_SPLevelMenu_Event, NULL, UI_SPLevelMenu_DrawPlayer };
static item_t levelBack = { 105, 104, 218, 428, 1, UI_SPLevelMenu_Event, NULL, UI_SPLevelMenu_DrawButton };
static item_t levelFight = { 105, 103, 422, 428, 1, UI_SPLevelMenu_Event, NULL, UI_SPLevelMenu_DrawButton };

static void *levelItemList[5] = {
    &levelStrip, &levelPlayer, &levelBack, &levelFight, NULL
};

static menu_t levelMenu = { 1, 4, levelItemList, UI_SPLevelMenu_Init, UI_SPLevelMenu_Draw };

static void UI_SPLevelMenu_StartServer(int arg)
{
    int character;
    int skin;
    char *botinfo;
    char *botName;
    char *p;
    char *map;
    int count;
    int i;
    char bots[1024];
    char pad[64];

    (void)pad;
    (void)unused;
    if (selectedLevel == 20) {
        fn_8c09952a();
        return;
    }

    g_8c5219d8 = 2;
    memset(g_8c5209a8, 0, sizeof(g_8c5209a8));

    if (!fn_8c0a521a(Cvar_VariableString("model0"), &character, &skin)) {
        fn_8c0a521a("sarge/default", &character, &skin);
    }
    g_8c5209a8[0].model = g_8c109f54[character].model;
    g_8c5209a8[0].skin = g_8c109f54[character].skins[skin];

    count = 1;
    Q_strncpyz(bots, Info_ValueForKey(levels[selectedLevel].info, "bots"), sizeof(bots));
    p = bots;
    while (*p && count < 4) {
        while (*p && *p == ' ') {
            p++;
        }
        if (!p) {
            break;
        }

        botName = p;
        while (*p && *p != ' ') {
            p++;
        }
        if (*p) {
            *p++ = 0;
        }

        botinfo = G_GetBotInfoByName(botName);
        if (!botinfo) {
            continue;
        }
        if (!fn_8c0a521a(Info_ValueForKey(botinfo, "model"), &character, &skin)) {
            continue;
        }
        Q_strncpyz(botNames[count], botName, 16);
        g_8c5209a8[count].bot = 1;
        g_8c5209a8[count].name = botNames[count];
        g_8c5209a8[count].model = g_8c109f54[character].model;
        g_8c5209a8[count].skin = g_8c109f54[character].skins[skin];
        count++;
    }

    for (i = count; i < 4; i++) {
        g_8c5209a8[i].bot = 1;
        g_8c5209a8[i].name = "OFF";
    }

    map = Info_ValueForKey(levels[selectedLevel].info, "map");
    if (*map == '!') {
        return;
    }
    DC_SetReturn(2);
    // A multiplayer match without bots leaves this at 0, and then the match has no opponent and never ends.
    trap_Cvar_SetValue("bot_enable", 1);
    trap_Cvar_SetValue("sv_maxclients", count);
    trap_Cmd_ExecuteText(EXEC_APPEND, va("spmap %s\n", map));
}

void fn_8c09d310(void)
{
    levelLocked = levels[selectedLevel].state == 1;
}

static void UI_SPLevelMenu_DrawLevels(void *ptr, int focus)
{
    item_t *item;
    int y;
    int x;
    int px;
    int py;
    int row;
    int col;
    int start;
    int n;
    level_t *lv;
    int shader;
    unsigned int color;
    unsigned int pulse;
    char *s;
    int style;

    item = (item_t *)ptr;
    x = item->x;
    y = item->y;

    if (scrollX > 0) {
        scrollX -= uis.frametime * 0.65;
        if (scrollX < 0) {
            scrollX = 0;
        }
    } else if (scrollX < 0) {
        scrollX += uis.frametime * 0.65;
        if (scrollX > 0) {
            scrollX = 0;
        }
    }

    if (scrollY > 0) {
        scrollY -= uis.frametime * 0.65 / 2;
        if (scrollY < 0) {
            scrollY = 0;
        }
    } else if (scrollY < 0) {
        scrollY += uis.frametime * 0.65 / 2;
        if (scrollY > 0) {
            scrollY = 0;
        }
    }

    n = selectedLevel;
    if (!scrollX && !scrollY) {
        if (n % 4 == 3) {
            n /= 4;
            s = va("TIER %d BOSS", n + 1);
        } else if (n == 20) {
            s = "VICTORY";
        } else {
            n /= 4;
            s = va("TIER %d", n + 1);
        }
        fn_8c0aef24(320, y - 32, &g_8c10d0f0, 0x7080d0ff, 9, s);

        if (levels[selectedLevel].state == 1) {
            s = "ACCESS DENIED";
            style = 25;
            color = 0xff7700ff;
        } else {
            if (selectedLevel == 20) {
                s = "ARENA LORDS";
                color = 0x7080d0ff;
                style = 9;
            } else {
                s = Info_ValueForKey(levels[selectedLevel].info, "longname");
                color = 0x7080d0ff;
                style = 9;
            }
        }
        fn_8c0aef24(320, y + 135, &g_8c10d1e0, color, style, s);
    } else {
        fn_8c0af64c(x, y - 4, 464, 116);
    }

    py = scrollY + y - 116;
    for (row = -1; row < 2; row++, py += 116) {
        if (!scrollY && (row < 0 || row > 0)) {
            continue;
        }
        if (row < 0) {
            start = firstLevel + 3;
        } else if (row == 0) {
            start = firstLevel;
        } else if (row > 0) {
            start = firstLevel - 3;
        }

        px = scrollX + x - 156;
        for (col = -1; col < 4; col++, px += 156) {
            if (!scrollX && (col < 0 || col > 2)) {
                continue;
            }
            n = (start + col + 21) % 21;
            lv = &levels[n];
            if (n == selectedLevel && !scrollX) {
                color = 0xffffffff;
            } else {
                color = 0x666666ff;
            }
            if (lv->state != 1) {
                fn_8c0af296(px, py, 144, 108, color, lv->shader);
            }
            if (lv->state == 1) {
                if (n % 4 == 3) {
                    shader = g_8c525bfc;
                } else {
                    shader = g_8c525bf4;
                }
                fn_8c0af296(px, py, 144, 108, color, shader);
            } else if (lv->state == 2) {
                fn_8c0af296(px, py, 144, 108, 0xffffffc0, g_8c525bf8);
            }
        }
    }

    if (scrollX || scrollY) {
        fn_8c0af64c(0, 0, 0, 0);
    }

    if (focus && !scrollX && !scrollY) {
        pulse = fn_8c0aed34(0.85 + 0.15 * sin(uis.realtime * 0.013333333), 0, 0x6666ddc0);
        fn_8c0af296(52, y + 13, 35, 80, pulse, g_8c525b84);
        fn_8c0af296(553, y + 13, 35, 80, pulse, g_8c525b88);
        px = (selectedLevel - firstLevel) * 156 + x - 22;
        fn_8c0af296(px, y - 15, 188, 137, pulse, g_8c525ba8);
    }
}

static void UI_SPLevelMenu_DrawPlayer(void *ptr, int focus)
{
    int y;
    int x;
    int i;
    int award;
    int value;
    unsigned int color;
    unsigned int pulse;
    char buf[16];

    y = ((item_t *)ptr)->y;
    fn_8c0af296(288, y, 64, 64, focus ? 0xffffffff : 0x666666ff, playerIcon);
    if (focus) {
        pulse = fn_8c0aed34(0.85 + 0.15 * sin(uis.realtime * 0.013333333), 0, 0x6666ddff);
        fn_8c0af296(276, y - 12, 88, 88, pulse, g_8c525ba8);
    }
    fn_8c0aef24(320, y + 68, &g_8c10d6e0, 0xa0a0a0ff, 520, playerName);

    y -= 30;
    x = 46;
    for (i = 0; i < 6; i++, x += 84) {
        if (i < 3) {
            y += 12;
        } else if (i > 3) {
            y -= 12;
        } else {
            x += 80;
        }
        award = g_8c109370[i];
        value = awardLevels[award];
        if (value) {
            color = 0xffffffff;
        } else {
            color = 0xffffff50;
        }
        fn_8c0af296(x, y, 48, 48, color, g_8c525c00[award]);
        fn_8c0aef24(x + 24, y - 18, &g_8c10d8c0, 0x7080d0ff, 8, ui_medalNames[award]);
        if (value >= 1000000) {
            sprintf(buf, "%dM", value / 1000000);
        } else if (value >= 1000) {
            sprintf(buf, "%dK", value / 1000);
        } else if (value > 0) {
            sprintf(buf, "%d", value);
        }
        if (value) {
            fn_8c0aef24(x + 24, y + 48, &g_8c10d6e0, 0x7080d0ff, 8, buf);
        }
    }
}

static void UI_SPLevelMenu_DrawButton(void *ptr, int focus)
{
    item_t *item;
    unsigned int color;
    int style;

    item = (item_t *)ptr;
    if (focus) {
        color = 0xff7700ff;
        style = 24;
    } else {
        color = 0x7080d0ff;
        style = 8;
    }

    if (item == &levelBack) {
        if (focus) {
            fn_8c07c7ec(134, 422, 256, 32, 0, 0, 1, 1, 0xff7700ff, g_8c525c58);
        }
        fn_8c0aef24(item->x, item->y, &g_8c10d0a0, color, style, "BACK");
    } else if (item == &levelFight) {
        if (focus) {
            fn_8c07c7ec(250, 422, 256, 32, 1, 0, 0, 1, 0xff7700ff, g_8c525c58);
        }
        if (levelLocked) {
            color = 0x7080d060;
        }
        fn_8c0aef24(item->x, item->y, &g_8c10d0a0, color, style, "FIGHT");
    }
}

static int UI_SPLevelMenu_LevelKey(void *ptr, void *a, int b, int key)
{
    int ret;

    (void)ptr;
    (void)a;
    (void)b;
    ret = 0;
    if (scrollX || scrollY) {
        return 1;
    }

    switch (key) {
    case 210:
    case 185:
    case 202:
    case 133:
    case 168:
        if (selectedLevel > 0) {
            selectedLevel--;
            if (selectedLevel < 19 && selectedLevel % 4 == 3) {
                firstLevel = selectedLevel - 2;
                scrollY = 116;
            }
            fn_8c0ae612(g_8c525c74);
        } else {
            fn_8c0ae612(g_8c525c7c);
        }
        if (firstLevel > selectedLevel) {
            firstLevel = selectedLevel;
            scrollX = -156;
        }
        levelLocked = levels[selectedLevel].state == 1;
        ret = 1;
        break;
    case 211:
    case 186:
    case 203:
    case 134:
    case 170:
        if (selectedLevel < numLevels - 1) {
            selectedLevel++;
            if (selectedLevel < 20 && selectedLevel % 4 == 0) {
                firstLevel = selectedLevel;
                scrollY = -116;
            }
            fn_8c0ae612(g_8c525c74);
        } else {
            fn_8c0ae612(g_8c525c7c);
        }
        if (firstLevel < selectedLevel - 2) {
            firstLevel = selectedLevel - 2;
            scrollX = 156;
        }
        levelLocked = levels[selectedLevel].state == 1;
        ret = 1;
        break;
    }
    return ret;
}

static int UI_SPLevelMenu_Event(void *ptr, int event)
{
    int next;

    next = -1;

    switch (((item_t *)ptr)->id) {
    case 101:
        if (event == 101) {
            if (!levelLocked) {
                next = 103;
            } else {
                next = 104;
            }
        } else if (event == 102) {
            next = 102;
        } else if (event == 100) {
            if (levelLocked) {
                fn_8c0ae612(g_8c525c7c);
            } else {
                fn_8c0ae612(g_8c525c70);
                fn_8c0a8732(3, UI_SPLevelMenu_StartServer, 0);
            }
        }
        break;
    case 102:
        if (event == 101) {
            next = 101;
        } else if (event == 102) {
            if (!levelLocked) {
                next = 103;
            } else {
                next = 104;
            }
        } else if (event == 100) {
            fn_8c0a5722(0, 0);
        }
        break;
    case 103:
        if (event == 101) {
            next = 102;
        } else if (event == 102) {
            next = 101;
        } else if (event == 103) {
            next = 104;
        } else if (event == 104) {
            next = 104;
        } else if (event == 100) {
            fn_8c0ae612(g_8c525c70);
            fn_8c0a8732(3, UI_SPLevelMenu_StartServer, 0);
        }
        break;
    case 104:
        if (event == 101) {
            next = 102;
        } else if (event == 102) {
            next = 101;
        } else if ((event == 103 || event == 104) && !levelLocked) {
            next = 103;
        } else if (event == 100) {
            fn_8c0ae69c(0, -1);
        }
        break;
    }
    return next;
}

static void UI_SPLevelMenu_Draw(void)
{
    int i;
    int y;

    fn_8c0b6728();
    fn_8c0af2bc(40, 110, 560, 140, 0xaf38, g_8c525aa0);

    fn_8c07c7ec(20, 88, 128, 64, 0, 0, 1, 1, -1, g_8c525c4c);
    fn_8c07c7ec(492, 88, 128, 64, 1, 0, 0, 1, -1, g_8c525c4c);
    y = 152;
    for (i = 0; i < 2; i++) {
        fn_8c07c7ec(20, y, 32, 32, 0, 0, 1, 1, -1, g_8c525c50);
        fn_8c07c7ec(588, y, 32, 32, 1, 0, 0, 1, -1, g_8c525c50);
        y += 27;
    }
    fn_8c07c7ec(20, y, 128, 64, 0, 1, 1, 0, -1, g_8c525c4c);
    fn_8c07c7ec(492, y, 128, 64, 1, 1, 0, 0, -1, g_8c525c4c);

    // The console bar has a third slot for the VMU save; join its two end frames without the middle.
    fn_8c07c7ec(134, 410, 186, 64, 0, 0, 186 / 512.0f, 1, -1, g_8c525c54);
    fn_8c07c7ec(320, 410, 186, 64, 326 / 512.0f, 0, 1, 1, -1, g_8c525c54);
    fn_8c0adee0("SELECT ARENA");
    fn_8c0adf18(&levelMenu);
}

static void UI_SPLevelMenu_SetupLevels(void)
{
    int cheat;
    int tier;
    int played;
    int level;
    int last;
    int won;
    int j;
    int score;
    char *scores;
    char *map;
    char key[16];
    char name[64];

    fn_8c06bdd4(playerName, 64, name);
    cheat = !Q_stricmp(name, "iamacheat");

    memset(levels, 0, 20 * sizeof(level_t));
    for (j = 0; j < 20; j++) {
        levels[j].state = cheat ? 0 : 1;
    }
    levels[0].state = 0;

    scores = Cvar_VariableString(va("g_spScores%d", g_spSkill.integer));
    played = 0;
    last = 0;
    level = 0;
    for (tier = 0; tier < 5; tier++) {
        won = 0;
        for (j = 0; j < 4; j++, level++) {
            sprintf(key, "l%i", level);
            score = atoi(Info_ValueForKey(scores, key));
            if (score == 1) {
                levels[level].state = 2;
                played++;
                if (j < 3) {
                    won++;
                }
            } else if (level == 0 && !cheat) {
                break;
            } else if (j < 3 || won == 3) {
                levels[level].state = 0;
                if (!last) {
                    last = level + 1;
                }
            }
        }
        if (!cheat && (!level || levels[level - 1].state != 2 || won != 3)) {
            break;
        }
    }

    selectedLevel = last - 1;
    if (selectedLevel < 0) {
        selectedLevel = 0;
    }
    levelLocked = levels[selectedLevel].state == 1;
    firstLevel = selectedLevel / 4 * 4;
    if (firstLevel < selectedLevel - 2) {
        firstLevel = selectedLevel - 2;
    }

    numLevels = (tier + 1) * 4;
    if (numLevels > 20) {
        numLevels = 20;
    }
    for (last = 0; last < numLevels; last++) {
        levels[last].info = dc_arenaInfos[last];
        map = Info_ValueForKey(dc_arenaInfos[last], "map");
        levels[last].shader = trap_R_RegisterShaderNoMip(va("ui/mappix/%s", map));
    }

    scrollX = 0;
    scrollY = 0;
    if (played == 20) {
        numLevels = 21;
        selectedLevel = 20;
        firstLevel = 18;
        levelLocked = 0;
        levels[20].info = NULL;
        levels[20].state = 0;
        levels[20].shader = g_8c525bec;
    }
}

static void UI_SPLevelMenu_Init(int arg)
{
    char *skin;
    char model[64];
    int level = selectedLevel;
    int first = firstLevel;

    fn_8c0af84c(Cvar_VariableString("name0"), 32, 11, playerName);
    trap_Cvar_VariableStringBuffer("model0", model, sizeof(model));
    skin = strchr(model, '/');
    if (skin) {
        *skin++ = 0;
    } else {
        skin = "default";
    }
    playerIcon = trap_R_RegisterShaderNoMip(va("models/players/%s/icon_%s", model, skin));
    UI_SPLevelMenu_SetupLevels();
    // -1 = a layer above closed. The fade does that just before the match starts, so keep the selected level.
    if (arg == -1 && level < numLevels) {
        selectedLevel = level;
        firstLevel = first;
        levelLocked = levels[level].state == 1;
    }
}

void fn_8c09e6f2(void)
{
    int i;

    fn_8c0ae940(levelShaders);
    for (i = 0; i < 6; i++) {
        awardLevels[i] = UI_GetAwardLevel(i);
    }
    awardLevels[4] = awardLevels[4] / 100 * 100;
    fn_8c0ae7a0(&levelMenu, 0);
}
