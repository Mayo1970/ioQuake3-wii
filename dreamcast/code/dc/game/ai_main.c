/* ai_main.c; older than 1.17: no interbreeding cvars, team report or bot_challenge, BLERR return codes, botlib called directly. */
#include "ai_local.h"

#define MAX_PATH 144
#define BLERR_AICLIENTNOTSETUP 19
#define BLERR_AICLIENTALREADYSHUTDOWN 23
#define CTF_TEAM_RED 1

bot_state_t *botstates[MAX_CLIENTS];
int numbots;
float regularupdate_time;
vmCvar_t bot_thinktime;
vmCvar_t bot_memorydump;
int local_time;
int botlib_residual;
int lastbotthink_time;

void BotAI_Print(int type, char *fmt, ...) {
    char str[128];
    va_list ap;

    va_start(ap, fmt);
    Q_vsnprintf(str, sizeof(str), fmt, ap);
    va_end(ap);

    switch (type) {
        case PRT_MESSAGE: {
            G_Printf("%s", str);
            break;
        }
        case PRT_WARNING: {
            G_DPrintf("Warning: %s", str);
            break;
        }
        case PRT_ERROR: {
            G_DPrintf("Error: %s", str);
            break;
        }
        case PRT_FATAL: {
            G_DPrintf("Fatal: %s", str);
            break;
        }
        case PRT_EXIT: {
            G_Error("Exit: %s", str);
            break;
        }
    }
}

void BotAI_Trace(bsp_trace_t *bsptrace, vec3_t start, vec3_t mins, vec3_t maxs, vec3_t end, int passent, int contentmask) {
    trace_t trace;

    trap_Trace(&trace, start, mins, maxs, end, passent, contentmask);
    bsptrace->allsolid = trace.allsolid;
    bsptrace->startsolid = trace.startsolid;
    bsptrace->fraction = trace.fraction;
    VectorCopy(trace.endpos, bsptrace->endpos);
    bsptrace->plane.dist = trace.plane.dist;
    VectorCopy(trace.plane.normal, bsptrace->plane.normal);
    bsptrace->plane.signbits = trace.plane.signbits;
    bsptrace->plane.type = trace.plane.type;
    bsptrace->surface.value = trace.surfaceFlags;
    bsptrace->ent = trace.entityNum;
    bsptrace->exp_dist = 0;
    bsptrace->sidenum = 0;
    bsptrace->contents = 0;
}

int BotAI_GetClientState(int clientNum, playerState_t *state) {
    gentity_t *ent;

    ent = &g_entities[clientNum];
    if (!ent->inuse) {
        return 0;
    }
    if (!ent->client) {
        return 0;
    }

    memcpy(state, &ent->client->ps, sizeof(playerState_t));
    return 1;
}

int BotAI_GetEntityState(int entityNum, entityState_t *state) {
    gentity_t *ent;

    ent = &g_entities[entityNum];
    memset(state, 0, sizeof(entityState_t));
    if (!ent->inuse) return 0;
    if (!ent->r.linked) return 0;
    if (ent->r.svFlags & SVF_NOCLIENT) return 0;
    memcpy(state, &ent->s, sizeof(entityState_t));
    return 1;
}

int BotAI_GetSnapshotEntity(int clientNum, int sequence, entityState_t *state) {
    int entNum;

    entNum = trap_BotGetSnapshotEntity(clientNum, sequence);
    if (entNum == -1) {
        memset(state, 0, sizeof(entityState_t));
        return -1;
    }

    BotAI_GetEntityState(entNum, state);

    return sequence + 1;
}

void BotAI_BotInitialChat(bot_state_t *bs, char *type, ...) {
    int i, mcontext;
    va_list ap;
    char *p;
    char *vars[MAX_MATCHVARIABLES];

    memset(vars, 0, sizeof(vars));
    va_start(ap, type);
    p = va_arg(ap, char *);
    for (i = 0; i < MAX_MATCHVARIABLES; i++) {
        if (!p) {
            break;
        }
        vars[i] = p;
        p = va_arg(ap, char *);
    }
    va_end(ap);

    mcontext = CONTEXT_NORMAL|CONTEXT_NEARBYITEM|CONTEXT_NAMES;
    if (BotCTFTeam(bs) == CTF_TEAM_RED) mcontext |= CONTEXT_CTFREDTEAM;
    else mcontext |= CONTEXT_CTFBLUETEAM;

    trap_BotInitialChat(bs->cs, type, mcontext, vars[0], vars[1], vars[2], vars[3], vars[4], vars[5], vars[6], vars[7]);
}

