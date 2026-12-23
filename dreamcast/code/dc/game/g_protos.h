/* g_protos.h; function prototypes of the game files. */

/* g_active.c */
void P_DamageFeedback(gentity_t *player);
void P_WorldEffects(gentity_t *ent);
void G_SetClientSound(gentity_t *ent);
void ClientImpacts(gentity_t *ent, pmove_t *pm);
void G_TouchTriggers(gentity_t *ent);
void SpectatorThink(gentity_t *ent, usercmd_t *ucmd);
qboolean ClientInactivityTimer(gclient_t *client);
void ClientTimerActions(gentity_t *ent, int msec);
void ClientIntermissionThink(gclient_t *client);
void ClientEvents(gentity_t *ent, int oldEventSequence);
void ClientThink_real(gentity_t *ent);
void ClientThink(int clientNum);
void G_RunClient(gentity_t *ent);
void SpectatorClientEndFrame(gentity_t *ent);
void ClientEndFrame(gentity_t *ent);

/* g_bot.c */
const char *G_GetArenaInfoByMap(const char *map);
void G_CheckBotSpawn(void);
void G_QueueBotBegin(int clientNum);
qboolean G_BotConnect(int clientNum, qboolean restart);
void Svcmd_AddBot_f(void);
char *G_GetBotInfoByName(const char *name);
void G_InitBots(qboolean restart);

/* g_client.c */
void SP_info_player_deathmatch(gentity_t *ent);
void SP_info_player_start(gentity_t *ent);
void SP_info_player_intermission(gentity_t *ent);
qboolean SpotWouldTelefrag(gentity_t *spot);
gentity_t *SelectNearestDeathmatchSpawnPoint(vec3_t from);
gentity_t *SelectRandomDeathmatchSpawnPoint(void);
gentity_t *SelectSpawnPoint(vec3_t avoidPoint, vec3_t origin, vec3_t angles);
gentity_t *SelectInitialSpawnPoint(vec3_t origin, vec3_t angles);
gentity_t *SelectSpectatorSpawnPoint(vec3_t origin, vec3_t angles);
void InitBodyQue(void);
void BodySink(gentity_t *ent);
void CopyToBodyQue(gentity_t *ent);
void SetClientViewAngle(gentity_t *ent, vec3_t angle);
void respawn(gentity_t *ent);
int PickTeam(int ignoreClientNum);
void ForceClientSkin(gclient_t *client, char *model, const char *skin);
void ClientUserinfoChanged(int clientNum);
char *ClientConnect(int clientNum, qboolean firstTime, qboolean isBot);
void ClientBegin(int clientNum);
void ClientSpawn(gentity_t *ent);
void ClientDisconnect(int clientNum);

/* g_cmds.c */
void DeathmatchScoreboardMessage(gentity_t *ent);
void Cmd_Score_f(gentity_t *ent);
qboolean CheatsOk(gentity_t *ent);
char *ConcatArgs(int start);
void SanitizeString(char *in, char *out);
int ClientNumberFromString(gentity_t *to, char *s);
void Cmd_God_f(gentity_t *ent);
void Cmd_Notarget_f(gentity_t *ent);
void Cmd_Noclip_f(gentity_t *ent);
void Cmd_Kill_f(gentity_t *ent);
void SetTeam(gentity_t *ent, char *s);
void StopFollowing(gentity_t *ent);
void Cmd_Team_f(gentity_t *ent);
void Cmd_Follow_f(gentity_t *ent);
void Cmd_FollowCycle_f(gentity_t *ent, int dir);
void G_SayTo(gentity_t *ent, gentity_t *other, int mode, int color, const char *name, const char *message);
void G_Say(gentity_t *ent, gentity_t *target, int mode, const char *chatText);
void Cmd_Say_f(gentity_t *ent, int mode, qboolean arg0);
void Cmd_Tell_f(gentity_t *ent);
void Cmd_GameCommand_f(gentity_t *ent);
void ClientCommand(int clientNum);

