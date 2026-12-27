#ifndef STRUCTS_GLOBALS_HERO_H
#define STRUCTS_GLOBALS_HERO_H

/*
 * Globals of hero. A struct has the fields that the code reads and writes; the rest is unknown.
 */

#include "common.h"
#include "vu0.h"

/* `collision_output`. */
struct CollisionOutput {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ void *unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ u8 unk_30[0x10];
    /* 0x40 */ vu0_v4 unk_40;
};

/* `damage_queue_entries`. */
struct DamageQueueEntries {
    /* 0x00 */ vu0_q unk_00;
    /* 0x10 */ vu0_v4 direction;
    /* 0x20 */ void *target;
    /* 0x24 */ u32 flags;
    /* 0x28 */ u8 kind;
    /* 0x29 */ u8 unk_29;
    /* 0x2A */ u16 unk_2A;
    /* 0x2C */ f32 amount;
    /* 0x30 */ u32 flags30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ void *owner;
    /* 0x3C */ s32 unk_3C;
};

/* `game_cameras`. */
struct GameCameras {
    /* 0x000 */ u8 unk_00[0x8];
    /* 0x008 */ f32 unk_08;
    /* 0x00C */ u8 unk_0C[0x14];
    /* 0x020 */ f32 unk_20;
    /* 0x024 */ u8 unk_24[0x4];
    /* 0x028 */ s32 timer;
    /* 0x02C */ s32 unk_2C;
    /* 0x030 */ u8 unk_30[0x10];
    /* 0x040 */ f32 unk_40;
    /* 0x044 */ u8 unk_44[0x4];
    /* 0x048 */ s32 unk_48;
    /* 0x04C */ u8 unk_4C[0x4];
    /* 0x050 */ void *object;
    /* 0x054 */ u8 unk_54[0x3FC];
    /* 0x450 */ s32 unk_450;
    /* 0x454 */ u8 unk_454[0xC];
};

/* `hero_attach_mats`. */
struct HeroAttachMats {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ vu0_q unk_30;
};

/* `hero_attack_anim_table`. */
struct HeroAttackAnimTable {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ s32 state;
    /* 0x08 */ u8 unk_08[0x10];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 unk_24[0x8];
};

/* `hero_attack_data`. */
struct HeroAttackData {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ s32 state;
    /* 0x08 */ u8 unk_08[0x10];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 unk_1C[0x4];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 unk_24[0x8];
};

/* `hero_fire_layer_pose_buffers`. */
struct HeroFireLayerPoseBuffers {
    /* 0x000 */ u8 first[1536];
    /* 0x600 */ u8 second[1536];
};

/* `hero_gravity_center`. */
struct HeroGravityCenter {
    /* 0x0000 */ vu0_q pos;
    /* 0x0010 */ u8 unk_10[0x2534];
    /* 0x2544 */ u8 unk_2544;
    /* 0x2545 */ u8 unk_2545[0xB];
};

/* `hero_melee_attack_table`. */
struct HeroMeleeAttackTable {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ s32 state;
    /* 0x08 */ u8 unk_08[0xC];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 hit_from;
    /* 0x20 */ s32 hit_to;
    /* 0x24 */ u8 unk_24[0x8];
};

/* `hero_melee_attacks`. */
struct HeroMeleeAttacks {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ s32 state;
    /* 0x08 */ u8 unk_08[0x10];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 unk_24[0x8];
};

/* `hero_pickup_point`. */
struct HeroPickupPoint {
    /* 0x00 */ f32 velocity[4];
};

/* `hero_rotation`. */
struct HeroRotation {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 pitch;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 unk_0C[0x4];
};

/* `hero_spawn_transform`. */
struct HeroSpawnTransform {
    /* 0x00 */ vu0_q pos;
    /* 0x10 */ vu0_q rot;
};

/* `hero_walk_speed_bands`. */
struct HeroWalkSpeedBands {
    /* 0x00 */ f32 start;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ u8 unk_08[0x8];
};

/* `temp_moby_class_stack`. */
struct TempMobyClassStack {
    /* 0x00 */ s32 count;
    /* 0x04 */ s32 ids[8];
    /* 0x24 */ s32 values[8];
    /* 0x44 */ s32 saved[8];
    /* 0x64 */ s32 other[8];
    /* 0x84 */ s32 tail[8];
};

/* `usage_records`. */
struct UsageRecords {
    /* 0x00 */ u16 count;
    /* 0x02 */ u8 unk_02[0x2];
    /* 0x04 */ u32 maximum;
    /* 0x08 */ u32 levels;
};

/* `mp_local_heroes`, the data at 0x2524, the data at 0x68. */
struct MpLocalHeroesUnk2524Unk68 {
    /* 0x00 */ void *unk_00;
    /* 0x04 */ u8 unk_04[0x2C];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ s16 unk_34;
    /* 0x36 */ u8 unk_36[0x2];
    /* 0x38 */ u8 unk_38;
    /* 0x39 */ u8 unk_39[0x5];
    /* 0x3E */ u8 unk_3E;
    /* 0x3F */ u8 unk_3F[0x1];
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ u8 unk_44[0x2C];
    /* 0x70 */ void *ratchet;
};

