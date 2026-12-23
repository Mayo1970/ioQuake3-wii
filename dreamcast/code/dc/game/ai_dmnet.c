/* ai_dmnet.c; an older version than 1.17: no suicidal fight, no CTF checks in BotNearbyGoal and LTG_RUSHBASE, and Battle_Retreat stays when it has no goal. */
#include "ai_local.h"

#define BFL_IDEALVIEWSET 32
#define CTF_TEAM_BLUE 2
#define CTF_TEAM_RED 1
#define LTG_CAMP 7
#define LTG_CAMPORDER 8
#define LTG_DEFENDKEYAREA 3
#define LTG_GETFLAG 4
#define LTG_GETITEM 10
#define LTG_KILL 11
#define LTG_PATROL 9
#define LTG_RETURNFLAG 6
#define LTG_RUSHBASE 5
#define LTG_TEAMACCOMPANY 2
#define LTG_TEAMHELP 1
#define MAX_NETNAME 36
#define PATROL_BACK 4
#define MAX_NODESWITCHES 50
#define GFL_AIR 16

int numnodeswitches;
char nodeswitch[MAX_NODESWITCHES+1][144];

void BotResetNodeSwitches(void) {
	numnodeswitches = 0;
}

void BotDumpNodeSwitches(bot_state_t *bs) {
	int i;
	char netname[MAX_NETNAME];

	ClientName(bs->client, netname, sizeof(netname));
	BotAI_Print(PRT_MESSAGE, "%s at %1.1f switched more than %d AI nodes\n", netname, trap_AAS_Time(), MAX_NODESWITCHES);
	for (i = 0; i < numnodeswitches; i++) {
		BotAI_Print(PRT_MESSAGE, nodeswitch[i]);
	}
	BotAI_Print(PRT_FATAL, "");
}

void BotRecordNodeSwitch(bot_state_t *bs, char *node, char *str) {
	char netname[MAX_NETNAME];

	ClientName(bs->client, netname, sizeof(netname));
	Com_sprintf(nodeswitch[numnodeswitches], 144, "%s at %2.1f entered %s: %s\n", netname, trap_AAS_Time(), node, str);
	numnodeswitches++;
}

int BotGetAirGoal(bot_state_t *bs, bot_goal_t *goal) {
	bsp_trace_t bsptrace;
	vec3_t end, mins = {-15, -15, -2}, maxs = {15, 15, 2};
	int areanum;

	VectorCopy(bs->origin, end);
	end[2] += 1000;
	BotAI_Trace(&bsptrace, bs->origin, mins, maxs, end, bs->entitynum, CONTENTS_SOLID|CONTENTS_PLAYERCLIP);

	VectorCopy(bsptrace.endpos, end);
	BotAI_Trace(&bsptrace, end, mins, maxs, bs->origin, bs->entitynum, CONTENTS_WATER|CONTENTS_SLIME|CONTENTS_LAVA);

	if (bsptrace.fraction > 0) {
		areanum = BotPointAreaNum(bsptrace.endpos);
		if (areanum) {
			VectorCopy(bsptrace.endpos, goal->origin);
			goal->origin[2] -= 2;
			goal->areanum = areanum;
			goal->mins[0] = -15;
			goal->mins[1] = -15;
			goal->mins[2] = -1;
			goal->maxs[0] = 15;
			goal->maxs[1] = 15;
			goal->maxs[2] = 1;
			goal->flags = GFL_AIR;
			goal->number = 0;
			goal->iteminfo = 0;
			goal->entitynum = 0;
			return 1;
		}
	}
	return 0;
}

int BotGoForAir(bot_state_t *bs, int tfl, bot_goal_t *ltg, float range) {
	bot_goal_t goal;

	if (bs->lastair_time < trap_AAS_Time() - 6) {

		if (BotGetAirGoal(bs, &goal)) {
			trap_BotPushGoal(bs->gs, &goal);
			return 1;
		}
		else {

			while(trap_BotChooseNBGItem(bs->gs, bs->origin, bs->inventory, tfl, ltg, range)) {
				trap_BotGetTopGoal(bs->gs, &goal);

				if (!(trap_AAS_PointContents(goal.origin) & (CONTENTS_WATER|CONTENTS_SLIME|CONTENTS_LAVA))) {
					return 1;
				}
				trap_BotPopGoal(bs->gs);
			}
			trap_BotResetAvoidGoals(bs->gs);
		}
	}
	return 0;
}

int BotNearbyGoal(bot_state_t *bs, int tfl, bot_goal_t *ltg, float range) {
	int ret;

	if (BotGoForAir(bs, tfl, ltg, range)) return 1;

	ret = trap_BotChooseNBGItem(bs->gs, bs->origin, bs->inventory, tfl, ltg, range);

	return ret;
}

int BotReachedGoal(bot_state_t *bs, bot_goal_t *goal) {
	if (goal->flags & GFL_ITEM) {

		if (trap_BotTouchingGoal(bs->origin, goal)) return 1;

		if (trap_BotItemGoalInVisButNotVisible(bs->entitynum, bs->eye, bs->viewangles, goal)) return 1;

		if (bs->areanum == goal->areanum) {
			if (bs->origin[0] > goal->origin[0] + goal->mins[0] && bs->origin[0] < goal->origin[0] + goal->maxs[0]) {
				if (bs->origin[1] > goal->origin[1] + goal->mins[1] && bs->origin[1] < goal->origin[1] + goal->maxs[1]) {
					if (!trap_AAS_Swimming(bs->origin)) {
						return 1;
					}
				}
			}
		}
	}
	else if (goal->flags & GFL_AIR) {

		if (trap_BotTouchingGoal(bs->origin, goal)) return 1;

		if (bs->lastair_time > trap_AAS_Time() - 1) return 1;
	}
	else {

		if (trap_BotTouchingGoal(bs->origin, goal)) return 1;
	}
	return 0;
}

int BotGetItemLongTermGoal(bot_state_t *bs, int tfl, bot_goal_t *goal) {

	if (!trap_BotGetTopGoal(bs->gs, goal)) {

		bs->ltg_time = 0;
	}

	else if (BotReachedGoal(bs, goal)) {
		BotChooseWeapon(bs);
		bs->ltg_time = 0;
	}

	if (bs->ltg_time < trap_AAS_Time()) {

		trap_BotPopGoal(bs->gs);

		if (trap_BotChooseLTGItem(bs->gs, bs->origin, bs->inventory, tfl)) {

			bs->ltg_time = trap_AAS_Time() + 20;
		}
		else {

			trap_BotResetAvoidGoals(bs->gs);
			trap_BotResetAvoidReach(bs->ms);
		}

		return trap_BotGetTopGoal(bs->gs, goal);
	}
	return 1;
}

