// The Dreamcast's event, config string and counter numbers. Protocol 43 servers use the same ones.
#ifndef DC_PUBLIC_H
#define DC_PUBLIC_H

#include "../../game/bg_public.h"

#define EV_BULLET_HIT_FLESH 47
#define EV_BULLET_HIT_WALL 48
#define EV_MISSILE_HIT 49
#define EV_MISSILE_MISS 50
#define EV_RAILTRAIL 51
#define EV_SHOTGUN 52
#define EV_BULLET 53
#define EV_PAIN 54
#define EV_DEATH1 55
#define EV_DEATH2 56
#define EV_DEATH3 57
#define EV_OBITUARY 58
#define EV_POWERUP_QUAD 59
#define EV_POWERUP_BATTLESUIT 60
#define EV_POWERUP_REGEN 61
#define EV_GIB_PLAYER 62
#define EV_DEBUG_LINE 63
#define EV_TAUNT 64

#define ET_EVENTS 12

#undef CS_GAME_VERSION
#undef CS_LEVEL_START_TIME
#undef CS_INTERMISSION
#define CS_GAME_VERSION 12
#define CS_LEVEL_START_TIME 13
#define CS_INTERMISSION 14

#define PERS_REWARD_COUNT 5
#define PERS_REWARD 6
#define PERS_ATTACKER 7
#define PERS_GAUNTLET_FRAG_COUNT 11
#define PERS_ACCURACY_SHOTS 12
#define PERS_ACCURACY_HITS 13

#define REWARD_IMPRESSIVE 1
#define REWARD_EXCELLENT 2
#define REWARD_DENIED 3
#define REWARD_GAUNTLET 4

#endif
