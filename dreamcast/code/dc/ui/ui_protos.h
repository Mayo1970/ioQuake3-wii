// Functions and globals that the menu files share; the names are the decomp addresses.

// ui_alert.c
extern int g_8c51f0ec;
void fn_8c09fea0(void);
void fn_8c09fecc(int x, int y, int w, int h, char *text);
void fn_8c0a0202(listmenu_t *m);
void fn_8c0a029a(void);
void fn_8c0a0348(void);
int fn_8c0a0810(void);
void fn_8c0a0832(void);
int fn_8c0a0852(int down, int key);
void fn_8c0a089a(void);

// ui_arenaopts.c
void fn_8c0a14de(void);

// ui_atoms.c
extern int g_8c525a88;
extern int g_8c525a8c;
extern int g_8c525a90;
extern int g_8c525a94;
extern int g_8c525a98;
extern int g_8c525a9c;
extern int g_8c525aa4;
extern int g_8c525aa8;
extern int g_8c525aac;
extern int g_8c525ab0;
extern int g_8c525ab4;
extern int g_8c525ab8;
extern int g_8c525abc;
extern int g_8c525ac0;
extern int g_8c525ac4;
extern int g_8c525ac8;
extern int g_8c525acc;
extern int g_8c525ad0;
extern int g_8c525ad4;
extern int g_8c525ad8;
extern int g_8c525adc;
extern int g_8c525ae0;
extern int g_8c525ae4;
extern int g_8c525ae8;
extern int g_8c525aec;
extern int g_8c525af0;
extern int g_8c525af4;
extern int g_8c525af8;
extern int g_8c525afc;
extern int g_8c525b00;
extern int g_8c525b04;
extern int g_8c525b08;
extern int g_8c525b0c;
extern int g_8c525b10;
extern int g_8c525b14;
extern int g_8c525b18;
extern int g_8c525b1c;
extern int g_8c525b20;
extern int g_8c525b24;
extern int g_8c525b28;
extern int g_8c525b2c;
extern int g_8c525b30;
extern int g_8c525b34;
extern int g_8c525b38;
extern int g_8c525b3c;
extern menu_t *g_8c525b44[10];
extern int g_8c525b6c;
extern int g_8c525b70;
extern int g_8c525b74;
extern int g_8c525b78;
extern int g_8c525b7c;
extern int g_8c525b80;
extern int g_8c525b84;
extern int g_8c525b88;
extern int g_8c525b8c;
extern int g_8c525b90;
extern int g_8c525b94;
extern int g_8c525b98;
extern int g_8c525b9c;
extern int g_8c525ba0;
extern int g_8c525ba4;
extern int g_8c525ba8;
extern int g_8c525bac;
extern int g_8c525bb0;
extern int g_8c525bb4;
extern int g_8c525bb8;
extern int g_8c525bbc;
extern int g_8c525bc0;
extern int g_8c525bc4;
extern int g_8c525bc8;
extern int g_8c525bcc;
extern int g_8c525bd0;
extern int g_8c525bd4;
extern int g_8c525bd8;
extern menu_t *g_8c525bdc;
extern int g_8c525be0;
extern int g_8c525be4;
extern int g_8c525be8;
extern int g_8c525bec;
extern int g_8c525bf0;
extern int g_8c525bf4;
extern int g_8c525bf8;
extern int g_8c525bfc;
extern int g_8c525c00[6];
extern int g_8c525c18[4];
extern int g_8c525c28;
extern int g_8c525c2c;
extern int g_8c525c30;
extern int g_8c525c34;
extern int g_8c525c38;
extern int g_8c525c3c;
extern int g_8c525c40;
extern int g_8c525c44;
extern int g_8c525c48;
extern int g_8c525c4c;
extern int g_8c525c50;
extern int g_8c525c54;
extern int g_8c525c58;
extern int g_8c525c5c;
extern int g_8c525c60;
extern int g_8c525c64;
extern int g_8c525c68;
extern int g_8c525c6c;
extern int g_8c525c70;
extern int g_8c525c74;
extern int g_8c525c78;
extern int g_8c525c7c;
extern int g_8c525c80;
extern int g_8c525c84;
extern int g_8c525c88;
extern int g_8c525c8c;
extern int g_8c525c90;
extern int g_8c525c94;
extern int g_8c525c98;
extern int g_8c525c9c;
extern int g_8c525cb0;
extern int g_8c525cb4;
extern int g_8c525cb8;
extern int g_8c525cbc;
extern int g_8c525cc0;
extern int g_8c525cc4;
extern int g_8c525cc8;
extern int g_8c525ccc;
extern int g_8c525cd0;
extern int g_8c525cd4;
extern shaderinfo_t g_8c10c968[];
extern shaderinfo_t g_8c10c9c0[];
void fn_8c0ad958(text_t *t, int focus);
void fn_8c0ad9a0(bitmap_t *b, int focus);
void fn_8c0ada14(helpbox_t *box);
void fn_8c0adac8(helpbox_t *box);
int fn_8c0adcbc(menufield_t *f, int player, int key);
void fn_8c0adcc8(menufield_t *f, int focus);
void fn_8c0adce2(menufield_t *f, char *a);
int fn_8c0add18(slider_t *s, int player, int key);
int fn_8c0ade32(radio_t *r, int player, int key);
void fn_8c0adee0(char *title);
void fn_8c0adf18(menu_t *m);
int fn_8c0adfa0(menu_t *m, int dir);
void fn_8c0ae066(menu_t *m, int id);
int fn_8c0ae092(menu_t *m, int player, int key);
void fn_8c0ae31a(rect_t *r);
void fn_8c0ae34c(int x, int y, int w, int h, int width, unsigned int color);
void fn_8c0ae408(int x, int y, int w, int h, int width, unsigned int color, char *text);
void fn_8c0ae4ec(int x, int y, unsigned int n, unsigned int color, int glow, char *text);
int fn_8c0ae5e0(void);
void fn_8c0ae612(int sfx);
void fn_8c0ae618(int player, int key, int down);
void fn_8c0ae69c(int flags, int arg);
void fn_8c0ae7a0(menu_t *m, int flags);
void fn_8c0ae846(void);
void fn_8c0ae940(shaderinfo_t *t);
void fn_8c0ae972(void);
void fn_8c0ae9b4(int mask);
void fn_8c0aea14(int menu, int mask);