void BotInterbreedBots(void) {
    float ranks[MAX_CLIENTS];
    int parent1, parent2, child;
    int i;

    for (i = 0; i < MAX_CLIENTS; i++) {
        if (botstates[i] && botstates[i]->inuse) {
            ranks[i] = botstates[i]->num_kills * 2 - botstates[i]->num_deaths;
        }
        else {
            ranks[i] = -1;
        }
    }

    if (trap_GeneticParentsAndChildSelection(MAX_CLIENTS, ranks, &parent1, &parent2, &child)) {
        trap_BotInterbreedGoalFuzzyLogic(botstates[parent1]->gs, botstates[parent2]->gs, botstates[child]->gs);
        trap_BotMutateGoalFuzzyLogic(botstates[child]->gs, 1);
    }
    for (i = 0; i < MAX_CLIENTS; i++) {
        if (botstates[i] && botstates[i]->inuse) {
            botstates[i]->num_kills = 0;
            botstates[i]->num_deaths = 0;
        }
    }
}

void BotEntityInfo(int entnum, aas_entityinfo_t *info) {
    trap_AAS_EntityInfo(entnum, info);
}

int NumBots(void) {
    return numbots;
}

float AngleDifference(float ang1, float ang2) {
    float diff;

    diff = ang1 - ang2;
    if (ang1 > ang2) {
        if (diff > 180.0) diff -= 360.0;
    }
    else {
        if (diff < -180.0) diff += 360.0;
    }
    return diff;
}

float BotChangeViewAngle(float angle, float ideal_angle, float speed) {
    float move;

    angle = AngleMod(angle);
    ideal_angle = AngleMod(ideal_angle);
    if (angle == ideal_angle) return angle;
    move = ideal_angle - angle;
    if (ideal_angle > angle) {
        if (move > 180.0) move -= 360.0;
    }
    else {
        if (move < -180.0) move += 360.0;
    }
    if (move > 0) {
        if (move > speed) move = speed;
    }
    else {
        if (move < -speed) move = -speed;
    }
    return AngleMod(angle + move);
}

void BotChangeViewAngles(bot_state_t *bs, float thinktime) {
    float diff, factor, maxchange, anglespeed;
    int i;

    if (bs->ideal_viewangles[PITCH] > 180) bs->ideal_viewangles[PITCH] -= 360;
    if (bs->enemy >= 0) {
        factor = trap_Characteristic_BFloat(bs->character, CHARACTERISTIC_VIEW_FACTOR, 0.01, 1);
        maxchange = trap_Characteristic_BFloat(bs->character, CHARACTERISTIC_VIEW_MAXCHANGE, 1, 1800);
    }
    else {
        factor = 0.25;
        maxchange = 300;
    }
    maxchange *= thinktime;
    for (i = 0; i < 2; i++) {
        diff = abs((int)AngleDifference(bs->viewangles[i], bs->ideal_viewangles[i]));
        anglespeed = diff * factor;
        if (anglespeed > maxchange) anglespeed = maxchange;
        bs->viewangles[i] = BotChangeViewAngle(bs->viewangles[i], bs->ideal_viewangles[i], anglespeed);
    }
    if (bs->viewangles[PITCH] > 180) bs->viewangles[PITCH] -= 360;
    trap_EA_View(bs->client, bs->viewangles);
}

