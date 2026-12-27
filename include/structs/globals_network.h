#ifndef STRUCTS_GLOBALS_NETWORK_H
#define STRUCTS_GLOBALS_NETWORK_H

/*
 * Globals of network. A struct has the fields that the code reads and writes; the rest is unknown.
 */

#include "common.h"
#include "vu0.h"

struct Moby;

/* `game_camera_mp`. */
struct GameCameraMp {
    /* 0x000 */ u8 unk_00[0x140];
    /* 0x140 */ f32 x;
    /* 0x144 */ f32 y;
    /* 0x148 */ f32 pos_z;
    /* 0x14C */ u8 unk_14C[0x4];
    /* 0x150 */ f32 rotation;
    /* 0x154 */ f32 pitch;
    /* 0x158 */ f32 yaw;
    /* 0x15C */ u8 unk_15C[0x4];
    /* 0x160 */ f32 forward;
    /* 0x164 */ f32 unk_164;
    /* 0x168 */ u8 unk_168[0x8];
    /* 0x170 */ f32 right;
    /* 0x174 */ f32 unk_174;
    /* 0x178 */ u8 unk_178[0x8];
    /* 0x180 */ f32 unk_180;
    /* 0x184 */ f32 unk_184;
};

/* One entry of the lists of `guber_owned_used_lists`. */
struct GuberOwnedNode {
    /* 0x00 */ u32 key;
    /* 0x04 */ struct GuberOwnedNode *next;
    /* 0x08 */ void *prev;
    /* 0x0C */ void *unk_0C;
};

/* `guber_owned_used_lists`. */
struct GuberOwnedUsedLists {
    /* 0x00 */ u32 key;
    /* 0x04 */ struct GuberOwnedNode *next;
    /* 0x08 */ void *prev;
    /* 0x0C */ void *unk_0C;
    /* 0x10 */ u8 unk_10[0x10];
    /* 0x20 */ void *unk_20[8];
};

/* `message_text_ids`. */
struct MessageTextIds {
    /* 0x00 */ s32 unk_00[38];
};

/* `morph_beam_points_mp`. */
struct MorphBeamPointsMp {
    /* 0x00 */ vu0_v4 pos;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0xA0];
};

/* `net_in_pending_list`. */
struct NetInPendingList {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 unk_0C[0x78];
    /* 0x84 */ void *msg;
};

/* `net_units`. */
struct NetUnits {
    /* 0x00 */ s32 uid;
    /* 0x04 */ u8 unk_04[0x14];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ struct Moby *obj;
    /* 0x20 */ u8 unk_20[0x10];
    /* 0x30 */ u8 owned;
    /* 0x31 */ u8 active;
    /* 0x32 */ u8 unk_32[0xA];
    /* 0x3C */ s32 owner;
    /* 0x40 */ u8 unk_40[0x4];
};

/* `unit_groups`. */
struct UnitGroups {
    /* 0x00 */ s32 id;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 data[10];
};

/* `mp_game_option_descriptors`. */
struct MpGameOptionDescriptors {
    /* 0x00 */ s32 option;
    /* 0x04 */ s32 state;
    /* 0x08 */ s32 mask;
    /* 0x0C */ u8 server_filter;
    /* 0x0D */ u8 unk_0D[0x3];
};

/* `mp_lobby_context`, the data at 0x38, the data at 0x404. */
struct MpLobbyContextClanEntries {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ void **unk_08;
};

/* `mp_lobby_context`, the data at 0x38. */
struct MpLobbyContextClan {
    /* 0x000 */ s32 clan_id;
    /* 0x004 */ u8 clan_name[48];
    /* 0x034 */ u8 is_leader;
    /* 0x035 */ u8 unk_35[0x387];
    /* 0x3BC */ u8 unk_3BC;
    /* 0x3BD */ u8 unk_3BD[0x2F];
    /* 0x3EC */ u8 unk_3EC;
    /* 0x3ED */ u8 unk_3ED[0x3];
    /* 0x3F0 */ s32 unk_3F0;
    /* 0x3F4 */ u8 unk_3F4;
    /* 0x3F5 */ u8 unk_3F5[0x7];
    /* 0x3FC */ s32 unk_3FC;
    /* 0x400 */ u8 unk_400[0x4];
    /* 0x404 */ struct MpLobbyContextClanEntries entries[1];
};

/* `mp_lobby_context`, the data at 0x30. */
struct MpLobbyContextAccount {
    /* 0x000 */ s32 unk_00;
    /* 0x004 */ u8 unk_04[0x24];
    /* 0x028 */ s32 location;
    /* 0x02C */ u8 unk_2C;
    /* 0x02D */ u8 unk_2D[0x3F];
    /* 0x06C */ s32 error;
    /* 0x070 */ u8 unk_70[0xC0];
    /* 0x130 */ s32 unk_130;
};

