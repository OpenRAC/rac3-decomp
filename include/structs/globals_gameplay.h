#ifndef STRUCTS_GLOBALS_GAMEPLAY_H
#define STRUCTS_GLOBALS_GAMEPLAY_H

/*
 * Globals of gameplay. A struct has the fields that the code reads and writes; the rest is unknown.
 */

#include "version.h"
#include "common.h"
#include "vu0.h"

struct DmeConnection;
struct Moby;

/* `D_L07_001DE6F4_sdata`. */
struct DL07001DE6F4Sdata {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ u8 unk_04[0x4];
};

/* `annihilation_camera`. */
struct AnnihilationCamera {
    /* 0x000 */ vu0_v4 x;
    /* 0x010 */ u8 unk_10[0x10];
    /* 0x020 */ f32 scale;
    /* 0x024 */ u8 unk_24[0x4];
    /* 0x028 */ s32 timer;
    /* 0x02C */ s32 state;
    /* 0x030 */ u8 unk_30[0x10];
    /* 0x040 */ f32 unk_40;
    /* 0x044 */ u8 unk_44[0x4];
    /* 0x048 */ s32 unk_48;
    /* 0x04C */ u8 unk_4C[0xF8];
    /* 0x144 */ void *moby;
    /* 0x148 */ s32 count;
    /* 0x14C */ u8 unk_14C[0x234];
    /* 0x380 */ vu0_v4 direction;
    /* 0x390 */ u8 unk_390[0xD0];
};

/* `annihilation_item_table`. */
struct AnnihilationItemTable {
    /* 0x00 */ u8 unk_00[0x1];
    /* 0x01 */ u8 upgraded;
    /* 0x02 */ u8 unk_02[0x36];
    /* 0x38 */ u16 icon;
    /* 0x3A */ u8 unk_3A[0x4A];
    /* 0x84 */ u16 unk_84;
    /* 0x86 */ u8 unk_86[0x4];
    /* 0x8A */ u16 unk_8A;
    /* 0x8C */ u8 unk_8C[0x64];
};

/* `area_table`, the data at 0x20. */
struct AreaTablePaths {
    /* 0x00 */ u8 unk_00[0x12];
    /* 0x12 */ s16 count;
    /* 0x14 */ u8 unk_14[0xC];
    /* 0x20 */ s32 *ids;
    /* 0x24 */ u8 unk_24[0xC];
};

/* `area_table`. */
struct AreaTable {
    /* 0x00 */ s32 count;
    /* 0x04 */ u8 unk_04[0x1C];
    /* 0x20 */ struct AreaTablePaths paths[1];
};

/* `arena_challenge_table`. */
struct ArenaChallengeTable {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ u8 *rows;
    /* 0x08 */ u8 unk_08[0x4];
    /* 0x0C */ u8 unk_0C;
    /* 0x0D */ u8 unk_0D[0x3];
};

/* `arena_roulette_weapons`. */
struct ArenaRouletteWeapons {
    /* 0x00 */ s32 idx;
    /* 0x04 */ u8 count;
    /* 0x05 */ u8 unk_05[0x3];
};

/* `bolt_coin_kinds`. */
struct BoltCoinKinds {
    /* 0x00 */ f32 scale;
    /* 0x04 */ f32 up_offset;
    /* 0x08 */ f32 axis_offset;
    /* 0x0C */ f32 pitch;
    /* 0x10 */ f32 spin_step;
    /* 0x14 */ f32 angle;
    /* 0x18 */ s32 bolts;
};

/* `bomb_fireball_end_colors`. */
struct BombFireballEndColors {
    /* 0x00 */ s32 unk_00[6];
};

/* `boss_route_legs`. */
struct BossRouteLegs {
    /* 0x00 */ s8 index;
    /* 0x01 */ s8 list_index;
    /* 0x02 */ s8 entry;
    /* 0x03 */ s8 exit;
    /* 0x04 */ s8 index_4;
    /* 0x05 */ u8 unk_05;
    /* 0x06 */ u8 unk_06;
    /* 0x07 */ u8 unk_07;
};

/* `camera_transform_megabot`. */
struct CameraTransformMegabot {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ u8 unk_24[0x4];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
};

/* `challenge_table`. */
struct ChallengeTable {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ u8 unk_02[0x2];
    /* 0x04 */ void *unk_04;
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09[0x3];
    /* 0x0C */ s32 prize;
    /* 0x10 */ u8 unk_10[0x4];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 owned_index;
    /* 0x1C */ u8 mask;
    /* 0x1D */ u8 condition;
    /* 0x1E */ u8 unk_1E[0x2];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 unk_24[0x4];
};

/* `charge_orb_arcs`. */
struct ChargeOrbArcs {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ u8 unk_10[0x40];
};

/* `cheat_big_clank`. */
struct CheatBigClank {
    /* 0x00 */ u8 unk_00[0x1];
    /* 0x01 */ u8 unk_01;
};

/* `checkpoint_saved_record`. */
struct CheckpointSavedRecord {
    /* 0x000 */ s32 valid;
    /* 0x004 */ u8 unk_04[0xC];
    /* 0x010 */ vu0_q unk_10;
    /* 0x020 */ vu0_q unk_20;
    /* 0x030 */ s32 unk_30;
    /* 0x034 */ s32 unk_34;
    /* 0x038 */ s32 unk_38;
    /* 0x03C */ u8 unk_3C;
    /* 0x03D */ u8 unk_3D;
    /* 0x03E */ u8 unk_3E;
    /* 0x03F */ u8 unk_3F;
    /* 0x040 */ u8 unk_40;
    /* 0x041 */ u8 unk_41;
    /* 0x042 */ u8 unk_42[0x2];
    /* 0x044 */ f32 unk_44;
    /* 0x048 */ f32 unk_48;
    /* 0x04C */ f32 unk_4C;
    /* 0x050 */ f32 unk_50;
    /* 0x054 */ s32 unk_54;
    /* 0x058 */ u8 unk_58[0x4];
    /* 0x05C */ s32 unk_5C;
    /* 0x060 */ u8 unk_60[0x404];
    /* 0x464 */ u8 arr[1];
    /* 0x465 */ u8 unk_465[0x7FF];
    /* 0xC64 */ s32 unk_C64;
    /* 0xC68 */ s32 unk_C68;
    /* 0xC6C */ u8 unk_C6C[0x4];
};

/* `coil_lightning_rays`. */
struct CoilLightningRays {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 unk_0C[0x4];
    /* 0x10 */ s32 owner;
    /* 0x14 */ f32 length;
    /* 0x18 */ s32 frames_left;
    /* 0x1C */ s32 frames_total;
    /* 0x20 */ f32 f32_;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2C;
};

/* `coll_output_megabot`. */
struct CollOutputMegabot {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ u8 *moby;
    /* 0x1C */ u8 unk_1C[0x4];
    /* 0x20 */ vu0_v4 pos;
};

/* `coll_result`, the data at 0x40. */
struct CollResultNormal {
    /* 0x00 */ f32 unk_00[4];
};

/* `coll_result`: what the last collision test hit. */
struct CollResult {
    /* 0x00 */ s32 mesh;
    /* 0x04 */ void *joint_places;
    /* 0x08 */ void *posed_mobys;
    /* 0x0C */ s32 next_posed_moby; /* 0 to 7 */
    /* 0x10 */ s32 flags; /* goes up by one with each test; with bit 31 set nothing is ever hit */
    /* 0x14 */ s32 next_hit; /* damage_queue_entries is a ring, this one is used next */
    /* 0x18 */ struct Moby *moby;
    /* 0x1C */ s32 surface; /* above 0: the triangle that was hit, its low 5 bits are the material (0x1F is none) */
    /* 0x20 */ vu0_v4 pos;
    /* 0x30 */ vu0_v4 corrected;
    /* 0x40 */ vu0_v4 normal;
};

/* `consistency_check_config`. */
struct ConsistencyCheckConfig {
    /* 0x000 */ s32 first;
    /* 0x004 */ s32 second;
    /* 0x008 */ u8 unk_08[0x4];
    /* 0x00C */ s32 w[192];
};

/* `cuboid_table`. */
struct CuboidTable {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x10];
    /* 0x30 */ vu0_q pos;
    /* 0x40 */ u8 unk_40[0x30];
    /* 0x70 */ f32 angles_x;
    /* 0x74 */ f32 unk_74;
    /* 0x78 */ f32 unk_78;
    /* 0x7C */ u8 unk_7C[0x4];
};

/* `cuboids`. */
struct Cuboids {
    /* 0x00 */ u8 unk_00[48];
    /* 0x30 */ vu0_v4 pos;
    /* 0x40 */ u8 unk_40[0x30];
    /* 0x70 */ vu0_q rot;
};

/* `disc_toc_mp`, the data at 0xC80. */
struct DiscTocMpUnkC80 {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
};

/* `disc_toc_mp`, the data at 0xC50. */
struct DiscTocMpUnkC50 {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
};

/* `disc_toc_mp`. */
struct DiscTocMp {
    /* 0x0000 */ u8 unk_00[0x64C];
    /* 0x064C */ s32 unk_64C;
    /* 0x0650 */ u8 unk_650[0x20];
    /* 0x0670 */ s32 unk_670;
    /* 0x0674 */ s32 unk_674;
    /* 0x0678 */ u8 unk_678[0x1C];
    /* 0x0694 */ s32 base;
    /* 0x0698 */ u8 unk_698[0x5B8];
    /* 0x0C50 */ struct DiscTocMpUnkC50 unk_C50[6 + DISC_TOC_SHIFT / 8];
    /* 0x0C80 */ struct DiscTocMpUnkC80 unk_C80[13];
    /* 0x0CE8 */ u8 unk_CE8[0x3C6C];
    /* 0x4954 */ s32 asset_base;
    /* 0x4958 */ u8 unk_4958[0x20D8];
    /* 0x6A30 */ s32 image_offset;
    /* 0x6A34 */ s32 image_size;
    /* 0x6A38 */ u8 unk_6A38[0xF6C];
    /* 0x79A4 */ s32 unk_79A4;
    /* 0x79A8 */ u8 unk_79A8[0x8];
    /* 0x79B0 */ s32 unk_79B0;
    /* 0x79B4 */ s32 unk_79B4;
    /* 0x79B8 */ u8 unk_79B8[0x8];
    /* 0x79C0 */ s32 unk_79C0;
    /* 0x79C4 */ s32 unk_79C4;
};

/* `dme_cycle_clock`. */
struct DmeCycleClock {
    /* 0x00 */ u32 seconds;
    /* 0x04 */ u32 cycles;
    /* 0x08 */ u32 microseconds;
    /* 0x0C */ u32 previous;
};

