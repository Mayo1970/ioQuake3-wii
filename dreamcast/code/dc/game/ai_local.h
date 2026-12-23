/* ai_local.h; shared types of the Dreamcast bot code. */
#ifndef DC_AI_LOCAL_H
#define DC_AI_LOCAL_H

#include "g_local.h"
#include "../../botlib/botlib.h"
#include "../../botlib/be_aas.h"
#include "../../botlib/be_ea.h"
#include "../../botlib/be_ai_char.h"
#include "../../botlib/be_ai_chat.h"
#include "../../botlib/be_ai_gen.h"
#include "../../botlib/be_ai_goal.h"
#include "../../botlib/be_ai_move.h"
#include "../../botlib/be_ai_weap.h"
#include "../../game/chars.h"
#include "../../game/match.h"
#include "../../game/syn.h"

/* The disc bot files use these item indexes; they differ from the stock inv.h. */
#define INVENTORY_ARMOR 1
#define INVENTORY_GAUNTLET 4
#define INVENTORY_SHOTGUN 5
#define INVENTORY_MACHINEGUN 6
#define INVENTORY_GRENADELAUNCHER 7
#define INVENTORY_ROCKETLAUNCHER 8
#define INVENTORY_LIGHTNING 9
#define INVENTORY_RAILGUN 10
#define INVENTORY_PLASMAGUN 11
#define INVENTORY_BFG10K 13
#define INVENTORY_GRAPPLINGHOOK 14
#define INVENTORY_SHELLS 15
#define INVENTORY_BULLETS 16
#define INVENTORY_GRENADES 17
#define INVENTORY_CELLS 18
#define INVENTORY_LIGHTNINGAMMO 20
#define INVENTORY_ROCKETS 21
#define INVENTORY_SLUGS 22
#define INVENTORY_BFGAMMO 23
#define INVENTORY_HEALTH 24
#define INVENTORY_TELEPORTER 25
#define INVENTORY_MEDKIT 26
#define MODELINDEX_TELEPORTER 26
#define INVENTORY_QUAD 27
#define MODELINDEX_MEDKIT 27
#define INVENTORY_ENVIRONMENTSUIT 28
#define INVENTORY_HASTE 29
#define INVENTORY_INVISIBILITY 30
#define INVENTORY_REGEN 31
#define INVENTORY_FLIGHT 32
#define INVENTORY_REDFLAG 33
#define INVENTORY_BLUEFLAG 34
#define ENEMY_HORIZONTAL_DIST 200
#define ENEMY_HEIGHT 201

typedef struct bot_waypoint_s {
    int inuse;
    char name[32];
    bot_goal_t goal;
    struct bot_waypoint_s *next, *prev;
} bot_waypoint_t;

typedef struct bot_state_s {
    int inuse;
    int botthink_residual;
    int client;
    int entitynum;
    playerState_t cur_ps;
    int last_eFlags;
    usercmd_t lastucmd;
    int entityeventTime[1024];
    bot_settings_t settings;
    int (*ainode)(struct bot_state_s *bs);
    float thinktime;
    vec3_t origin;
    vec3_t velocity;
    int presencetype;
    vec3_t eye;
    int areanum;
    int inventory[MAX_ITEMS];
    int tfl;
    int flags;
    int respawn_wait;
    int lasthealth;
    int lastkilledplayer;
    int lastkilledby;
    int botdeathtype;
    int enemydeathtype;
    int botsuicide;
    int enemysuicide;
    int setupcount;
    int entergamechat;
    int num_deaths;
    int num_kills;
    int revenge_enemy;
    int revenge_kills;
    int lastframe_health;
    int lasthitcount;
    int chatto;
    float walker;
    float ltime;
    float entergame_time;
    float ltg_time;
    float nbg_time;
    float respawn_time;
    float respawnchat_time;
    float chase_time;
    float enemyvisible_time;
    float check_time;
    float stand_time;
    float lastchat_time;
    float standfindenemy_time;
    float attackstrafe_time;
    float attackcrouch_time;
    float attackchase_time;
    float attackjump_time;
    float enemysight_time;
    float enemydeath_time;
    float enemyposition_time;
    float activate_time;
    float activatemessage_time;
    float defendaway_time;
    float defendaway_range;
    float rushbaseaway_time;
    float ctfroam_time;
    float killedenemy_time;
    float arrive_time;
    float lastair_time;
    float teleport_time;
    float camp_time;
    float camp_range;
    float weaponchange_time;
    float firethrottlewait_time;
    float firethrottleshoot_time;
    vec3_t aimtarget;
    vec3_t enemyvelocity;
    vec3_t enemyorigin;
    int character;
    int ms;
    int gs;
    int cs;
    int ws;
    int enemy;
    int lastenemyareanum;
    vec3_t lastenemyorigin;
    int weaponnum;
    vec3_t viewangles;
    vec3_t ideal_viewangles;
    int ltgtype;
    int teammate;
    bot_goal_t teamgoal;
    float teammessage_time;
    float teamgoal_time;
    float teammatevisible_time;
    int lead_teammate;
    bot_goal_t lead_teamgoal;
    float lead_time;
    float leadvisible_time;
    float leadmessage_time;
    float leadbackup_time;
    char teamleader[32];
    float askteamleader_time;
    float becometeamleader_time;
    float teamgiveorders_time;
    int numteammates;
    int redflagstatus;
    int blueflagstatus;
    int flagstatuschanged;
    int forceorders;
    int flagcarrier;
    char subteam[32];
    float formation_dist;
    char formation_teammate[16];
    float formation_angle;
    vec3_t formation_dir;
    vec3_t formation_origin;
    bot_goal_t formation_goal;
    bot_goal_t activategoal;
    bot_waypoint_t *checkpoints;
    bot_waypoint_t *patrolpoints;
    bot_waypoint_t *curpatrolpoint;
    int patrolflags;
} bot_state_t;




#define MAX_WAYPOINTS 128

/* aasfile.h is private to the botlib. */
#define PRESENCE_NONE 1
#define PRESENCE_NORMAL 2
#define PRESENCE_CROUCH 4

extern int gametype;
extern int max_bspmodelindex;
extern bot_goal_t ctf_redflag;
extern bot_goal_t ctf_blueflag;
extern vec3_t lastteleport_origin;
extern float lastteleport_time;
extern bot_waypoint_t botai_waypoints[MAX_WAYPOINTS];
extern bot_waypoint_t *botai_freewaypoints;

extern vmCvar_t bot_nochat;
extern vmCvar_t bot_grapple;
extern vmCvar_t bot_fastchat;
extern vmCvar_t bot_testrchat;
extern vmCvar_t bot_rocketjump;

#include "ai_protos.h"

#endif