/* `mp_lobby_context`, the data at 0x4C. */
struct MpLobbyContextChannels {
    /* 0x000 */ s32 id;
    /* 0x004 */ u8 unk_04[0x195];
    /* 0x199 */ u8 pending;
    /* 0x19A */ u8 unk_19A[0x2];
};

/* `mp_lobby_context`, the data at 0x50. */
struct MpLobbyContextConnection {
    /* 0x00 */ u8 unk_00[0x11];
    /* 0x11 */ u8 name[131];
    /* 0x94 */ s32 unk_94;
    /* 0x98 */ u8 unk_98;
    /* 0x99 */ u8 unk_99[0x4];
    /* 0x9D */ u8 unk_9D;
    /* 0x9E */ u8 unk_9E[0x2];
};

/* `mp_lobby_context`, the data at 0x78, the data at 0x14. */
struct MpLobbyContextCitiesList {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ s32 count;
    /* 0x08 */ void **items;
};

/* `mp_lobby_context`, the data at 0x78. */
struct MpLobbyContextCities {
    /* 0x00 */ u8 pending;
    /* 0x01 */ u8 unk_01[0x7];
    /* 0x08 */ s32 revision;
    /* 0x0C */ u8 unk_0C[0x1];
    /* 0x0D */ u8 available;
    /* 0x0E */ u8 unk_0E[0x6];
    /* 0x14 */ struct MpLobbyContextCitiesList list;
};

/* `mp_lobby_context`, the data at 0x40, the data at 0x28. */
struct MpLobbyContextIgnoreListItems {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ s32 count;
    /* 0x08 */ void **entries;
};

/* `mp_lobby_context`, the data at 0x40. */
struct MpLobbyContextIgnoreList {
    /* 0x00 */ u8 active;
    /* 0x01 */ u8 unk_01[0x3];
    /* 0x04 */ s32 current_group;
    /* 0x08 */ u8 pending;
    /* 0x09 */ u8 unk_09[0x7];
    /* 0x10 */ s32 revision;
    /* 0x14 */ u8 unk_14[0x14];
    /* 0x28 */ struct MpLobbyContextIgnoreListItems items[1];
};

/* `mp_lobby_context`, the data at 0x34, the data at 0x28. */
struct MpLobbyContextBuddiesEntries {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ s32 count;
    /* 0x08 */ void **items;
};

/* `mp_lobby_context`, the data at 0x34. */
struct MpLobbyContextBuddies {
    /* 0x00 */ u8 active;
    /* 0x01 */ u8 unk_01[0x3];
    /* 0x04 */ s32 cur;
    /* 0x08 */ u8 busy;
    /* 0x09 */ u8 unk_09[0x7];
    /* 0x10 */ s32 serial;
    /* 0x14 */ u8 unk_14[0x14];
    /* 0x28 */ struct MpLobbyContextBuddiesEntries entries[1];
};

/* `mp_lobby_context`. */
struct MpLobbyContext {
    /* 0x00 */ u8 unk_00[0x1];
    /* 0x01 */ u8 pending;
    /* 0x02 */ u8 unk_02[0x6];
    /* 0x08 */ s32 started_at;
    /* 0x0C */ u8 unk_0C[0x4];
    /* 0x10 */ s32 error;
    /* 0x14 */ s32 first_error;
    /* 0x18 */ u8 unk_18[0x4];
    /* 0x1C */ u8 pumping;
    /* 0x1D */ u8 unk_1D[0x3];
    /* 0x20 */ void *chat_message_handler;
    /* 0x24 */ u8 unk_24[0xC];
    /* 0x30 */ struct MpLobbyContextAccount *account;
    /* 0x34 */ struct MpLobbyContextBuddies *buddies;
    /* 0x38 */ struct MpLobbyContextClan *clan;
    /* 0x3C */ void *games;
    /* 0x40 */ struct MpLobbyContextIgnoreList *ignore_list;
    /* 0x44 */ void *ladder;
    /* 0x48 */ void *accounts;
    /* 0x4C */ struct MpLobbyContextChannels *channels;
    /* 0x50 */ struct MpLobbyContextConnection *connection;
    /* 0x54 */ u8 *news;
    /* 0x58 */ u8 unk_58[0x18];
    /* 0x70 */ void *browser;
    /* 0x74 */ u8 unk_74[0x4];
    /* 0x78 */ struct MpLobbyContextCities *cities;
};

