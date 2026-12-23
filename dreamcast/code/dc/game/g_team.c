/* g_team.c; the DC build keeps float team-state times and has no obelisks or one-flag CTF. */
#include "g_local.h"

#define MAX_TEAM_SPAWN_POINTS 16
#define CTF_CAPTURE_BONUS 5
#define CTF_TEAM_BONUS 5
#define CTF_RECOVERY_BONUS 1
#define CTF_FLAG_BONUS 0
#define CTF_FRAG_CARRIER_BONUS 2
#define CTF_FRAG_CARRIER_ASSIST_BONUS 2
#define CTF_RETURN_FLAG_ASSIST_BONUS 1
#define CTF_CARRIER_DANGER_PROTECT_BONUS 2
#define CTF_CARRIER_PROTECT_BONUS 1
#define CTF_FLAG_DEFENSE_BONUS 1
#define CTF_TARGET_PROTECT_RADIUS 400
#define CTF_ATTACKER_PROTECT_RADIUS 400
#define CTF_CARRIER_DANGER_PROTECT_TIMEOUT 8
#define CTF_FRAG_CARRIER_ASSIST_TIMEOUT 10000
#define CTF_RETURN_FLAG_ASSIST_TIMEOUT 10000

typedef struct {
    float last_flag_capture;
    int last_capture_team;
} teamgame_t;

teamgame_t teamgame;



void Team_InitGame(void) {
    memset(&teamgame, 0, sizeof teamgame);
}

int OtherTeam(int team) {
    if (team == TEAM_RED)
        return TEAM_BLUE;
    else if (team == TEAM_BLUE)
        return TEAM_RED;
    return team;
}

const char *TeamName(int team) {
    if (team == TEAM_RED)
        return "RED";
    else if (team == TEAM_BLUE)
        return "BLUE";
    else if (team == TEAM_SPECTATOR)
        return "SPECTATOR";
    return "FREE";
}

const char *OtherTeamName(int team) {
    if (team == TEAM_RED)
        return "BLUE";
    else if (team == TEAM_BLUE)
        return "RED";
    else if (team == TEAM_SPECTATOR)
        return "SPECTATOR";
    return "FREE";
}

const char *TeamColorString(int team) {
    if (team == TEAM_RED)
        return S_COLOR_RED;
    else if (team == TEAM_BLUE)
        return S_COLOR_BLUE;
    else if (team == TEAM_SPECTATOR)
        return S_COLOR_YELLOW;
    return S_COLOR_WHITE;
}

void PrintMsg(gentity_t *ent, const char *fmt, ...) {
    char msg[256];
    va_list argptr;
    char *p;

    va_start(argptr, fmt);
    Q_vsnprintf(msg, sizeof(msg), fmt, argptr);
    va_end(argptr);

    while ((p = strchr(msg, '"')) != NULL)
        *p = '\'';

    trap_SendServerCommand(((ent == NULL) ? -1 : ent - g_entities), va("print \"%s\"", msg));
}

qboolean OnSameTeam(gentity_t *ent1, gentity_t *ent2) {
    if (!ent1->client || !ent2->client) {
        return qfalse;
    }

    if (g_gametype.integer < GT_TEAM) {
        return qfalse;
    }

    if (ent1->client->sess.sessionTeam == ent2->client->sess.sessionTeam) {
        return qtrue;
    }

    return qfalse;
}

