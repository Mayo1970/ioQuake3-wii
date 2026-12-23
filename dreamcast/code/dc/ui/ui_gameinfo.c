#include "ui_local.h"

// ui_gameinfo.c; the 1.17 single player score/award helpers, DC has 4-place scores and static arenas.
#define MAX_INFO_VALUE 1024

void UI_GetBestScore(int level, int *score, int *skill)
{
    int n;
    int skillScore;
    int bestScore;
    int bestScoreSkill;
    char arenaKey[16];
    char scores[MAX_INFO_VALUE];

    bestScore = 0;
    bestScoreSkill = 0;

    for (n = 1; n <= 5; n++) {
        trap_Cvar_VariableStringBuffer(va("g_spScores%i", n), scores, MAX_INFO_VALUE);

        Com_sprintf(arenaKey, sizeof(arenaKey), "l%i", level);
        skillScore = atoi(Info_ValueForKey(scores, arenaKey));

        if (skillScore < 1 || skillScore > 4) {
            continue;
        }

        if (!bestScore || skillScore <= bestScore) {
            bestScore = skillScore;
            bestScoreSkill = n;
        }
    }

    *score = bestScore;
    *skill = bestScoreSkill;
}

void UI_SetBestScore(int level, int score)
{
    int skill;
    int oldScore;
    char arenaKey[16];
    char scores[MAX_INFO_VALUE];

    if (score < 1 || score > 4) {
        return;
    }

    skill = (int)trap_Cvar_VariableValue("g_spSkill");
    if (skill < 1 || skill > 5) {
        return;
    }

    trap_Cvar_VariableStringBuffer(va("g_spScores%i", skill), scores, MAX_INFO_VALUE);

    Com_sprintf(arenaKey, sizeof(arenaKey), "l%i", level);
    oldScore = atoi(Info_ValueForKey(scores, arenaKey));
    if (oldScore && oldScore <= score) {
        return;
    }

    Info_SetValueForKey(scores, arenaKey, va("%i", score));
    trap_Cvar_Set(va("g_spScores%i", skill), scores);
}

// DC only: tier reached at a skill, from the last level won with first place.
int fn_8c09e974(int skill)
{
    int last;
    char scores[MAX_INFO_VALUE];
    char key[8];
    int i;
    int score;

    trap_Cvar_VariableStringBuffer(va("g_spScores%i", skill), scores, MAX_INFO_VALUE);

    last = 0;
    for (i = 0; i < 20; i++) {
        sprintf(key, "l%d", i);
        score = atoi(Info_ValueForKey(scores, key));
        if (score == 1) {
            last = i;
        }
    }
    return last / 4 + 1;
}

void UI_LogAwardData(int award, int data)
{
    char key[16];
    char awardData[MAX_INFO_VALUE];
    int oldValue;

    if (data == 0) {
        return;
    }

    trap_Cvar_VariableStringBuffer("g_spAwards", awardData, sizeof(awardData));

    Com_sprintf(key, sizeof(key), "a%i", award);
    oldValue = atoi(Info_ValueForKey(awardData, key));

    Info_SetValueForKey(awardData, key, va("%i", oldValue + data));
    trap_Cvar_Set("g_spAwards", awardData);
}

int UI_GetAwardLevel(int award)
{
    char key[16];
    char awardData[MAX_INFO_VALUE];

    trap_Cvar_VariableStringBuffer("g_spAwards", awardData, sizeof(awardData));

    Com_sprintf(key, sizeof(key), "a%i", award);
    return atoi(Info_ValueForKey(awardData, key));
}

void UI_NewGame(void)
{
    trap_Cvar_Reset("g_spSkill");
    trap_Cvar_Reset("g_spScores1");
    trap_Cvar_Reset("g_spScores2");
    trap_Cvar_Reset("g_spScores3");
    trap_Cvar_Reset("g_spScores4");
    trap_Cvar_Reset("g_spScores5");
    trap_Cvar_Reset("g_spAwards");
}

char *ui_medalNames[] = {"ACCURACY", "IMPRESSIVE", "EXCELLENT", "GAUNTLET", "FRAGS", "PERFECT"};