/* g_combat.c */
void AddScore(gentity_t *ent, int score);
void TossClientItems(gentity_t *self);
void LookAtKiller(gentity_t *self, gentity_t *inflictor, gentity_t *attacker);
void GibEntity(gentity_t *self, int killer);
void body_die(gentity_t *self, gentity_t *inflictor, gentity_t *attacker, int damage, int meansOfDeath);
void player_die(gentity_t *self, gentity_t *inflictor, gentity_t *attacker, int damage, int meansOfDeath);
int CheckArmor(gentity_t *ent, int damage, int dflags);
void G_Damage(gentity_t *targ, gentity_t *inflictor, gentity_t *attacker, vec3_t dir, vec3_t point, int damage, int dflags, int mod);
qboolean CanDamage(gentity_t *targ, vec3_t origin);
qboolean G_RadiusDamage(vec3_t origin, gentity_t *attacker, float damage, float radius, gentity_t *ignore, int mod);

/* g_items.c */
int Pickup_Powerup(gentity_t *ent, gentity_t *other);
int Pickup_Holdable(gentity_t *ent, gentity_t *other);
void Add_Ammo(gentity_t *ent, int weapon, int count);
int Pickup_Ammo(gentity_t *ent, gentity_t *other);
int Pickup_Weapon(gentity_t *ent, gentity_t *other);
int Pickup_Health(gentity_t *ent, gentity_t *other);
int Pickup_Armor(gentity_t *ent, gentity_t *other);
void RespawnItem(gentity_t *ent);
void Touch_Item(gentity_t *ent, gentity_t *other, trace_t *trace);
gentity_t *LaunchItem(gitem_t *item, vec3_t origin, vec3_t velocity);
gentity_t *Drop_Item(gentity_t *ent, gitem_t *item, float angle);
void Use_Item(gentity_t *ent, gentity_t *other, gentity_t *activator);
void FinishSpawningItem(gentity_t *ent);
void G_CheckTeamItems(void);
void ClearRegisteredItems(void);
void RegisterItem(gitem_t *item);
void SaveRegisteredItems(void);
void G_SpawnItem(gentity_t *ent, gitem_t *item);
void G_BounceItem(gentity_t *ent, trace_t *trace);
void G_RunItem(gentity_t *ent);

/* g_main.c */
void G_Error(const char *fmt, ...);
void G_FindTeams(void);
void G_RegisterCvars(void);
void G_InitGame(int levelTime, int randomSeed, int restart);
void G_ShutdownGame(int restart);
void UpdateTournamentInfo(void);
void AddTournamentPlayer(void);
void RemoveTournamentLoser(void);
void AdjustTournamentScores(void);
int SortRanks(const void *a, const void *b);
void CalculateRanks(void);
void SendScoreboardMessageToAllClients(void);
void MoveClientToIntermission(gentity_t *ent);
void FindIntermissionPoint(void);
void BeginIntermission(void);
void ExitLevel(void);
void G_LogPrintf(const char *fmt, ...);
void LogExit(void);
void CheckIntermissionExit(void);
qboolean ScoreIsTied(void);
void CheckExitRules(void);
void CheckTournament(void);
void CheckVote(void);
void G_RunThink(gentity_t *ent);
void G_RunFrame(int levelTime);

/* g_misc.c */
void SP_info_camp(gentity_t *self);
void SP_info_null(gentity_t *self);
void SP_info_notnull(gentity_t *self);
void SP_light(gentity_t *self);
void TeleportPlayer(gentity_t *player, vec3_t origin, vec3_t angles);
void SP_misc_teleporter_dest(gentity_t *ent);
void SP_misc_model(gentity_t *ent);
void locateCamera(gentity_t *ent);
void SP_misc_portal_surface(gentity_t *ent);
void SP_misc_portal_camera(gentity_t *ent);
void Use_Shooter(gentity_t *ent, gentity_t *other, gentity_t *activator);
void InitShooter(gentity_t *ent, int weapon);
void SP_shooter_rocket(gentity_t *ent);
void SP_shooter_plasma(gentity_t *ent);
void SP_shooter_grenade(gentity_t *ent);

