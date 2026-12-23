#include "ui_local.h"

// ui_spskill.c; the DC skill menu is a static item table drawn over a framed panel.

static int UI_SPSkillMenu_Event(void *ptr, int event);
static void UI_SPSkillMenu_Draw(void);

static shaderinfo_t skillShaders[] = {
    { &g_8c525c4c, "ui/frame01" },
    { &g_8c525c50, "ui/frame02" },
    { NULL, NULL }
};

static text_t skillItems[6] = {
    { { 100, 100, 320, 125, 1, UI_SPSkillMenu_Event }, "I CAN WIN", 8, &g_8c10d618, 0x404040ff, 0xff7700ff },
    { { 100, 101, 320, 165, 1, UI_SPSkillMenu_Event }, "BRING IT ON", 8, &g_8c10d618, 0x404040ff, 0xff7700ff },
    { { 100, 102, 320, 207, 1, UI_SPSkillMenu_Event }, "HURT ME", 8, &g_8c10d618, 0x404040ff, 0xff7700ff },
    { { 100, 103, 320, 249, 1, UI_SPSkillMenu_Event }, "HARDCORE", 8, &g_8c10d618, 0x404040ff, 0xff7700ff },
    { { 100, 104, 320, 291, 1, UI_SPSkillMenu_Event }, "NIGHTMARE!", 8, &g_8c10d618, 0x404040ff, 0xff7700ff },
    { { 100, 105, 320, 355, 1, UI_SPSkillMenu_Event }, "RETURN", 8, &g_8c10d5c8, 0x404040ff, 0xff7700ff }
};

static void *skillItemList[6] = {
    &skillItems[0], &skillItems[1], &skillItems[2], &skillItems[3], &skillItems[4], &skillItems[5]
};

static menu_t skillMenu = { 1, 6, skillItemList, NULL, UI_SPSkillMenu_Draw };

static int UI_SPSkillMenu_Event(void *ptr, int event)
{
    if (event != 100) {
        return 0;
    }

    switch (((item_t *)ptr)->id) {
    case 100:
    case 101:
    case 102:
    case 103:
    case 104:
        trap_Cvar_SetValue("g_spSkill", ((item_t *)ptr)->id - 99);
        fn_8c09e6f2();
        break;
    case 105:
        fn_8c0ae69c(0, -1);
        break;
    }
    return -1;
}

static void UI_SPSkillMenu_Draw(void)
{
    int i;
    int y;

    fn_8c0b6728();
    fn_8c0af2bc(90, 118, 460, 273, 0xaf38, g_8c525aa0);

    fn_8c07c7ec(70, 96, 128, 64, 0, 0, 1, 1, -1, g_8c525c4c);
    fn_8c07c7ec(442, 96, 128, 64, 1, 0, 0, 1, -1, g_8c525c4c);
    y = 160;
    for (i = 0; i < 7; i++) {
        fn_8c07c7ec(70, y, 32, 32, 0, 0, 1, 1, -1, g_8c525c50);
        fn_8c07c7ec(538, y, 32, 32, 1, 0, 0, 1, -1, g_8c525c50);
        y += 27;
    }
    fn_8c07c7ec(70, y, 128, 64, 0, 1, 1, 0, -1, g_8c525c4c);
    fn_8c07c7ec(442, y, 128, 64, 1, 1, 0, 0, -1, g_8c525c4c);

    fn_8c0adee0("SELECT SKILL");
    fn_8c0adf18(&skillMenu);
}

void fn_8c09d02a(void)
{
    fn_8c0ae940(skillShaders);
    fn_8c0ae7a0(&skillMenu, 0);
    skillMenu.cursor = g_spSkill.integer - 1;
}