// ui_backdrop.c
void fn_8c0b637c(void);
void fn_8c0b65a4(void);
void fn_8c0b6666(void);
void fn_8c0b6728(void);

// ui_botselect.c
extern botslot_t g_8c51f124[4];
extern modelentry_t g_8c51f1f4[161];
extern int g_8c52010c;
int fn_8c0a1568(char *name, char *model, modelentry_t *list, int count, int *out);
int fn_8c0a163e(modelentry_t *list, int mode);
void fn_8c0a23f4(int player, int slot, int mode);

// ui_cheats.c
void fn_8c09960c(void);
void fn_8c099b14(void);

// ui_confirm.c
extern menu_t g_8c10eaac;
void fn_8c0b46b4(char *text1, char *text2, int mode, int arg, void (*action)(int id, int arg));

// ui_controls.c
void fn_8c0a690c(int n);
void fn_8c0a6972(void);
void fn_8c0a69cc(void);
void fn_8c0a821c(void);
void fn_8c0a84e8(int localClient);

// ui_fade.c
void fn_8c0a858c(int arg);
void fn_8c0a8732(int mode, void (*func)(int arg), int arg);

// ui_field.c
int fn_8c0ab06c(short *s);
void fn_8c0ab086(field_t *f, int wide, void *text);
void fn_8c0ab114(field_t *f);
void fn_8c0ab132(int x, int y, field_t *f, int focus);
int fn_8c0ab338(field_t *f, int local, int key);

// ui_gameinfo.c
extern char *ui_medalNames[];
void UI_GetBestScore(int level, int *score, int *skill);
void UI_SetBestScore(int level, int score);
int fn_8c09e974(int skill);
void UI_LogAwardData(int award, int data);
int UI_GetAwardLevel(int award);
void UI_NewGame(void);