void BotInputToUserCommand(bot_input_t *bi, usercmd_t *ucmd, int delta_angles[3], int time) {
    vec3_t angles, forward, right;
    short temp;
    int j;

    memset(ucmd, 0, sizeof(usercmd_t));
    ucmd->serverTime = time;
    if (bi->actionflags & ACTION_DELAYEDJUMP) {
        bi->actionflags |= ACTION_JUMP;
        bi->actionflags &= ~ACTION_DELAYEDJUMP;
    }
    if (bi->actionflags & ACTION_RESPAWN) ucmd->buttons = BUTTON_ATTACK;
    if (bi->actionflags & ACTION_ATTACK) ucmd->buttons |= BUTTON_ATTACK;
    if (bi->actionflags & ACTION_TALK) ucmd->buttons |= BUTTON_TALK;
    if (bi->actionflags & ACTION_GESTURE) ucmd->buttons |= BUTTON_GESTURE;
    if (bi->actionflags & ACTION_USE) ucmd->buttons |= BUTTON_USE_HOLDABLE;
    if (bi->actionflags & ACTION_WALK) ucmd->buttons |= BUTTON_WALKING;
    ucmd->weapon = bi->weapon;
    ucmd->angles[PITCH] = ANGLE2SHORT(bi->viewangles[PITCH]);
    ucmd->angles[YAW] = ANGLE2SHORT(bi->viewangles[YAW]);
    ucmd->angles[ROLL] = ANGLE2SHORT(bi->viewangles[ROLL]);
    for (j = 0; j < 3; j++) {
        temp = ucmd->angles[j] - delta_angles[j];
        ucmd->angles[j] = temp;
    }
    if (bi->dir[2]) angles[PITCH] = bi->viewangles[PITCH];
    else angles[PITCH] = 0;
    angles[YAW] = bi->viewangles[YAW];
    angles[ROLL] = 0;
    AngleVectors(angles, forward, right, NULL);
    bi->speed = bi->speed * 127 / 400;
    ucmd->forwardmove = DotProduct(forward, bi->dir) * bi->speed;
    ucmd->rightmove = DotProduct(right, bi->dir) * bi->speed;
    ucmd->upmove = abs((int)forward[2]) * bi->dir[2] * bi->speed;
    if (bi->actionflags & ACTION_MOVEFORWARD) ucmd->forwardmove += 127;
    if (bi->actionflags & ACTION_MOVEBACK) ucmd->forwardmove -= 127;
    if (bi->actionflags & ACTION_MOVELEFT) ucmd->rightmove -= 127;
    if (bi->actionflags & ACTION_MOVERIGHT) ucmd->rightmove += 127;
    if (bi->actionflags & ACTION_JUMP) ucmd->upmove += 127;
    if (bi->actionflags & ACTION_CROUCH) ucmd->upmove -= 127;
}

void BotUpdateInput(bot_state_t *bs, int time) {
    bot_input_t bi;
    int j;

    for (j = 0; j < 3; j++) {
        bs->viewangles[j] = AngleMod(bs->viewangles[j] + SHORT2ANGLE(bs->cur_ps.delta_angles[j]));
    }
    BotChangeViewAngles(bs, (float) time / 1000);
    trap_EA_GetInput(bs->client, (float) time / 1000, &bi);
    if (bi.actionflags & ACTION_RESPAWN) {
        if (bs->lastucmd.buttons & BUTTON_ATTACK) bi.actionflags &= ~(ACTION_RESPAWN|ACTION_ATTACK);
    }
    BotInputToUserCommand(&bi, &bs->lastucmd, bs->cur_ps.delta_angles, time);
    bs->lastucmd.serverTime = time;
    for (j = 0; j < 3; j++) {
        bs->viewangles[j] = AngleMod(bs->viewangles[j] - SHORT2ANGLE(bs->cur_ps.delta_angles[j]));
    }
}

void BotAIRegularUpdate(void) {
    if (regularupdate_time < trap_AAS_Time()) {
        trap_BotUpdateEntityItems();
        regularupdate_time = trap_AAS_Time() + 1;
    }
}