/* `mp_match_rules`. */
struct MpMatchRules {
    /* 0x00 */ s32 game_mode_;
    /* 0x04 */ s32 rules_set;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 option22;
    /* 0x10 */ u8 unk_10[0x10];
    /* 0x20 */ s32 join_message;
};

/* `mp_message_box_left_button_x`. */
struct MpMessageBoxLeftButtonX {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ f32 unk_04;
};

/* `mp_network_state`. */
struct MpNetworkState {
    /* 0x000 */ s32 unk_00;
    /* 0x004 */ s32 connection;
    /* 0x008 */ s32 client;
    /* 0x00C */ s32 local_count;
    /* 0x010 */ s32 handle;
    /* 0x014 */ s32 level;
    /* 0x018 */ s32 team;
    /* 0x01C */ s32 skin;
    /* 0x020 */ s8 key[17];
    /* 0x031 */ u8 unk_31[0x3];
    /* 0x034 */ s32 account;
    /* 0x038 */ s32 clan_id;
    /* 0x03C */ u8 unk_3C[0x22];
    /* 0x05E */ s8 name[18];
    /* 0x070 */ s32 city_id;
    /* 0x074 */ u8 unk_74[0x4];
    /* 0x078 */ s32 channel_id;
    /* 0x07C */ s32 city_id_7C;
    /* 0x080 */ u8 clan_tag;
    /* 0x081 */ u8 unk_81[0x7];
    /* 0x088 */ f32 rating_a[8];
    /* 0x0A8 */ u8 unk_A8[0x2];
    /* 0x0AA */ u8 split_screen;
    /* 0x0AB */ u8 unk_AB[0x1];
    /* 0x0AC */ s32 unk_AC;
    /* 0x0B0 */ u8 unk_B0[0x8];
    /* 0x0B8 */ u8 unk_B8;
    /* 0x0B9 */ u8 unk_B9[0x3];
    /* 0x0BC */ u8 unk_BC;
    /* 0x0BD */ u8 unk_BD;
    /* 0x0BE */ u8 unk_BE[0x40];
    /* 0x0FE */ u8 password[34];
    /* 0x120 */ s32 state;
    /* 0x124 */ u8 unk_124[0x4];
    /* 0x128 */ s32 time;
    /* 0x12C */ s32 client_count;
    /* 0x130 */ s32 player_count;
    /* 0x134 */ s32 max_players;
    /* 0x138 */ s32 reserved_a;
    /* 0x13C */ s32 reserved_b;
    /* 0x140 */ s32 initial_a;
    /* 0x144 */ s32 initial_b;
    /* 0x148 */ s32 clients[8];
    /* 0x168 */ u8 host;
    /* 0x169 */ u8 changed;
    /* 0x16A */ u8 unk_16A[0x2];
    /* 0x16C */ s32 host_client;
    /* 0x170 */ s32 offline;
    /* 0x174 */ s32 game_type;
    /* 0x178 */ u8 reset;
    /* 0x179 */ u8 unk_179[0x3];
    /* 0x17C */ s32 game_flag;
    /* 0x180 */ u8 online;
    /* 0x181 */ u8 flag;
    /* 0x182 */ u8 unk_182[0x1A];
    /* 0x19C */ s32 unk_19C;
    /* 0x1A0 */ u8 unk_1A0[0xD4];
    /* 0x274 */ s32 unk_274;
    /* 0x278 */ u8 unk_278[0x34];
    /* 0x2AC */ s32 unk_2AC;
    /* 0x2B0 */ u8 unk_2B0[0x10];
    /* 0x2C0 */ s32 disconnected;
    /* 0x2C4 */ s32 port;
    /* 0x2C8 */ u8 connect_mode;
    /* 0x2C9 */ u8 network_flag;
    /* 0x2CA */ u8 unk_2CA[0x2];
    /* 0x2CC */ s32 unk_2CC;
    /* 0x2D0 */ u8 unk_2D0[0x4];
    /* 0x2D4 */ s32 request_status;
    /* 0x2D8 */ s32 update_status;
    /* 0x2DC */ s32 error;
    /* 0x2E0 */ s32 errors;
    /* 0x2E4 */ u8 active;
    /* 0x2E5 */ u8 unk_2E5;
    /* 0x2E6 */ u8 update_lobby;
    /* 0x2E7 */ u8 unk_2E7[0x1];
    /* 0x2E8 */ s32 real_time;
    /* 0x2EC */ s32 leave_flag;
    /* 0x2F0 */ u8 unk_2F0[0x18C];
    /* 0x47C */ u8 report_player;
    /* 0x47D */ u8 unk_47D[0x3];
    /* 0x480 */ s32 player_time;
    /* 0x484 */ u8 report_world;
    /* 0x485 */ u8 unk_485[0x3];
    /* 0x488 */ s32 world_time;
    /* 0x48C */ s8 unk_48C[20];
    /* 0x4A0 */ s32 world;
    /* 0x4A4 */ s32 players;
    /* 0x4A8 */ s8 unk_4A8[64];
    /* 0x4E8 */ u8 stats[256];
    /* 0x5E8 */ s32 unk_5E8;
    /* 0x5EC */ s32 unk_5EC;
    /* 0x5F0 */ s32 unk_5F0;
    /* 0x5F4 */ s32 options;
    /* 0x5F8 */ s32 unk_5F8;
    /* 0x5FC */ s32 unk_5FC;
    /* 0x600 */ s32 unk_600;
    /* 0x604 */ s32 room_options;
    /* 0x608 */ s32 status;
    /* 0x60C */ u8 pending;
    /* 0x60D */ u8 unk_60D[0x3];
    /* 0x610 */ s32 unk_610;
    /* 0x614 */ u8 unk_614;
    /* 0x615 */ u8 unk_615[0x3];
    /* 0x618 */ void *destination;
    /* 0x61C */ s32 unk_61C;
    /* 0x620 */ u8 unk_620;
    /* 0x621 */ u8 unk_621[0x3];
    /* 0x624 */ s32 unk_624;
    /* 0x628 */ u8 unk_628;
    /* 0x629 */ u8 unk_629[0x3];
    /* 0x62C */ s32 unk_62C;
    /* 0x630 */ u8 waiting_for_answer;
    /* 0x631 */ u8 unk_631[0x3];
    /* 0x634 */ s32 join_error;
    /* 0x638 */ s16 map_option;
    /* 0x63A */ u8 unk_63A[0x2];
    /* 0x63C */ s32 flags;
    /* 0x640 */ s32 request_clients[8];
    /* 0x660 */ s32 request_states[8];
    /* 0x680 */ s32 update_pending;
    /* 0x684 */ s32 update_state;
    /* 0x688 */ s32 update_index;
    /* 0x68C */ s32 last_message[8];
    /* 0x6AC */ u8 host_silent;
    /* 0x6AD */ u8 slot_by_client[8];
    /* 0x6B5 */ u8 unk_6B5[0xFB];
    /* 0x7B0 */ s32 last_state[8];
    /* 0x7D0 */ s32 last_host;
    /* 0x7D4 */ u8 reliable;
    /* 0x7D5 */ u8 unk_7D5[8];
    /* 0x7DD */ u8 unk_7DD[0x80];
    /* 0x85D */ u8 notice_pending;
    /* 0x85E */ u8 unk_85E[0x6];
    /* 0x864 */ u8 notice_kind;
    /* 0x865 */ u8 unk_865[0x3];
    /* 0x868 */ s32 unk_868;
    /* 0x86C */ u8 unk_86C[0x8];
    /* 0x874 */ void *data;
    /* 0x878 */ u8 unk_878[0x403];
    /* 0xC7B */ u8 unk_C7B;
};