int BotGetLongTermGoal(bot_state_t *bs, int tfl, int retreat, bot_goal_t *goal) {
	vec3_t target, dir;
	char netname[MAX_NETNAME];
	char buf[MAX_MESSAGE_SIZE];
	int areanum;
	float croucher;
	aas_entityinfo_t entinfo;
	bot_waypoint_t *wp;

	if (bs->ltgtype == LTG_TEAMHELP && !retreat) {

		if (bs->teammessage_time && bs->teammessage_time < trap_AAS_Time()) {
			BotAI_BotInitialChat(bs, "help_start", EasyClientName(bs->teammate, netname, sizeof(netname)), NULL);
			trap_BotEnterChat(bs->cs, bs->client, CHAT_TEAM);
			bs->teammessage_time = 0;
		}

		if (bs->teamgoal_time < trap_AAS_Time())
			bs->ltgtype = 0;

		if (bs->teammatevisible_time < trap_AAS_Time() - 10) bs->ltgtype = 0;

		BotEntityInfo(bs->teammate, &entinfo);

		if (BotEntityVisible(bs->entitynum, bs->eye, bs->viewangles, 360, bs->teammate)) {

			VectorSubtract(entinfo.origin, bs->origin, dir);
			if (VectorLength(dir) < 100) {
				trap_BotResetAvoidReach(bs->ms);
				return 0;
			}
		}
		else {

			bs->teammatevisible_time = trap_AAS_Time();
		}

		if (entinfo.valid) {
			areanum = BotPointAreaNum(entinfo.origin);
			if (areanum && trap_AAS_AreaReachability(areanum)) {

				bs->teamgoal.entitynum = bs->teammate;
				bs->teamgoal.areanum = areanum;
				VectorCopy(entinfo.origin, bs->teamgoal.origin);
				VectorSet(bs->teamgoal.mins, -8, -8, -8);
				VectorSet(bs->teamgoal.maxs, 8, 8, 8);
			}
		}
		memcpy(goal, &bs->teamgoal, sizeof(bot_goal_t));
		return 1;
	}

	if (bs->ltgtype == LTG_TEAMACCOMPANY && !retreat) {

		if (bs->teammessage_time && bs->teammessage_time < trap_AAS_Time()) {
			BotAI_BotInitialChat(bs, "accompany_start", EasyClientName(bs->teammate, netname, sizeof(netname)), NULL);
			trap_BotEnterChat(bs->cs, bs->client, CHAT_TEAM);
			bs->teammessage_time = 0;
		}

		if (bs->teamgoal_time < trap_AAS_Time()) {
			BotAI_BotInitialChat(bs, "accompany_stop", EasyClientName(bs->teammate, netname, sizeof(netname)), NULL);
			trap_BotEnterChat(bs->cs, bs->client, CHAT_TEAM);
			bs->ltgtype = 0;
		}

		BotEntityInfo(bs->teammate, &entinfo);

		if (BotEntityVisible(bs->entitynum, bs->eye, bs->viewangles, 360, bs->teammate)) {

			bs->teammatevisible_time = trap_AAS_Time();
			VectorSubtract(entinfo.origin, bs->origin, dir);
			if (VectorLength(dir) < bs->formation_dist) {

				if (bs->attackcrouch_time < trap_AAS_Time() - 5) {
					croucher = trap_Characteristic_BFloat(bs->character, CHARACTERISTIC_CROUCHER, 0, 1);
					if (random() < bs->thinktime * croucher) {
						bs->attackcrouch_time = trap_AAS_Time() + 5 + croucher * 15;
					}
				}

				if (trap_AAS_Swimming(bs->origin)) bs->attackcrouch_time = trap_AAS_Time() - 1;

				if (bs->arrive_time < trap_AAS_Time() - 2) {

					if (!bs->arrive_time) {
						trap_EA_Gesture(bs->client);
						BotAI_BotInitialChat(bs, "accompany_arrive", EasyClientName(bs->teammate, netname, sizeof(netname)), NULL);
						trap_BotEnterChat(bs->cs, bs->client, CHAT_TEAM);
						bs->arrive_time = trap_AAS_Time();
					}

					else if (bs->attackcrouch_time > trap_AAS_Time()) {
						trap_EA_Crouch(bs->client);
					}

					else if (random() < bs->thinktime * 0.3) {

						trap_EA_Gesture(bs->client);
					}
				}

				if (bs->arrive_time > trap_AAS_Time() - 2) {
					VectorSubtract(entinfo.origin, bs->origin, dir);
					vectoangles(dir, bs->ideal_viewangles);
					bs->ideal_viewangles[2] *= 0.5;
				}

				else if (random() < bs->thinktime * 0.8) {
					BotRoamGoal(bs, target);
					VectorSubtract(target, bs->origin, dir);
					vectoangles(dir, bs->ideal_viewangles);
					bs->ideal_viewangles[2] *= 0.5;
				}

				if (BotGoForAir(bs, bs->tfl, &bs->teamgoal, 400)) {
					trap_BotResetLastAvoidReach(bs->ms);

					bs->nbg_time = trap_AAS_Time() + 8;
					AIEnter_Seek_NBG(bs);
					return 0;
				}

				trap_BotResetAvoidReach(bs->ms);
				return 0;
			}
		}

		if (entinfo.valid) {
			areanum = BotPointAreaNum(entinfo.origin);
			if (areanum && trap_AAS_AreaReachability(areanum)) {

				bs->teamgoal.entitynum = bs->teammate;
				bs->teamgoal.areanum = areanum;
				VectorCopy(entinfo.origin, bs->teamgoal.origin);
				VectorSet(bs->teamgoal.mins, -8, -8, -8);
				VectorSet(bs->teamgoal.maxs, 8, 8, 8);
			}
		}

		memcpy(goal, &bs->teamgoal, sizeof(bot_goal_t));

		if (bs->teammatevisible_time < trap_AAS_Time() - 60) {
			BotAI_BotInitialChat(bs, "accompany_cannotfind", EasyClientName(bs->teammate, netname, sizeof(netname)), NULL);
			trap_BotEnterChat(bs->cs, bs->client, CHAT_TEAM);
			bs->ltgtype = 0;
		}
		return 1;
	}

	if (bs->ltgtype == LTG_DEFENDKEYAREA) {
		if (trap_AAS_AreaTravelTimeToGoalArea(bs->areanum, bs->origin,
				bs->teamgoal.areanum, TFL_DEFAULT) > bs->defendaway_range) {
			bs->defendaway_time = 0;
		}
	}

	if (bs->ltgtype == LTG_DEFENDKEYAREA && !retreat &&
				bs->defendaway_time < trap_AAS_Time()) {

		if (bs->teammessage_time && bs->teammessage_time < trap_AAS_Time()) {
			trap_BotGoalName(bs->teamgoal.number, buf, sizeof(buf));
			BotAI_BotInitialChat(bs, "defend_start", buf, NULL);
			trap_BotEnterChat(bs->cs, bs->client, CHAT_TEAM);
			bs->teammessage_time = 0;
		}

		memcpy(goal, &bs->teamgoal, sizeof(bot_goal_t));

		if (bs->teamgoal_time < trap_AAS_Time()) {
			trap_BotGoalName(bs->teamgoal.number, buf, sizeof(buf));
			BotAI_BotInitialChat(bs, "defend_stop", buf, NULL);
			trap_BotEnterChat(bs->cs, bs->client, CHAT_TEAM);
			bs->ltgtype = 0;
		}

		VectorSubtract(goal->origin, bs->origin, dir);
		if (VectorLength(dir) < 70) {
			trap_BotResetAvoidReach(bs->ms);
			bs->defendaway_time = trap_AAS_Time() + 2 + 5 * random();
			bs->defendaway_range = 300;
		}
		return 1;
	}

	if (bs->ltgtype == LTG_KILL && !retreat) {

		if (bs->teammessage_time && bs->teammessage_time < trap_AAS_Time()) {
			EasyClientName(bs->teamgoal.entitynum, buf, sizeof(buf));
			BotAI_BotInitialChat(bs, "kill_start", buf, NULL);
			trap_BotEnterChat(bs->cs, bs->client, CHAT_TEAM);
			bs->teammessage_time = 0;
		}

		if (bs->lastkilledplayer == bs->teamgoal.entitynum) {
			EasyClientName(bs->teamgoal.entitynum, buf, sizeof(buf));
			BotAI_BotInitialChat(bs, "kill_done", buf, NULL);
			trap_BotEnterChat(bs->cs, bs->client, CHAT_TEAM);
			bs->lastkilledplayer = -1;
			bs->ltgtype = 0;
		}

		if (bs->teamgoal_time < trap_AAS_Time()) {
			bs->ltgtype = 0;
		}

		return BotGetItemLongTermGoal(bs, tfl, goal);
	}

	if (bs->ltgtype == LTG_GETITEM && !retreat) {

		if (bs->teammessage_time && bs->teammessage_time < trap_AAS_Time()) {
			trap_BotGoalName(bs->teamgoal.number, buf, sizeof(buf));
			BotAI_BotInitialChat(bs, "getitem_start", buf, NULL);
			trap_BotEnterChat(bs->cs, bs->client, CHAT_TEAM);
			bs->teammessage_time = 0;
		}

		memcpy(goal, &bs->teamgoal, sizeof(bot_goal_t));

		if (bs->teamgoal_time < trap_AAS_Time()) {
			bs->ltgtype = 0;
		}

		if (trap_BotItemGoalInVisButNotVisible(bs->entitynum, bs->eye, bs->viewangles, goal)) {
			trap_BotGoalName(bs->teamgoal.number, buf, sizeof(buf));
			BotAI_BotInitialChat(bs, "getitem_notthere", buf, NULL);
			trap_BotEnterChat(bs->cs, bs->client, CHAT_TEAM);
			bs->ltgtype = 0;
		}
		else if (BotReachedGoal(bs, goal)) {
			trap_BotGoalName(bs->teamgoal.number, buf, sizeof(buf));
			BotAI_BotInitialChat(bs, "getitem_gotit", buf, NULL);
			trap_BotEnterChat(bs->cs, bs->client, CHAT_TEAM);
			bs->ltgtype = 0;
		}
		return 1;
	}

	if ((bs->ltgtype == LTG_CAMP || bs->ltgtype == LTG_CAMPORDER) && !retreat) {

		if (bs->teammessage_time && bs->teammessage_time < trap_AAS_Time()) {
			if (bs->ltgtype == LTG_CAMPORDER) {
				BotAI_BotInitialChat(bs, "camp_start", EasyClientName(bs->teammate, netname, sizeof(netname)), NULL);
				trap_BotEnterChat(bs->cs, bs->client, CHAT_TEAM);
			}
			bs->teammessage_time = 0;
		}

		memcpy(goal, &bs->teamgoal, sizeof(bot_goal_t));

		if (bs->teamgoal_time < trap_AAS_Time()) {
			if (bs->ltgtype == LTG_CAMPORDER) {
				BotAI_BotInitialChat(bs, "camp_stop", NULL);
				trap_BotEnterChat(bs->cs, bs->client, CHAT_TEAM);
			}
			bs->ltgtype = 0;
		}

		VectorSubtract(goal->origin, bs->origin, dir);
		if (VectorLength(dir) < 60)
		{

			if (!bs->arrive_time) {
				if (bs->ltgtype == LTG_CAMPORDER) {
					BotAI_BotInitialChat(bs, "camp_arrive", EasyClientName(bs->teammate, netname, sizeof(netname)), NULL);
					trap_BotEnterChat(bs->cs, bs->client, CHAT_TEAM);
				}
				bs->arrive_time = trap_AAS_Time();
			}

			if (random() < bs->thinktime * 0.8) {
				BotRoamGoal(bs, target);
				VectorSubtract(target, bs->origin, dir);
				vectoangles(dir, bs->ideal_viewangles);
				bs->ideal_viewangles[2] *= 0.5;
			}

			if (bs->attackcrouch_time < trap_AAS_Time() - 5) {
				croucher = trap_Characteristic_BFloat(bs->character, CHARACTERISTIC_CROUCHER, 0, 1);
				if (random() < bs->thinktime * croucher) {
					bs->attackcrouch_time = trap_AAS_Time() + 5 + croucher * 15;
				}
			}

			if (bs->attackcrouch_time > trap_AAS_Time()) {
				trap_EA_Crouch(bs->client);
			}

			if (trap_AAS_Swimming(bs->origin)) bs->attackcrouch_time = trap_AAS_Time() - 1;

			if (trap_PointContents(bs->eye,bs->entitynum) & (CONTENTS_WATER|CONTENTS_SLIME|CONTENTS_LAVA)) {
				if (bs->ltgtype == LTG_CAMPORDER) {
					BotAI_BotInitialChat(bs, "camp_stop", NULL);
					trap_BotEnterChat(bs->cs, bs->client, CHAT_TEAM);
				}
				bs->ltgtype = 0;
			}

			if (bs->camp_range > 0) {

			}

			trap_BotResetAvoidReach(bs->ms);
			return 0;
		}
		return 1;
	}

	if (bs->ltgtype == LTG_PATROL && !retreat) {

		if (bs->teammessage_time && bs->teammessage_time < trap_AAS_Time()) {
			strcpy(buf, "");
			for (wp = bs->patrolpoints; wp; wp = wp->next) {
				strcat(buf, wp->name);
				if (wp->next) strcat(buf, " to ");
			}
			BotAI_BotInitialChat(bs, "patrol_start", buf, NULL);
			trap_BotEnterChat(bs->cs, bs->client, CHAT_TEAM);
			bs->teammessage_time = 0;
		}

		if (!bs->curpatrolpoint) {
			bs->ltgtype = 0;
			return 0;
		}

		if (trap_BotTouchingGoal(bs->origin, &bs->curpatrolpoint->goal)) {
			if (bs->patrolflags & PATROL_BACK) {
				if (bs->curpatrolpoint->prev) {
					bs->curpatrolpoint = bs->curpatrolpoint->prev;
				}
				else {
					bs->curpatrolpoint = bs->curpatrolpoint->next;
					bs->patrolflags &= ~PATROL_BACK;
				}
			}
			else {
				if (bs->curpatrolpoint->next) {
					bs->curpatrolpoint = bs->curpatrolpoint->next;
				}
				else {
					bs->curpatrolpoint = bs->curpatrolpoint->prev;
					bs->patrolflags |= PATROL_BACK;
				}
			}
		}

		if (bs->teamgoal_time < trap_AAS_Time()) {
			BotAI_BotInitialChat(bs, "patrol_stop", NULL);
			trap_BotEnterChat(bs->cs, bs->client, CHAT_TEAM);
			bs->ltgtype = 0;
		}
		if (!bs->curpatrolpoint) {
			bs->ltgtype = 0;
			return 0;
		}
		memcpy(goal, &bs->curpatrolpoint->goal, sizeof(bot_goal_t));
		return 1;
	}

	if (bs->ltgtype == LTG_GETFLAG) {

		if (bs->teammessage_time && bs->teammessage_time < trap_AAS_Time()) {
			BotAI_BotInitialChat(bs, "captureflag_start", NULL);
			trap_BotEnterChat(bs->cs, bs->client, CHAT_TEAM);
			bs->teammessage_time = 0;
		}

		switch(BotCTFTeam(bs)) {
			case CTF_TEAM_RED: *goal = ctf_blueflag; break;
			case CTF_TEAM_BLUE: *goal = ctf_redflag; break;
			default: bs->ltgtype = 0; return 0;
		}

		if (trap_BotTouchingGoal(bs->origin, goal)) bs->ltgtype = 0;

		if (bs->teamgoal_time < trap_AAS_Time()) {
			bs->ltgtype = 0;
		}
		return 1;
	}

	if (bs->ltgtype == LTG_RUSHBASE && bs->rushbaseaway_time < trap_AAS_Time()) {
		switch(BotCTFTeam(bs)) {
			case CTF_TEAM_RED: *goal = ctf_redflag; break;
			case CTF_TEAM_BLUE: *goal = ctf_blueflag; break;
			default: bs->ltgtype = 0; return 0;
		}

		if (bs->teamgoal_time < trap_AAS_Time()) bs->ltgtype = 0;

		if (trap_BotTouchingGoal(bs->origin, goal)) {

			if (BotCTFCarryingFlag(bs)) {
				trap_BotResetAvoidReach(bs->ms);
				bs->rushbaseaway_time = trap_AAS_Time() + 5 + 10 * random();

			}
			else {
				bs->ltgtype = 0;
			}
		}
		return 1;
	}

	if (bs->ltgtype == LTG_RETURNFLAG) {

		if (bs->teammessage_time && bs->teammessage_time < trap_AAS_Time()) {
			EasyClientName(bs->teamgoal.entitynum, buf, sizeof(buf));
			BotAI_BotInitialChat(bs, "returnflag_start", buf, NULL);
			trap_BotEnterChat(bs->cs, bs->client, CHAT_TEAM);
			bs->teammessage_time = 0;
		}

		if (bs->teamgoal_time < trap_AAS_Time()) {
			bs->ltgtype = 0;
		}

		return BotGetItemLongTermGoal(bs, tfl, goal);
	}

	return BotGetItemLongTermGoal(bs, tfl, goal);
}