/* `dme_server_api`. */
struct DmeServerApi {
    /* 0x00 */ void *open;
    /* 0x04 */ void *get_code;
    /* 0x08 */ void *get_data;
    /* 0x0C */ void *initialize;
    /* 0x10 */ void *shutdown;
    /* 0x14 */ void *stop_discovery;
    /* 0x18 */ void *start_discovery;
    /* 0x1C */ void *disconnect;
    /* 0x20 */ void *disconnect_all;
    /* 0x24 */ void *poll;
    /* 0x28 */ void *poll_discovery;
    /* 0x2C */ void *poll_all;
    /* 0x30 */ void *send_app;
    /* 0x34 */ void *unsupported;
    /* 0x38 */ void *probe;
    /* 0x3C */ void *queue_usage;
    /* 0x40 */ void *get_local_address;
    /* 0x44 */ void *get_interface_address;
    /* 0x48 */ void *resolve;
    /* 0x4C */ void *get_address;
    /* 0x50 */ void *configure;
    /* 0x54 */ void *statistics;
    /* 0x58 */ void *set_flush_interval;
    /* 0x5C */ void *set_aggregation_time;
    /* 0x60 */ void *defaults;
    /* 0x64 */ void *clear_option;
    /* 0x68 */ void *idle;
    /* 0x6C */ void *get_socket_handle;
};

/* `dme_session_api`, the data at 0x52D0. */
struct DmeSessionApiUnk52D0 {
    /* 0x00 */ s32 offset;
    /* 0x04 */ s32 size;
    /* 0x08 */ s32 count;
    /* 0x0C */ s32 group;
    /* 0x10 */ u8 name[16];
};

/* `dme_session_api`, the data at 0xD2D0. */
struct DmeSessionApiGroups {
    /* 0x000 */ s32 size;
    /* 0x004 */ s32 count;
    /* 0x008 */ u8 name[32];
    /* 0x028 */ void *unk_28[64];
    /* 0x128 */ s32 offsets[64];
};

/* `dme_session_api`. */
struct DmeSessionApi {
    /* 0x0000 */ u8 unk_00[0xCC];
    /* 0x00CC */ s32 group_index;
    /* 0x00D0 */ s32 registered_fields;
    /* 0x00D4 */ s32 counter;
    /* 0x00D8 */ s32 count;
    /* 0x00DC */ s32 object_limit;
    /* 0x00E0 */ void *session_data;
    /* 0x00E4 */ u32 last_ping;
    /* 0x00E8 */ struct DmeConnection *connection;
    /* 0x00EC */ s32 leaving;
    /* 0x00F0 */ u8 unk_F0[0x4];
    /* 0x00F4 */ void *leave_user;
    /* 0x00F8 */ void *on_client;
    /* 0x00FC */ void *client_user;
    /* 0x0100 */ void *on_host_change;
    /* 0x0104 */ void *host_user;
    /* 0x0108 */ s32 running;
    /* 0x010C */ s32 count_10C;
    /* 0x0110 */ s8 states[4096];
    /* 0x1110 */ void *objects[4096];
    /* 0x5110 */ u32 first[16];
    /* 0x5150 */ u32 second[16];
    /* 0x5190 */ u32 third[16];
    /* 0x51D0 */ void *ids[64];
    /* 0x52D0 */ struct DmeSessionApiUnk52D0 unk_52D0[1024];
    /* 0xD2D0 */ struct DmeSessionApiGroups groups[16];
    /* 0xF550 */ u8 unk_F550[0x80];
    /* 0xF5D0 */ s32 relay_via_host[256];
};

/* `dme_socket_api`. */
struct DmeSocketApi {
    /* 0x00 */ void *get_code;
    /* 0x04 */ void *get_data;
    /* 0x08 */ void *init;
    /* 0x0C */ void *shutdown;
    /* 0x10 */ void *default_options;
    /* 0x14 */ void *connect;
    /* 0x18 */ void *close;
    /* 0x1C */ void *send;
    /* 0x20 */ void *send_to;
    /* 0x24 */ void *query_endpoint;
    /* 0x28 */ void *receive;
    /* 0x2C */ void *receive_from;
    /* 0x30 */ void *read_endpoint;
    /* 0x34 */ void *peek;
    /* 0x38 */ void *get_address;
    /* 0x3C */ void *get_interface_address;
    /* 0x40 */ void *resolve;
    /* 0x44 */ void *get_socket_address;
    /* 0x48 */ void *statistics;
    /* 0x4C */ void *reset;
    /* 0x50 */ void *get_handle;
    /* 0x54 */ void *get_port;
    /* 0x58 */ void *is_ready;
    /* 0x5C */ void *poll;
    /* 0x60 */ void *start_dns;
};

/* `dme_transport_api`. */
struct DmeTransportApi {
    /* 0x00 */ void *get_data;
    /* 0x04 */ void *create;
    /* 0x08 */ void *release;
    /* 0x0C */ void *resize_queue;
    /* 0x10 */ void *set_xml_budget;
    /* 0x14 */ void *get_queue_size;
    /* 0x18 */ void *get_xml_budget;
    /* 0x1C */ void *get_queue_usage;
    /* 0x20 */ void *discover;
    /* 0x24 */ void *get_public_address;
    /* 0x28 */ void *get_local_address;
    /* 0x2C */ void *get_address;
    /* 0x30 */ void *mark_connected;
    /* 0x34 */ void *connect;
    /* 0x38 */ void *close;
    /* 0x3C */ void *set_peer_index;
    /* 0x40 */ void *send_peer;
    /* 0x44 */ void *send;
    /* 0x48 */ void *broadcast;
    /* 0x4C */ void *receive;
    /* 0x50 */ void *peek;
    /* 0x54 */ void *set_auto_accept;
    /* 0x58 */ u8 unk_58[0x4];
    /* 0x5C */ void *reject;
    /* 0x60 */ void *add_peer;
    /* 0x64 */ void *poll;
    /* 0x68 */ void *refresh;
};

/* `dnas_session`. */
struct DnasSession {
    /* 0x0000 */ u8 host[512];
    /* 0x0200 */ s32 secure;
    /* 0x0204 */ s8 proxy_host[511];
    /* 0x0403 */ s8 unk_403;
    /* 0x0404 */ s32 unk_404;
    /* 0x0408 */ u16 proxy_port;
    /* 0x040A */ u8 unk_40A[0x6];
    /* 0x0410 */ long timeout_ticks;
    /* 0x0418 */ s32 worker_thread;
    /* 0x041C */ s32 timer_thread;
    /* 0x0420 */ s32 worker_stack;
    /* 0x0424 */ s32 unk_424;
    /* 0x0428 */ s32 unk_428;
    /* 0x042C */ u8 unk_42C[0x8];
    /* 0x0434 */ u8 unk_434[66128];
    /* 0x10684 */ u8 result_class;
    /* 0x10685 */ u8 result_detail;
    /* 0x10686 */ u8 result_flags;
    /* 0x10687 */ u8 unk_10687[0x1];
    /* 0x10688 */ unsigned long flags;
    /* 0x10690 */ s32 tagged_request;
    /* 0x10694 */ s32 request;
    /* 0x10698 */ u8 unk_10698[0x1];
    /* 0x10699 */ u8 status;
    /* 0x1069A */ u8 status_1069A;
    /* 0x1069B */ u8 unk_1069B[0x1];
    /* 0x1069C */ u8 *http;
    /* 0x106A0 */ s32 http_size;
    /* 0x106A4 */ u8 *message;
    /* 0x106A8 */ s32 message_size;
    /* 0x106AC */ u8 *packet;
    /* 0x106B0 */ s32 unk_106B0;
    /* 0x106B4 */ s32 state;
    /* 0x106B8 */ s32 retry_flags;
    /* 0x106BC */ s32 unk_106BC;
    /* 0x106C0 */ s32 unk_106C0;
    /* 0x106C4 */ s32 unk_106C4;
    /* 0x106C8 */ s32 status_lock;
    /* 0x106CC */ s32 unk_106CC;
    /* 0x106D0 */ s32 sema;
    /* 0x106D4 */ s32 unk_106D4;
    /* 0x106D8 */ s32 alarm_signal;
    /* 0x106DC */ s32 err;
    /* 0x106E0 */ s32 request_flag;
    /* 0x106E4 */ s32 request_waiters;
    /* 0x106E8 */ s32 followup_waiters;
    /* 0x106EC */ u8 unk_106EC[0x4];
    /* 0x106F0 */ s32 shutting_down;
    /* 0x106F4 */ s32 abort_requested;
    /* 0x106F8 */ s32 timed_out;
    /* 0x106FC */ u8 unk_106FC[0x4];
    /* 0x10700 */ s32 status_10700;
    /* 0x10704 */ s32 result;
    /* 0x10708 */ u8 unk_10708[0x4];
    /* 0x1070C */ s32 arg;
    /* 0x10710 */ void *unk_10710;
    /* 0x10714 */ u8 unk_10714[0x4];
    /* 0x10718 */ void *transport;
    /* 0x1071C */ u8 unk_1071C[0x8];
    /* 0x10724 */ void *unk_10724;
    /* 0x10728 */ u8 unk_10728[0x4];
    /* 0x1072C */ void *unk_1072C;
    /* 0x10730 */ void *unk_10730;
    /* 0x10734 */ s32 unk_10734;
    /* 0x10738 */ s32 err_10738;
    /* 0x1073C */ u8 unk_1073C[0x4];
};

/* `dnas_trust_anchors`. */
struct DnasTrustAnchors {
    /* 0x00 */ u8 *name;
    /* 0x04 */ s32 name_len;
    /* 0x08 */ u8 *key;
    /* 0x0C */ s32 key_len;
    /* 0x10 */ void *decoded_name;
};

/* `duck_v5_slots`. */
struct DuckV5Slots {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ s32 active;
    /* 0x24 */ f32 angle;
    /* 0x28 */ f32 phase;
    /* 0x2C */ u8 unk_2C[0x4];
};

/* `exhibit_fighter_power_levels`. */
struct ExhibitFighterPowerLevels {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01[0x3];
    /* 0x04 */ u8 unk_04;
    /* 0x05 */ u8 unk_05[0x3];
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09[0x3];
    /* 0x0C */ u8 unk_0C;
    /* 0x0D */ u8 unk_0D[0x3];
    /* 0x10 */ u8 unk_10;
    /* 0x11 */ u8 unk_11[0x3];
    /* 0x14 */ f32 outer_color;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 explosion_color;
    /* 0x20 */ s32 particle_color;
    /* 0x24 */ f32 damage;
    /* 0x28 */ f32 power_scale;
    /* 0x2C */ u8 unk_2C[0x4];
};