/* `mp_local_heroes`, the data at 0x2524. */
struct MpLocalHeroesUnk2524 {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x4];
    /* 0x24 */ u8 *unk_24;
    /* 0x28 */ u8 unk_28[0x8];
    /* 0x30 */ u8 unk_30;
    /* 0x31 */ u8 unk_31[0x3];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0x2C];
    /* 0x62 */ u8 unk_62;
    /* 0x63 */ u8 unk_63[0x5];
    /* 0x68 */ struct MpLocalHeroesUnk2524Unk68 *unk_68;
    /* 0x6C */ u8 unk_6C[0x12];
    /* 0x7E */ u8 unk_7E;
    /* 0x7F */ u8 unk_7F[0x3F];
    /* 0xBE */ s8 unk_BE;
    /* 0xBF */ u8 unk_BF[0x1];
    /* 0xC0 */ u8 unk_C0[48];
    /* 0xF0 */ vu0_v4 unk_F0;
};

/* `mp_local_heroes`, the data at 0x2530. */
struct MpLocalHeroesUnk2530 {
    /* 0x000 */ u8 unk_00[0x10];
    /* 0x010 */ vu0_v4 unk_10;
    /* 0x020 */ u8 unk_20[0x25B];
    /* 0x27B */ u8 unk_27B;
    /* 0x27C */ u8 unk_27C[0x104];
    /* 0x380 */ u8 unk_380[16];
};

/* `mp_local_heroes`, the data at 0x2534. */
struct MpLocalHeroesUnk2534 {
    /* 0x000 */ u8 unk_00[0x1A0];
    /* 0x1A0 */ s32 unk_1A0;
    /* 0x1A4 */ u8 unk_1A4[0x28];
    /* 0x1CC */ s32 unk_1CC;
    /* 0x1D0 */ u8 unk_1D0[0x39C];
    /* 0x56C */ void *unk_56C;
    /* 0x570 */ u8 *unk_570;
};

/* `mp_local_heroes`, the data at 0x2558, the data at 0x4. */
struct MpLocalHeroesUnk2558Unk04 {
    /* 0x00 */ u8 unk_00[0x38];
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ u8 unk_3C[0xC];
    /* 0x48 */ s32 item_in_hand;
    /* 0x4C */ u8 unk_4C[0x34];
    /* 0x80 */ u16 unk_80;
    /* 0x82 */ u16 unk_82;
    /* 0x84 */ u16 unk_84;
    /* 0x86 */ u8 unk_86[0x2];
};

/* `mp_local_heroes`, the data at 0x2558. */
struct MpLocalHeroesUnk2558 {
    /* 0x000 */ u8 unk_00[0x4];
    /* 0x004 */ struct MpLocalHeroesUnk2558Unk04 *unk_04;
    /* 0x008 */ u8 unk_08[0x8];
    /* 0x010 */ u8 track[16];
    /* 0x020 */ u8 unk_20[0x140];
    /* 0x160 */ s32 unk_160;
    /* 0x164 */ s32 unk_164;
    /* 0x168 */ u8 unk_168[0x4];
    /* 0x16C */ s32 unk_16C;
    /* 0x170 */ vu0_v4 unk_170;
    /* 0x180 */ vu0_v4 unk_180;
    /* 0x190 */ vu0_v4 unk_190;
    /* 0x1A0 */ u8 unk_1A0[0xAC0];
    /* 0xC60 */ s32 unk_C60;
    /* 0xC64 */ s32 unk_C64;
    /* 0xC68 */ u8 unk_C68[0x8];
};