int BotLongTermGoal(bot_state_t *bs, int tfl, int retreat, bot_goal_t *goal) {
	aas_entityinfo_t entinfo;
	char teammate[MAX_MESSAGE_SIZE];
	float dist;
	int areanum;
	vec3_t dir;

	if (bs->lead_time > 0 && !retreat) {
		if (bs->lead_time < trap_AAS_Time()) {

			bs->lead_time = 0;
			return BotGetLongTermGoal(bs, tfl, retreat, goal);
		}

		if (bs->leadmessage_time < 0 && -bs->leadmessage_time < trap_AAS_Time()) {
			BotAI_BotInitialChat(bs, "followme", EasyClientName(bs->lead_teammate, teammate, sizeof(teammate)), NULL);
			trap_BotEnterChat(bs->cs, bs->client, CHAT_TEAM);
			bs->leadmessage_time = trap_AAS_Time();
		}

		BotEntityInfo(bs->lead_teammate, &entinfo);

		if (entinfo.valid) {
			areanum = BotPointAreaNum(entinfo.origin);
			if (areanum && trap_AAS_AreaReachability(areanum)) {

				bs->lead_teamgoal.entitynum = bs->lead_teammate;
				bs->lead_teamgoal.areanum = areanum;
				VectorCopy(entinfo.origin, bs->lead_teamgoal.origin);
				VectorSet(bs->lead_teamgoal.mins, -8, -8, -8);
				VectorSet(bs->lead_teamgoal.maxs, 8, 8, 8);
			}
		}

		if (BotEntityVisible(bs->entitynum, bs->eye, bs->viewangles, 360, bs->lead_teammate)) {
			bs->leadvisible_time = trap_AAS_Time();
		}

		if (bs->leadvisible_time < trap_AAS_Time() - 1) {
			bs->leadbackup_time = trap_AAS_Time() + 2;
		}

		VectorSubtract(bs->origin, bs->lead_teamgoal.origin, dir);
		dist = VectorLength(dir);

		if (bs->leadbackup_time > trap_AAS_Time()) {
			if (bs->leadmessage_time < trap_AAS_Time() - 20) {
				BotAI_BotInitialChat(bs, "followme", EasyClientName(bs->lead_teammate, teammate, sizeof(teammate)), NULL);
				trap_BotEnterChat(bs->cs, bs->client, CHAT_TEAM);
				bs->leadmessage_time = trap_AAS_Time();
			}

			if (dist < 100) {
				bs->leadbackup_time = 0;
			}

			memcpy(goal, &bs->lead_teamgoal, sizeof(bot_goal_t));
			return 1;
		}
		else {

			if (dist > 500) {
				if (bs->leadmessage_time < trap_AAS_Time() - 20) {
					BotAI_BotInitialChat(bs, "followme", EasyClientName(bs->lead_teammate, teammate, sizeof(teammate)), NULL);
					trap_BotEnterChat(bs->cs, bs->client, CHAT_TEAM);
					bs->leadmessage_time = trap_AAS_Time();
				}

				VectorSubtract(entinfo.origin, bs->origin, dir);
				vectoangles(dir, bs->ideal_viewangles);
				bs->ideal_viewangles[2] *= 0.5;

				return 0;
			}
		}
	}
	return BotGetLongTermGoal(bs, tfl, retreat, goal);
}