/* `game_camera_position`, the data at 0x3F0. */
struct GameCameraPositionUnk3F0 {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 target;
    /* 0x08 */ f32 distance;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ void *unk_10;
};

/* `game_camera_position`. */
struct GameCameraPosition {
    /* 0x000 */ u8 unk_00[0x10];
    /* 0x010 */ vu0_q unk_10;
    /* 0x020 */ f32 unk_20;
    /* 0x024 */ u8 unk_24[0x4];
    /* 0x028 */ s32 unk_28;
    /* 0x02C */ s32 unk_2C;
    /* 0x030 */ u8 unk_30[0x20];
    /* 0x050 */ void *unk_50;
    /* 0x054 */ u8 unk_54[0x13C];
    /* 0x190 */ u8 unk_190[0xF4];
    /* 0x284 */ void *unk_284;
    /* 0x288 */ u8 unk_288[0x168];
    /* 0x3F0 */ struct GameCameraPositionUnk3F0 look;
    /* 0x404 */ u8 unk_404[0x5C];
};

/* `guise_talker_spent_record`. */
struct GuiseTalkerSpentRecord {
    /* 0x000 */ u8 unk_00[0x464];
    /* 0x464 */ u8 spent[1];
};

/* `hero_position`. */
struct HeroPosition {
    /* 0x0000 */ vu0_q pos;
    /* 0x0010 */ vu0_v4 previous_pos_10;
    /* 0x0020 */ vu0_v4 position2;
    /* 0x0030 */ u8 unk_30[0x4];
    /* 0x0034 */ s32 joint;
    /* 0x0038 */ u8 unk_38[0x4];
    /* 0x003C */ f32 damage;
    /* 0x0040 */ u8 unk_40[0x4];
    /* 0x0044 */ s32 unk_44;
    /* 0x0048 */ s32 sequence;
    /* 0x004C */ u8 unk_4C[0x4];
    /* 0x0050 */ s32 unk_50;
    /* 0x0054 */ u8 unk_54[0x4];
    /* 0x0058 */ s32 unk_58;
    /* 0x005C */ u8 unk_5C[0x4];
    /* 0x0060 */ s32 unk_60;
    /* 0x0064 */ u8 unk_64[0xC];
    /* 0x0070 */ vu0_v4 position;
    /* 0x0080 */ u8 unk_80[0x5C];
    /* 0x00DC */ s32 unk_DC;
    /* 0x00E0 */ u8 unk_E0[0x94];
    /* 0x0174 */ s16 target_valid;
    /* 0x0176 */ u8 unk_176[0x8];
    /* 0x017E */ s16 unk_17E;
    /* 0x0180 */ u8 unk_180[0x20];
    /* 0x01A0 */ f32 unk_1A0;
    /* 0x01A4 */ u8 unk_1A4[0xC];
    /* 0x01B0 */ f32 unk_1B0;
    /* 0x01B4 */ u8 unk_1B4[0x4];
    /* 0x01B8 */ s32 moby_index;
    /* 0x01BC */ u8 unk_1BC[0x4];
    /* 0x01C0 */ s32 linked_index;
    /* 0x01C4 */ u8 unk_1C4[0x4];
    /* 0x01C8 */ f32 scale;
    /* 0x01CC */ u8 unk_1CC[0x4];
    /* 0x01D0 */ s32 unk_1D0;
    /* 0x01D4 */ u8 unk_1D4[0x4];
    /* 0x01D8 */ f32 scale2;
    /* 0x01DC */ u8 unk_1DC[0x28];
    /* 0x0204 */ f32 radius;
    /* 0x0208 */ u8 unk_208[0x2C];
    /* 0x0234 */ s16 unk_234;
    /* 0x0236 */ u8 unk_236[0x66];
    /* 0x029C */ f32 unk_29C;
    /* 0x02A0 */ u8 unk_2A0[0x3C];
    /* 0x02DC */ void *ground_moby;
    /* 0x02E0 */ u8 unk_2E0[0x10];
    /* 0x02F0 */ s32 linked_index2;
    /* 0x02F4 */ u8 unk_2F4[0x4];
    /* 0x02F8 */ s32 unk_2F8;
    /* 0x02FC */ u8 unk_2FC[0xC];
    /* 0x0308 */ f32 unk_308;
    /* 0x030C */ u8 unk_30C[0xE9C];
    /* 0x11A8 */ s32 unk_11A8;
    /* 0x11AC */ u8 unk_11AC[0xEC];
    /* 0x1298 */ s32 unk_1298;
    /* 0x129C */ u8 unk_129C[0x394];
    /* 0x1630 */ s32 unk_1630;
    /* 0x1634 */ u8 unk_1634[0x3A8];
    /* 0x19DC */ f32 unk_19DC;
    /* 0x19E0 */ u8 unk_19E0[0xB60];
    /* 0x2540 */ struct Moby *moby;
    /* 0x2544 */ s32 state;
    /* 0x2548 */ u8 unk_2548[0x4];
    /* 0x254C */ s32 seat_state;
};

/* `hydra_arc_ends`. */
struct HydraArcEnds {
    /* 0x00 */ f32 radius[4];
};

/* `info_slideshow_pages_mp`. */
struct InfoSlideshowPagesMp {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ s32 type;
    /* 0x1C */ s32 count;
    /* 0x20 */ s32 height;
    /* 0x24 */ s32 duration;
};

/* `info_slideshow_state_mp`. */
struct InfoSlideshowStateMp {
    /* 0x000 */ s32 w[2];
    /* 0x008 */ s32 z;
    /* 0x00C */ u8 unk_0C[0x8];
    /* 0x014 */ s32 unk_14;
    /* 0x018 */ s32 texture_allocation_base;
    /* 0x01C */ s16 image_buffer;
    /* 0x01E */ s16 image_index;
    /* 0x020 */ s16 frame_count;
    /* 0x022 */ s16 page;
    /* 0x024 */ s16 unk_24;
    /* 0x026 */ s16 image_ready;
    /* 0x028 */ s16 state;
    /* 0x02A */ u8 unk_2A[0x2];
    /* 0x02C */ s32 timer;
    /* 0x030 */ u8 unk_30[0x340];
    /* 0x370 */ s32 unk_370;
    /* 0x374 */ s32 unk_374;
    /* 0x378 */ f32 slide;
    /* 0x37C */ f32 unk_37C;
    /* 0x380 */ s32 unk_380;
    /* 0x384 */ f32 unk_384;
    /* 0x388 */ s32 style;
};

/* `input_device_state`, the data at 0x88, the data at 0x0. */
struct InputDeviceStateKeyboardsDevice {
    /* 0x00 */ u8 unk_00[0x2];
    /* 0x02 */ s16 type;
    /* 0x04 */ s16 id;
};

/* `input_device_state`, the data at 0x88, the data at 0xC8. */
struct InputDeviceStateKeyboardsLast {
    /* 0x00 */ u8 unk_00[0xC];
    /* 0x0C */ u16 action;
};

/* `input_device_state`, the data at 0x88, the data at 0x28. */
struct InputDeviceStateKeyboardsEvents {
    /* 0x00 */ u8 unk_00[0xC];
    /* 0x0C */ u16 action;
    /* 0x0E */ u8 unk_0E[0x2];
};

/* `input_device_state`, the data at 0x88. */
struct InputDeviceStateKeyboards {
    /* 0x000 */ struct InputDeviceStateKeyboardsDevice device;
    /* 0x006 */ u8 unk_06[0xA];
    /* 0x010 */ s32 error;
    /* 0x014 */ s32 open_port;
    /* 0x018 */ s32 id;
    /* 0x01C */ s32 state;
    /* 0x020 */ u8 leds;
    /* 0x021 */ u8 modifiers;
    /* 0x022 */ u8 unk_22[0x2];
    /* 0x024 */ u16 start;
    /* 0x026 */ u16 count;
    /* 0x028 */ struct InputDeviceStateKeyboardsEvents events[10];
    /* 0x0C8 */ struct InputDeviceStateKeyboardsLast last;
    /* 0x0D6 */ u8 unk_D6[0x2];
    /* 0x0D8 */ unsigned long time;
    /* 0x0E0 */ u8 held[32];
    /* 0x100 */ s32 key_count;
    /* 0x104 */ u8 keys[8];
    /* 0x10C */ u8 unk_10C[0x4];
};

/* `input_device_state`, the data at 0x4C8, the data at 0x0. */
struct InputDeviceStateUnk4C8Device {
    /* 0x00 */ u8 unk_00[0x2];
    /* 0x02 */ s16 type;
    /* 0x04 */ s16 id;
};

/* `input_device_state`, the data at 0x4C8, the data at 0x40. */
struct InputDeviceStateUnk4C8Events {
    /* 0x00 */ u32 time;
    /* 0x04 */ u8 buttons;
    /* 0x05 */ s8 x;
    /* 0x06 */ s8 y;
    /* 0x07 */ s8 wheel;
};

/* `input_device_state`, the data at 0x4C8. */
struct InputDeviceStateUnk4C8 {
    /* 0x00 */ struct InputDeviceStateUnk4C8Device device;
    /* 0x06 */ u8 unk_06[0x8];
    /* 0x0E */ u16 flags;
    /* 0x10 */ s32 error;
    /* 0x14 */ u8 unk_14[0x8];
    /* 0x1C */ s32 state;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 write;
    /* 0x28 */ u8 unk_28[0x14];
    /* 0x3C */ u16 count;
    /* 0x3E */ u8 unk_3E[0x2];
    /* 0x40 */ struct InputDeviceStateUnk4C8Events events[5];
};

/* `input_device_state`. */
struct InputDeviceState {
    /* 0x000 */ u8 unk_00[0x24];
    /* 0x024 */ void *server;
    /* 0x028 */ s32 reply;
    /* 0x02C */ s32 lock;
    /* 0x030 */ s32 thread;
    /* 0x034 */ s32 input_initialized;
    /* 0x038 */ s32 suppress_replies;
    /* 0x03C */ s32 close_request;
    /* 0x040 */ s32 keyboard_count;
    /* 0x044 */ s32 mouse_count;
    /* 0x048 */ u8 unk_48[0x8];
    /* 0x050 */ s32 keyboards_connected;
    /* 0x054 */ s32 mice_connected;
    /* 0x058 */ s32 opened;
    /* 0x05C */ u8 unk_5C[0x4];
    /* 0x060 */ s32 repeat;
    /* 0x064 */ s32 keyboard_changed;
    /* 0x068 */ s32 mouse_changed;
    /* 0x06C */ u8 unk_6C[0x4];
    /* 0x070 */ unsigned long interval;
    /* 0x078 */ s32 delay;
    /* 0x07C */ void *key_table;
    /* 0x080 */ u8 unk_80[0x4];
    /* 0x084 */ s32 table_size;
    /* 0x088 */ struct InputDeviceStateKeyboards keyboards[4];
    /* 0x4C8 */ struct InputDeviceStateUnk4C8 unk_4C8[4];
};