int BotAI(int client, float thinktime) {
    bot_state_t *bs;
    char buf[1024], *args;
    int j;

    trap_EA_ResetInput(client);
    bs = botstates[client];
    if (!bs || !bs->inuse) {
        BotAI_Print(PRT_FATAL, "client %d hasn't been setup\n", client);
        return BLERR_AICLIENTNOTSETUP;
    }

    BotAI_GetClientState(client, &bs->cur_ps);

    while (trap_BotGetServerCommand(client, buf, sizeof(buf))) {
        args = strchr(buf, ' ');
        if (!args) continue;
        *args++ = '\0';

        Q_StripColors(args, strlen(args) + 1, args);

        if (!Q_stricmp(buf, "cp "))
            { }
        else if (!Q_stricmp(buf, "cs"))
            { }
        else if (!Q_stricmp(buf, "print")) {
            trap_BotQueueConsoleMessage(bs->cs, CMS_NORMAL, args);
        }
        else if (!Q_stricmp(buf, "chat")) {
            trap_BotQueueConsoleMessage(bs->cs, CMS_CHAT, args);
        }
        else if (!Q_stricmp(buf, "tchat")) {
            trap_BotQueueConsoleMessage(bs->cs, CMS_CHAT, args);
        }
        else if (!Q_stricmp(buf, "scores"))
            { }
    }
    for (j = 0; j < 3; j++) {
        bs->viewangles[j] = AngleMod(bs->viewangles[j] + SHORT2ANGLE(bs->cur_ps.delta_angles[j]));
    }
    bs->ltime += thinktime;
    bs->thinktime = thinktime;
    VectorCopy(bs->cur_ps.origin, bs->origin);
    VectorCopy(bs->cur_ps.origin, bs->eye);
    bs->eye[2] += bs->cur_ps.viewheight;
    bs->areanum = BotPointAreaNum(bs->origin);
    BotDeathmatchAI(bs, thinktime);
    trap_EA_SelectWeapon(bs->client, bs->weaponnum);
    for (j = 0; j < 3; j++) {
        bs->viewangles[j] = AngleMod(bs->viewangles[j] - SHORT2ANGLE(bs->cur_ps.delta_angles[j]));
    }
    return BLERR_NOERROR;
}

void BotScheduleBotThink(void) {
    int i, botnum;

    botnum = 0;

    for (i = 0; i < MAX_CLIENTS; i++) {
        if (!botstates[i] || !botstates[i]->inuse) {
            continue;
        }
        botstates[i]->botthink_residual = bot_thinktime.integer * botnum / numbots;
        botnum++;
    }
}

int BotAISetupClient(int client, bot_settings_t *settings) {
    char filename[MAX_PATH], name[MAX_PATH], gender[MAX_PATH];
    bot_state_t *bs;
    int errnum;

    if (!botstates[client]) botstates[client] = BotAllocState(sizeof(bot_state_t));
    bs = botstates[client];

    if (bs && bs->inuse) {
        BotAI_Print(PRT_FATAL, "client %d already setup\n", client);
        return 0;
    }

    if (!trap_AAS_Initialized()) {
        BotAI_Print(PRT_FATAL, "AAS not initialized\n");
        return 0;
    }

    bs->character = trap_BotLoadCharacter(settings->characterfile, settings->skill);
    if (!bs->character) {
        BotAI_Print(PRT_FATAL, "couldn't load skill %d from %s\n", settings->skill, settings->characterfile);
        return 0;
    }
    memcpy(&bs->settings, settings, sizeof(bot_settings_t));
    bs->gs = trap_BotAllocGoalState(client);
    trap_Characteristic_String(bs->character, CHARACTERISTIC_ITEMWEIGHTS, filename, MAX_PATH);
    errnum = trap_BotLoadItemWeights(bs->gs, filename);
    if (errnum != BLERR_NOERROR) {
        trap_BotFreeGoalState(bs->gs);
        return 0;
    }
    bs->ws = trap_BotAllocWeaponState();
    trap_Characteristic_String(bs->character, CHARACTERISTIC_WEAPONWEIGHTS, filename, MAX_PATH);
    errnum = trap_BotLoadWeaponWeights(bs->ws, filename);
    if (errnum != BLERR_NOERROR) {
        trap_BotFreeGoalState(bs->gs);
        trap_BotFreeWeaponState(bs->ws);
        return 0;
    }
    bs->cs = trap_BotAllocChatState();
    if (gametype >= GT_TEAM) {
        trap_Characteristic_String(bs->character, CHARACTERISTIC_CHAT_NAME, name, MAX_PATH);
        errnum = trap_BotLoadChatFile(bs->cs, "teamplay.c", "");
        if (errnum != BLERR_NOERROR) {
            trap_BotFreeChatState(bs->cs);
            trap_BotFreeGoalState(bs->gs);
            trap_BotFreeWeaponState(bs->ws);
            return 0;
        }
    }
    trap_Characteristic_String(bs->character, CHARACTERISTIC_GENDER, gender, MAX_PATH);
    if (*gender == 'f' || *gender == 'F') trap_BotSetChatGender(bs->cs, CHAT_GENDERFEMALE);
    else if (*gender == 'm' || *gender == 'M') trap_BotSetChatGender(bs->cs, CHAT_GENDERMALE);
    else trap_BotSetChatGender(bs->cs, CHAT_GENDERLESS);

    bs->inuse = 1;
    bs->client = client;
    bs->entitynum = client;
    bs->setupcount = 4;
    bs->entergame_time = trap_AAS_Time();
    bs->ms = trap_BotAllocMoveState();
    bs->walker = trap_Characteristic_BFloat(bs->character, CHARACTERISTIC_WALKER, 0, 1);
    numbots++;

    if (trap_Cvar_VariableIntegerValue("bot_testichat")) {
        trap_BotLibVarSet("bot_testichat", "1");
        BotChatTest(bs);
    }
    BotScheduleBotThink();
    return 1;
}

