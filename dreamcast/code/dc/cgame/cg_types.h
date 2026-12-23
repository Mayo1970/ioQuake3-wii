#define MAX_SPLIT 4
#define LEF_PUFF_DONT_SCALE 1
#define GIB_VELOCITY 250
#define GIB_JUMP 250
#define ITEM_SCALEUP_TIME 1000
#define STEP_TIME 200
#define MAX_STEP_CHANGE 32
#define FOOTSTEP_METAL 5
#define FOOTSTEP_SPLASH 6
#define GENDER_NEUTER 2
#define MAX_LOCAL_ENTITIES 512
#define SINK_TIME 500
#define LEF_TUMBLE 2
#define NUM_CROSSHAIRS 10
#define FOOTSTEP_NORMAL 0
#define FOOTSTEP_BOOT 1
#define FOOTSTEP_FLESH 2
#define FOOTSTEP_MECH 3
#define FOOTSTEP_ENERGY 4
#define MAX_MARK_POLYS 128
#define MAX_VERTS_ON_POLY 10
#define MAX_MARK_FRAGMENTS 128
#define MAX_MARK_POINTS 384
#define MARK_TOTAL_TIME 10000
#define MARK_FADE_TIME 1000
#define MAX_CUSTOM_SOUNDS 13
#define PAIN_TWITCH_TIME 200
#define SHADOW_DISTANCE 128
#define DEFAULT_MODEL "sarge"
#define DAMAGE_TIME 500
#define MAX_TOUCHENTS 32
#define POWERUP_BLINKS 5
#define POWERUP_BLINK_TIME 1000
#define FOCUS_DISTANCE 512
#define DUCK_TIME 100
#define DAMAGE_DEFLECT_TIME 100
#define DAMAGE_RETURN_TIME 400
#define LAND_DEFLECT_TIME 150
#define LAND_RETURN_TIME 300
#define ZOOM_TIME 150
#define BRASS_TIME 1250
#define RAIL_TRAIL_TIME 400
#define MUZZLE_FLASH_TIME 20


typedef enum { LE_MARK, LE_EXPLOSION, LE_SPRITE_EXPLOSION, LE_FRAGMENT, LE_MOVE_SCALE_FADE, LE_FALL_SCALE_FADE, LE_FADE_RGB, LE_SCALE_FADE } leType_t;
typedef enum { LEMT_NONE, LEMT_BLOOD } leMarkType_t;
typedef enum { LEBS_NONE, LEBS_BLOOD, LEBS_BRASS } leBounceSoundType_t;