// ui_gametype.c
extern char *g_8c109c9c[];
extern char *g_8c109cb4[];
void fn_8c0a3fe4(void);
void fn_8c09ce2a(void);

// ui_keyboard.c
extern int g_8c526afc;
extern menu_t g_8c10f0dc;
void fn_8c0b6270(field_t *src, void (*callback)(int key));

// ui_lobby.c
void fn_8c0b2cf4(void);
void fn_8c0b2d6c(char *adrstr, char *info, int pingtime);
void fn_8c0b2ef8(void);
void fn_8c0b2f8a(void);
void fn_8c0b2fb6(void);
void fn_8c0b4384(void);

// ui_lords.c
void fn_8c098698(void);
void fn_8c098760(void);
void fn_8c098958(int side);
void fn_8c098a88(void);
void fn_8c098bfc(void);
void fn_8c098c8a(int mode);
void fn_8c098d18(void);
void fn_8c099232(bitmap_t *b, int focus);
int fn_8c09932c(item_t *item, int key);
void fn_8c0993a4(void);
int fn_8c0993f4(int player, int key);
void fn_8c099480(int arg);
void fn_8c09952a(void);

// ui_pause.c
void fn_8c0a8e00(void);
void fn_8c0a8e14(void);
void fn_8c0a8e78(void);

// ui_players.c
float UI_MachinegunSpinAngle(playerInfo_t *pi);
qboolean UI_RegisterClientModelname(playerInfo_t *pi, const char *modelSkinName);
void UI_PlayerInfo_SetModel(playerInfo_t *pi, const char *model);
void UI_PlayerInfo_SetInfo(playerInfo_t *pi, int legsAnim, int torsoAnim, vec3_t viewAngles, vec3_t moveAngles, int weaponNumber, qboolean chat);
qboolean fn_8c0ac804(void);
int fn_8c0ac882(int next);
void UI_DrawPlayer(playerInfo_t *pi);

// ui_playersettings.c
void fn_8c0a670a(void);
void fn_8c0a6860(int n);

// ui_playersetup.c
extern int g_8c109ccc[7];
extern int g_8c109ce8[7];
extern char *g_8c109f48[3];
extern modelinfo_t g_8c109f54[23];
extern fxcolor_t g_8c10a348[7];
extern int g_8c5219dc[10];
extern refdef_t g_8c521a04;
extern playerInfo_t g_8c521b74;
int fn_8c0a5072(char *model, modelentry_t *list, int count, int *out);
int fn_8c0a51a0(modelentry_t *list, int mode);
int fn_8c0a521a(char *name, int *index, int *skin);
void fn_8c0a5722(int player, int mode);

// ui_select.c
extern slot_t g_8c5209a8[4];
extern int g_8c5219d8;
extern unsigned int g_8c109b20[4][2];
void fn_8c0a3c2c(void);

// ui_serverinfo.c
void fn_8c099c08(void);
void fn_8c09a114(void);

// ui_servers.c
void fn_8c0b5460(char *address);

// ui_setup.c
void fn_8c0a9b04(int player, int a);

// ui_sound.c
void fn_8c0a9588(void);

// ui_splevel.c
void fn_8c09d310(void);
void fn_8c09e6f2(void);

// ui_sppostgame.c
extern int g_8c51ef5c;
void UI_SPPostgameMenu_f(void);

// ui_spskill.c
void fn_8c09d02a(void);

// ui_startserver.c
extern int g_8c5207c0;
extern arena_t g_8c5207c4[38];
char *fn_8c0a2478(char *map);
void fn_8c0a26a8(void);
void fn_8c0a2e98(void);

// ui_title.c
extern playerInfo_t g_8c525cd8;
extern playerInfo_t g_8c525fd8;
extern playerInfo_t g_8c5262d8;
extern refdef_t g_8c5265d8;
extern menu_t g_8c10d9d0;
void fn_8c0af974(void);
void fn_8c0b0d74(int a);
void fn_8c0b0dea(void);