/* g_missile.c */
void G_BounceMissile(gentity_t *ent, trace_t *trace);
void G_MissileImpact(gentity_t *ent, trace_t *trace);
void G_ExplodeMissile(gentity_t *ent);
void G_RunMissile(gentity_t *ent);
gentity_t *fire_plasma(gentity_t *self, vec3_t start, vec3_t dir);
gentity_t *fire_grenade(gentity_t *self, vec3_t start, vec3_t dir);
gentity_t *fire_bfg(gentity_t *self, vec3_t start, vec3_t dir);
gentity_t *fire_rocket(gentity_t *self, vec3_t start, vec3_t dir);
gentity_t *fire_grapple(gentity_t *self, vec3_t start, vec3_t dir);

/* g_mover.c */
gentity_t *G_TestEntityPosition(gentity_t *ent);
qboolean G_TryPushingEntity(gentity_t *check, gentity_t *pusher, vec3_t move, vec3_t amove);
qboolean G_MoverPush(gentity_t *pusher, vec3_t move, vec3_t amove, gentity_t **obstacle);
void G_MoverTeam(gentity_t *ent);
void G_RunMover(gentity_t *ent);
void SetMoverState(gentity_t *ent, moverState_t moverState, int time);
void MatchTeam(gentity_t *teamLeader, int moverState, int time);
void ReturnToPos1(gentity_t *ent);
void Reached_BinaryMover(gentity_t *ent);
void Use_BinaryMover(gentity_t *ent, gentity_t *other, gentity_t *activator);
void InitMover(gentity_t *ent);
void Blocked_Door(gentity_t *ent, gentity_t *other);
void Touch_DoorTrigger(gentity_t *ent, gentity_t *other, trace_t *trace);
void Think_SpawnNewDoorTrigger(gentity_t *ent);
void Think_MatchTeam(gentity_t *ent);
void SP_func_door(gentity_t *ent);
void Touch_Plat(gentity_t *ent, gentity_t *other, trace_t *trace);
void Touch_PlatCenterTrigger(gentity_t *ent, gentity_t *other, trace_t *trace);
void SpawnPlatTrigger(gentity_t *ent);
void SP_func_plat(gentity_t *ent);
void Touch_Button(gentity_t *ent, gentity_t *other, trace_t *trace);
void SP_func_button(gentity_t *ent);
void Think_BeginMoving(gentity_t *ent);
void Reached_Train(gentity_t *ent);
void Think_SetupTrainTargets(gentity_t *ent);
void SP_path_corner(gentity_t *self);
void SP_func_train(gentity_t *self);
void SP_func_static(gentity_t *ent);
void SP_func_rotating(gentity_t *ent);
void SP_func_bobbing(gentity_t *ent);
void SP_func_pendulum(gentity_t *ent);

/* g_session.c */
void G_WriteClientSessionData(gclient_t *client);
void G_ReadSessionData(gclient_t *client);
void G_InitSessionData(gclient_t *client, char *userinfo);
void G_InitWorldSession(void);
void G_WriteSessionData(void);

/* g_spawn.c */
qboolean G_SpawnString(const char *key, const char *defaultString, char **out);
qboolean G_SpawnFloat(const char *key, const char *defaultString, float *out);
qboolean G_SpawnInt(const char *key, const char *defaultString, int *out);
qboolean G_SpawnVector(const char *key, const char *defaultString, float *out);
qboolean G_CallSpawn(gentity_t *ent);
char *G_NewString(const char *string);
void G_ParseField(const char *key, const char *value, gentity_t *ent);
void G_SpawnGEntityFromSpawnVars(void);
char *G_AddSpawnVarToken(const char *string);
qboolean G_GetEntityToken(char *buffer, int bufferSize);
qboolean G_ParseSpawnVars(void);
void SP_worldspawn(void);
void G_SpawnEntitiesFromString(void);