void AIEnter_Intermission(bot_state_t *bs) {
	BotRecordNodeSwitch(bs, "intermission", "");

	BotResetState(bs);

	if (BotChat_EndLevel(bs)) {
		trap_BotEnterChat(bs->cs, bs->client, bs->chatto);
	}
	bs->ainode = AINode_Intermission;
}

int AINode_Intermission(bot_state_t *bs) {

	if (!BotIntermission(bs)) {
		if (BotChat_StartLevel(bs)) {
			bs->stand_time = trap_AAS_Time() + BotChatTime(bs);
		}
		else {
			bs->stand_time = trap_AAS_Time() + 2;
		}
		AIEnter_Stand(bs);
	}
	return 1;
}

void AIEnter_Observer(bot_state_t *bs) {
	BotRecordNodeSwitch(bs, "observer", "");

	BotResetState(bs);
	bs->ainode = AINode_Observer;
}

int AINode_Observer(bot_state_t *bs) {

	if (!BotIsObserver(bs)) {
		AIEnter_Stand(bs);
	}
	return 1;
}

void AIEnter_Stand(bot_state_t *bs) {
	BotRecordNodeSwitch(bs, "stand", "");
	bs->standfindenemy_time = trap_AAS_Time() + 1;
	bs->ainode = AINode_Stand;
}

int AINode_Stand(bot_state_t *bs) {

	if (bs->lastframe_health > bs->inventory[INVENTORY_HEALTH]) {
		if (BotChat_HitTalking(bs)) {
			bs->standfindenemy_time = trap_AAS_Time() + BotChatTime(bs) + 0.1;
			bs->stand_time = trap_AAS_Time() + BotChatTime(bs) + 0.1;
		}
	}
	if (bs->standfindenemy_time < trap_AAS_Time()) {
		if (BotFindEnemy(bs, -1)) {
			AIEnter_Battle_Fight(bs);
			return 0;
		}
		bs->standfindenemy_time = trap_AAS_Time() + 1;
	}
	trap_EA_Talk(bs->client);
	if (bs->stand_time < trap_AAS_Time()) {
		trap_BotEnterChat(bs->cs, bs->client, bs->chatto);
		AIEnter_Seek_LTG(bs);
		return 0;
	}

	return 1;
}