void Team_FragBonuses(gentity_t *targ, gentity_t *inflictor, gentity_t *attacker) {
    int i;
    gentity_t *ent;
    int flag_pw, enemy_flag_pw;
    int otherteam;
    gentity_t *flag, *carrier = NULL;
    char *c;
    vec3_t v1, v2;
    int team;

    (void)inflictor;
    if (!targ->client || !attacker->client || targ == attacker)
        return;

    team = targ->client->sess.sessionTeam;
    otherteam = OtherTeam(targ->client->sess.sessionTeam);
    if (otherteam < 0)
        return;

    if (team == TEAM_RED) {
        flag_pw = PW_REDFLAG;
        enemy_flag_pw = PW_BLUEFLAG;
    } else {
        flag_pw = PW_BLUEFLAG;
        enemy_flag_pw = PW_REDFLAG;
    }

    if (targ->client->ps.powerups[enemy_flag_pw]) {
        attacker->client->pers.teamState.lastfraggedcarrier = level.time;
        AddScore(attacker, CTF_FRAG_CARRIER_BONUS);
        attacker->client->pers.teamState.fragcarrier++;
        PrintMsg(NULL, "%s" S_COLOR_WHITE " fragged %s's flag carrier!\n",
                 attacker->client->pers.netname, TeamName(team));

        for (i = 0; i < g_maxclients.integer; i++) {
            ent = g_entities + i;
            if (ent->inuse && ent->client->sess.sessionTeam == otherteam)
                ent->client->pers.teamState.lasthurtcarrier = 0;
        }
        return;
    }

    if (targ->client->pers.teamState.lasthurtcarrier &&
        level.time - targ->client->pers.teamState.lasthurtcarrier < CTF_CARRIER_DANGER_PROTECT_TIMEOUT &&
        !attacker->client->ps.powerups[flag_pw]) {
        AddScore(attacker, CTF_CARRIER_DANGER_PROTECT_BONUS);

        attacker->client->pers.teamState.carrierdefense++;
        team = attacker->client->sess.sessionTeam;
        PrintMsg(NULL, "%s" S_COLOR_WHITE " defends %s's flag carrier against an agressive enemy\n",
                 attacker->client->pers.netname, TeamName(team));
        return;
    }

    switch (attacker->client->sess.sessionTeam) {
    case TEAM_RED:
        c = "team_CTF_redflag";
        break;
    case TEAM_BLUE:
        c = "team_CTF_blueflag";
        break;
    default:
        return;
    }

    flag = NULL;
    while ((flag = G_Find(flag, FOFS(classname), c)) != NULL) {
        if (!(flag->flags & FL_DROPPED_ITEM))
            break;
    }

    if (!flag)
        return;

    for (i = 0; i < g_maxclients.integer; i++) {
        carrier = g_entities + i;
        if (carrier->inuse && carrier->client->ps.powerups[flag_pw])
            break;
        carrier = NULL;
    }

    VectorSubtract(targ->s.origin, flag->s.origin, v1);
    VectorSubtract(attacker->s.origin, flag->s.origin, v2);

    if ((VectorLength(v1) < CTF_TARGET_PROTECT_RADIUS ||
         VectorLength(v2) < CTF_TARGET_PROTECT_RADIUS ||
         CanDamage(flag, targ->s.origin) || CanDamage(flag, attacker->s.origin)) &&
        attacker->client->sess.sessionTeam != targ->client->sess.sessionTeam) {
        AddScore(attacker, CTF_FLAG_DEFENSE_BONUS);
        attacker->client->pers.teamState.basedefense++;
        if (!flag->r.contents) {
            PrintMsg(NULL, "%s" S_COLOR_WHITE " defends the %s base.\n",
                     attacker->client->pers.netname,
                     TeamName(attacker->client->sess.sessionTeam));
        } else {
            PrintMsg(NULL, "%s" S_COLOR_WHITE " defends the %s flag.\n",
                     attacker->client->pers.netname,
                     TeamName(attacker->client->sess.sessionTeam));
        }
        return;
    }

    if (carrier && carrier != attacker) {
        VectorSubtract(targ->s.origin, carrier->s.origin, v1);
        VectorSubtract(attacker->s.origin, carrier->s.origin, v1);

        if (VectorLength(v1) < CTF_ATTACKER_PROTECT_RADIUS ||
            VectorLength(v2) < CTF_ATTACKER_PROTECT_RADIUS ||
            CanDamage(carrier, targ->s.origin) || CanDamage(carrier, attacker->s.origin)) {
            AddScore(attacker, CTF_CARRIER_PROTECT_BONUS);
            attacker->client->pers.teamState.carrierdefense++;
            PrintMsg(NULL, "%s" S_COLOR_WHITE " defends the %s's flag carrier.\n",
                     attacker->client->pers.netname,
                     TeamName(attacker->client->sess.sessionTeam));
            return;
        }
    }
}

void Team_CheckHurtCarrier(gentity_t *targ, gentity_t *attacker) {
    int flag_pw;

    if (!targ->client || !attacker->client)
        return;

    if (targ->client->sess.sessionTeam == TEAM_RED)
        flag_pw = PW_BLUEFLAG;
    else
        flag_pw = PW_REDFLAG;

    if (targ->client->ps.powerups[flag_pw] &&
        targ->client->sess.sessionTeam != attacker->client->sess.sessionTeam)
        attacker->client->pers.teamState.lasthurtcarrier = level.time;
}