/* g_svcmds.c */
void Svcmd_EntityList_f(void);
gclient_t *ClientForString(const char *s);
void Svcmd_ForceTeam_f(void);
qboolean ConsoleCommand(void);

/* g_target.c */
void Use_Target_Give(gentity_t *ent, gentity_t *other, gentity_t *activator);
void SP_target_give(gentity_t *ent);
void Use_target_remove_powerups(gentity_t *ent, gentity_t *other, gentity_t *activator);
void SP_target_remove_powerups(gentity_t *ent);
void Think_Target_Delay(gentity_t *ent);
void Use_Target_Delay(gentity_t *ent, gentity_t *other, gentity_t *activator);
void SP_target_delay(gentity_t *ent);
void Use_Target_Score(gentity_t *ent, gentity_t *other, gentity_t *activator);
void SP_target_score(gentity_t *ent);
void Use_Target_Print(gentity_t *ent, gentity_t *other, gentity_t *activator);
void SP_target_print(gentity_t *ent);
void Use_Target_Speaker(gentity_t *ent, gentity_t *other, gentity_t *activator);
void SP_target_speaker(gentity_t *ent);
void target_laser_think(gentity_t *self);
void target_laser_on(gentity_t *self);
void target_laser_off(gentity_t *self);
void target_laser_use(gentity_t *self, gentity_t *other, gentity_t *activator);
void target_laser_start(gentity_t *self);
void SP_target_laser(gentity_t *self);
void target_teleporter_use(gentity_t *self, gentity_t *other, gentity_t *activator);
void SP_target_teleporter(gentity_t *self);
void target_relay_use(gentity_t *self, gentity_t *other, gentity_t *activator);
void SP_target_relay(gentity_t *self);
void target_kill_use(gentity_t *self, gentity_t *other, gentity_t *activator);
void SP_target_kill(gentity_t *self);
void SP_target_position(gentity_t *self);
void SP_target_location(gentity_t *self);

/* g_team.c */
void Team_InitGame(void);
int OtherTeam(int team);
const char *TeamName(int team);
const char *OtherTeamName(int team);
const char *TeamColorString(int team);
void PrintMsg(gentity_t *ent, const char *fmt, ...);
qboolean OnSameTeam(gentity_t *ent1, gentity_t *ent2);
void Team_FragBonuses(gentity_t *targ, gentity_t *inflictor, gentity_t *attacker);
void Team_CheckHurtCarrier(gentity_t *targ, gentity_t *attacker);
gentity_t *Team_ResetFlag(int team);
void Team_ResetFlags(void);
void Team_ReturnFlagSound(gentity_t *ent, int team);
void Team_ReturnFlag(int team);
void Team_FreeEntity(gentity_t *ent);
void Team_DroppedFlagThink(gentity_t *ent);
int Team_TouchOurFlag(gentity_t *ent, gentity_t *other, int team);
int Team_TouchEnemyFlag(gentity_t *ent, gentity_t *other, int team);
int Pickup_Team(gentity_t *ent, gentity_t *other);
gentity_t *Team_GetLocation(gentity_t *ent);
qboolean Team_GetLocationMsg(gentity_t *ent, char *loc, int loclen);
gentity_t *SelectRandomTeamSpawnPoint(int teamstate, team_t team);
gentity_t *SelectCTFSpawnPoint(team_t team, int teamstate, vec3_t origin, vec3_t angles);
void TeamplayInfoMessage(gentity_t *ent);
void CheckTeamStatus(void);
void SP_team_CTF_redplayer(gentity_t *ent);
void SP_team_CTF_blueplayer(gentity_t *ent);
void SP_team_CTF_redspawn(gentity_t *ent);
void SP_team_CTF_bluespawn(gentity_t *ent);

