// Built-in bot and arena tables; the console has no arenas.txt or bots.txt.
#include "../../qcommon/q_shared.h"
#include "dc_info.h"

char *dc_botInfos[DC_NUM_BOTS] = {
    "\\name\\Anarki\\funname\\^1A^2n^3a^4r^5k^6i\\model\\anarki\\aifile\\bots/anarki_c.c",
    "\\name\\Angel\\model\\lucy/angel\\aifile\\bots/angel_c.c",
    "\\name\\Biker\\model\\biker\\aifile\\bots/biker_c.c",
    "\\name\\Bitterman\\model\\bitterman\\aifile\\bots/bitterman_c.c",
    "\\name\\Bones\\model\\bones\\aifile\\bots/bones_c.c",
    "\\name\\Cadavre\\model\\biker/cadavre\\aifile\\bots/cadavre_c.c",
    "\\name\\Crash\\model\\crash\\aifile\\bots/crash_c.c",
    "\\name\\Daemia\\model\\major/daemia\\aifile\\bots/daemia_c.c",
    "\\name\\Doom\\model\\doom\\aifile\\bots/doom_c.c",
    "\\name\\Gorre\\model\\visor/gorre\\aifile\\bots/gorre_c.c",
    "\\name\\Grunt\\model\\grunt\\aifile\\bots/grunt_c.c",
    "\\name\\Hossman\\model\\biker/hossman\\aifile\\bots/hossman_c.c",
    "\\name\\Hunter\\model\\hunter\\aifile\\bots/hunter_c.c",
    "\\name\\Keel\\model\\keel\\aifile\\bots/keel_c.c",
    "\\name\\Klesk\\model\\klesk\\aifile\\bots/klesk_c.c",
    "\\name\\Lucy\\model\\lucy\\aifile\\bots/lucy_c.c",
    "\\name\\Major\\model\\major\\aifile\\bots/major_c.c",
    "\\name\\Mynx\\model\\mynx\\aifile\\bots/mynx_c.c",
    "\\name\\Orbb\\model\\orbb\\aifile\\bots/orbb_c.c",
    "\\name\\Patriot\\model\\razor/patriot\\aifile\\bots/patriot_c.c",
    "\\name\\Phobos\\model\\doom/phobos\\aifile\\bots/phobos_c.c",
    "\\name\\Ranger\\model\\ranger\\aifile\\bots/ranger_c.c",
    "\\name\\Razor\\model\\razor\\aifile\\bots/razor_c.c",
    "\\name\\Sarge\\model\\sarge\\aifile\\bots/sarge_c.c",
    "\\name\\Slash\\model\\slash\\aifile\\bots/slash_c.c",
    "\\name\\Sorlag\\model\\sorlag\\aifile\\bots/sorlag_c.c",
    "\\name\\Stripe\\model\\grunt/stripe\\aifile\\bots/stripe_c.c",
    "\\name\\Tankjr\\model\\tankjr\\aifile\\bots/tankjr_c.c",
    "\\name\\Uriel\\model\\uriel\\aifile\\bots/uriel_c.c",
    "\\name\\Visor\\model\\visor\\aifile\\bots/visor_c.c",
    "\\name\\Wrack\\model\\ranger/wrack\\aifile\\bots/wrack_c.c",
    "\\name\\Xaero\\model\\xaero\\aifile\\bots/xaero_c.c",
};