typedef struct lerpFrame_s {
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

typedef struct playerEntity_s {
    lerpFrame_t legs;
    lerpFrame_t torso;
    int painTime;
    int painDirection;
    int lightningFiring;
    vec3_t railgunImpact;
    qboolean railgunFlash;
    float barrelAngle;
    int barrelTime;
    qboolean barrelSpinning;
} playerEntity_t;

typedef struct centity_s {
    entityState_t currentState;
    entityState_t nextState;
    int interpolate;
    int currentValid;
    int muzzleFlashTime;
    int previousEvent;
    int teleportFlag;
    int trailTime;
    int miscTime;
    playerEntity_t pe;
    int errorTime;
    vec3_t errorOrigin;
    vec3_t errorAngles;
    qboolean extrapolated;
    vec3_t rawOrigin;
    vec3_t rawAngles;
    vec3_t beamEnd;
    vec3_t lerpOrigin;
    vec3_t lerpAngles;
} centity_t;

typedef struct clientInfo_s {
    qboolean infoValid;
    char name[64];
    int team;
    int botSkill;
    vec3_t color;
    int score;
    int location;
    int health;
    int armor;
    int curWeapon;
    int handicap;
    int wins;
    int losses;
    int powerups;
    qboolean deferred;
    char modelName[64];
    char skinName[64];
    vec3_t headOffset;
    int footsteps;
    int gender;
    qhandle_t modelIcon;
    int lcdIcon;
    qhandle_t legsModel;
    qhandle_t legsSkin;
    qhandle_t torsoModel;
    qhandle_t torsoSkin;
    qhandle_t headModel;
    qhandle_t headSkin;
    animation_t animations[MAX_ANIMATIONS];
    sfxHandle_t sounds[13];
    sfxHandle_t announceSound;
    sfxHandle_t winsSound;
} clientInfo_t;

typedef struct modelCache_s {
    qboolean inUse;
    char modelName[64];
    char skinName[64];
    vec3_t headOffset;
    int footsteps;
    int gender;
    qhandle_t modelIcon;
    qhandle_t lcdIcon;
    qhandle_t legsModel;
    qhandle_t legsSkin;
    qhandle_t torsoModel;
    qhandle_t torsoSkin;
    qhandle_t headModel;
    qhandle_t headSkin;
    animation_t animations[MAX_ANIMATIONS];
    sfxHandle_t sounds[13];
    sfxHandle_t announceSound;
    sfxHandle_t winsSound;
} modelCache_t;

typedef struct weaponInfo_s {
    qboolean registered;
    gitem_t *item;
    qhandle_t handsModel;
    qhandle_t weaponModel;
    qhandle_t barrelModel;
    qhandle_t flashModel;
    vec3_t weaponMidpoint;
    float flashDlight;
    vec3_t flashDlightColor;
    sfxHandle_t flashSound[4];
    qhandle_t weaponIcon;
    qhandle_t ammoIcon;
    qhandle_t ammoModel;
    qhandle_t missileModel;
    sfxHandle_t missileSound;
    void (*missileTrailFunc)(centity_t *, const struct weaponInfo_s *);
    float missileDlight;
    vec3_t missileDlightColor;
    int missileRenderfx;
    void (*ejectBrassFunc)(centity_t *);
    float trailRadius;
    float wiTrailTime;
    sfxHandle_t readySound;
    sfxHandle_t firingSound;
} weaponInfo_t;

typedef struct itemInfo_s {
    qboolean registered;
    qhandle_t models[4];
    qhandle_t icon;
} itemInfo_t;

typedef struct localEntity_s {
    struct localEntity_s *prev;
    struct localEntity_s *next;
    leType_t leType;
    int leFlags;
    int startTime;
    int endTime;
    float lifeRate;
    trajectory_t pos;
    trajectory_t angles;
    float bounceFactor;
    float color[4];
    float radius;
    float light;
    vec3_t lightColor;
    leMarkType_t leMarkType;
    leBounceSoundType_t leBounceSoundType;
    refEntity_t refEntity;
} localEntity_t;

typedef struct markPoly_s {
    struct markPoly_s *prevMark;
    struct markPoly_s *nextMark;
    int time;
    qhandle_t markShader;
    qboolean alphaFade;
    float color[4];
    poly_t poly;
    polyVert_t verts[10];
} markPoly_t;

typedef struct score_s {
    int client;
    int score;
    int ping;
    int time;
    int scoreFlags;
} score_t;

typedef struct scores_s {
    int scoresRequestTime;
    int numScores;
    int teamScores[2];
    score_t scores[MAX_CLIENTS];
} scores_t;

typedef struct lagometer_s {
    int frameSamples[128];
    int frameCount;
    int snapshotFlags[128];
    int snapshotSamples[128];
    int snapshotCount;
} lagometer_t;

typedef struct cg_s {
    int serverCommandSequence;
    int processedSnapshotNum;
    int clientFrame;
    int localNum;
    cvar_t *drawCrosshair;
    cvar_t *thirdPerson;
    cvar_t *statusbar;
    cvar_t *messages;
    cvar_t *autoswitch;
    int intermissionStarted;
    int latestSnapshotNum;
    int latestSnapshotTime;
    snapshot_t *snap;
    snapshot_t *nextSnap;
    snapshot_t activeSnapshots[2];
    float frameInterpolation;
    qboolean thisFrameTeleport;
    qboolean nextFrameTeleport;
    int frametime;
    int time;
    int oldTime;
    int physicsTime;
    int timelimitWarnings;
    int fraglimitWarnings;
    qboolean renderingThirdPerson;
    qboolean hyperspace;
    playerState_t predictedPlayerState;
    centity_t predictedPlayerEntity;
    qboolean validPPS;
    int predictedErrorTime;
    vec3_t predictedError;
    float stepChange;
    int stepTime;
    float duckChange;
    int duckTime;
    float landChange;
    int landTime;
    int weaponSelect;
    vec3_t autoAngles;
    vec3_t autoAxis[3];
    vec3_t autoAnglesFast;
    vec3_t autoAxisFast[3];
    refdef_t refdef;
    vec3_t refdefViewAngles;
    qboolean zoomed;
    int zoomTime;
    float zoomSensitivity;
    int sbNumScores;
    int killer;
    int sbHideTime;
    int sbFadeTime;
    int sbRefresh;
    int centerPrintTime;
    font_t *centerPrintFont;
    int centerPrintY;
    char centerPrint[64];
    int centerPrintLines;
    int centerPrintFlags;
    int centerPrintColor;
    int centerPrintColor2;
    int lowAmmoWarning;
    int f1a72c;
    int crosshairClientNum;
    int crosshairClientTime;
    int powerupActive;
    int powerupTime;
    int attackerTime;
    int rewardTime;
    int rewardCount;
    qhandle_t rewardShader;
    int rewardSound;
    int warmup;
    int warmupCount;
    int f1a75c;
    int itemPickup;
    int itemPickupTime;
    int itemPickupBlendTime;
    int weaponSelectTime;
    int f1a774;
    float damageTime;
    float damageX;
    float damageY;
    float damageValue;
    float headEndPitch;
    float headEndYaw;
    int headEndTime;
    float headStartPitch;
    float headStartYaw;
    int headStartTime;
    float v_dmg_time;
    float v_dmg_pitch;
    float v_dmg_roll;
    vec3_t kick_angles;
    vec3_t kick_origin;
    float bobfracsin;
    int bobcycle;
    float xyspeed;
} cg_t;

typedef struct cgs_s {
    qboolean loading;
    int gametype;
    int dmflags;
    int teamflags;
    int fraglimit;
    int capturelimit;
    int timelimit;
    int maxclients;
    char mapname[64];
    int voteTime;
    int voteYes;
    int voteNo;
    qboolean voteModified;
    char voteString[256];
    int levelStartTime;
    int scores1;
    int scores2;
    int musicTrack;
    qhandle_t gameModels[256];
    sfxHandle_t gameSounds[256];
    int numInlineModels;
    qhandle_t inlineDrawModel[256];
    vec3_t inlineModelMidpoints[256];
    clientInfo_t clientinfo[MAX_CLIENTS];
    modelCache_t modelCache[4];
    cg_t *localCg[MAX_CLIENTS];
    qhandle_t redFlagModel;
    qhandle_t blueFlagModel;
    qhandle_t armorModel;
    qhandle_t armorIcon;
    qhandle_t gibAbdomen;
    qhandle_t gibArm;
    qhandle_t gibChest;
    qhandle_t gibFist;
    qhandle_t gibFoot;
    qhandle_t gibForearm;
    qhandle_t gibIntestine;
    qhandle_t gibLeg;
    qhandle_t gibSkull;
    qhandle_t gibBrain;
    qhandle_t machinegunBrassModel;
    qhandle_t shotgunBrassModel;
    qhandle_t railRingsShader;
    qhandle_t railCoreShader;
    qhandle_t lightningShader;
    qhandle_t friendShader;
    qhandle_t balloonShader;
    qhandle_t connectionShader;
    qhandle_t selectShader;
    qhandle_t viewBloodShader;
    qhandle_t tracerShader;
    qhandle_t crosshairShader[10];
    qhandle_t noammoShader;
    qhandle_t smokePuffShader;
    qhandle_t shotgunSmokePuffShader;
    qhandle_t plasmaBallShader;
    qhandle_t waterBubbleShader;
    qhandle_t bloodTrailShader;
    qhandle_t shadowMarkShader;
    qhandle_t wakeMarkShader;
    qhandle_t bloodMarkShader;
    qhandle_t bulletMarkShader;
    qhandle_t burnMarkShader;
    qhandle_t holeMarkShader;
    qhandle_t energyMarkShader;
    qhandle_t quadShader;
    qhandle_t redQuadShader;
    qhandle_t quadWeaponShader;
    qhandle_t invisShader;
    qhandle_t regenShader;
    qhandle_t battleSuitShader;
    qhandle_t battleWeaponShader;
    qhandle_t hastePuffShader;
    qhandle_t bulletFlashModel;
    qhandle_t ringFlashModel;
    qhandle_t dishFlashModel;
    qhandle_t lightningExplosionModel;
    qhandle_t railExplosionShader;
    qhandle_t plasmaExplosionShader;
    qhandle_t bulletExplosionShader;
    qhandle_t rocketExplosionShader;
    qhandle_t grenadeExplosionShader;
    qhandle_t bfgExplosionShader;
    qhandle_t bloodExplosionShader;
    qhandle_t teleportEffectModel;
    qhandle_t teleportEffectShader;
    qhandle_t medalImpressive;
    qhandle_t medalExcellent;
    qhandle_t medalGauntlet;
    qhandle_t statusShader;
    qhandle_t evilFaceShader;
    qhandle_t redFlagShader;
    qhandle_t blueFlagShader;
    qhandle_t lcdImpressive;
    qhandle_t lcdExcellent;
    qhandle_t lcdGauntlet;
    qhandle_t podiumModel;
    qhandle_t medalAccuracy;
    qhandle_t medalImpressive2;
    qhandle_t medalExcellent2;
    qhandle_t medalGauntlet2;
    qhandle_t medalFrags;
    qhandle_t medalVictory;
    sfxHandle_t quadSound;
    sfxHandle_t tracerSound;
    sfxHandle_t selectSound;
    sfxHandle_t useNothingSound;
    sfxHandle_t wearOffSound;
    sfxHandle_t footsteps[7][2];
    sfxHandle_t sfx_lghit1;
    sfxHandle_t sfx_lghit2;
    sfxHandle_t sfx_lghit3;
    sfxHandle_t sfx_ric1;
    sfxHandle_t sfx_ric2;
    sfxHandle_t sfx_ric3;
    sfxHandle_t sfx_rockexp;
    sfxHandle_t sfx_plasmaexp;
    sfxHandle_t gibSound;
    sfxHandle_t gibBounce1Sound;
    sfxHandle_t gibBounce2Sound;
    sfxHandle_t gibBounce3Sound;
    sfxHandle_t teleInSound;
    sfxHandle_t teleOutSound;
    sfxHandle_t noAmmoSound;
    sfxHandle_t respawnSound;
    sfxHandle_t talkSound;
    sfxHandle_t landSound;
    sfxHandle_t jumpPadSound;
    sfxHandle_t oneMinuteSound;
    sfxHandle_t fiveMinuteSound;
    sfxHandle_t suddenDeathSound;
    sfxHandle_t threeFragSound;
    sfxHandle_t twoFragSound;
    sfxHandle_t oneFragSound;
    sfxHandle_t hitSound;
    sfxHandle_t hitTeamSound;
    sfxHandle_t impressiveSound;
    sfxHandle_t excellentSound;
    sfxHandle_t deniedSound;
    sfxHandle_t humiliationSound;
    sfxHandle_t takenLeadSound;
    sfxHandle_t tiedLeadSound;
    sfxHandle_t lostLeadSound;
    sfxHandle_t watrInSound;
    sfxHandle_t watrOutSound;
    sfxHandle_t watrUnSound;
    sfxHandle_t flightSound;
    sfxHandle_t medkitSound;
    sfxHandle_t redLeadsSound;
    sfxHandle_t blueLeadsSound;
    sfxHandle_t teamsTiedSound;
    sfxHandle_t count3Sound;
    sfxHandle_t count2Sound;
    sfxHandle_t count1Sound;
    sfxHandle_t countFightSound;
    sfxHandle_t countPrepareSound;
    sfxHandle_t youWinSound;
    sfxHandle_t accuracySound;
    sfxHandle_t impressiveSound2;
    sfxHandle_t excellentSound2;
    sfxHandle_t gauntletSound;
    sfxHandle_t fragsSound;
    sfxHandle_t perfectSound;
} cgs_t;

// DC sound slots of clientInfo_t.sounds
enum {
    SND_DEATH1, SND_DEATH2, SND_DEATH3, SND_JUMP1, SND_PAIN25, SND_PAIN50, SND_PAIN75,
    SND_PAIN100, SND_FALLING1, SND_GASP, SND_DROWN, SND_FALL1, SND_TAUNT
};