/* g_trigger.c */
void InitTrigger(gentity_t *self);
void multi_wait(gentity_t *ent);
void multi_trigger(gentity_t *ent, gentity_t *activator);
void Use_Multi(gentity_t *ent, gentity_t *other, gentity_t *activator);
void Touch_Multi(gentity_t *self, gentity_t *other, trace_t *trace);
void SP_trigger_multiple(gentity_t *ent);
void trigger_always_think(gentity_t *ent);
void SP_trigger_always(gentity_t *ent);
void trigger_push_touch(gentity_t *self, gentity_t *other, trace_t *trace);
void AimAtTarget(gentity_t *self);
void SP_trigger_push(gentity_t *self);
void Use_target_push(gentity_t *self, gentity_t *other, gentity_t *activator);
void SP_target_push(gentity_t *self);
void trigger_teleporter_touch(gentity_t *self, gentity_t *other, trace_t *trace);
void SP_trigger_teleport(gentity_t *self);
void hurt_use(gentity_t *self, gentity_t *other, gentity_t *activator);
void hurt_touch(gentity_t *self, gentity_t *other, trace_t *trace);
void SP_trigger_hurt(gentity_t *self);
void func_timer_think(gentity_t *self);
void func_timer_use(gentity_t *self, gentity_t *other, gentity_t *activator);
void SP_func_timer(gentity_t *self);

/* g_utils.c */
int G_FindConfigstringIndex(char *name, int start, int max, qboolean create);
int G_ModelIndex(char *name);
int G_SoundIndex(char *name);
void G_TeamCommand(int team, char *cmd);
gentity_t *G_Find(gentity_t *from, int fieldofs, const char *match);
gentity_t *G_PickTarget(char *targetname);
void G_UseTargets(gentity_t *ent, gentity_t *activator);
float *tv(float x, float y, float z);
char *vtos(const vec3_t v);
void G_SetMovedir(vec3_t angles, vec3_t movedir);
float vectoyaw(const vec3_t vec);
void G_InitGentity(gentity_t *e);
gentity_t *G_Spawn(void);
void G_FreeEntity(gentity_t *ed);
gentity_t *G_TempEntity(vec3_t origin, int event);
void G_KillBox(gentity_t *ent);
void G_AddPredictableEvent(gentity_t *ent, int event, int eventParm);
void G_AddEvent(gentity_t *ent, int event, int eventParm);
void G_Sound(gentity_t *ent, int channel, int soundIndex);
void G_SetOrigin(gentity_t *ent, vec3_t origin);

/* g_weapon.c */
void Weapon_Gauntlet(gentity_t *ent);
qboolean CheckGauntletAttack(gentity_t *ent);
void SnapVectorTowards(vec3_t v, vec3_t to);
void Bullet_Fire(gentity_t *ent, float spread, int damage);
void BFG_Fire(gentity_t *ent);
qboolean ShotgunPellet(vec3_t start, vec3_t end, gentity_t *ent);
void ShotgunPattern(vec3_t origin, vec3_t origin2, int seed, gentity_t *ent);
void weapon_supershotgun_fire(gentity_t *ent);
void weapon_grenadelauncher_fire(gentity_t *ent);
void Weapon_RocketLauncher_Fire(gentity_t *ent);
void Weapon_Plasmagun_Fire(gentity_t *ent);
void weapon_railgun_fire(gentity_t *ent);
void Weapon_GrapplingHook_Fire(gentity_t *ent);
void Weapon_HookFree(gentity_t *ent);
void Weapon_HookThink(gentity_t *ent);
void Weapon_LightningFire(gentity_t *ent);
qboolean LogAccuracyHit(gentity_t *target, gentity_t *attacker);
void CalcMuzzlePoint(gentity_t *ent, vec3_t forward, vec3_t right, vec3_t up, vec3_t muzzlePoint);
void FireWeapon(gentity_t *ent);