/* `item_ammo`. */
struct ItemAmmo {
    /* 0x00 */ u16 saved_ammo;
    /* 0x02 */ u8 unk_02[0x2];
};

/* `item_level_table`. */
struct ItemLevelTable {
    /* 0x00 */ s32 key;
    /* 0x04 */ s32 level;
};

/* `item_weapon_rows`. */
struct ItemWeaponRows {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 weapon;
    /* 0x11 */ u8 unk_11[0x4];
    /* 0x15 */ u8 index;
    /* 0x16 */ u8 unk_16[0x19];
    /* 0x2F */ u8 player;
    /* 0x30 */ u8 unk_30[0x27];
    /* 0x57 */ u8 player_57;
    /* 0x58 */ u8 unk_58[0x1F];
    /* 0x77 */ u8 weapon_table_index;
    /* 0x78 */ u8 unk_78[0x17];
    /* 0x8F */ u8 unk_8F;
};

/* `koros_cone_point_table`. */
struct KorosConePointTable {
    /* 0x000 */ u8 unk_00[0x4];
    /* 0x004 */ s32 count;
    /* 0x008 */ u8 unk_08[0x8];
    /* 0x010 */ vu0_v4 unk_10[200];
};

/* `koros_vent_quadrant_angle_bounds`. */
struct KorosVentQuadrantAngleBounds {
    /* 0x00 */ f32 unk_00[5];
};

/* `level_mission_tables`. */
struct LevelMissionTables {
    /* 0x00 */ s16 order_and_category;
    /* 0x02 */ u8 unk_02[0x6];
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s16 unk_10;
    /* 0x12 */ u8 unk_12[0x2];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u16 flags;
    /* 0x1A */ u8 unk_1A[0xE];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s16 state;
    /* 0x2E */ s16 unk_2E;
};

/* `level_rails`, the data at 0x10. */
struct LevelRailsSpline {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04[0xC];
    /* 0x10 */ f32 x;
    /* 0x14 */ u8 unk_14[0x4];
    /* 0x18 */ f32 z;
};

/* `level_splines`, the data at 0x10. */
struct LevelSplinesX {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 pos_y;
    /* 0x08 */ u8 unk_08[0x8];
};

/* `level_splines`. */
struct LevelSplines {
    /* 0x00 */ s32 count;
    /* 0x04 */ u8 unk_04[0xC];
    /* 0x10 */ vu0_v4 x;
    /* 0x20 */ vu0_v4 unk_20;
};

/* `light_slots`. */
struct LightSlots {
    /* 0x00 */ f32 red;
    /* 0x04 */ f32 green;
    /* 0x08 */ f32 blue;
    /* 0x0C */ s32 x;
    /* 0x10 */ f32 pos;
    /* 0x14 */ f32 y;
    /* 0x18 */ f32 z;
    /* 0x1C */ f32 w;
};

/* `map_path_table`, the data at 0x10. */
struct MapPathTablePts {
    /* 0x00 */ u8 unk_00[0xC];
    /* 0x0C */ s32 state;
};

/* `map_path_table`. */
struct MapPathTable {
    /* 0x00 */ s32 count;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
    /* 0x0C */ u8 unk_0C[0x4];
    /* 0x10 */ vu0_v4 pts[1];
    /* 0x20 */ vu0_v4 x;
};

/* `map_screen_state`. */
struct MapScreenState {
    /* 0x000 */ u8 unk_00[0xC];
    /* 0x00C */ s32 unk_0C;
    /* 0x010 */ s32 unk_10;
    /* 0x014 */ s32 unk_14;
    /* 0x018 */ u8 unk_18[0x10];
    /* 0x028 */ s32 unk_28;
    /* 0x02C */ u8 unk_2C[0x3E4];
    /* 0x410 */ s32 unk_410;
};

/* `medius_channel_filter`. */
struct MediusChannelFilter {
    /* 0x00 */ s32 filter_word0;
    /* 0x04 */ s32 filter_word1;
    /* 0x08 */ s32 filter_word2;
    /* 0x0C */ s32 filter_word3;
    /* 0x10 */ s32 active;
    /* 0x14 */ s32 filter_options;
    /* 0x18 */ s32 pending;
};

/* `miniturret_shots`. */
struct MiniturretShots {
    /* 0x00 */ vu0_q pos;
    /* 0x10 */ vu0_q step;
    /* 0x20 */ f32 timer;
    /* 0x24 */ s32 owner;
    /* 0x28 */ u8 unk_28[0x8];
};

/* `mission_table`. */
struct MissionTable {
    /* 0x00 */ u8 unk_00[0xC];
    /* 0x0C */ s32 story_flag_index;
    /* 0x10 */ u8 unk_10[0x8];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 unk_1C[0x1C];
};

/* `moby_spent_by_uid`, the data at 0x58. */
struct MobySpentByUidPtr {
    /* 0x00 */ u8 unk_00[0x38];
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
};

/* `moby_spent_by_uid`. */
struct MobySpentByUid {
    /* 0x000 */ s32 active;
    /* 0x004 */ u8 unk_04[0xC];
    /* 0x010 */ vu0_v4 pos;
    /* 0x020 */ vu0_v4 rot;
    /* 0x030 */ s32 unk_30;
    /* 0x034 */ s32 unk_34;
    /* 0x038 */ s32 unk_38;
    /* 0x03C */ u8 unk_3C;
    /* 0x03D */ u8 unk_3D;
    /* 0x03E */ u8 unk_3E;
    /* 0x03F */ u8 fog_red_florana;
    /* 0x040 */ u8 fog_green_florana;
    /* 0x041 */ u8 fog_blue_florana;
    /* 0x042 */ u8 unk_42[0x2];
    /* 0x044 */ f32 unk_44;
    /* 0x048 */ f32 unk_48;
    /* 0x04C */ f32 unk_4C;
    /* 0x050 */ f32 unk_50;
    /* 0x054 */ s32 body_kind;
    /* 0x058 */ struct MobySpentByUidPtr *ptr;
    /* 0x05C */ s32 unk_5C;
    /* 0x060 */ u8 unk_60[0x404];
    /* 0x464 */ u8 bits[2048];
    /* 0xC64 */ s32 unk_C64;
    /* 0xC68 */ s32 unk_C68;
    /* 0xC6C */ u8 unk_C6C[0x4];
};

/* `modexp_range_table`. */
struct ModexpRangeTable {
    /* 0x00 */ s32 get_impl;
    /* 0x04 */ s32 lo_bits;
    /* 0x08 */ s32 hi_bits;
    /* 0x0C */ s32 flags;
};

/* `nav_link_table`. */
struct NavLinkTable {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x10];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ u8 unk_34[0xC];
};

/* `nav_node_table`. */
struct NavNodeTable {
    /* 0x00 */ vu0_q pos;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ s32 marker_tag;
    /* 0x20 */ s16 unk_20[8];
    /* 0x30 */ f32 unk_30[8];
    /* 0x50 */ u8 unk_50[8];
    /* 0x58 */ u8 unk_58[0x8];
};

/* `nav_region_table`. */
struct NavRegionTable {
    /* 0x00 */ vu0_q pos;
    /* 0x10 */ s16 idx[8];
    /* 0x20 */ s16 tag;
    /* 0x22 */ s16 box_count;
    /* 0x24 */ s16 sphere_count;
    /* 0x26 */ s16 cylinder_count;
    /* 0x28 */ u8 unk_28[0x4];
    /* 0x2C */ s32 *boxes;
    /* 0x30 */ s32 *spheres;
    /* 0x34 */ s32 *cylinders;
    /* 0x38 */ s32 *unk_38;
    /* 0x3C */ u8 unk_3C[0x4];
};

/* `nav_zone_table`. */
struct NavZoneTable {
    /* 0x00 */ vu0_q pos;
    /* 0x10 */ f32 radius;
    /* 0x14 */ f32 size;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ s32 unk_1C;
};

/* `net_player_slots`. */
struct NetPlayerSlots {
    /* 0x000 */ u8 unk_00[0x4];
    /* 0x004 */ u8 *ent;
    /* 0x008 */ u8 unk_08[0xC68];
};

/* `net_players`. */
struct NetPlayers {
    /* 0x000 */ s32 client;
    /* 0x004 */ void *data;
    /* 0x008 */ u8 unk_08[0xF8];
    /* 0x100 */ void *spawn;
    /* 0x104 */ u8 unk_104[0x9C];
    /* 0x1A0 */ s16 local;
    /* 0x1A2 */ s16 active;
    /* 0x1A4 */ s16 pending_removal;
    /* 0x1A6 */ s16 attached;
    /* 0x1A8 */ u8 unk_1A8[0x8];
    /* 0x1B0 */ s8 name[64];
    /* 0x1F0 */ u8 queue[2624];
    /* 0xC30 */ u8 unk_C30[0x4];
    /* 0xC34 */ s32 sequence;
    /* 0xC38 */ u8 unk_C38[0x38];
};

/* `net_socket_list`. */
struct NetSocketList {
    /* 0x00 */ u32 command;
    /* 0x04 */ s32 request_id;
    /* 0x08 */ s32 status;
    /* 0x0C */ s32 ready;
    /* 0x10 */ u32 id;
    /* 0x14 */ s32 value;
    /* 0x18 */ void *record;
    /* 0x1C */ s32 wrap;
    /* 0x20 */ s32 remote_port;
    /* 0x24 */ s32 address;
    /* 0x28 */ void *state;
    /* 0x2C */ void *link;
    /* 0x30 */ struct NetSocketList *next;
};

/* `obani_menu_unlock_rows`. */
struct ObaniMenuUnlockRows {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04[0x8];
    /* 0x0C */ void *unk_0C;
    /* 0x10 */ s32 state;
    /* 0x14 */ u8 unk_14;
    /* 0x15 */ u8 unk_15[0x3];
};

/* `obani_override_unlock_rows`. */
struct ObaniOverrideUnlockRows {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04[0x8];
    /* 0x0C */ void *unk_0C;
    /* 0x10 */ s32 state;
    /* 0x14 */ u8 unk_14;
    /* 0x15 */ u8 unk_15[0x3];
};

/* `obj_builtin_table`. */
struct ObjBuiltinTable {
    /* 0x00 */ void *unk_00;
    /* 0x04 */ void *unk_04;
    /* 0x08 */ s32 nid;
    /* 0x0C */ u8 unk_0C[0xC];
};