int BotAIShutdownClient(int client) {
    bot_state_t *bs;

    bs = botstates[client];
    if (!bs || !bs->inuse) {
        return BLERR_AICLIENTALREADYSHUTDOWN;
    }

    if (BotChat_ExitGame(bs)) {
        trap_BotEnterChat(bs->cs, bs->client, CHAT_ALL);
    }

    trap_BotFreeMoveState(bs->ms);
    trap_BotFreeGoalState(bs->gs);
    trap_BotFreeChatState(bs->cs);
    trap_BotFreeWeaponState(bs->ws);
    trap_BotFreeCharacter(bs->character);
    BotFreeWaypoints(bs->checkpoints);
    BotFreeWaypoints(bs->patrolpoints);
    memset(bs, 0, sizeof(bot_state_t));
    bs->inuse = 0;
    numbots--;
    return BLERR_NOERROR;
}

void BotResetState(bot_state_t *bs) {
    int client, entitynum, inuse;
    int movestate, goalstate, chatstate, weaponstate;
    bot_settings_t settings;
    int character;
    playerState_t ps;
    float entergame_time;

    memcpy(&settings, &bs->settings, sizeof(bot_settings_t));
    memcpy(&ps, &bs->cur_ps, sizeof(playerState_t));
    inuse = bs->inuse;
    client = bs->client;
    entitynum = bs->entitynum;
    character = bs->character;
    movestate = bs->ms;
    goalstate = bs->gs;
    chatstate = bs->cs;
    weaponstate = bs->ws;
    entergame_time = bs->entergame_time;
    BotFreeWaypoints(bs->checkpoints);
    BotFreeWaypoints(bs->patrolpoints);
    memset(bs, 0, sizeof(bot_state_t));
    bs->ms = movestate;
    bs->gs = goalstate;
    bs->cs = chatstate;
    bs->ws = weaponstate;
    memcpy(&bs->cur_ps, &ps, sizeof(playerState_t));
    memcpy(&bs->settings, &settings, sizeof(bot_settings_t));
    bs->inuse = inuse;
    bs->client = client;
    bs->entitynum = entitynum;
    bs->character = character;
    bs->entergame_time = entergame_time;
    if (bs->ms) trap_BotResetMoveState(bs->ms);
    if (bs->gs) trap_BotResetGoalState(bs->gs);
    if (bs->ws) trap_BotResetWeaponState(bs->ws);
    if (bs->gs) trap_BotResetAvoidGoals(bs->gs);
    if (bs->ms) trap_BotResetAvoidReach(bs->ms);
}

/* The disc AAS files hold the checksum of other BSPs. The Dreamcast never checked it, but the
   ioquake3 botlib does, so pass it the checksum of the AAS file. */
static void BotAcceptAas(const char *mapname) {
    struct {
        int ident;
        int version;
        byte checksum[4];
    } header;
    fileHandle_t f;
    int i, checksum;

    if (trap_FS_FOpenFile(va("maps/%s.aas", mapname), &f, FS_READ) < (int)sizeof(header)) {
        if (f) {
            trap_FS_FCloseFile(f);
        }
        return;
    }
    trap_FS_Read(&header, sizeof(header), f);
    trap_FS_FCloseFile(f);
    if (LittleLong(header.version) == 5) {
        for (i = 0; i < 4; i++) {
            header.checksum[i] ^= (byte)(i * 119);
        }
    }
    memcpy(&checksum, header.checksum, sizeof(checksum));
    trap_BotLibVarSet("sv_mapChecksum", va("%i", LittleLong(checksum)));
}

