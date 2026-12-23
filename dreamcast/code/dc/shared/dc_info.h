// Built-in bot and arena tables, used by the game and the menus.
#ifndef DC_INFO_H
#define DC_INFO_H

#define DC_NUM_BOTS 32
#define DC_NUM_ARENAS 38

extern char *dc_botInfos[DC_NUM_BOTS];
extern char *dc_arenaInfos[DC_NUM_ARENAS];

const char *G_GetArenaInfoByMap(const char *map);
char *G_GetBotInfoByName(const char *name);
#endif