/* `mp_local_heroes`. */
struct MpLocalHeroes {
    /* 0x0000 */ s32 collector_uid;
    /* 0x0004 */ u8 unk_04[0x10];
    /* 0x0014 */ void *vtable;
    /* 0x0018 */ u8 unk_18[0x8];
    /* 0x0020 */ vu0_v4 matrix_x;
    /* 0x0030 */ u8 unk_30[0x10];
    /* 0x0040 */ vu0_v4 matrix_z;
    /* 0x0050 */ u8 unk_50[0x50];
    /* 0x00A0 */ vu0_v4 x;
    /* 0x00B0 */ vu0_v4 rotation;
    /* 0x00C0 */ u8 unk_C0[0x20];
    /* 0x00E0 */ f32 unk_E0[4];
    /* 0x00F0 */ u8 unk_F0[0xF0];
    /* 0x01E0 */ f32 capsule_top;
    /* 0x01E4 */ f32 capsule_bottom;
    /* 0x01E8 */ u8 unk_1E8[0xC];
    /* 0x01F4 */ f32 radius;
    /* 0x01F8 */ u8 unk_1F8[0xB0];
    /* 0x02A8 */ f32 ground_z;
    /* 0x02AC */ f32 ground_distance;
    /* 0x02B0 */ u8 unk_2B0[0x70];
    /* 0x0320 */ s16 timer_320;
    /* 0x0322 */ u8 unk_322[0xA];
    /* 0x032C */ s16 timer;
    /* 0x032E */ u8 unk_32E[0x42];
    /* 0x0370 */ s16 ground_type;
    /* 0x0372 */ u8 unk_372[0xB2];
    /* 0x0424 */ u8 *unk_424;
    /* 0x0428 */ u8 unk_428[0x50];
    /* 0x0478 */ s32 item_in_hand;
    /* 0x047C */ u8 unk_47C[0xD24];
    /* 0x11A0 */ u8 unk_11A0[64];
    /* 0x11E0 */ f32 look_cam_yaw;
    /* 0x11E4 */ u8 unk_11E4[0x1C];
    /* 0x1200 */ f32 look_cam_pitch;
    /* 0x1204 */ u8 unk_1204[0x8C];
    /* 0x1290 */ vu0_v4 look_cam_facing;
    /* 0x12A0 */ u8 unk_12A0[0x2C];
    /* 0x12CC */ s32 unk_12CC;
    /* 0x12D0 */ u8 unk_12D0[0x8];
    /* 0x12D8 */ s32 unk_12D8;
    /* 0x12DC */ u8 unk_12DC[0x50];
    /* 0x132C */ f32 look_eye_height;
    /* 0x1330 */ u8 unk_1330[0x6B0];
    /* 0x19E0 */ s16 unk_19E0;
    /* 0x19E2 */ u8 unk_19E2[0x24];
    /* 0x1A06 */ u8 gravity_mode;
    /* 0x1A07 */ u8 unk_1A07[0xA];
    /* 0x1A11 */ u8 pickup_instant;
    /* 0x1A12 */ u8 unk_1A12[0x2E];
    /* 0x1A40 */ u8 unk_1A40[16];
    /* 0x1A50 */ u8 unk_1A50[0x948];
    /* 0x2398 */ s32 idx;
    /* 0x239C */ s32 cnt;
    /* 0x23A0 */ u8 unk_23A0[0xB0];
    /* 0x2450 */ s32 camera_request;
    /* 0x2454 */ u8 unk_2454[0x22];
    /* 0x2476 */ u8 unk_2476;
    /* 0x2477 */ u8 unk_2477[0x4D];
    /* 0x24C4 */ u8 unk_24C4;
    /* 0x24C5 */ u8 unk_24C5;
    /* 0x24C6 */ u8 unk_24C6[0x3];
    /* 0x24C9 */ u8 local_player;
    /* 0x24CA */ u8 unk_24CA[0x50];
    /* 0x251A */ u8 unk_251A;
    /* 0x251B */ u8 unk_251B[0x1];
    /* 0x251C */ s32 unk_251C;
    /* 0x2520 */ f32 *unk_2520;
    /* 0x2524 */ struct MpLocalHeroesUnk2524 *body_moby;
    /* 0x2528 */ s32 unk_2528;
    /* 0x252C */ u8 unk_252C[0x4];
    /* 0x2530 */ struct MpLocalHeroesUnk2530 *own_camera;
    /* 0x2534 */ struct MpLocalHeroesUnk2534 *unk_2534;
    /* 0x2538 */ f32 unk_2538;
    /* 0x253C */ f32 unk_253C;
    /* 0x2540 */ f32 unk_2540;
    /* 0x2544 */ s32 player_index;
    /* 0x2548 */ s32 team;
    /* 0x254C */ s32 vehicle_mode;
    /* 0x2550 */ u8 unk_2550[0x4];
    /* 0x2554 */ u8 unk_2554;
    /* 0x2555 */ u8 unk_2555[0x3];
    /* 0x2558 */ struct MpLocalHeroesUnk2558 *net_data;
    /* 0x255C */ u8 unk_255C[0x3];
    /* 0x255F */ u8 unk_255F;
    /* 0x2560 */ u8 unk_2560[0x1DAC];
    /* 0x430C */ u8 unk_430C[16];
    /* 0x431C */ u8 unk_431C[0x1E4];
};

/* `mp_remote_hero_records`, the data at 0x2558, the data at 0x4. */
struct MpRemoteHeroRecordsUnk2558Unk04 {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 unk_0C[0x4];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ u8 unk_20[0x18];
    /* 0x38 */ s32 collector_uid;
    /* 0x3C */ u8 team;
    /* 0x3D */ u8 unk_3D[0x3];
    /* 0x40 */ s32 team2;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ u8 unk_48[0xC];
    /* 0x54 */ s32 player;
    /* 0x58 */ s32 unk_58[3];
    /* 0x64 */ s32 unk_64[3];
    /* 0x70 */ s32 unk_70[3];
};

/* `mp_remote_hero_records`, the data at 0x2558. */
struct MpRemoteHeroRecordsUnk2558 {
    /* 0x000 */ u8 unk_00[0x4];
    /* 0x004 */ struct MpRemoteHeroRecordsUnk2558Unk04 *unk_04;
    /* 0x008 */ u8 unk_08[0x8];
    /* 0x010 */ u8 track[240];
    /* 0x100 */ void *unk_100;
    /* 0x104 */ u8 unk_104[0xAC];
    /* 0x1B0 */ u8 unk_1B0[1];
    /* 0x1B1 */ u8 unk_1B1[0x3];
};

#endif