int BotAILoadMap(int restart) {
    int i;
    char mapname[MAX_QPATH];

    if (!restart) {
        trap_Cvar_VariableStringBuffer("mapname", mapname, sizeof(mapname));
        BotAcceptAas(mapname);
        trap_BotLibLoadMap(mapname);
    }

    for (i = 0; i < MAX_CLIENTS; i++) {
        if (botstates[i] && botstates[i]->inuse) {
            BotResetState(botstates[i]);
            botstates[i]->setupcount = 4;
        }
    }

    BotSetupDeathmatchAI();

    return BLERR_NOERROR;
}

static void BotUpdateCvars(void) {
    trap_Cvar_Update(&bot_thinktime);
    trap_Cvar_Update(&bot_memorydump);
    trap_Cvar_Update(&bot_nochat);
    trap_Cvar_Update(&bot_grapple);
    trap_Cvar_Update(&bot_fastchat);
    trap_Cvar_Update(&bot_testrchat);
    trap_Cvar_Update(&bot_rocketjump);
}

int BotAIStartFrame(int time) {
    int i;
    gentity_t *ent;
    bot_entitystate_t state;
    int elapsed_time, thinktime;

    G_CheckBotSpawn();
    BotUpdateCvars();

    if (bot_memorydump.integer) {
        trap_BotLibVarSet("memorydump", "1");
        trap_Cvar_Set("memorydump", "0");
    }
    if (bot_thinktime.integer != lastbotthink_time) {
        lastbotthink_time = bot_thinktime.integer;
        BotScheduleBotThink();
    }

    elapsed_time = time - local_time;
    local_time = time;

    botlib_residual += elapsed_time;

    if (elapsed_time > bot_thinktime.integer) thinktime = elapsed_time;
    else thinktime = bot_thinktime.integer;

    if (botlib_residual >= thinktime) {
        botlib_residual -= thinktime;

        trap_BotLibStartFrame((float) time / 1000);

        if (!trap_AAS_Initialized()) return BLERR_NOERROR;

        for (i = 0; i < MAX_GENTITIES; i++) {
            ent = &g_entities[i];
            if (!ent->inuse) continue;
            if (!ent->r.linked) continue;
            if (ent->r.svFlags & SVF_NOCLIENT) continue;
            memset(&state, 0, sizeof(bot_entitystate_t));
            VectorCopy(ent->r.currentOrigin, state.origin);
            VectorCopy(ent->r.currentAngles, state.angles);
            VectorCopy(ent->s.origin2, state.old_origin);
            VectorCopy(ent->r.mins, state.mins);
            VectorCopy(ent->r.maxs, state.maxs);
            state.type = ent->s.eType;
            state.flags = ent->s.eFlags;
            if (ent->r.bmodel) state.solid = SOLID_BSP;
            else state.solid = SOLID_BBOX;
            state.groundent = ent->s.groundEntityNum;
            state.modelindex = ent->s.modelindex;
            state.modelindex2 = ent->s.modelindex2;
            state.frame = ent->s.frame;
            state.event = ent->s.event;
            state.eventParm = ent->s.eventParm;
            state.powerups = ent->s.powerups;
            state.legsAnim = ent->s.legsAnim;
            state.torsoAnim = ent->s.torsoAnim;
            state.weapon = ent->s.weapon;
            trap_BotLibUpdateEntity(i, &state);
        }

        BotAIRegularUpdate();
    }

    for (i = 0; i < MAX_CLIENTS; i++) {
        if (!botstates[i] || !botstates[i]->inuse) {
            continue;
        }
        botstates[i]->botthink_residual += elapsed_time;
        if (botstates[i]->botthink_residual >= thinktime) {
            botstates[i]->botthink_residual -= thinktime;

            if (!trap_AAS_Initialized()) return BLERR_NOERROR;

            if (g_entities[i].client->pers.connected == CON_CONNECTED) {
                BotAI(i, (float) thinktime / 1000);
            }
        }
    }

    for (i = 0; i < MAX_CLIENTS; i++) {
        if (!botstates[i] || !botstates[i]->inuse) {
            continue;
        }
        if (g_entities[i].client->pers.connected == CON_CONNECTED) {
            BotUpdateInput(botstates[i], time);
            trap_BotUserCommand(botstates[i]->client, &botstates[i]->lastucmd);
        }
    }

    return BLERR_NOERROR;
}