/* `particle_texture_lists`. */
struct ParticleTextureLists {
    /* 0x000 */ u8 unk_00[16];
    /* 0x010 */ u8 *unk_10;
    /* 0x014 */ u8 unk_14[0x48];
    /* 0x05C */ u8 *unk_5C;
    /* 0x060 */ u8 unk_60[0x2C];
    /* 0x08C */ u8 *unk_8C;
    /* 0x090 */ u8 unk_90[0x44];
    /* 0x0D4 */ u8 *unk_D4;
    /* 0x0D8 */ u8 unk_D8[0x8C];
    /* 0x164 */ u8 *texture;
    /* 0x168 */ u8 *unk_168;
    /* 0x16C */ u8 *unk_16C;
    /* 0x170 */ u8 *unk_170;
    /* 0x174 */ u8 unk_174[0x10];
    /* 0x184 */ u8 *unk_184;
    /* 0x188 */ u8 *unk_188;
    /* 0x18C */ u8 unk_18C[0x64];
    /* 0x1F0 */ u8 *sounds;
};

/* `particle_texture_lists_holostar_ratchet`. */
struct ParticleTextureListsHolostarRatchet {
    /* 0x000 */ u8 unk_00[0x184];
    /* 0x184 */ u8 *unk_184;
    /* 0x188 */ u8 unk_188[0x18];
    /* 0x1A0 */ u8 *unk_1A0;
};

/* `particle_texture_table`. */
struct ParticleTextureTable {
    /* 0x00 */ u8 unk_00[0x64];
    /* 0x64 */ u8 *data;
    /* 0x68 */ u8 unk_68[0x6C];
    /* 0xD4 */ u8 *unk_D4;
};

/* `phoenix_particle_textures`. */
struct PhoenixParticleTextures {
    /* 0x000 */ u8 unk_00[0xD4];
    /* 0x0D4 */ u8 *unk_D4;
    /* 0x0D8 */ u8 unk_D8[0x8C];
    /* 0x164 */ u8 *sounds;
    /* 0x168 */ u8 unk_168[0x4];
    /* 0x16C */ u8 *unk_16C;
};

/* `player_bolts`. */
struct PlayerBolts {
    /* 0x00 */ s32 bolts;
    /* 0x04 */ u8 unk_04[0x4];
    /* 0x08 */ s32 max_health;
    /* 0x0C */ u8 unk_0C[0x4];
    /* 0x10 */ s32 gun;
    /* 0x14 */ s32 item_weapon_row_index;
    /* 0x18 */ s32 recent_weapons;
    /* 0x1C */ u8 unk_1C[0x10];
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ u8 unk_30[0x2];
    /* 0x32 */ u8 count2;
    /* 0x33 */ u8 unk_33;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 banked_xp;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s16 worn_armor;
    /* 0x42 */ s16 crystals;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ u8 unk_4C[0xE];
    /* 0x5A */ u8 unk_5A;
    /* 0x5B */ u8 unk_5B;
    /* 0x5C */ u8 unk_5C[0x4];
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ u16 level_time;
    /* 0x72 */ u16 checkpoint_time;
    /* 0x74 */ u8 checkpoint_ammo;
    /* 0x75 */ u8 checkpoint_id;
    /* 0x76 */ u8 checkpoint_weapon;
    /* 0x77 */ u8 checkpoint_flags;
    /* 0x78 */ u16 kept_armor;
};

/* `player_mine_lists_mp`. */
struct PlayerMineListsMp {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ u8 unk_02[0x7E];
};

/* `quick_select_orbit`. */
struct QuickSelectOrbit {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x10];
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ f32 unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ u8 unk_58[0x8];
};

/* `rt_traffic_stats`. */
struct RtTrafficStats {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ u32 total;
    /* 0x0C */ f32 rate;
    /* 0x10 */ f32 peak_rate;
    /* 0x14 */ u32 total_14;
    /* 0x18 */ f32 rate_18;
    /* 0x1C */ f32 peak_rate_1C;
    /* 0x20 */ u32 total_20;
    /* 0x24 */ f32 rate_24;
    /* 0x28 */ f32 peak_rate_28;
    /* 0x2C */ u32 total_2C;
    /* 0x30 */ f32 rate_30;
    /* 0x34 */ f32 peak_rate_34;
};

/* `save_card_dir_entries`. */
struct SaveCardDirEntries {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 size;
    /* 0x14 */ u8 unk_14[0xC];
    /* 0x20 */ u8 name[4];
    /* 0x24 */ u8 unk_24;
    /* 0x25 */ u8 unk_25[0x1B];
};

/* `scenery_matrices`. */
struct SceneryMatrices {
    /* 0x00 */ u8 unk_00[32];
    /* 0x20 */ u8 unk_20[16];
    /* 0x30 */ vu0_q pos;
};

/* `scf_month_days`. */
struct ScfMonthDays {
    /* 0x00 */ s8 days[1];
    /* 0x01 */ s8 unk_01;
};

/* `shock_arcs`, the data at 0x30. */
struct ShockArcsUnk30 {
    /* 0x00 */ u8 unk_00[0x7C];
    /* 0x7C */ s32 owner;
    /* 0x80 */ u8 unk_80[0x8];
    /* 0x88 */ s32 reach_left;
};

/* `shock_arcs`. */
struct ShockArcs {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ struct ShockArcsUnk30 arc_tip;
    /* 0xBC */ u8 unk_BC[0x14];
};

/* One entry of the lists of `shot_event_free_list`. */
struct ShotEventNode {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ struct ShotEventNode *prev;
    /* 0x24 */ struct ShotEventNode *next;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ u8 unk_34[0xC];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ u8 unk_50[0x10];
    /* 0x60 */ s32 unk_60;
};

/* `shrub_classes`, the data at 0x18. */
struct ShrubClassesFirst {
    /* 0x00 */ u8 unk_00[0xC];
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ u8 unk_14[0x3];
    /* 0x17 */ u8 unk_17;
    /* 0x18 */ s16 unk_18;
    /* 0x1A */ u8 unk_1A;
    /* 0x1B */ u8 unk_1B;
    /* 0x1C */ u16 unk_1C;
    /* 0x1E */ u16 unk_1E;
};

/* `shrub_classes`. */
struct ShrubClasses {
    /* 0x00 */ u8 unk_00[0xC];
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ u8 unk_10[0x6];
    /* 0x16 */ u16 counter;
    /* 0x18 */ struct ShrubClassesFirst *first;
    /* 0x1C */ f32 *unk_1C;
    /* 0x20 */ f32 unk_20;
};

/* `siege_match_state`, the data at 0x20C. */
struct SiegeMatchStateUnk20C {
    /* 0x00 */ u8 unk_00[0x40];
    /* 0x40 */ s32 slot_moby[8];
    /* 0x60 */ s32 alt_slot_moby[8];
    /* 0x80 */ u8 unk_80[0x8];
    /* 0x88 */ s32 slot_team[8];
    /* 0xA8 */ s32 alt_slot_team[8];
};

/* `siege_match_state`. */
struct SiegeMatchState {
    /* 0x000 */ u8 unk_00[0x38];
    /* 0x038 */ u8 unk_38[8];
    /* 0x040 */ u8 unk_40[8];
    /* 0x048 */ u8 unk_48[8];
    /* 0x050 */ u8 unk_50[0x1A4];
    /* 0x1F4 */ s32 unk_1F4;
    /* 0x1F8 */ f32 unk_1F8[2];
    /* 0x200 */ u8 unk_200[0xC];
    /* 0x20C */ struct SiegeMatchStateUnk20C *bases;
    /* 0x210 */ s32 *unk_210;
};

/* `skin_table`. */
struct SkinTable {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
};

/* `sound_callback_arrays`. */
struct SoundCallbackArrays {
    /* 0x00 */ s32 callback;
    /* 0x04 */ u8 unk_04[0x4];
    /* 0x08 */ long context;
};

/* `sound_loader_callback`. */
struct SoundLoaderCallback {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ long context;
};

/* `sound_volume_grids_mp`. */
struct SoundVolumeGridsMp {
    /* 0x00 */ u32 x;
    /* 0x04 */ s32 y;
    /* 0x08 */ u32 z;
    /* 0x0C */ u8 *data;
};

/* `splash_emitter_stages`. */
struct SplashEmitterStages {
    /* 0x00 */ f32 duration;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
};

/* `ssl3_cipher_table`. */
struct Ssl3CipherTable {
    /* 0x00 */ s32 valid;
    /* 0x04 */ u8 unk_04[0x4];
    /* 0x08 */ unsigned long id;
    /* 0x10 */ u8 unk_10[0x18];
};

/* `storm_arcs`. */
struct StormArcs {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ u8 unk_30[0x5C];
    /* 0x8C */ s32 unk_8C;
    /* 0x90 */ u8 unk_90[0x4];
    /* 0x94 */ s32 unk_94;
    /* 0x98 */ u8 unk_98[0x8];
};

/* `story_flags`. */
struct StoryFlags {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ u8 intro_seen;
    /* 0x19 */ u8 all_done;
    /* 0x1A */ u8 unk_1A[0x2];
    /* 0x1C */ u8 objective_done[4];
    /* 0x20 */ u8 unk_20[0x5];
    /* 0x25 */ u8 unk_25;
    /* 0x26 */ u8 unk_26[0xD];
    /* 0x33 */ u8 unk_33;
    /* 0x34 */ u8 unk_34[0x9];
    /* 0x3D */ u8 unk_3D;
    /* 0x3E */ u8 unk_3E[0x3D];
    /* 0x7B */ u8 unk_7B;
    /* 0x7C */ u8 unk_7C[0x9];
    /* 0x85 */ u8 unk_85;
    /* 0x86 */ u8 unk_86[0x33];
    /* 0xB9 */ u8 done;
    /* 0xBA */ u8 unk_BA;
    /* 0xBB */ u8 unk_BB[0x3];
    /* 0xBE */ u8 first_message;
    /* 0xBF */ u8 unk_BF[0x13];
    /* 0xD2 */ u8 unk_D2;
    /* 0xD3 */ u8 unk_D3[0x1];
    /* 0xD4 */ u8 state;
    /* 0xD5 */ u8 unk_D5[0x1];
    /* 0xD6 */ u8 unk_D6;
    /* 0xD7 */ u8 unk_D7[0x8];
    /* 0xDF */ u8 unk_DF;
    /* 0xE0 */ u8 unk_E0[0x4];
    /* 0xE4 */ u8 unk_E4;
};