void AIEnter_Respawn(bot_state_t *bs) {
	BotRecordNodeSwitch(bs, "respawn", "");

	trap_BotResetMoveState(bs->ms);
	trap_BotResetGoalState(bs->gs);
	trap_BotResetAvoidGoals(bs->gs);
	trap_BotResetAvoidReach(bs->ms);

	if (BotChat_Death(bs)) {
		bs->respawn_time = trap_AAS_Time() + BotChatTime(bs);
		bs->respawnchat_time = trap_AAS_Time();
	}
	else {
		bs->respawn_time = trap_AAS_Time() + 1 + random();
		bs->respawnchat_time = 0;
	}

	bs->respawn_wait = 0;
	bs->ainode = AINode_Respawn;
}

int AINode_Respawn(bot_state_t *bs) {
	if (bs->respawn_wait) {
		if (!BotIsDead(bs)) {
			AIEnter_Seek_LTG(bs);
		}
		else {
			trap_EA_Respawn(bs->client);
		}
	}
	else if (bs->respawn_time < trap_AAS_Time()) {

		bs->respawn_wait = 1;

		trap_EA_Respawn(bs->client);

		if (bs->respawnchat_time) {
			trap_BotEnterChat(bs->cs, bs->client, bs->chatto);
			bs->enemy = -1;
		}
	}
	if (bs->respawnchat_time && bs->respawnchat_time < trap_AAS_Time() - 0.5) {
		trap_EA_Talk(bs->client);
	}

	return 1;
}

void AIEnter_Seek_ActivateEntity(bot_state_t *bs) {
	BotRecordNodeSwitch(bs, "activate entity", "");
	bs->ainode = AINode_Seek_ActivateEntity;
}

int AINode_Seek_ActivateEntity(bot_state_t *bs) {
	bot_goal_t *goal;
	vec3_t target, dir;
	bot_moveresult_t moveresult;

	if (BotIsObserver(bs)) {
		AIEnter_Observer(bs);
		return 0;
	}

	if (BotIntermission(bs)) {
		AIEnter_Intermission(bs);
		return 0;
	}

	if (BotIsDead(bs)) {
		AIEnter_Respawn(bs);
		return 0;
	}

	bs->tfl = TFL_DEFAULT;
	if (bot_grapple.integer) bs->tfl |= TFL_GRAPPLEHOOK;

	if (BotInLavaOrSlime(bs)) bs->tfl |= TFL_LAVA|TFL_SLIME;

	BotMapScripts(bs);

	bs->enemy = -1;

	goal = &bs->activategoal;

	if (!goal) bs->activate_time = 0;

	else if (trap_BotTouchingGoal(bs->origin, goal)) {
		BotChooseWeapon(bs);
		bs->activate_time = 0;
	}

	if (bs->activate_time < trap_AAS_Time()) {
		AIEnter_Seek_NBG(bs);
		return 0;
	}

	BotSetupForMovement(bs);

	trap_BotMoveToGoal(&moveresult, bs->ms, goal, bs->tfl);

	if (moveresult.failure) {

		trap_BotResetAvoidReach(bs->ms);
		bs->nbg_time = 0;
	}

	BotAIBlocked(bs, &moveresult, 1);

	if (moveresult.flags & (MOVERESULT_MOVEMENTVIEWSET|MOVERESULT_MOVEMENTVIEW|MOVERESULT_SWIMVIEW)) {
		VectorCopy(moveresult.ideal_viewangles, bs->ideal_viewangles);
	}

	else if (moveresult.flags & MOVERESULT_WAITING) {
		if (random() < bs->thinktime * 0.8) {
			BotRoamGoal(bs, target);
			VectorSubtract(target, bs->origin, dir);
			vectoangles(dir, bs->ideal_viewangles);
			bs->ideal_viewangles[2] *= 0.5;
		}
	}
	else if (!(bs->flags & BFL_IDEALVIEWSET)) {
		if (trap_BotMovementViewTarget(bs->ms, goal, bs->tfl, 300, target)) {
			VectorSubtract(target, bs->origin, dir);
			vectoangles(dir, bs->ideal_viewangles);
		}
		else {

		}
		bs->ideal_viewangles[2] *= 0.5;
	}

	if (moveresult.flags & MOVERESULT_MOVEMENTWEAPON) bs->weaponnum = moveresult.weapon;

	if (BotFindEnemy(bs, -1)) {
		if (BotWantsToRetreat(bs)) {

			AIEnter_Battle_NBG(bs);
		}
		else {
			trap_BotResetLastAvoidReach(bs->ms);

			trap_BotEmptyGoalStack(bs->gs);

			AIEnter_Battle_Fight(bs);
		}
	}
	return 1;
}

void AIEnter_Seek_NBG(bot_state_t *bs) {
	bot_goal_t goal;
	char buf[144];

	if (trap_BotGetTopGoal(bs->gs, &goal)) {
		trap_BotGoalName(goal.number, buf, 144);
		BotRecordNodeSwitch(bs, "seek NBG", buf);
	}
	else {
		BotRecordNodeSwitch(bs, "seek NBG", "no goal");
	}
	bs->ainode = AINode_Seek_NBG;
}

int AINode_Seek_NBG(bot_state_t *bs) {
	bot_goal_t goal;
	vec3_t target, dir;
	bot_moveresult_t moveresult;

	if (BotIsObserver(bs)) {
		AIEnter_Observer(bs);
		return 0;
	}

	if (BotIntermission(bs)) {
		AIEnter_Intermission(bs);
		return 0;
	}

	if (BotIsDead(bs)) {
		AIEnter_Respawn(bs);
		return 0;
	}

	bs->tfl = TFL_DEFAULT;
	if (bot_grapple.integer) bs->tfl |= TFL_GRAPPLEHOOK;

	if (BotInLavaOrSlime(bs)) bs->tfl |= TFL_LAVA|TFL_SLIME;

	if (BotCanAndWantsToRocketJump(bs)) {
		bs->tfl |= TFL_ROCKETJUMP;
	}

	BotMapScripts(bs);

	bs->enemy = -1;

	if (!trap_BotGetTopGoal(bs->gs, &goal)) bs->nbg_time = 0;

	else if (BotReachedGoal(bs, &goal)) {
		BotChooseWeapon(bs);
		bs->nbg_time = 0;
	}

	if (bs->nbg_time < trap_AAS_Time()) {

		trap_BotPopGoal(bs->gs);

		bs->check_time = trap_AAS_Time() + 0.05;

		AIEnter_Seek_LTG(bs);
		return 0;
	}

	BotSetupForMovement(bs);

	trap_BotMoveToGoal(&moveresult, bs->ms, &goal, bs->tfl);

	if (moveresult.failure) {

		trap_BotResetAvoidReach(bs->ms);
		bs->nbg_time = 0;
	}

	BotAIBlocked(bs, &moveresult, 1);

	if (moveresult.flags & (MOVERESULT_MOVEMENTVIEWSET|MOVERESULT_MOVEMENTVIEW|MOVERESULT_SWIMVIEW)) {
		VectorCopy(moveresult.ideal_viewangles, bs->ideal_viewangles);
	}

	else if (moveresult.flags & MOVERESULT_WAITING) {
		if (random() < bs->thinktime * 0.8) {
			BotRoamGoal(bs, target);
			VectorSubtract(target, bs->origin, dir);
			vectoangles(dir, bs->ideal_viewangles);
			bs->ideal_viewangles[2] *= 0.5;
		}
	}
	else if (!(bs->flags & BFL_IDEALVIEWSET)) {
		if (!trap_BotGetSecondGoal(bs->gs, &goal)) trap_BotGetTopGoal(bs->gs, &goal);
		if (trap_BotMovementViewTarget(bs->ms, &goal, bs->tfl, 300, target)) {
			VectorSubtract(target, bs->origin, dir);
			vectoangles(dir, bs->ideal_viewangles);
		}

		else vectoangles(moveresult.movedir, bs->ideal_viewangles);
		bs->ideal_viewangles[2] *= 0.5;
	}

	if (moveresult.flags & MOVERESULT_MOVEMENTWEAPON) bs->weaponnum = moveresult.weapon;

	if (BotFindEnemy(bs, -1)) {
		if (BotWantsToRetreat(bs)) {

			AIEnter_Battle_NBG(bs);
		}
		else {
			trap_BotResetLastAvoidReach(bs->ms);

			trap_BotEmptyGoalStack(bs->gs);

			AIEnter_Battle_Fight(bs);
		}
	}
	return 1;
}