int BotInitLibrary(void) {
    char buf[144];

    trap_Cvar_VariableStringBuffer("sv_maxclients", buf, sizeof(buf));
    if (!strlen(buf)) strcpy(buf, "8");
    trap_BotLibVarSet("maxclients", buf);
    Com_sprintf(buf, sizeof(buf), "%d", MAX_GENTITIES);
    trap_BotLibVarSet("maxentities", buf);
    trap_Cvar_VariableStringBuffer("sv_mapChecksum", buf, sizeof(buf));
    if (strlen(buf)) trap_BotLibVarSet("sv_mapChecksum", buf);
    trap_Cvar_VariableStringBuffer("max_aaslinks", buf, sizeof(buf));
    if (strlen(buf)) trap_BotLibVarSet("max_aaslinks", buf);
    trap_Cvar_VariableStringBuffer("max_levelitems", buf, sizeof(buf));
    if (strlen(buf)) trap_BotLibVarSet("max_levelitems", buf);
    trap_Cvar_VariableStringBuffer("autolaunchbspc", buf, sizeof(buf));
    if (strlen(buf)) trap_BotLibVarSet("autolaunchbspc", "1");
    trap_Cvar_VariableStringBuffer("g_gametype", buf, sizeof(buf));
    if (!strlen(buf)) strcpy(buf, "0");
    trap_BotLibVarSet("g_gametype", buf);
    trap_Cvar_VariableStringBuffer("bot_developer", buf, sizeof(buf));
    if (!strlen(buf)) strcpy(buf, "0");
    trap_BotLibVarSet("bot_developer", buf);
    trap_Cvar_VariableStringBuffer("bot_developer", buf, sizeof(buf));
    if (!strlen(buf)) strcpy(buf, "0");
    trap_BotLibVarSet("log", buf);
    trap_Cvar_VariableStringBuffer("bot_nochat", buf, sizeof(buf));
    if (strlen(buf)) trap_BotLibVarSet("nochat", buf);
    trap_Cvar_VariableStringBuffer("forceclustering", buf, sizeof(buf));
    if (strlen(buf)) trap_BotLibVarSet("forceclustering", buf);
    trap_Cvar_VariableStringBuffer("forcereachability", buf, sizeof(buf));
    if (strlen(buf)) trap_BotLibVarSet("forcereachability", buf);
    trap_Cvar_VariableStringBuffer("nooptimize", buf, sizeof(buf));
    if (strlen(buf)) trap_BotLibVarSet("nooptimize", buf);
    trap_Cvar_VariableStringBuffer("framereachability", buf, sizeof(buf));
    if (!strlen(buf)) strcpy(buf, "20");
    trap_BotLibVarSet("framereachability", buf);
    trap_Cvar_VariableStringBuffer("bot_reloadcharacters", buf, sizeof(buf));
    if (!strlen(buf)) strcpy(buf, "0");
    trap_BotLibVarSet("bot_reloadcharacters", buf);
    trap_Cvar_VariableStringBuffer("fs_basepath", buf, sizeof(buf));
    if (strlen(buf)) trap_BotLibVarSet("basedir", buf);
    trap_Cvar_VariableStringBuffer("fs_game", buf, sizeof(buf));
    if (strlen(buf)) trap_BotLibVarSet("gamedir", buf);
    trap_Cvar_VariableStringBuffer("fs_cdpath", buf, sizeof(buf));
    if (strlen(buf)) trap_BotLibVarSet("cddir", buf);
    return trap_BotLibSetup();
}

int BotAISetup(int restart) {
    int errnum;

    trap_Cvar_Register(&bot_thinktime, "bot_thinktime", "100", 0);
    trap_Cvar_Register(&bot_memorydump, "memorydump", "0", 0);

    if (restart) {
        return BLERR_NOERROR;
    }

    memset(botstates, 0, sizeof(botstates));

    errnum = BotInitLibrary();
    if (errnum != BLERR_NOERROR) return BLERR_NOERROR;
    local_time = 0;
    botlib_residual = 0;
    lastbotthink_time = 0;
    return BLERR_NOERROR;
}

int BotAIShutdown(int restart) {
    int i;

    if (restart) {
        for (i = 0; i < MAX_CLIENTS; i++) {
            if (botstates[i] && botstates[i]->inuse) {
                BotAIShutdownClient(botstates[i]->client);
            }
        }
        return BLERR_NOERROR;
    }
    trap_BotLibShutdown();
    return BLERR_NOERROR;
}