gentity_t *Team_ResetFlag(int team) {
    char *c;
    gentity_t *ent, *rent = NULL;

    switch (team) {
    case TEAM_RED:
        c = "team_CTF_redflag";
        break;
    case TEAM_BLUE:
        c = "team_CTF_blueflag";
        break;
    default:
        return NULL;
    }

    ent = NULL;
    while ((ent = G_Find(ent, FOFS(classname), c)) != NULL) {
        if (ent->flags & FL_DROPPED_ITEM)
            G_FreeEntity(ent);
        else {
            rent = ent;
            RespawnItem(ent);
        }
    }

    return rent;
}

void Team_ResetFlags(void) {
    Team_ResetFlag(TEAM_RED);
    Team_ResetFlag(TEAM_BLUE);
}

void Team_ReturnFlagSound(gentity_t *ent, int team) {
    gentity_t *te;

    if (ent == NULL) {
        G_DPrintf("Warning:  NULL passed to Team_ReturnFlagSound\n");
        return;
    }

    te = G_TempEntity(ent->s.pos.trBase, EV_GLOBAL_SOUND);
    if (team == TEAM_RED)
        te->s.eventParm = G_SoundIndex("sound/teamplay/flagret_red.adp");
    else
        te->s.eventParm = G_SoundIndex("sound/teamplay/flagret_blu.adp");
    te->r.svFlags |= SVF_BROADCAST;
}

void Team_ReturnFlag(int team) {
    Team_ReturnFlagSound(Team_ResetFlag(team), team);
    PrintMsg(NULL, "The %s flag has returned!\n", TeamName(team));
}

void Team_FreeEntity(gentity_t *ent) {
    if (ent->item->giTag == PW_REDFLAG)
        Team_ReturnFlag(TEAM_RED);
    else if (ent->item->giTag == PW_BLUEFLAG)
        Team_ReturnFlag(TEAM_BLUE);
}

void Team_DroppedFlagThink(gentity_t *ent) {
    if (ent->item->giTag == PW_REDFLAG)
        Team_ReturnFlagSound(Team_ResetFlag(TEAM_RED), TEAM_RED);
    else if (ent->item->giTag == PW_BLUEFLAG)
        Team_ReturnFlagSound(Team_ResetFlag(TEAM_BLUE), TEAM_BLUE);
}

int Team_TouchOurFlag(gentity_t *ent, gentity_t *other, int team) {
    int i;
    gentity_t *player;
    gclient_t *cl = other->client;
    int our_flag, enemy_flag;
    gentity_t *te;

    if (cl->sess.sessionTeam == TEAM_RED) {
        our_flag = PW_REDFLAG;
        enemy_flag = PW_BLUEFLAG;
    } else {
        our_flag = PW_BLUEFLAG;
        enemy_flag = PW_REDFLAG;
    }

    if (ent->flags & FL_DROPPED_ITEM) {
        PrintMsg(NULL, "%s" S_COLOR_WHITE " returned the %s flag!\n",
                 cl->pers.netname, TeamName(team));
        AddScore(other, CTF_RECOVERY_BONUS);
        other->client->pers.teamState.flagrecovery++;
        other->client->pers.teamState.lastreturnedflag = level.time;
        Team_ReturnFlagSound(Team_ResetFlag(team), team);
        return 0;
    }

    if (!cl->ps.powerups[enemy_flag])
        return 0;

    PrintMsg(NULL, "%s" S_COLOR_WHITE " captured the %s flag!\n", cl->pers.netname, TeamName(OtherTeam(team)));

    cl->ps.powerups[enemy_flag] = 0;

    teamgame.last_flag_capture = level.time;
    teamgame.last_capture_team = team;

    level.teamScores[other->client->sess.sessionTeam]++;

    other->client->pers.teamState.captures++;

    AddScore(other, CTF_CAPTURE_BONUS);

    te = G_TempEntity(ent->s.pos.trBase, EV_GLOBAL_SOUND);
    te->s.eventParm = G_SoundIndex(our_flag == PW_REDFLAG ? "sound/teamplay/flagcap_red.adp"
                                                          : "sound/teamplay/flagcap_blu.adp");
    te->r.svFlags |= SVF_BROADCAST;

    for (i = 0; i < g_maxclients.integer; i++) {
        player = &g_entities[i];
        if (!player->inuse)
            continue;

        if (player->client->sess.sessionTeam != cl->sess.sessionTeam) {
            player->client->pers.teamState.lasthurtcarrier = -5;
        } else if (player->client->sess.sessionTeam == cl->sess.sessionTeam) {
            if (player != other)
                AddScore(player, CTF_TEAM_BONUS);

            if (player->client->pers.teamState.lastreturnedflag +
                CTF_RETURN_FLAG_ASSIST_TIMEOUT > level.time) {
                PrintMsg(NULL,
                         "%s" S_COLOR_WHITE " gets an assist for returning the %s flag!\n",
                         player->client->pers.netname,
                         TeamName(team));
                AddScore(player, CTF_RETURN_FLAG_ASSIST_BONUS);
                other->client->pers.teamState.assists++;
            }
            if (player->client->pers.teamState.lastfraggedcarrier +
                CTF_FRAG_CARRIER_ASSIST_TIMEOUT > level.time) {
                PrintMsg(NULL,
                         "%s" S_COLOR_WHITE " gets an assist for fragging the %s flag carrier!\n",
                         player->client->pers.netname,
                         TeamName(OtherTeam(team)));
                AddScore(player, CTF_FRAG_CARRIER_ASSIST_BONUS);
                other->client->pers.teamState.assists++;
            }
        }
    }
    Team_ResetFlags();

    CalculateRanks();

    return 0;
}

