// Shared declarations of the Dreamcast menus. Player 0 is the only local player on PC.
#ifndef DC_UI_LOCAL_H
#define DC_UI_LOCAL_H

#include "../../qcommon/q_shared.h"
#include "../../renderercommon/tr_types.h"
#include "../shared/dc_public.h"
#include "../../ui/ui_public.h"
#include "../../client/keycodes.h"
#include "../shared/dc_draw.h"
#include "../shared/dc_info.h"
#include "ui_traps.h"

#define DC_ANIMATIONS 25
#define DC_GLOBAL_SERVERS 4000
#define DC_PING_SLOTS 32

typedef int (*itemEvent_t)(void *self, int event);
typedef int (*itemKey_t)(void *menu, void *self, int player, int key);
typedef void (*itemDraw_t)(void *self, int focus);

// Item types: 100 text, 102 help line, 103 field, 104 bitmap, 105 custom, 106 slider, 107 radio.
typedef struct {
    int type;
    int id;
    int x;
    int y;
    int flags;
    itemEvent_t callback;
    itemKey_t key;
    itemDraw_t draw;
} item_t;

typedef struct {
    int unknown0;
    int count;
    void **items;
    void (*frame)(int arg);
    void (*draw)(void);
    int (*key)(int player, int key);
    void (*close)(void *menu, int key);
    int cursor;
    int time;
    int frames;
    int depth;
} menu_t;

typedef struct {
    item_t generic;
    char *text;
    int style;
    font_t *font;
    unsigned int color;
    unsigned int focuscolor;
} text_t;

typedef struct {
    item_t generic;
    int w;
    int h;
    int *shader;
    int *focusshader;
} bitmap_t;

typedef struct {
    item_t generic;
    char *text;
    int flags;
    int lines;
    int count;
    int charw;
    float scroll;
    int offset;
} helpbox_t;

typedef struct {
    item_t generic;
    int width;
    float min;
    float max;
    float step;
    float value;
} slider_t;

typedef struct {
    item_t generic;
    int value;
} radio_t;

// Characters are 16 bits wide; the high byte is the color.
typedef struct {
    char *label;
    char *hint;
    int flags;
    font_t *font;
    unsigned int color;
    unsigned int color2;
    int maxchars;
    int width;
    int cursor;
    int scroll;
    int changed;
    int blink;
    short buffer[64];
} field_t;

typedef struct {
    item_t generic;
    field_t field;
} menufield_t;

typedef struct {
    int *handle;
    char *name;
} shaderinfo_t;

typedef struct {
    int x;
    int y;
    int w;
    int h;
    unsigned int color;
    int *shader;
} rect_t;

typedef struct listmenu_s {
    char *title;
    int count;
    struct listitem_s *items;
    int (*callback)(struct listmenu_s *m);
    int top;
    int cursor;
    int opentime;
    int closetime;
} listmenu_t;

typedef struct listitem_s {
    char *text;
    int disabled;
    unsigned int color;
} listitem_t;

typedef struct {
    int oldFrame;
    int oldFrameTime;
    int frame;
    int frameTime;
    float backlerp;
    float yawAngle;
    qboolean yawing;
    float pitchAngle;
    qboolean pitching;
    int animationNumber;
    animation_t *animation;
    int animationTime;
} lerpFrame_t;

typedef struct {
    int id;
    vec3_t origin;
    qhandle_t legsModel;
    qhandle_t legsSkin;
    lerpFrame_t legs;
    qhandle_t torsoModel;
    qhandle_t torsoSkin;
    lerpFrame_t torso;
    qhandle_t headModel;
    qhandle_t headSkin;
    animation_t animations[DC_ANIMATIONS];
    sfxHandle_t sounds[3];
    qhandle_t weaponModel;
    qhandle_t barrelModel;
    qhandle_t flashModel;
    vec3_t flashDlightColor;
    int muzzleFlashTime;
    vec3_t viewAngles;
    vec3_t moveAngles;
    int currentWeapon;
    int legsAnim;
    int torsoAnim;
    int weapon;
    int lastWeapon;
    int pendingWeapon;
    int weaponTimer;
    int pendingLegsAnim;
    int torsoAnimationTimer;
    int pendingTorsoAnim;
    int legsAnimationTimer;
    qboolean chat;
    qboolean newModel;
    qboolean barrelSpinning;
    float barrelAngle;
    int barrelTime;
    int realWeapon;
    vec3_t headOffset;
} playerInfo_t;

typedef struct {
    char name[16];
    char model[16];
    char skin[16];
    int skill;
} botslot_t;

// One table for player models and bots; "aux" is the sex of a player model.
typedef struct {
    char *name;
    char *model;
    char *skin;
    int sex;
    int icon;
} modelentry_t;

typedef struct {
    char *model;
    int sex;
    float scale;
    int numSkins;
    char *skins[7];
} modelinfo_t;

typedef struct {
    unsigned int on;
    unsigned int off;
} fxcolor_t;

typedef struct {
    char *name;
    char *model;
    char *skin;
    int sex;
    char text[32];
    int bot;
    int skill;
    int shader;
    int number;
} slot_t;

typedef struct {
    char *info;
    int shader;
} arena_t;

typedef struct {
    int realtime;
    int frametime;
    int startTime;
    qboolean keyDown[256];
} uiStatic_t;

extern uiStatic_t uis;
extern vmCvar_t cl_paused, dmflags, cl_cheats, g_spSkill;

#include "ui_protos.h"

extern int g_8c10c734, g_8c10c738, g_8c5259e8, g_8c5259ec, g_8c5259f0, g_8c5259f8, g_8c2e1310;
extern float g_8c5259f4;
extern int g_8c51ecfc[4], g_8c109370[6];
extern gitem_t bg_itemlist[];

void QDECL Com_DPrintf(const char *fmt, ...) Q_PRINTF_FUNC(1, 2);
char *Cvar_VariableString(const char *name);
char *Cmd_Argv(int arg);
int UI_ReadFile(const char *name, char **buffer);
void DC_RenderScene(const refdef_t *fd);
void DC_Draw3DModel(int x, int y, int w, int h, qhandle_t model, qhandle_t skin, vec3_t origin, vec3_t angles);
int DC_GetBinding(int player, int key);
void DC_SetBinding(int player, int key, int id);
extern int dc_menuPlayer;
int DC_DeviceType(int device);
void DC_ResetDevices(int player, qboolean save);
void DC_SetDevicePlayer(int device, int player, qboolean save);
qboolean DC_CanSplit(void);
void DC_PlayerCommand(const char *text);
int DC_StringToKeynum(const char *name);
void DC_StartMusic(int track);
void DC_StopMusic(void);
int DC_PlayingTrack(void);
int DC_GameType(void);
void DC_GetConfigString(int index, char *buf, int size);
qboolean DC_IsLocalServer(void);
void DC_SetReturn(int page);
void DC_QueryMaster(void);
#endif