/* `mp_player_table`, the data at 0x2558, the data at 0x4. */
struct MpPlayerTableUnk2558Unk04 {
    /* 0x00 */ u8 unk_00[0x40];
    /* 0x40 */ s32 unk_40;
};

/* `mp_player_table`, the data at 0x2558. */
struct MpPlayerTableUnk2558 {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ struct MpPlayerTableUnk2558Unk04 *unk_04;
};

/* `mp_player_table`, the data at 0x2528. */
struct MpPlayerTableUnk2528 {
    /* 0x000 */ u8 unk_00[0x2D0];
    /* 0x2D0 */ f32 *pos;
    /* 0x2D4 */ u8 unk_2D4[0x4];
    /* 0x2D8 */ void *unk_2D8;
};

/* `mp_player_table`. */
struct MpPlayerTable {
    /* 0x0000 */ u8 unk_00[0x14];
    /* 0x0014 */ void *unk_14;
    /* 0x0018 */ u8 unk_18[0x19CC];
    /* 0x19E4 */ u8 unk_19E4;
    /* 0x19E5 */ u8 unk_19E5[0x1];
    /* 0x19E6 */ u8 unk_19E6;
    /* 0x19E7 */ u8 unk_19E7[0x2D];
    /* 0x1A14 */ u8 unk_1A14;
    /* 0x1A15 */ u8 unk_1A15[0xAB4];
    /* 0x24C9 */ u8 player;
    /* 0x24CA */ u8 unk_24CA[0x52];
    /* 0x251C */ void *unk_251C;
    /* 0x2520 */ u8 unk_2520[0x4];
    /* 0x2524 */ f32 *pos;
    /* 0x2528 */ struct MpPlayerTableUnk2528 *unk_2528;
    /* 0x252C */ u8 unk_252C[0x4];
    /* 0x2530 */ u8 *unk_2530;
    /* 0x2534 */ u8 unk_2534[0x10];
    /* 0x2544 */ s32 unk_2544;
    /* 0x2548 */ s32 team;
    /* 0x254C */ u8 unk_254C[0xC];
    /* 0x2558 */ struct MpPlayerTableUnk2558 *unk_2558;
};