char *dc_arenaInfos[DC_NUM_ARENAS] = {
    "\\num\\0\\map\\dc_map01\\bots\\crash\\longname\\Introduction\\special\\Training\\fraglimit\\5\\type\\single",
    "\\num\\1\\map\\dc_map02\\bots\\ranger\\longname\\Arena Gate\\fraglimit\\10\\type\\single ffa tourney team",
    "\\num\\2\\map\\dc_map03\\bots\\phobos\\longname\\House Of Pain\\fraglimit\\10\\type\\single ffa tourney team",
    "\\num\\3\\map\\dc_map04\\bots\\anarki\\longname\\Powerstation 0218\\fraglimit\\10\\type\\single ffa tourney team",
    "\\num\\4\\map\\dc_map05\\bots\\mynx orbb\\longname\\Arena Of Death\\fraglimit\\15\\type\\single ffa team",
    "\\num\\5\\map\\dc_map06\\bots\\wrack doom\\longname\\Blue Monday\\fraglimit\\15\\type\\single ffa team",
    "\\num\\6\\map\\dc_map07\\bots\\keel visor daemia\\longname\\Hidden Fortress\\fraglimit\\15\\type\\single ffa team",
    "\\num\\7\\map\\dc_map08\\bots\\klesk\\longname\\Dark Chapel\\fraglimit\\15\\type\\single ffa team",
    "\\num\\8\\map\\dc_map09\\bots\\angel bitterman grunt\\longname\\Place Of Many Deaths\\fraglimit\\20\\type\\single ffa team",
    "\\num\\9\\map\\dc_map10\\bots\\hossman stripe\\longname\\The Forgotten Place\\fraglimit\\15\\type\\single ffa team",
    "\\num\\10\\map\\dc_map11\\bots\\wrack patriot biker\\longname\\The Camping Grounds\\fraglimit\\20\\type\\single ffa team",
    "\\num\\11\\map\\dc_map12\\bots\\uriel\\longname\\Fatal Instinct\\fraglimit\\10\\type\\single ffa tourney team",
    "\\num\\12\\map\\dc_map13\\bots\\lucy major keel\\longname\\Temple of Retribution\\fraglimit\\20\\type\\single ffa team",
    "\\num\\13\\map\\dc_map14\\bots\\visor hunter cadavre\\longname\\Lost World\\fraglimit\\20\\type\\single ffa team",
    "\\num\\14\\map\\dc_map15\\bots\\razor gorre slash\\longname\\Gaze Of The Abyss\\fraglimit\\20\\type\\single ffa tourney team",
    "\\num\\15\\map\\dc_map16\\bots\\tankjr\\longname\\The Proving Grounds\\fraglimit\\10\\type\\single ffa tourney team",
    "\\num\\16\\map\\dc_map17\\bots\\daemia patriot angel\\longname\\Evil Playground\\fraglimit\\15\\type\\single ffa team",
    "\\num\\17\\map\\dc_map18\\bots\\doom sarge bones\\longname\\The Bouncy Map\\fraglimit\\15\\type\\single ffa team",
    "\\num\\18\\map\\dc_map19\\bots\\major sorlag orbb\\longname\\The Longest Yard\\fraglimit\\20\\type\\single ffa team",
    "\\num\\19\\map\\dc_map20\\bots\\xaero\\longname\\Hell's Gate\\fraglimit\\10\\type\\single ffa tourney team",
    "\\num\\20\\map\\dc_map21\\longname\\Dueling Keeps\\type\\ctf",
    "\\num\\21\\map\\dc_map22\\longname\\Space CTF\\type\\ctf",
    "\\num\\22\\map\\dc_map23\\longname\\Blast Radius\\type\\ctf",
    "\\num\\23\\map\\dc_map24\\longname\\Fallout Bunker\\type\\ctf",
    "\\num\\24\\map\\dc_ss401\\longname\\Revolver\\type\\ffa tourney team ss2 ss4",
    "\\num\\25\\map\\dc_ss402\\longname\\Frenzy\\type\\ffa tourney team ss2 ss4",
    "\\num\\26\\map\\dc_ss403\\longname\\Incinerator\\type\\ffa tourney team ss2 ss4",
    "\\num\\27\\map\\dc_ss404\\longname\\Brute Force\\type\\ffa tourney team ss2 ss4",
    "\\num\\28\\map\\dc_ss405\\longname\\Agony\\type\\ffa tourney team ss2 ss4",
    "\\num\\29\\map\\dc_ss406\\longname\\Crisis\\type\\ffa tourney team ss2 ss4",
    "\\num\\30\\map\\dc_ss407\\longname\\Incinerator\\type\\ctf ss2 ss4",
    "\\num\\31\\map\\dc_ss408\\longname\\Slow Burn\\type\\ctf ss2 ss4",
    "\\num\\32\\map\\dc_ss409\\longname\\Revolver\\type\\ctf ss2 ss4",
    "\\num\\33\\map\\dc_ss201\\longname\\House Of Pain\\type\\ffa tourney team ss2",
    "\\num\\34\\map\\dc_ss202\\longname\\Arena Of Death\\type\\ffa team ss2",
    "\\num\\35\\map\\dc_ss203\\longname\\Place Of Many Deaths\\type\\ffa team ss2",
    "\\num\\36\\map\\dc_ss204\\longname\\Powerstation 0218\\type\\ffa team ss2",
    "\\num\\37\\map\\dc_ss205\\longname\\Blue Monday\\type\\ffa tourney team ss2",
};

const char *G_GetArenaInfoByMap(const char *map)
{
    int n;

    for (n = 0; n < DC_NUM_ARENAS; n++) {
        if (!Q_stricmp(Info_ValueForKey(dc_arenaInfos[n], "map"), map)) {
            return dc_arenaInfos[n];
        }
    }
    return NULL;
}

char *G_GetBotInfoByName(const char *name)
{
    int n;

    for (n = 0; n < DC_NUM_BOTS; n++) {
        if (!Q_stricmp(Info_ValueForKey(dc_botInfos[n], "name"), name)) {
            return dc_botInfos[n];
        }
    }
    return NULL;
}