int Team_TouchEnemyFlag(gentity_t *ent, gentity_t *other, int team) {
    gclient_t *cl = other->client;

    (void)ent;
    PrintMsg(NULL, "%s" S_COLOR_WHITE " got the %s flag!\n",
             other->client->pers.netname, TeamName(team));
    AddScore(other, CTF_FLAG_BONUS);

    if (team == TEAM_RED)
        cl->ps.powerups[PW_REDFLAG] = INT_MAX;
    else
        cl->ps.powerups[PW_BLUEFLAG] = INT_MAX;

    cl->pers.teamState.flagsince = level.time;

    return -1;
}

int Pickup_Team(gentity_t *ent, gentity_t *other) {
    int team;
    gclient_t *cl = other->client;

    if (strcmp(ent->classname, "team_CTF_redflag") == 0)
        team = TEAM_RED;
    else if (strcmp(ent->classname, "team_CTF_blueflag") == 0)
        team = TEAM_BLUE;
    else {
        PrintMsg(other, "Don't know what team the flag is on.\n");
        return 0;
    }

    return ((team == cl->sess.sessionTeam) ?
            Team_TouchOurFlag : Team_TouchEnemyFlag)
           (ent, other, team);
}

gentity_t *Team_GetLocation(gentity_t *ent) {
    gentity_t *eloc, *best;
    float bestlen, len;
    vec3_t origin;

    best = NULL;
    bestlen = 3 * 8192.0 * 8192.0;

    VectorCopy(ent->r.currentOrigin, origin);

    for (eloc = level.locationHead; eloc; eloc = eloc->nextTrain) {
        len = (origin[0] - eloc->r.currentOrigin[0]) * (origin[0] - eloc->r.currentOrigin[0])
            + (origin[1] - eloc->r.currentOrigin[1]) * (origin[1] - eloc->r.currentOrigin[1])
            + (origin[2] - eloc->r.currentOrigin[2]) * (origin[2] - eloc->r.currentOrigin[2]);

        if (len > bestlen) {
            continue;
        }

        if (!trap_InPVS(origin, eloc->r.currentOrigin)) {
            continue;
        }

        bestlen = len;
        best = eloc;
    }

    return best;
}

qboolean Team_GetLocationMsg(gentity_t *ent, char *loc, int loclen) {
    gentity_t *best;

    best = Team_GetLocation(ent);

    if (!best)
        return qfalse;

    if (best->count) {
        if (best->count < 0)
            best->count = 0;
        if (best->count > 7)
            best->count = 7;
        Com_sprintf(loc, loclen, "%c%c%s" S_COLOR_WHITE, Q_COLOR_ESCAPE, best->count + '0', best->message);
    } else
        Com_sprintf(loc, loclen, "%s", best->message);

    return qtrue;
}