void AIEnter_Seek_LTG(bot_state_t *bs) {
	bot_goal_t goal;
	char buf[144];

	if (trap_BotGetTopGoal(bs->gs, &goal)) {
		trap_BotGoalName(goal.number, buf, 144);
		BotRecordNodeSwitch(bs, "seek LTG", buf);
	}
	else {
		BotRecordNodeSwitch(bs, "seek LTG", "no goal");
	}
	bs->ainode = AINode_Seek_LTG;
}

int AINode_Seek_LTG(bot_state_t *bs)
{
	bot_goal_t goal;
	vec3_t target, dir;
	bot_moveresult_t moveresult;
	int range;

	if (BotIsObserver(bs)) {
		AIEnter_Observer(bs);
		return 0;
	}

	if (BotIntermission(bs)) {
		AIEnter_Intermission(bs);
		return 0;
	}

	if (BotIsDead(bs)) {
		AIEnter_Respawn(bs);
		return 0;
	}

	if (BotChat_Random(bs)) {
		bs->stand_time = trap_AAS_Time() + BotChatTime(bs);
		AIEnter_Stand(bs);
		return 0;
	}

	bs->tfl = TFL_DEFAULT;
	if (bot_grapple.integer) bs->tfl |= TFL_GRAPPLEHOOK;

	if (BotInLavaOrSlime(bs)) bs->tfl |= TFL_LAVA|TFL_SLIME;

	if (BotCanAndWantsToRocketJump(bs)) {
		bs->tfl |= TFL_ROCKETJUMP;
	}

	BotMapScripts(bs);

	bs->enemy = -1;

	if (bs->killedenemy_time > trap_AAS_Time() - 2) {
		if (random() < bs->thinktime * 1) {
			trap_EA_Gesture(bs->client);
		}
	}

	if (BotFindEnemy(bs, -1)) {
		if (BotWantsToRetreat(bs)) {

			AIEnter_Battle_Retreat(bs);
			return 0;
		}
		else {
			trap_BotResetLastAvoidReach(bs->ms);

			trap_BotEmptyGoalStack(bs->gs);

			AIEnter_Battle_Fight(bs);
			return 0;
		}
	}
	if (gametype == GT_CTF) {

		BotCTFSeekGoals(bs);
	}

	if (!BotLongTermGoal(bs, bs->tfl, 0, &goal)) {
		return 1;
	}

	if (bs->check_time < trap_AAS_Time()) {
		bs->check_time = trap_AAS_Time() + 0.5;

		BotWantsToCamp(bs);

		if (bs->ltgtype == LTG_DEFENDKEYAREA) range = 400;
		else range = 150;

		if (BotCTFCarryingFlag(bs)) range = 50;

		if (BotNearbyGoal(bs, bs->tfl, &goal, range)) {
			trap_BotResetLastAvoidReach(bs->ms);

			bs->nbg_time = trap_AAS_Time() + 4 + range * 0.01;
			AIEnter_Seek_NBG(bs);
			return 0;
		}
	}

	BotSetupForMovement(bs);

	trap_BotMoveToGoal(&moveresult, bs->ms, &goal, bs->tfl);

	if (moveresult.failure) {

		trap_BotResetAvoidReach(bs->ms);

		bs->ltg_time = 0;
	}

	BotAIBlocked(bs, &moveresult, 1);

	if (moveresult.flags & (MOVERESULT_MOVEMENTVIEWSET|MOVERESULT_MOVEMENTVIEW|MOVERESULT_SWIMVIEW)) {
		VectorCopy(moveresult.ideal_viewangles, bs->ideal_viewangles);
	}

	else if (moveresult.flags & MOVERESULT_WAITING) {
		if (random() < bs->thinktime * 0.8) {
			BotRoamGoal(bs, target);
			VectorSubtract(target, bs->origin, dir);
			vectoangles(dir, bs->ideal_viewangles);
			bs->ideal_viewangles[2] *= 0.5;
		}
	}
	else if (!(bs->flags & BFL_IDEALVIEWSET)) {
		if (trap_BotMovementViewTarget(bs->ms, &goal, bs->tfl, 300, target)) {
			VectorSubtract(target, bs->origin, dir);
			vectoangles(dir, bs->ideal_viewangles);
		}

		else if (VectorLength(moveresult.movedir)) {
			vectoangles(moveresult.movedir, bs->ideal_viewangles);
		}
		else if (random() < bs->thinktime * 0.8) {
			BotRoamGoal(bs, target);
			VectorSubtract(target, bs->origin, dir);
			vectoangles(dir, bs->ideal_viewangles);
			bs->ideal_viewangles[2] *= 0.5;
		}
		bs->ideal_viewangles[2] *= 0.5;
	}

	if (moveresult.flags & MOVERESULT_MOVEMENTWEAPON) bs->weaponnum = moveresult.weapon;

	return 1;
}

void AIEnter_Battle_Fight(bot_state_t *bs) {
	BotRecordNodeSwitch(bs, "battle fight", "");
	trap_BotResetLastAvoidReach(bs->ms);
	bs->ainode = AINode_Battle_Fight;
}