/* `strand_holder_strands`. */
struct StrandHolderStrands {
    /* 0x00 */ vu0_v4 pts;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ u32 unk_2C;
    /* 0x30 */ u8 unk_30[0x80];
};

/* `target_registry`. */
struct TargetRegistry {
    /* 0x00 */ s32 id;
    /* 0x04 */ s32 team;
    /* 0x08 */ u8 *guber;
};

/* `team_code_table`. */
struct TeamCodeTable {
    /* 0x000 */ u8 unk_00[0x40];
    /* 0x040 */ s32 unk_40[2];
    /* 0x048 */ u8 unk_48[0x40];
    /* 0x088 */ s32 tbl[24];
    /* 0x0E8 */ s32 unk_E8[8];
};

/* `transition_rules_mp`. */
struct TransitionRulesMp {
    /* 0x00 */ s16 key;
    /* 0x02 */ s16 to_level;
    /* 0x04 */ s32 idx;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
};

/* `uid_spent_flags_block`. */
struct UidSpentFlagsBlock {
    /* 0x000 */ u8 unk_00[0x464];
    /* 0x464 */ u8 spent[1];
};

/* `unlock_entries_any`. */
struct UnlockEntriesAny {
    /* 0x00 */ s32 active;
    /* 0x04 */ u8 unk_04[0x8];
    /* 0x0C */ void *list;
    /* 0x10 */ s32 kind;
    /* 0x14 */ u8 flag;
    /* 0x15 */ u8 unk_15[0x3];
};

/* `unlock_id_requirements`. */
struct UnlockIdRequirements {
    /* 0x00 */ s32 id;
    /* 0x04 */ s32 required;
};

/* `unlock_level_table`. */
struct UnlockLevelTable {
    /* 0x00 */ s32 key;
    /* 0x04 */ s32 flag_index;
};

/* `unlock_list_entries_any`. */
struct UnlockListEntriesAny {
    /* 0x00 */ s32 id;
    /* 0x04 */ u8 unk_04[0x8];
    /* 0x0C */ void *bit;
    /* 0x10 */ s32 kind;
    /* 0x14 */ u8 flag;
    /* 0x15 */ u8 unk_15[0x3];
};

/* `vendor_item_levels`. */
struct VendorItemLevels {
    /* 0x00 */ s32 key;
    /* 0x04 */ s32 level;
};

/* `vendor_screen`, the data at 0x140. */
struct VendorScreenSlots {
    /* 0x00 */ s32 item_weapon_row_index;
    /* 0x04 */ u8 ammo;
    /* 0x05 */ u8 unk_05[0x3];
    /* 0x08 */ s32 class_id;
    /* 0x0C */ u8 unk_0C[0x4];
    /* 0x10 */ u8 unk_10;
    /* 0x11 */ u8 unk_11;
    /* 0x12 */ u8 all;
    /* 0x13 */ u8 unk_13;
};

/* `vendor_screen`, the data at 0x148. */
struct VendorScreenEnt {
    /* 0x00 */ s32 armor;
    /* 0x04 */ u8 unk_04[0xC];
};

/* `vendor_screen`. */
struct VendorScreen {
    /* 0x000 */ s32 type;
    /* 0x004 */ s32 timer;
    /* 0x008 */ s32 pending;
    /* 0x00C */ s32 unk_0C;
    /* 0x010 */ s32 unk_10;
    /* 0x014 */ s32 unk_14;
    /* 0x018 */ u8 unk_18[0x4];
    /* 0x01C */ s32 unk_1C;
    /* 0x020 */ s32 unk_20;
    /* 0x024 */ s32 unk_24;
    /* 0x028 */ struct Moby *sound;
    /* 0x02C */ void *objs;
    /* 0x030 */ u8 unk_30[0x4];
    /* 0x034 */ s32 idx;
    /* 0x038 */ s32 state;
    /* 0x03C */ s32 text;
    /* 0x040 */ u8 unk_40[0x4];
    /* 0x044 */ s32 unk_44;
    /* 0x048 */ u8 unk_48[0x4];
    /* 0x04C */ s32 unk_4C;
    /* 0x050 */ s32 unk_50;
    /* 0x054 */ s32 unk_54;
    /* 0x058 */ s32 unk_58;
    /* 0x05C */ s32 unk_5C;
    /* 0x060 */ s32 unk_60;
    /* 0x064 */ s32 unk_64;
    /* 0x068 */ s32 equipped;
    /* 0x06C */ s32 offset;
    /* 0x070 */ s32 unk_70;
    /* 0x074 */ u8 unk_74[0x4];
    /* 0x078 */ s32 previous;
    /* 0x07C */ s32 unk_7C;
    /* 0x080 */ s32 cur;
    /* 0x084 */ s32 state_84;
    /* 0x088 */ u8 shown;
    /* 0x089 */ u8 locked;
    /* 0x08A */ u8 unk_8A[0x2];
    /* 0x08C */ s32 unk_8C;
    /* 0x090 */ s32 alpha;
    /* 0x094 */ f32 spin;
    /* 0x098 */ s32 unk_98;
    /* 0x09C */ s32 choice;
    /* 0x0A0 */ s32 idle;
    /* 0x0A4 */ f32 goalx;
    /* 0x0A8 */ f32 goaly;
    /* 0x0AC */ f32 goalz;
    /* 0x0B0 */ f32 rotx;
    /* 0x0B4 */ f32 roty;
    /* 0x0B8 */ f32 rotz;
    /* 0x0BC */ u8 unk_BC[0x4];
    /* 0x0C0 */ f32 matrix;
    /* 0x0C4 */ f32 unk_C4;
    /* 0x0C8 */ f32 unk_C8;
    /* 0x0CC */ u8 unk_CC[0x4];
    /* 0x0D0 */ vu0_v4 pos;
    /* 0x0E0 */ vu0_q rot;
    /* 0x0F0 */ u8 unk_F0[0x50];
    /* 0x140 */ struct VendorScreenSlots slots[79];
    /* 0x76C */ s32 unk_76C;
    /* 0x770 */ s32 skip;
    /* 0x774 */ s32 changed;
    /* 0x778 */ s32 result;
    /* 0x77C */ s32 unk_77C;
};

/* `vidcomic_camera`. */
struct VidcomicCamera {
    /* 0x000 */ f32 unk_00[4];
    /* 0x010 */ f32 unk_10[4];
    /* 0x020 */ f32 unk_20[4];
    /* 0x030 */ u8 unk_30[0x110];
    /* 0x140 */ f32 x;
    /* 0x144 */ f32 y;
    /* 0x148 */ f32 z;
};

/* `vidcomic_fidget_slots`. */
struct VidcomicFidgetSlots {
    /* 0x00 */ u8 unk_00[0x58];
    /* 0x58 */ f32 rate;
    /* 0x5C */ u8 unk_5C[0x4];
    /* 0x60 */ s32 busy;
    /* 0x64 */ u8 unk_64[0xC];
};

/* `vidcomic_glob_trail_emitter`. */
struct VidcomicGlobTrailEmitter {
    /* 0x00 */ u8 obj[16];
    /* 0x10 */ s32 unk_10;
};

/* `vidcomic_l36_boss_piece_grab_skips`. */
struct VidcomicL36BossPieceGrabSkips {
    /* 0x00 */ s32 unk_00[4];
};

/* `vidcomic_light_array`. */
struct VidcomicLightArray {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 unk_0C[0x4];
    /* 0x10 */ f32 x;
    /* 0x14 */ f32 y;
    /* 0x18 */ f32 z;
    /* 0x1C */ u8 unk_1C[0x4];
};

/* `vidcomic_particle_type_textures`. */
struct VidcomicParticleTypeTextures {
    /* 0x000 */ u8 unk_00[0x10];
    /* 0x010 */ u8 *unk_10;
    /* 0x014 */ u8 unk_14[0x158];
    /* 0x16C */ u8 *unk_16C;
};

/* `vidcomic_spitter_charge_emitter`. */
struct VidcomicSpitterChargeEmitter {
    /* 0x00 */ u8 obj[16];
    /* 0x10 */ s32 unk_10;
};

/* `vidcomic_spitter_coll_result`. */
struct VidcomicSpitterCollResult {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ u8 *hit_moby;
    /* 0x1C */ u8 unk_1C[0x4];
    /* 0x20 */ vu0_v4 hit_position;
};

/* `vidcomic_spitter_streak_emitter`. */
struct VidcomicSpitterStreakEmitter {
    /* 0x00 */ u8 obj[16];
    /* 0x10 */ s32 unk_10;
};

/* `vidcomic_swirl_emitter`. */
struct VidcomicSwirlEmitter {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ u8 unk_04[0xC];
    /* 0x10 */ s32 unk_10;
};

/* `water_waves`. */
struct WaterWaves {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 phase;
    /* 0x10 */ f32 wave_x;
    /* 0x14 */ f32 wave_y;
    /* 0x18 */ f32 unk_18;
};

/* `weapon_info_table`. */
struct WeaponInfoTable {
    /* 0x00 */ s16 text;
    /* 0x02 */ u8 unk_02[0x12];
    /* 0x14 */ s16 icon;
    /* 0x16 */ u8 unk_16[0x8];
    /* 0x1E */ s16 full_ammo;
    /* 0x20 */ u8 unk_20[0x1];
    /* 0x21 */ s8 weapon_info_index;
    /* 0x22 */ u8 unk_22[0x5E];
};

/* `weapon_upgrade_state`. */
struct WeaponUpgradeState {
    /* 0x00 */ s16 state;
    /* 0x02 */ s16 timer;
    /* 0x04 */ f32 step;
    /* 0x08 */ s16 item;
    /* 0x0A */ u8 unk_0A[0x2];
    /* 0x0C */ u8 flag0_c;
    /* 0x0D */ u8 flag0_d;
    /* 0x0E */ s16 flag0_e;
    /* 0x10 */ vu0_q position;
    /* 0x20 */ vu0_q rotation;
    /* 0x30 */ u8 *moby;
    /* 0x34 */ u8 flag34;
    /* 0x35 */ u8 flag35;
    /* 0x36 */ s16 unk_36;
    /* 0x38 */ u8 unk_38[0x8];
};

/* `weather_camera_motion`. */
struct WeatherCameraMotion {
    /* 0x00 */ vu0_q unk_00;
};

/* `weather_drift`. */
struct WeatherDrift {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
};