gentity_t *SelectRandomTeamSpawnPoint(int teamstate, team_t team) {
    gentity_t *spot;
    int count;
    int selection;
    gentity_t *spots[MAX_TEAM_SPAWN_POINTS];
    char *classname;

    if (teamstate == TEAM_BEGIN) {
        if (team == TEAM_RED)
            classname = "team_CTF_redplayer";
        else if (team == TEAM_BLUE)
            classname = "team_CTF_blueplayer";
        else
            return NULL;
    } else {
        if (team == TEAM_RED)
            classname = "team_CTF_redspawn";
        else if (team == TEAM_BLUE)
            classname = "team_CTF_bluespawn";
        else
            return NULL;
    }
    count = 0;

    spot = NULL;

    while ((spot = G_Find(spot, FOFS(classname), classname)) != NULL) {
        if (SpotWouldTelefrag(spot)) {
            continue;
        }
        spots[count] = spot;
        if (++count == MAX_TEAM_SPAWN_POINTS)
            break;
    }

    if (!count) {
        return G_Find(NULL, FOFS(classname), classname);
    }

    selection = rand() % count;
    return spots[selection];
}

gentity_t *SelectCTFSpawnPoint(team_t team, int teamstate, vec3_t origin, vec3_t angles) {
    gentity_t *spot;

    spot = SelectRandomTeamSpawnPoint(teamstate, team);

    if (!spot) {
        return SelectSpawnPoint(vec3_origin, origin, angles);
    }

    VectorCopy(spot->s.origin, origin);
    origin[2] += 9;
    VectorCopy(spot->s.angles, angles);

    return spot;
}

void TeamplayInfoMessage(gentity_t *ent) {
    char entry[1024];
    char string[1400];
    int stringlength;
    int i, j;
    gentity_t *player;
    int cnt;
    int h, a;

    string[0] = 0;
    stringlength = 0;

    for (i = 0, cnt = 0; i < level.numConnectedClients && cnt < TEAM_MAXOVERLAY; i++) {
        player = g_entities + level.sortedClients[i];
        if (player->inuse && player->client->sess.sessionTeam ==
            ent->client->sess.sessionTeam) {

            h = player->client->ps.stats[STAT_HEALTH];
            a = player->client->ps.stats[STAT_ARMOR];
            if (h < 0) h = 0;
            if (a < 0) a = 0;

            Com_sprintf(entry, sizeof(entry),
                        " %i %i %i %i %i %i",
                        level.sortedClients[i],
                        player->client->pers.teamState.location, h, a,
                        player->client->ps.weapon, player->s.powerups);
            j = strlen(entry);
            if ((unsigned int)(stringlength + j) > sizeof(string))
                break;
            strcpy(string + stringlength, entry);
            stringlength += j;
            cnt++;
        }
    }

    trap_SendServerCommand(ent - g_entities, va("tinfo %i%s", cnt, string));
}

void CheckTeamStatus(void) {
    int i;
    gentity_t *loc, *ent;

    if (level.time - level.lastTeamLocationTime > TEAM_LOCATION_UPDATE_TIME) {

        level.lastTeamLocationTime = level.time;

        for (i = 0; i < g_maxclients.integer; i++) {
            ent = g_entities + i;
            if (ent->inuse &&
                (ent->client->sess.sessionTeam == TEAM_RED ||
                 ent->client->sess.sessionTeam == TEAM_BLUE)) {
                loc = Team_GetLocation(ent);
                if (loc)
                    ent->client->pers.teamState.location = loc->health;
                else
                    ent->client->pers.teamState.location = 0;
            }
        }

        for (i = 0; i < g_maxclients.integer; i++) {
            ent = g_entities + i;
            if (ent->inuse &&
                (ent->client->sess.sessionTeam == TEAM_RED ||
                 ent->client->sess.sessionTeam == TEAM_BLUE)) {
                TeamplayInfoMessage(ent);
            }
        }
    }
}

void SP_team_CTF_redplayer(gentity_t *ent) {
    (void)ent;
}

void SP_team_CTF_blueplayer(gentity_t *ent) {
    (void)ent;
}

void SP_team_CTF_redspawn(gentity_t *ent) {
    (void)ent;
}

void SP_team_CTF_bluespawn(gentity_t *ent) {
    (void)ent;
}