int AINode_Battle_Fight(bot_state_t *bs) {
	int areanum;
	aas_entityinfo_t entinfo;
	bot_moveresult_t moveresult;

	if (BotIsObserver(bs)) {
		AIEnter_Observer(bs);
		return 0;
	}

	if (BotIntermission(bs)) {
		AIEnter_Intermission(bs);
		return 0;
	}

	if (BotIsDead(bs)) {
		AIEnter_Respawn(bs);
		return 0;
	}

	if (bs->enemy < 0) {
		AIEnter_Seek_LTG(bs);
		return 0;
	}

	BotEntityInfo(bs->enemy, &entinfo);

	if (bs->enemydeath_time) {
		if (bs->enemydeath_time < trap_AAS_Time() - 1.5) {
			bs->enemydeath_time = 0;
			if (bs->enemysuicide) {
				BotChat_EnemySuicide(bs);
			}
			if (bs->lastkilledplayer == bs->enemy && BotChat_Kill(bs)) {
				bs->stand_time = trap_AAS_Time() + BotChatTime(bs);
				AIEnter_Stand(bs);
			}
			else {
				bs->ltg_time = 0;
				AIEnter_Seek_LTG(bs);
			}
			return 0;
		}
	}
	else {
		if (EntityIsDead(&entinfo)) {
			bs->enemydeath_time = trap_AAS_Time();
		}
	}

	if (EntityIsInvisible(&entinfo) && !EntityIsShooting(&entinfo)) {
		if (random() < 0.2) {
			AIEnter_Seek_LTG(bs);
			return 0;
		}
	}

	areanum = BotPointAreaNum(entinfo.origin);
	if (areanum && trap_AAS_AreaReachability(areanum)) {
		VectorCopy(entinfo.origin, bs->lastenemyorigin);
		bs->lastenemyareanum = areanum;
	}

	BotUpdateBattleInventory(bs, bs->enemy);

	if (bs->lastframe_health > bs->inventory[INVENTORY_HEALTH]) {
		if (BotChat_HitNoDeath(bs)) {
			bs->stand_time = trap_AAS_Time() + BotChatTime(bs);
			AIEnter_Stand(bs);
			return 0;
		}
	}

	if (bs->cur_ps.persistant[PERS_HITS] > bs->lasthitcount) {
		if (BotChat_HitNoKill(bs)) {
			bs->stand_time = trap_AAS_Time() + BotChatTime(bs);
			AIEnter_Stand(bs);
			return 0;
		}
	}

	if (!BotEntityVisible(bs->entitynum, bs->eye, bs->viewangles, 360, bs->enemy)) {
		if (BotWantsToChase(bs)) {
			AIEnter_Battle_Chase(bs);
			return 0;
		}
		else {
			AIEnter_Seek_LTG(bs);
			return 0;
		}
	}

	BotBattleUseItems(bs);

	bs->tfl = TFL_DEFAULT;
	if (bot_grapple.integer) bs->tfl |= TFL_GRAPPLEHOOK;

	if (BotInLavaOrSlime(bs)) bs->tfl |= TFL_LAVA|TFL_SLIME;

	if (BotCanAndWantsToRocketJump(bs)) {
		bs->tfl |= TFL_ROCKETJUMP;
	}

	BotChooseWeapon(bs);

	moveresult = BotAttackMove(bs, bs->tfl);

	if (moveresult.failure) {

		trap_BotResetAvoidReach(bs->ms);

		bs->ltg_time = 0;
	}

	BotAIBlocked(bs, &moveresult, 0);

	BotAimAtEnemy(bs);

	BotCheckAttack(bs);

	if (BotWantsToRetreat(bs)) {
		AIEnter_Battle_Retreat(bs);
		return 1;
	}
	return 1;
}

void AIEnter_Battle_Chase(bot_state_t *bs) {
	BotRecordNodeSwitch(bs, "battle chase", "");
	bs->chase_time = trap_AAS_Time();
	bs->ainode = AINode_Battle_Chase;
}

int AINode_Battle_Chase(bot_state_t *bs)
{
	bot_goal_t goal;
	vec3_t target, dir;
	bot_moveresult_t moveresult;
	float range;

	if (BotIsObserver(bs)) {
		AIEnter_Observer(bs);
		return 0;
	}

	if (BotIntermission(bs)) {
		AIEnter_Intermission(bs);
		return 0;
	}

	if (BotIsDead(bs)) {
		AIEnter_Respawn(bs);
		return 0;
	}

	if (bs->enemy < 0) {
		AIEnter_Seek_LTG(bs);
		return 0;
	}

	if (BotEntityVisible(bs->entitynum, bs->eye, bs->viewangles, 360, bs->enemy)) {
		AIEnter_Battle_Fight(bs);
		return 0;
	}

	if (BotFindEnemy(bs, -1)) {
		AIEnter_Battle_Fight(bs);
		return 0;
	}

	if (!bs->lastenemyareanum) {
		AIEnter_Seek_LTG(bs);
		return 0;
	}

	bs->tfl = TFL_DEFAULT;
	if (bot_grapple.integer) bs->tfl |= TFL_GRAPPLEHOOK;

	if (BotInLavaOrSlime(bs)) bs->tfl |= TFL_LAVA|TFL_SLIME;

	if (BotCanAndWantsToRocketJump(bs)) {
		bs->tfl |= TFL_ROCKETJUMP;
	}

	BotMapScripts(bs);

	goal.entitynum = bs->enemy;
	goal.areanum = bs->lastenemyareanum;
	VectorCopy(bs->lastenemyorigin, goal.origin);
	VectorSet(goal.mins, -8, -8, -8);
	VectorSet(goal.maxs, 8, 8, 8);

	if (trap_BotTouchingGoal(bs->origin, &goal)) bs->chase_time = 0;

	if (!bs->chase_time || bs->chase_time < trap_AAS_Time() - 10) {
		AIEnter_Seek_LTG(bs);
		return 0;
	}

	if (bs->check_time < trap_AAS_Time()) {
		bs->check_time = trap_AAS_Time() + 1;
		range = 150;

		if (BotNearbyGoal(bs, bs->tfl, &goal, range)) {

			bs->nbg_time = trap_AAS_Time() + 0.1 * range + 1;
			trap_BotResetLastAvoidReach(bs->ms);
			AIEnter_Battle_NBG(bs);
			return 0;
		}
	}

	BotUpdateBattleInventory(bs, bs->enemy);

	BotSetupForMovement(bs);

	trap_BotMoveToGoal(&moveresult, bs->ms, &goal, bs->tfl);

	if (moveresult.failure) {

		trap_BotResetAvoidReach(bs->ms);

		bs->ltg_time = 0;
	}

	BotAIBlocked(bs, &moveresult, 0);

	if (moveresult.flags & (MOVERESULT_MOVEMENTVIEWSET|MOVERESULT_MOVEMENTVIEW|MOVERESULT_SWIMVIEW)) {
		VectorCopy(moveresult.ideal_viewangles, bs->ideal_viewangles);
	}
	else if (!(bs->flags & BFL_IDEALVIEWSET)) {
		if (bs->chase_time > trap_AAS_Time() - 2) {
			BotAimAtEnemy(bs);
		}
		else {
			if (trap_BotMovementViewTarget(bs->ms, &goal, bs->tfl, 300, target)) {
				VectorSubtract(target, bs->origin, dir);
				vectoangles(dir, bs->ideal_viewangles);
			}
			else {
				vectoangles(moveresult.movedir, bs->ideal_viewangles);
			}
		}
		bs->ideal_viewangles[2] *= 0.5;
	}

	if (moveresult.flags & MOVERESULT_MOVEMENTWEAPON) bs->weaponnum = moveresult.weapon;

	if (bs->areanum == bs->lastenemyareanum) bs->chase_time = 0;

	if (BotWantsToRetreat(bs)) {
		AIEnter_Battle_Retreat(bs);
		return 1;
	}
	return 1;
}

void AIEnter_Battle_Retreat(bot_state_t *bs) {
	BotRecordNodeSwitch(bs, "battle retreat", "");
	bs->ainode = AINode_Battle_Retreat;
}