/* `mp_camera_table`. */
struct MpCameraTable {
    /* 0x000 */ u8 unk_00[0x24C];
    /* 0x24C */ s32 unk_24C;
    /* 0x250 */ u8 unk_250[0x1D4];
    /* 0x424 */ f32 target;
    /* 0x428 */ f32 current;
    /* 0x42C */ f32 rate;
    /* 0x430 */ f32 limit;
    /* 0x434 */ f32 bias;
    /* 0x438 */ u8 unk_438;
    /* 0x439 */ u8 dirty;
    /* 0x43A */ s16 frames;
    /* 0x43C */ f32 inverse_duration;
    /* 0x440 */ f32 start;
    /* 0x444 */ u8 unk_444[0x1C];
};

/* `mp_card_client`. */
struct MpCardClient {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ void *server;
};

/* `mp_card_path_request`. */
struct MpCardPathRequest {
    /* 0x000 */ s32 port;
    /* 0x004 */ s32 slot;
    /* 0x008 */ s32 mode;
    /* 0x00C */ s32 max_entries;
    /* 0x010 */ void *entries;
    /* 0x014 */ s8 path[1023];
    /* 0x413 */ s8 unk_413;
};

/* `mp_card_request`. */
struct MpCardRequest {
    /* 0x00 */ s32 descriptor;
    /* 0x04 */ s32 port;
    /* 0x08 */ s32 slot;
    /* 0x0C */ s32 want_format;
    /* 0x10 */ s32 want_free_clusters;
    /* 0x14 */ s32 inline_size;
    /* 0x18 */ u8 *transfer_buffer;
    /* 0x1C */ void *reply_buffer;
    /* 0x20 */ u8 inline_data[16];
};

/* `mp_cd_normal_client`. */
struct MpCdNormalClient {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ s32 server;
};

/* `mp_cd_ready_client`. */
struct MpCdReadyClient {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ s32 server;
};

/* `mp_console_channel`. */
struct MpConsoleChannel {
    /* 0x00 */ s32 channel_id;
    /* 0x04 */ s32 packet_size;
    /* 0x08 */ s32 received;
    /* 0x0C */ s32 busy;
    /* 0x10 */ void *packet;
    /* 0x14 */ s32 input;
    /* 0x18 */ void *ring;
};

/* `mp_effect_uploads`. */
struct MpEffectUploads {
    /* 0x00 */ u8 *clut;
    /* 0x04 */ s16 zero;
    /* 0x06 */ s16 clut_address;
    /* 0x08 */ u8 *image;
    /* 0x0C */ u8 width_log2;
    /* 0x0D */ u8 height_log2;
    /* 0x0E */ s16 address;
};

/* `mp_entry_alt_argv_second_template`. */
struct MpEntryAltArgvSecondTemplate {
    /* 0x00 */ s32 w;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ u8 unk_06[0x2];
};

/* `mp_file_descriptors`. */
struct MpFileDescriptors {
    /* 0x00 */ s32 handle;
    /* 0x04 */ s32 flags;
    /* 0x08 */ u8 unk_08[0x8];
};

/* `mp_file_request`. */
struct MpFileRequest {
    /* 0x000 */ s32 semaphore;
    /* 0x004 */ void *result_address;
    /* 0x008 */ s32 result_size;
    /* 0x00C */ s32 handle;
    /* 0x010 */ s32 offset_or_buffer;
    /* 0x014 */ s32 origin_or_size;
    /* 0x018 */ s32 seek_descriptor;
    /* 0x01C */ s32 read_descriptor;
    /* 0x020 */ u8 unk_20[0x3EB];
    /* 0x40B */ s8 unk_40B;
    /* 0x40C */ u8 input[7];
    /* 0x413 */ s8 unk_413;
    /* 0x414 */ s32 descriptor;
    /* 0x418 */ u8 unk_418[0x3F4];
    /* 0x80C */ s32 command;
    /* 0x810 */ u32 input_size;
    /* 0x814 */ void *output;
    /* 0x818 */ u32 output_size;
};

/* `mp_high_track_directory`. */
struct MpHighTrackDirectory {
    /* 0x0000 */ u8 unk_00[0x6964];
    /* 0x6964 */ s32 base;
};

/* `mp_hud_groups`. */
struct MpHudGroups {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ s32 palette_ends[8];
    /* 0x34 */ s32 image_ends[16];
    /* 0x74 */ s32 bases[1];
};

/* `mp_hud_images`. */
struct MpHudImages {
    /* 0x00 */ void *address;
    /* 0x04 */ u16 address_4;
    /* 0x06 */ u8 width_log2;
    /* 0x07 */ u8 height_log2;
};

/* `mp_hud_keys`. */
struct MpHudKeys {
    /* 0x00 */ u16 key;
    /* 0x02 */ u16 frame_count;
    /* 0x04 */ u16 first_frame;
};

/* `mp_level_paths`. */
struct MpLevelPaths {
    /* 0x00 */ s32 count;
    /* 0x04 */ void *unk_04;
    /* 0x08 */ void *unk_08;
    /* 0x0C */ void *unk_0C;
    /* 0x10 */ void *unk_10;
    /* 0x14 */ void *unk_14;
};

/* `mp_loader_packet`. */
struct MpLoaderPacket {
    /* 0x000 */ s32 module_id_or_result;
    /* 0x004 */ s32 length_or_status;
    /* 0x008 */ s8 path[251];
    /* 0x103 */ s8 unk_103;
    /* 0x104 */ s8 arguments[252];
};

/* `mp_match_loading_screen`. */
struct MpMatchLoadingScreen {
    /* 0x000 */ u8 unk_00;
    /* 0x001 */ u8 unk_01;
    /* 0x002 */ u8 unk_02;
    /* 0x003 */ u8 unk_03;
    /* 0x004 */ u8 unk_04;
    /* 0x005 */ u8 unk_05;
    /* 0x006 */ u8 unk_06;
    /* 0x007 */ u8 unk_07;
    /* 0x008 */ u8 unk_08;
    /* 0x009 */ u8 unk_09;
    /* 0x00A */ u8 unk_0A;
    /* 0x00B */ u8 unk_0B[0x1];
    /* 0x00C */ s32 map_index;
    /* 0x010 */ s32 timer;
    /* 0x014 */ s32 phase;
    /* 0x018 */ u8 unk_18[0x8];
    /* 0x020 */ f32 camera_x;
    /* 0x024 */ f32 camera_y;
    /* 0x028 */ s32 camera_z;
    /* 0x02C */ u8 unk_2C[0x4];
    /* 0x030 */ f32 rotation_x;
    /* 0x034 */ f32 rotation_y;
    /* 0x038 */ f32 rotation_z;
    /* 0x03C */ u8 unk_3C[0x4];
    /* 0x040 */ s8 map_name0[32];
    /* 0x060 */ s8 map_name1[32];
    /* 0x080 */ s8 map_name2[32];
    /* 0x0A0 */ s8 map_name3[32];
    /* 0x0C0 */ s8 map_name4[32];
    /* 0x0E0 */ s8 map_name5[32];
    /* 0x100 */ s8 map_name6[32];
    /* 0x120 */ s8 map_name7[32];
    /* 0x140 */ s8 map_name8[32];
    /* 0x160 */ s8 map_name9[32];
    /* 0x180 */ s8 mode_text[32];
    /* 0x1A0 */ s8 time_text[32];
    /* 0x1C0 */ s8 score_text[32];
    /* 0x1E0 */ s8 option22_text[32];
    /* 0x200 */ s8 option0_text[32];
    /* 0x220 */ s8 option7_text[32];
    /* 0x240 */ s8 option12_text[33];
    /* 0x261 */ s8 option19_text[31];
    /* 0x280 */ s8 unk_280[32];
    /* 0x2A0 */ s8 unk_2A0[32];
    /* 0x2C0 */ s8 unk_2C0[32];
    /* 0x2E0 */ s8 unk_2E0[32];
    /* 0x300 */ s8 unk_300[32];
    /* 0x320 */ s8 unk_320[32];
    /* 0x340 */ s8 unk_340[32];
    /* 0x360 */ s8 unk_360[32];
    /* 0x380 */ s8 unk_380[32];
    /* 0x3A0 */ s8 unk_3A0[32];
    /* 0x3C0 */ s8 unk_3C0[32];
    /* 0x3E0 */ s8 unk_3E0[32];
    /* 0x400 */ s8 unk_400[32];
    /* 0x420 */ s8 unk_420[32];
    /* 0x440 */ u8 unk_440[0x160];
    /* 0x5A0 */ s8 unk_5A0[32];
    /* 0x5C0 */ u8 unk_5C0[0xE0];
    /* 0x6A0 */ s32 unk_6A0;
    /* 0x6A4 */ s32 tip_id;
    /* 0x6A8 */ s32 time_limit;
    /* 0x6AC */ u8 weapon3;
    /* 0x6AD */ u8 weapon1;
    /* 0x6AE */ u8 weapon2;
    /* 0x6AF */ u8 weapon4;
    /* 0x6B0 */ u8 weapon5;
    /* 0x6B1 */ u8 weapon6;
    /* 0x6B2 */ u8 weapon9;
    /* 0x6B3 */ u8 weapon7;
};

/* `mp_memory_slots`. */
struct MpMemorySlots {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ u8 *selected_slot;
};

/* `mp_moby_class_entries`. */
struct MpMobyClassEntries {
    /* 0x00 */ s32 class_id;
    /* 0x04 */ s32 class_data;
    /* 0x08 */ void *record;
};

/* `mp_moby_class_headers`, the data at 0x28. */
struct MpMobyClassHeadersSlots {
    /* 0x00 */ u8 unk_00[0x1A];
    /* 0x1A */ s16 unk_1A;
    /* 0x1C */ s32 unk_1C;
};

/* `mp_moby_class_headers`. */
struct MpMobyClassHeaders {
    /* 0x00 */ u8 unk_00[0xD];
    /* 0x0D */ u8 unk_0D;
    /* 0x0E */ u8 unk_0E[0x1A];
    /* 0x28 */ struct MpMobyClassHeadersSlots *slots;
};

/* `mp_multitap_client`. */
struct MpMultitapClient {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ s32 server;
};

/* `mp_net_config_request`. */
struct MpNetConfigRequest {
    /* 0x000 */ u8 *buffer;
    /* 0x004 */ s32 type;
    /* 0x008 */ u8 unk_08[0x8];
    /* 0x010 */ s8 name[256];
    /* 0x110 */ s8 options[112];
};

/* `mp_pad_request`. */
struct MpPadRequest {
    /* 0x00 */ s32 command;
    /* 0x04 */ s32 port;
    /* 0x08 */ s32 slot;
    /* 0x0C */ s32 mask;
    /* 0x10 */ s32 result;
    /* 0x14 */ s32 result_14;
};

/* `mp_pad_slots`. */
struct MpPadSlots {
    /* 0x00 */ void *frames;
    /* 0x04 */ void *output;
    /* 0x08 */ u8 unk_08[0x8];
    /* 0x10 */ s32 open;
    /* 0x14 */ s32 slot_state;
    /* 0x18 */ s32 slot_flags;
};