/* `mp_score_table`, the data at 0x20C, the data at 0x88. */
struct MpScoreTableTblArr {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01[0x3];
};

/* `mp_score_table`, the data at 0x20C. */
struct MpScoreTableTbl {
    /* 0x000 */ s32 nodes[8];
    /* 0x020 */ s32 second_nodes[8];
    /* 0x040 */ s32 unk_40[8];
    /* 0x060 */ s32 unk_60[8];
    /* 0x080 */ u8 unk_80[0x4];
    /* 0x084 */ s32 arr_index;
    /* 0x088 */ s32 arr[8];
    /* 0x0A8 */ s32 unk_A8[8];
    /* 0x0C8 */ s32 unk_C8[8];
    /* 0x0E8 */ s32 unk_E8[8];
    /* 0x108 */ f32 unk_108[8];
    /* 0x128 */ f32 unk_128[8];
    /* 0x148 */ f32 unk_148[8];
    /* 0x168 */ s32 counter;
};

/* `mp_score_table`, the data at 0x210. */
struct MpScoreTableUnk210 {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
};

/* `mp_score_table`, the data at 0x214. */
struct MpScoreTableUnk214 {
    /* 0x000 */ s32 idx[64];
    /* 0x100 */ u8 unk_100[0x4];
    /* 0x104 */ s32 unk_104;
    /* 0x108 */ s32 unk_108;
};

/* `mp_score_table`, the data at 0x18. */
struct MpScoreTableUnk18 {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ u16 unk_02;
};

/* `mp_score_table`, the data at 0x1AC. */
struct MpScoreTableUnk1AC {
    /* 0x00 */ s32 killer;
    /* 0x04 */ s32 victim;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
};

/* `mp_score_table`. */
struct MpScoreTable {
    /* 0x000 */ s32 unk_00;
    /* 0x004 */ s32 unk_04;
    /* 0x008 */ s32 unk_08;
    /* 0x00C */ s32 unk_0C;
    /* 0x010 */ s32 unk_10;
    /* 0x014 */ s32 unk_14;
    /* 0x018 */ struct MpScoreTableUnk18 unk_18;
    /* 0x01C */ u8 unk_1C[0x1C];
    /* 0x038 */ u8 unk_38[8];
    /* 0x040 */ u8 unk_40[8];
    /* 0x048 */ u8 unk_48[8];
    /* 0x050 */ u8 unk_50[8];
    /* 0x058 */ f32 unk_58[8];
    /* 0x078 */ u8 unk_78[0x8];
    /* 0x080 */ struct MpScoreTableTbl *unk_80;
    /* 0x084 */ u8 unk_84[0x10C];
    /* 0x190 */ s32 unk_190;
    /* 0x194 */ u8 unk_194[0x4];
    /* 0x198 */ s16 unk_198[58];
    /* 0x20C */ struct MpScoreTableTbl *tbl;
    /* 0x210 */ struct MpScoreTableUnk210 *unk_210;
    /* 0x214 */ struct MpScoreTableUnk214 *unk_214;
    /* 0x218 */ s32 *unk_218;
    /* 0x21C */ s32 *unk_21C;
};

/* `mp_stats_definitions`. */
struct MpStatsDefinitions {
    /* 0x00 */ s32 stat_id;
    /* 0x04 */ s32 text_id;
    /* 0x08 */ u8 unk_08[0x4];
    /* 0x0C */ s32 type;
};

/* `mp_stats_unlock_sequence`. */
struct MpStatsUnlockSequence {
    /* 0x00 */ s32 sequence[6];
};

/* `mp_transfer_arena`. */
struct MpTransferArena {
    /* 0x00 */ s32 base;
    /* 0x04 */ s32 size;
    /* 0x08 */ u8 unk_08[0x28];
    /* 0x30 */ s32 cursor;
    /* 0x34 */ s32 count;
};

#endif