int AINode_Battle_Retreat(bot_state_t *bs) {
	bot_goal_t goal;
	aas_entityinfo_t entinfo;
	bot_moveresult_t moveresult;
	vec3_t target, dir;
	float attack_skill, range;
	int areanum;

	if (BotIsObserver(bs)) {
		AIEnter_Observer(bs);
		return 0;
	}

	if (BotIntermission(bs)) {
		AIEnter_Intermission(bs);
		return 0;
	}

	if (BotIsDead(bs)) {
		AIEnter_Respawn(bs);
		return 0;
	}

	if (bs->enemy < 0) {
		AIEnter_Seek_LTG(bs);
		return 0;
	}

	BotEntityInfo(bs->enemy, &entinfo);
	if (EntityIsDead(&entinfo)) {
		AIEnter_Seek_LTG(bs);
		return 0;
	}

	bs->tfl = TFL_DEFAULT;

	if (bot_grapple.integer) bs->tfl |= TFL_GRAPPLEHOOK;

	if (BotInLavaOrSlime(bs)) bs->tfl |= TFL_LAVA|TFL_SLIME;

	BotMapScripts(bs);

	BotUpdateBattleInventory(bs, bs->enemy);

	if (BotWantsToChase(bs)) {

		trap_BotEmptyGoalStack(bs->gs);

		AIEnter_Battle_Chase(bs);
		return 0;
	}

	if (BotEntityVisible(bs->entitynum, bs->eye, bs->viewangles, 360, bs->enemy)) {
		bs->enemyvisible_time = trap_AAS_Time();

		areanum = BotPointAreaNum(entinfo.origin);
		if (areanum && trap_AAS_AreaReachability(areanum)) {
			VectorCopy(entinfo.origin, bs->lastenemyorigin);
			bs->lastenemyareanum = areanum;
		}
	}

	if (bs->enemyvisible_time < trap_AAS_Time() - 4) {
		AIEnter_Seek_LTG(bs);
		return 0;
	}

	else if (bs->enemyvisible_time < trap_AAS_Time()) {

		if (BotFindEnemy(bs, -1)) {
			AIEnter_Battle_Fight(bs);
			return 0;
		}
	}

	if (gametype == GT_CTF) {
		BotCTFRetreatGoals(bs);
	}

	BotBattleUseItems(bs);

	if (!BotLongTermGoal(bs, bs->tfl, 1, &goal)) {
		return 1;
	}

	if (bs->check_time < trap_AAS_Time()) {
		bs->check_time = trap_AAS_Time() + 1;
		range = 150;

		if (BotCTFCarryingFlag(bs)) range = 100;

		if (BotNearbyGoal(bs, bs->tfl, &goal, range)) {
			trap_BotResetLastAvoidReach(bs->ms);

			bs->nbg_time = trap_AAS_Time() + range / 100 + 1;
			AIEnter_Battle_NBG(bs);
			return 0;
		}
	}

	BotSetupForMovement(bs);

	trap_BotMoveToGoal(&moveresult, bs->ms, &goal, bs->tfl);

	if (moveresult.failure) {

		trap_BotResetAvoidReach(bs->ms);

		bs->ltg_time = 0;
	}

	BotAIBlocked(bs, &moveresult, 0);

	BotChooseWeapon(bs);

	if (moveresult.flags & MOVERESULT_MOVEMENTVIEW) {
		VectorCopy(moveresult.ideal_viewangles, bs->ideal_viewangles);
	}
	else if (!(moveresult.flags & MOVERESULT_MOVEMENTVIEWSET)
				&& !(bs->flags & BFL_IDEALVIEWSET) ) {
		attack_skill = trap_Characteristic_BFloat(bs->character, CHARACTERISTIC_ATTACK_SKILL, 0, 1);

		if (attack_skill > 0.3) {
			BotAimAtEnemy(bs);
		}
		else {
			if (trap_BotMovementViewTarget(bs->ms, &goal, bs->tfl, 300, target)) {
				VectorSubtract(target, bs->origin, dir);
				vectoangles(dir, bs->ideal_viewangles);
			}
			else {
				vectoangles(moveresult.movedir, bs->ideal_viewangles);
			}
			bs->ideal_viewangles[2] *= 0.5;
		}
	}

	if (moveresult.flags & MOVERESULT_MOVEMENTWEAPON) bs->weaponnum = moveresult.weapon;

	BotCheckAttack(bs);

	return 1;
}

void AIEnter_Battle_NBG(bot_state_t *bs) {
	BotRecordNodeSwitch(bs, "battle NBG", "");
	bs->ainode = AINode_Battle_NBG;
}

int AINode_Battle_NBG(bot_state_t *bs) {
	int areanum;
	bot_goal_t goal;
	aas_entityinfo_t entinfo;
	bot_moveresult_t moveresult;
	float attack_skill;
	vec3_t target, dir;

	if (BotIsObserver(bs)) {
		AIEnter_Observer(bs);
		return 0;
	}

	if (BotIntermission(bs)) {
		AIEnter_Intermission(bs);
		return 0;
	}

	if (BotIsDead(bs)) {
		AIEnter_Respawn(bs);
		return 0;
	}

	if (bs->enemy < 0) {
		AIEnter_Seek_NBG(bs);
		return 0;
	}

	BotEntityInfo(bs->enemy, &entinfo);
	if (EntityIsDead(&entinfo)) {
		AIEnter_Seek_NBG(bs);
		return 0;
	}

	bs->tfl = TFL_DEFAULT;
	if (bot_grapple.integer) bs->tfl |= TFL_GRAPPLEHOOK;

	if (BotInLavaOrSlime(bs)) bs->tfl |= TFL_LAVA|TFL_SLIME;

	if (BotCanAndWantsToRocketJump(bs)) {
		bs->tfl |= TFL_ROCKETJUMP;
	}

	BotMapScripts(bs);

	if (BotEntityVisible(bs->entitynum, bs->eye, bs->viewangles, 360, bs->enemy)) {
		bs->enemyvisible_time = trap_AAS_Time();

		areanum = BotPointAreaNum(entinfo.origin);
		if (areanum && trap_AAS_AreaReachability(areanum)) {
			VectorCopy(entinfo.origin, bs->lastenemyorigin);
			bs->lastenemyareanum = areanum;
		}
	}

	if (!trap_BotGetTopGoal(bs->gs, &goal)) {
		bs->nbg_time = 0;
	}
	else if (trap_BotTouchingGoal(bs->origin, &goal)) {
		bs->nbg_time = 0;
	}

	if (bs->nbg_time < trap_AAS_Time()) {

		trap_BotPopGoal(bs->gs);

		if (trap_BotGetTopGoal(bs->gs, &goal)) AIEnter_Battle_Retreat(bs);
		else AIEnter_Battle_Fight(bs);

		return 0;
	}

	BotSetupForMovement(bs);

	trap_BotMoveToGoal(&moveresult, bs->ms, &goal, bs->tfl);

	if (moveresult.failure) {

		trap_BotResetAvoidReach(bs->ms);

		bs->nbg_time = 0;
	}

	BotAIBlocked(bs, &moveresult, 0);

	BotUpdateBattleInventory(bs, bs->enemy);

	BotChooseWeapon(bs);

	if (moveresult.flags & MOVERESULT_MOVEMENTVIEW) {
		VectorCopy(moveresult.ideal_viewangles, bs->ideal_viewangles);
	}
	else if (!(moveresult.flags & MOVERESULT_MOVEMENTVIEWSET)
				&& !(bs->flags & BFL_IDEALVIEWSET)) {
		attack_skill = trap_Characteristic_BFloat(bs->character, CHARACTERISTIC_ATTACK_SKILL, 0, 1);

		if (attack_skill > 0.3) {

			BotAimAtEnemy(bs);
		}
		else {
			if (trap_BotMovementViewTarget(bs->ms, &goal, bs->tfl, 300, target)) {
				VectorSubtract(target, bs->origin, dir);
				vectoangles(dir, bs->ideal_viewangles);
			}
			else {
				vectoangles(moveresult.movedir, bs->ideal_viewangles);
			}
			bs->ideal_viewangles[2] *= 0.5;
		}
	}

	if (moveresult.flags & MOVERESULT_MOVEMENTWEAPON) bs->weaponnum = moveresult.weapon;

	BotCheckAttack(bs);

	return 1;
}