/* `mp_primary_pad`. */
struct MpPrimaryPad {
    /* 0x000 */ u8 unk_00[0x1A4];
    /* 0x1A4 */ s32 buttons;
};

/* `mp_screen_width`. */
struct MpScreenWidth {
    /* 0x00 */ s32 width;
    /* 0x04 */ s32 height;
    /* 0x08 */ s32 x;
    /* 0x0C */ s32 y;
    /* 0x10 */ s32 left;
    /* 0x14 */ s32 top;
    /* 0x18 */ s32 right;
    /* 0x1C */ s32 bottom;
};

/* `mp_sif_command_state`. */
struct MpSifCommandState {
    /* 0x00 */ void *receive_buffer;
    /* 0x04 */ void *work_buffer;
    /* 0x08 */ s32 destination;
    /* 0x0C */ void *system_handlers;
    /* 0x10 */ s32 system_count;
    /* 0x14 */ s32 user_handlers;
    /* 0x18 */ s32 user_count;
    /* 0x1C */ s32 *registers;
};

/* `mp_sky_header`. */
struct MpSkyHeader {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ s16 relocated;
    /* 0x06 */ s16 layer_count;
    /* 0x08 */ u8 unk_08[0x4];
    /* 0x0C */ s16 image_count;
    /* 0x0E */ u8 unk_0E[0x2];
    /* 0x10 */ u8 *images;
    /* 0x14 */ s32 palette_data;
    /* 0x18 */ s32 image_data;
    /* 0x1C */ s32 optional_data;
    /* 0x20 */ void *layers[1];
};

/* `mp_sound_state`, the data at 0x80. */
struct MpSoundStateSlots {
    /* 0x00 */ u8 unk_00[0x50];
    /* 0x50 */ u8 state;
    /* 0x51 */ u8 unk_51[0x2F];
};

/* `mp_splash_state`. */
struct MpSplashState {
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 timer;
    /* 0x08 */ s32 scene_arg;
    /* 0x0C */ s32 initial_value;
    /* 0x10 */ s32 background_texture;
    /* 0x14 */ f32 unk_14;
};

/* `mp_stream_state`. */
struct MpStreamState {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ s16 read_state;
    /* 0x06 */ u8 cancel_read;
    /* 0x07 */ u8 suspended;
    /* 0x08 */ s32 sector;
    /* 0x0C */ u8 unk_0C[0x4];
    /* 0x10 */ s32 sectors;
    /* 0x14 */ s32 destination;
    /* 0x18 */ void *read_callback;
    /* 0x1C */ s32 callback_arg;
    /* 0x20 */ u8 unk_20[0x20];
    /* 0x40 */ u8 unk_40[0x10];
};

/* `mp_string_table_info`. */
struct MpStringTableInfo {
    /* 0x00 */ u8 unk_00[0x2C];
    /* 0x2C */ s32 count;
};

/* `mp_timer_state`. */
struct MpTimerState {
    /* 0x00 */ unsigned long overflows;
    /* 0x08 */ s32 handler_id;
    /* 0x0C */ s32 generation;
    /* 0x10 */ s32 allocated;
    /* 0x14 */ void *free_list;
    /* 0x18 */ void *unk_18;
    /* 0x1C */ s32 active_id;
};

/* `mp_transition_mode_state`. */
struct MpTransitionModeState {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 flags;
};

/* `mp_transition_state`. */
struct MpTransitionState {
    /* 0x00 */ void *hero_;
    /* 0x04 */ u8 unk_04[0x14];
    /* 0x18 */ s32 first_slot;
    /* 0x1C */ u8 unk_1C[0x4];
    /* 0x20 */ s16 phase;
    /* 0x22 */ s16 frame;
    /* 0x24 */ u8 unk_24[0x4];
    /* 0x28 */ s16 unk_28;
    /* 0x2A */ s16 unk_2A;
    /* 0x2C */ s16 timer;
    /* 0x2E */ s16 scene_index;
    /* 0x30 */ s32 second_slot;
    /* 0x34 */ u8 unk_34[0x4];
    /* 0x38 */ unsigned long cached_tex0;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ u8 unk_4C[0x18];
    /* 0x64 */ s32 handle;
};

/* `mp_view_context`. */
struct MpViewContext {
    /* 0x000 */ u8 unk_00[0xB0];
    /* 0x0B0 */ f32 unk_B0;
    /* 0x0B4 */ f32 unk_B4;
    /* 0x0B8 */ u8 unk_B8[0x170];
    /* 0x228 */ f32 unk_228;
    /* 0x22C */ f32 unk_22C;
    /* 0x230 */ u8 unk_230[0x8];
    /* 0x238 */ f32 unk_238;
    /* 0x23C */ f32 unk_23C;
    /* 0x240 */ s32 unk_240;
    /* 0x244 */ s32 unk_244;
    /* 0x248 */ s32 unk_248;
    /* 0x24C */ s32 unk_24C;
    /* 0x250 */ s32 unk_250;
    /* 0x254 */ s32 unk_254;
    /* 0x258 */ s32 unk_258;
    /* 0x25C */ s32 red;
    /* 0x260 */ s32 green;
    /* 0x264 */ s32 blue;
};

/* `mp_view_parameters`. */
struct MpViewParameters {
    /* 0x000 */ s32 fog_color;
    /* 0x004 */ s32 tag_control;
    /* 0x008 */ s32 tag_registers;
    /* 0x00C */ s32 tag_high;
    /* 0x010 */ vu0_q unk_10;
    /* 0x020 */ vu0_q unk_20;
    /* 0x030 */ vu0_q unk_30;
    /* 0x040 */ vu0_q unk_40;
    /* 0x050 */ vu0_q unk_50;
    /* 0x060 */ vu0_q unk_60;
    /* 0x070 */ s32 unk_70;
    /* 0x074 */ s32 unk_74;
    /* 0x078 */ s32 unk_78;
    /* 0x07C */ s32 unk_7C;
    /* 0x080 */ s32 unk_80;
    /* 0x084 */ s32 unk_84;
    /* 0x088 */ s32 unk_88;
    /* 0x08C */ s32 unk_8C;
    /* 0x090 */ s32 unk_90;
    /* 0x094 */ s32 unk_94;
    /* 0x098 */ s32 unk_98;
    /* 0x09C */ s32 unk_9C;
    /* 0x0A0 */ f32 near_clip;
    /* 0x0A4 */ f32 far_clip;
    /* 0x0A8 */ f32 aspect_x;
    /* 0x0AC */ f32 aspect_y;
    /* 0x0B0 */ vu0_q horizontal_fov;
    /* 0x0C0 */ f32 proj;
    /* 0x0C4 */ f32 unk_C4;
    /* 0x0C8 */ f32 unk_C8;
    /* 0x0CC */ f32 unk_CC;
    /* 0x0D0 */ f32 unk_D0;
    /* 0x0D4 */ f32 unk_D4;
    /* 0x0D8 */ f32 unk_D8;
    /* 0x0DC */ f32 unk_DC;
    /* 0x0E0 */ f32 unk_E0;
    /* 0x0E4 */ f32 unk_E4;
    /* 0x0E8 */ f32 unk_E8;
    /* 0x0EC */ f32 unk_EC;
    /* 0x0F0 */ f32 unk_F0;
    /* 0x0F4 */ f32 unk_F4;
    /* 0x0F8 */ f32 unk_F8;
    /* 0x0FC */ f32 unk_FC;
    /* 0x100 */ f32 proj2[11];
    /* 0x12C */ f32 unk_12C;
    /* 0x130 */ u8 unk_130[0x10];
    /* 0x140 */ f32 proj3;
    /* 0x144 */ u8 unk_144[0x10];
    /* 0x154 */ f32 unk_154;
    /* 0x158 */ u8 unk_158[0x10];
    /* 0x168 */ f32 unk_168;
    /* 0x16C */ u8 unk_16C[0xC];
    /* 0x178 */ f32 unk_178;
    /* 0x17C */ u8 unk_17C[0x4];
    /* 0x180 */ vu0_q unk_180;
    /* 0x190 */ vu0_q unk_190;
    /* 0x1A0 */ vu0_q center_x;
    /* 0x1B0 */ f32 unk_1B0;
    /* 0x1B4 */ f32 unk_1B4;
    /* 0x1B8 */ f32 unk_1B8;
    /* 0x1BC */ f32 unk_1BC;
    /* 0x1C0 */ vu0_q unk_1C0;
    /* 0x1D0 */ f32 unk_1D0;
    /* 0x1D4 */ f32 unk_1D4;
    /* 0x1D8 */ f32 unk_1D8;
    /* 0x1DC */ f32 unk_1DC;
    /* 0x1E0 */ vu0_q unk_1E0;
    /* 0x1F0 */ vu0_q unk_1F0;
    /* 0x200 */ vu0_q unk_200;
    /* 0x210 */ f32 half_width;
    /* 0x214 */ f32 half_height;
    /* 0x218 */ f32 scr_x;
    /* 0x21C */ f32 scr_y;
    /* 0x220 */ f32 fog_mul;
    /* 0x224 */ f32 fog_add;
    /* 0x228 */ f32 fog_near;
    /* 0x22C */ f32 fog_far_dist;
    /* 0x230 */ f32 fog_slope;
    /* 0x234 */ f32 fog_base;
    /* 0x238 */ f32 near_intensity;
    /* 0x23C */ f32 far_intensity;
    /* 0x240 */ s32 left;
    /* 0x244 */ s32 right;
    /* 0x248 */ s32 top;
    /* 0x24C */ s32 bottom;
    /* 0x250 */ s32 fog_red_;
    /* 0x254 */ s32 green;
    /* 0x258 */ s32 blue;
    /* 0x25C */ u8 unk_25C[0xC];
    /* 0x268 */ s32 wide_split;
    /* 0x26C */ u8 unk_26C[0x4];
};

/* `mp_weapon_tuning`. */
struct MpWeaponTuning {
    /* 0x000 */ s16 ints[26];
    /* 0x034 */ f32 floats_b[25];
    /* 0x098 */ f32 floats_c[25];
    /* 0x0FC */ f32 floats_d[25];
    /* 0x160 */ f32 floats_e[25];
    /* 0x1C4 */ f32 unk_1C4;
    /* 0x1C8 */ f32 unk_1C8;
    /* 0x1CC */ f32 unk_1CC;
    /* 0x1D0 */ f32 unk_1D0;
    /* 0x1D4 */ f32 unk_1D4;
    /* 0x1D8 */ s32 unk_1D8;
};

#endif
