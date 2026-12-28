#ifndef STRUCTS_SHARED_HERO_RECORDS_H
#define STRUCTS_SHARED_HERO_RECORDS_H

/* Records that the shared hero code reads and writes and that no other header has.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "version.h"
#include "common.h"
#include "vu0.h"

struct Moby;

/* Used by clank_throw_spawn_us. */
struct ClankThrowRecord {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04[4];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 unk_0C[0x14];
    /* 0x20 */ vu0_v4 unk_20;
};

/* Used by configure_hero_point_effect_emission. */
struct ConfigureHeroPointRatchet {
    /* 0x0000 */ u8 unk_00[0x1410];
    /* 0x1410 */ f32 unk_1410;
    /* 0x1414 */ f32 unk_1414;
    /* 0x1418 */ s32 unk_1418;
    /* 0x141C */ u16 unk_141C;
    /* 0x141E */ u16 unk_141E;
};

/* Used by crank_release_player. */
struct CrankReleasePlayerRecord {
    /* 0x0000 */ u8 unk_00[0x1a14];
    /* 0x1A14 */ u8 unk_1A14;
    /* 0x1A15 */ u8 unk_1A15[0xab4];
    /* 0x24C9 */ u8 player;
    /* 0x24CA */ u8 unk_24CA[0x5a];
    /* 0x2524 */ void *player_moby;
    /* 0x2528 */ u8 unk_2528[8];
    /* 0x2530 */ void *unk_2530;
};

/* Used by flag, hero_place_mp and 3 more. */
struct FlagRecord {
    /* 0x0000 */ u8 unk_00[0x14];
    /* 0x0014 */ void *vtable;
    /* 0x0018 */ u8 unk_18[0x88];
    /* 0x00A0 */ vu0_v4 position;
    /* 0x00B0 */ vu0_v4 rotation;
    /* 0x00C0 */ u8 unk_C0[0x230];
    /* 0x02F0 */ s32 state_timer;
    /* 0x02F4 */ u8 unk_2F4[0xccc];
    /* 0x0FC0 */ vu0_v4 move_dir;
    /* 0x0FD0 */ f32 move_yaw;
    /* 0x0FD4 */ u8 unk_FD4[0xa10];
    /* 0x19E4 */ u8 unk_19E4[2];
    /* 0x19E6 */ u8 state_type[1];
    /* 0x19E7 */ u8 prev_state[0xb49];
    /* 0x2530 */ void *own_camera;
    /* 0x2534 */ u8 unk_2534[0x24];
    /* 0x2558 */ void *net_data;
    /* 0x255C */ u8 unk_255C[1];
    /* 0x255D */ u8 unk_255D;
    /* 0x255E */ u8 unk_255E;
    /* 0x255F */ u8 unk_255F;
    /* 0x2560 */ u8 unk_2560[0xc];
    /* 0x256C */ u8 unk_256C[0x27b4];
    /* 0x4D20 */ u8 unk_4D20;
    /* 0x4D21 */ u8 unk_4D21[1];
    /* 0x4D22 */ u8 unk_4D22;
    /* 0x4D23 */ u8 unk_4D23;
    /* 0x4D24 */ u8 recorded_state;
    /* 0x4D25 */ u8 unk_4D25[0xb];
    /* 0x4D30 */ vu0_v4 received_position;
    /* 0x4D40 */ vu0_v4 unk_4D40;
    /* 0x4D50 */ vu0_v4 unk_4D50;
    /* 0x4D60 */ u8 unk_4D60[0x10];
    /* 0x4D70 */ vu0_v4 unk_4D70;
    /* 0x4D80 */ u8 unk_4D80[8];
    /* 0x4D88 */ s32 unk_4D88;
};

/* Used by func_L01_0050F410 and func_L01_005133E8. */
struct ClassL01_0050f410Record {
    /* 0x0000 */ u8 unk_00[0x150];
    /* 0x0150 */ vu0_v4 carried;
    /* 0x0160 */ u8 unk_160[0x1558];
    /* 0x16B8 */ f32 unk_16B8;
    /* 0x16BC */ f32 pull_back;
    /* 0x16C0 */ f32 unk_16C0;
    /* 0x16C4 */ f32 unk_16C4;
    /* 0x16C8 */ u8 unk_16C8[0xef8];
    /* 0x25C0 */ void *body_moby;
};

/* Used by func_L39_00642048. */
struct ClassL39_00642048Record {
    /* 0x0000 */ u8 unk_00[0x30c];
    /* 0x030C */ s32 unk_30C;
    /* 0x0310 */ u8 unk_310[0x16f7];
    /* 0x1A07 */ u8 firing;
    /* 0x1A08 */ u8 unk_1A08[0x948];
    /* 0x2350 */ s32 item_history_next;
    /* 0x2354 */ s32 unk_2354;
    /* 0x2358 */ u8 unk_2358[0x158];
    /* 0x24B0 */ s32 unk_24B0;
    /* 0x24B4 */ s32 unk_24B4;
};

/* Used by func_L39_0065F168 and hero_spawn_local_mp. */
struct HeroSpawnLocalRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
};

/* Used by gadget_install and gadget_select. */
struct GadgetFile {
    /* 0x00 */ s32 file;
    /* 0x04 */ u8 unk_04[4];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
};

/* Used by get_state, hero_camera_option_active_mp and 6 more. */
struct GetStateRecord {
    /* 0x0000 */ u8 unk_00;
    /* 0x0001 */ u8 unk_01[0x13];
    /* 0x0014 */ void *vtable;
    /* 0x0018 */ u8 unk_18[0x8];
    /* 0x0020 */ u8 unk_20[0x80];
    /* 0x00A0 */ vu0_v4 position;
    /* 0x00B0 */ u8 unk_B0[0x30];
    /* 0x00E0 */ u8 unk_E0[0x210];
    /* 0x02F0 */ s32 state_timer;
    /* 0x02F4 */ u8 unk_2F4[0x18];
    /* 0x030C */ s32 unk_30C;
    /* 0x0310 */ u8 unk_310[0xa0];
    /* 0x03B0 */ vu0_v4 aim_dir;
    /* 0x03C0 */ u8 unk_3C0[0x20];
    /* 0x03E0 */ s32 lockon_target;
    /* 0x03E4 */ u8 unk_3E4[0x90];
    /* 0x0474 */ s32 unk_474;
    /* 0x0478 */ u8 unk_478[0x2b8];
    /* 0x0730 */ vu0_v4 unk_730;
    /* 0x0740 */ u8 unk_740[0x938];
    /* 0x1078 */ void *target_1078;
    /* 0x107C */ u8 unk_107C[0x1b0];
    /* 0x122C */ s32 target_122C;
    /* 0x1230 */ u8 unk_1230[0x20];
    /* 0x1250 */ f32 look_cam_weight;
    /* 0x1254 */ u8 unk_1254[0xbc];
    /* 0x1310 */ s32 look_cam_mode;
    /* 0x1314 */ u8 unk_1314[0x24];
    /* 0x1338 */ u8 unk_1338[4];
    /* 0x133C */ u8 unk_133C[0x5b4];
    /* 0x18F0 */ vu0_v4 unk_18F0;
    /* 0x1900 */ u8 unk_1900[0xe4];
    /* 0x19E4 */ u8 unk_19E4[0x23];
    /* 0x1A07 */ u8 firing;
    /* 0x1A08 */ u8 wading;
    /* 0x1A09 */ u8 unk_1A09[2];
    /* 0x1A0B */ u8 no_firing;
    /* 0x1A0C */ u8 tilt_disabled;
    /* 0x1A0D */ u8 unk_1A0D;
    /* 0x1A0E */ u8 unk_1A0E[6];
    /* 0x1A14 */ u8 is_local;
    /* 0x1A15 */ u8 unk_1A15[0x2b];
    /* 0x1A40 */ u8 owned_items[0xa89];
    /* 0x24C9 */ u8 local_player;
    /* 0x24CA */ u8 unk_24CA[0x35];
    /* 0x24FF */ u8 unk_24FF;
    /* 0x2500 */ u8 unk_2500[0x24];
    /* 0x2524 */ void *body_moby;
    /* 0x2528 */ u8 unk_2528[8];
    /* 0x2530 */ void *own_camera;
    /* 0x2534 */ void *unk_2534;
    /* 0x2538 */ u8 unk_2538[0xc];
    /* 0x2544 */ s32 player_index;
    /* 0x2548 */ s32 team;
};

/* Used by hand_slots_update. */
struct HandSlotsSlotData {
    /* 0x0000 */ u8 unk_00[0x1200];
    /* 0x1200 */ struct Moby *obj;
    /* 0x1204 */ u8 unk_1204[0x17];
    /* 0x121B */ u8 unk_121B;
    /* 0x121C */ u8 unk_121C[4];
    /* 0x1220 */ s32 unk_1220;
    /* 0x1224 */ s32 unk_1224;
};

/* Used by hero_aim_pitch_update_mp. */
struct HeroAimPitchRecord {
    /* 0x0000 */ u8 unk_00[0xa0];
    /* 0x00A0 */ u8 unk_A0[0x154];
    /* 0x01F4 */ f32 radius;
    /* 0x01F8 */ u8 unk_1F8[0x150];
    /* 0x0348 */ s16 timer;
    /* 0x034A */ u8 unk_34A[0x12a];
    /* 0x0474 */ s32 unk_474;
    /* 0x0478 */ s32 sel;
    /* 0x047C */ u8 unk_47C[0x8c4];
    /* 0x0D40 */ f32 unk_D40;
    /* 0x0D44 */ f32 unk_D44;
    /* 0x0D48 */ u8 unk_D48[0x3c];
    /* 0x0D84 */ f32 unk_D84;
    /* 0x0D88 */ f32 unk_D88;
    /* 0x0D8C */ u8 unk_D8C[0x64];
    /* 0x0DF0 */ f32 fall_tilt;
    /* 0x0DF4 */ f32 unk_DF4;
    /* 0x0DF8 */ u8 unk_DF8[0x3c];
    /* 0x0E34 */ f32 unk_E34;
    /* 0x0E38 */ f32 unk_E38;
    /* 0x0E3C */ u8 unk_E3C[0x3c4];
    /* 0x1200 */ f32 look_cam_pitch;
    /* 0x1204 */ u8 unk_1204[0x10c];
    /* 0x1310 */ s32 look_cam_mode;
    /* 0x1314 */ u8 unk_1314[0x6f1];
    /* 0x1A05 */ u8 unk_1A05;
    /* 0x1A06 */ u8 unk_1A06[1];
    /* 0x1A07 */ u8 firing;
    /* 0x1A08 */ u8 wading;
    /* 0x1A09 */ u8 unk_1A09[2];
    /* 0x1A0B */ u8 no_firing;
    /* 0x1A0C */ u8 unk_1A0C[0xB];
    /* 0x1A17 */ u8 unk_1A17[0x10];
};

/* Used by hero_align_up_mp. */
struct HeroAlignUpMatrix {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ vu0_v4 unk_30;
};

/* Used by hero_anim_layer_play and moby_anim_layer_update. */
struct HeroAnimLayerRecord {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 unk_0C[0x14];
    /* 0x20 */ u8 keyframe;
    /* 0x21 */ u8 unk_21;
    /* 0x22 */ u8 sequence_22;
    /* 0x23 */ u8 sequence_23;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ u8 unk_30[4];
    /* 0x34 */ s32 unk_34;
};

/* Used by hero_anim_layers_update and moby_anim_layer_frame_number. */
struct HeroAnimLayersLayer {
    /* 0x00 */ u8 unk_00[5];
    /* 0x05 */ u8 unk_05;
    /* 0x06 */ u8 unk_06[2];
    /* 0x08 */ u8 unk_08[0x18];
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 unk_21;
    /* 0x22 */ u8 unk_22;
    /* 0x23 */ u8 unk_23;
    /* 0x24 */ f32 blend;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ u8 unk_2C[8];
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ void *from;
    /* 0x3C */ void *unk_3C;
};

/* Used by hero_camera_option_active_mp_us. */
struct HeroCameraOptionRecord {
    /* 0x0000 */ u8 unk_00[0x35c];
    /* 0x035C */ s32 timer;
    /* 0x0360 */ u8 unk_360[0x1684];
    /* 0x19E4 */ u8 unk_19E4[0x30];
    /* 0x1A14 */ u8 is_local;
    /* 0x1A15 */ u8 unk_1A15[0xb1b];
    /* 0x2530 */ void *own_camera;
    /* 0x2534 */ u8 unk_2534[0x10];
    /* 0x2544 */ s32 player_index;
};

/* Used by hero_camera_publish_mp. */
struct HeroCameraPublishSnapshot {
    /* 0x000 */ u8 unk_00[0xf0];
    /* 0x0F0 */ s32 body_moby;
    /* 0x0F4 */ s32 unk_F4;
    /* 0x0F8 */ s32 unk_F8;
    /* 0x0FC */ s32 camera_request;
    /* 0x100 */ s32 unk_100;
    /* 0x104 */ s32 unk_104;
    /* 0x108 */ s32 unk_108;
    /* 0x10C */ f32 full_speed;
    /* 0x110 */ f32 flat_speed;
    /* 0x114 */ f32 ground_distance;
    /* 0x118 */ f32 unk_118;
    /* 0x11C */ s32 unk_11C;
    /* 0x120 */ s16 frames_off_ground;
    /* 0x122 */ s16 air_frames;
    /* 0x124 */ s16 magnet_mode;
    /* 0x126 */ s16 lockon_strafing;
    /* 0x128 */ s16 frames_to_land;
    /* 0x12A */ u8 past_jump_apex;
    /* 0x12B */ u8 unk_12B;
    /* 0x12C */ u8 unk_12C;
    /* 0x12D */ u8 unk_12D;
    /* 0x12E */ u8 unk_12E;
    /* 0x12F */ u8 unk_12F;
    /* 0x130 */ u8 unk_130;
    /* 0x131 */ u8 unk_131;
    /* 0x132 */ u8 unk_132;
    /* 0x133 */ u8 pickup_instant;
    /* 0x134 */ s32 unk_134;
    /* 0x138 */ s32 swing_target_moby;
    /* 0x13C */ f32 swing_yaw;
    /* 0x140 */ f32 swing_rest_length;
    /* 0x144 */ s32 unk_144;
    /* 0x148 */ f32 ledge_wall_yaw;
};

/* Used by hero_change_state and hero_change_state_mp. */
struct HeroChangeRecord {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ f32 swing_rest_length;
    /* 0x08 */ u8 unk_08[0x4];
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 unk_18[0xc];
    /* 0x24 */ f32 swing_rope_spring_k;
    /* 0x28 */ f32 damping;
    /* 0x2C */ f32 damage;
};

/* Used by hero_change_state. */
struct HeroChangeRow {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
};

/* Used by hero_change_state_vidcomic. */
struct HeroChangeStateTargetVars4 {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ f32 swing_rest_length;
    /* 0x08 */ u8 unk_08[4];
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 unk_18[0xc];
    /* 0x24 */ f32 swing_rope_spring_k;
    /* 0x28 */ f32 damping;
    /* 0x2C */ f32 swing_rope_max_speed;
};

/* Used by hero_change_state_vidcomic. */
struct HeroChangeStateAltAttackData {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
};

/* Used by hero_collision_size_update_mp. */
struct HeroCollisionSizeRecord {
    /* 0x0000 */ u8 unk_00[0xa0];
    /* 0x00A0 */ u8 unk_A0[0x130];
    /* 0x01D0 */ u8 unk_1D0[0x10];
    /* 0x01E0 */ u8 unk_1E0[4];
    /* 0x01E4 */ f32 capsule_bottom;
    /* 0x01E8 */ f32 capsule_top_target;
    /* 0x01EC */ f32 capsule_bottom_target;
    /* 0x01F0 */ f32 rate;
    /* 0x01F4 */ f32 radius;
    /* 0x01F8 */ u8 target[0x1e];
    /* 0x0216 */ u8 wall_hit;
    /* 0x0217 */ u8 unk_217[0xd9];
    /* 0x02F0 */ s32 state_timer;
    /* 0x02F4 */ u8 unk_2F4[0x80];
    /* 0x0374 */ u8 unk_374;
    /* 0x0375 */ u8 unk_375[0x1139];
    /* 0x14AE */ u8 past_jump_apex;
    /* 0x14AF */ u8 unk_14AF[0xd];
    /* 0x14BC */ s16 jump_push_frames;
    /* 0x14BE */ u8 unk_14BE[0xa];
    /* 0x14C8 */ f32 jump_capsule_bottom;
    /* 0x14CC */ u8 unk_14CC[0x1031];
    /* 0x24FD */ u8 unk_24FD;
    /* 0x24FE */ u8 unk_24FE[0x22];
    /* 0x2520 */ void *unk_2520;
};

/* Used by hero_collision_size_update_mp. */
struct HeroCollisionSizeSizes {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 rate;
    /* 0x14 */ f32 capsule_top_target;
    /* 0x18 */ f32 capsule_bottom_target;
};

/* Used by hero_die_mp. */
struct HeroDieRecord {
    /* 0x0000 */ u8 unk_00[0x610];
    /* 0x0610 */ s32 unk_610;
    /* 0x0614 */ u8 unk_614[0x13ff];
    /* 0x1A13 */ u8 unk_1A13;
    /* 0x1A14 */ u8 unk_1A14;
    /* 0x1A15 */ u8 unk_1A15[0xab7];
    /* 0x24CC */ s32 unk_24CC;
    /* 0x24D0 */ u8 unk_24D0;
    /* 0x24D1 */ u8 unk_24D1[0x30];
    /* 0x2501 */ u8 unk_2501;
    /* 0x2502 */ u8 unk_2502[0x42];
    /* 0x2544 */ u8 unk_2544;
    /* 0x2545 */ u8 unk_2545[3];
    /* 0x2548 */ s32 unk_2548;
};

/* Used by hero_draw_glows. */
struct HeroDrawGlowsRatchet {
    /* 0x0000 */ u8 unk_00[0x21c];
    /* 0x021C */ s16 unk_21C;
    /* 0x021E */ u8 unk_21E[0x180e];
    /* 0x1A2C */ f32 unk_1A2C;
    /* 0x1A30 */ u8 throw_landing[0x10];
    /* 0x1A40 */ u8 unk_1A40[0x14];
    /* 0x1A54 */ s32 unk_1A54;
    /* 0x1A58 */ u8 unk_1A58[0x868];
    /* 0x22C0 */ u8 glow_pos[0x10];
    /* 0x22D0 */ f32 glow_scale_22D0;
    /* 0x22D4 */ f32 glow_scale_22D4;
    /* 0x22D8 */ f32 glow_scale_22D8;
    /* 0x22DC */ u8 unk_22DC[0x308];
    /* 0x25E4 */ u8 body_kind;
    /* 0x25E5 */ u8 unk_25E5[0x29f];
    /* 0x2884 */ s16 pack_moves_locked;
    /* 0x2886 */ u8 unk_2886[2];
    /* 0x2888 */ s16 unk_2888;
    /* 0x288A */ u8 unk_288A[0x1e];
    /* 0x28A8 */ s16 unk_28A8;
    /* 0x28AA */ u8 unk_28AA[2];
    /* 0x28AC */ s32 unk_28AC;
};

/* Used by hero_drop_flag_mp_us. */
struct HeroDropFlagRecord {
    /* 0x0000 */ u8 unk_00[0x1a14];
    /* 0x1A14 */ u8 is_local;
    /* 0x1A15 */ u8 unk_1A15[0xa93];
    /* 0x24A8 */ s16 timer;
    /* 0x24AA */ s8 unk_24AA;
    /* 0x24AB */ u8 unk_24AB[0x1e];
    /* 0x24C9 */ u8 local_player;
    /* 0x24CA */ u8 unk_24CA[0x52];
    /* 0x251C */ s32 unk_251C;
};

/* Used by hero_equip_items_mp. */
struct HeroEquipItemsRecord2 {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ void *pclass;
    /* 0x28 */ u8 unk_28[9];
    /* 0x31 */ u8 in_view;
    /* 0x32 */ s16 draw_dist;
    /* 0x34 */ u8 unk_34[4];
    /* 0x38 */ long light;
    /* 0x40 */ u8 unk_40[0x22];
    /* 0x62 */ u8 lod_dist;
    /* 0x63 */ u8 metal_dist;
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ u8 unk_68[0x28];
    /* 0x90 */ void *collector_uid;
    /* 0x94 */ u8 unk_94[0x24];
    /* 0xB8 */ void *body_moby;
};

/* Used by hero_face_camera_mp. */
struct HeroFaceCameraHeroPtr {
    /* 0x0000 */ u8 unk_00[0x3ec];
    /* 0x03EC */ f32 lockon_strafe_turn_rate;
    /* 0x03F0 */ u8 unk_3F0[0xc];
    /* 0x03FC */ s32 unk_3FC;
    /* 0x0400 */ u8 unk_400[0x1c];
    /* 0x041C */ f32 turn_error;
    /* 0x0420 */ u8 unk_420[0xba0];
    /* 0x0FC0 */ vu0_v4 move_dir;
    /* 0x0FD0 */ f32 move_yaw;
    /* 0x0FD4 */ f32 yaw_rate;
    /* 0x0FD8 */ f32 yaw_error;
    /* 0x0FDC */ u8 unk_FDC[0xa38];
    /* 0x1A14 */ u8 is_local;
    /* 0x1A15 */ u8 unk_1A15[0x9a3];
    /* 0x23B8 */ f32 unk_23B8;
    /* 0x23BC */ u8 unk_23BC[4];
    /* 0x23C0 */ vu0_v4 forward;
};

/* Used by hero_find_rail. */
struct HeroFindRailRatchet {
    /* 0x0000 */ u8 unk_00[0x1f4];
    /* 0x01F4 */ s16 unk_1F4;
    /* 0x01F6 */ s16 unk_1F6;
    /* 0x01F8 */ u8 unk_1F8[0x276];
    /* 0x046E */ u8 past_jump_apex;
    /* 0x046F */ u8 unk_46F[0x161];
    /* 0x05D0 */ s32 rail_spline;
    /* 0x05D4 */ u8 unk_5D4[8];
    /* 0x05DC */ s32 rail_found;
    /* 0x05E0 */ s32 rail_off_frames;
    /* 0x05E4 */ u8 unk_5E4[0x50];
    /* 0x0634 */ s32 grind_search_flag;
    /* 0x0638 */ u8 unk_638[0x1f8c];
    /* 0x25C4 */ s32 state;
    /* 0x25C8 */ u8 unk_25C8[4];
    /* 0x25CC */ s32 state_type;
};

/* Used by hero_fire_layers_resume. */
struct HeroFireLayersLayer {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 unk_0C[0x1c];
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ u8 unk_2C[0xc];
    /* 0x38 */ void *unk_38;
    /* 0x3C */ void *unk_3C;
};

/* Used by hero_footsteps_update_mp. */
struct HeroFootstepsRecord {
    /* 0x000 */ u8 unk_00[0x2f0];
    /* 0x2F0 */ s32 state_timer;
    /* 0x2F4 */ u8 unk_2F4[0x87];
    /* 0x37B */ u8 ground_sound_class;
    /* 0x37C */ u8 unk_37C[0x2a0];
    /* 0x61C */ s32 anim_changing;
    /* 0x620 */ u8 unk_620[0x13C4];
    /* 0x19E4 */ u8 unk_19E4[0x2];
    /* 0x19E6 */ u8 state_type[0x10];
};

/* Used by hero_gravity_mode_mp. */
struct HeroGravityModeRecord {
    /* 0x000 */ u8 unk_00[0x2d8];
    /* 0x2D8 */ s16 magnet_mode;
    /* 0x2DA */ u8 unk_2DA[4];
    /* 0x2DE */ s16 air_frames;
    /* 0x2E0 */ u8 unk_2E0[0x5e];
    /* 0x33E */ s16 timer;
    /* 0x340 */ u8 unk_340[0x37];
    /* 0x377 */ u8 on_magnet_ground;
    /* 0x378 */ u8 unk_378;
    /* 0x379 */ u8 unk_379[0x166B];
    /* 0x19E4 */ u8 unk_19E4[0x5C];
    /* 0x1A40 */ u8 unk_1A40[0x10];
};

/* Used by hero_ground_settle_mp. */
struct HeroGroundSettleRecord {
    /* 0x0000 */ u8 unk_00[0xa0];
    /* 0x00A0 */ u8 unk_A0[8];
    /* 0x00A8 */ f32 target2;
    /* 0x00AC */ u8 unk_AC[0x74];
    /* 0x0120 */ u8 dir[8];
    /* 0x0128 */ f32 unk_128;
    /* 0x012C */ u8 unk_12C[0x2c];
    /* 0x0158 */ f32 unk_158;
    /* 0x015C */ u8 unk_15C[0x48];
    /* 0x01A4 */ f32 flat_speed;
    /* 0x01A8 */ u8 unk_1A8[0x28];
    /* 0x01D0 */ u8 unk_1D0[0x24];
    /* 0x01F4 */ f32 radius;
    /* 0x01F8 */ u8 unk_1F8[0x1e];
    /* 0x0216 */ u8 wall_hit;
    /* 0x0217 */ u8 unk_217[0x49];
    /* 0x0260 */ vu0_v4 ground_point;
    /* 0x0270 */ u8 unk_270[0x38];
    /* 0x02A8 */ f32 target;
    /* 0x02AC */ f32 ground_distance;
    /* 0x02B0 */ u8 unk_2B0[0x24];
    /* 0x02D4 */ s32 rate;
    /* 0x02D8 */ u8 unk_2D8[6];
    /* 0x02DE */ s16 air_frames;
    /* 0x02E0 */ s32 unk_2E0;
    /* 0x02E4 */ f32 high_z;
    /* 0x02E8 */ f32 current_z;
    /* 0x02EC */ u8 unk_2EC[0x171a];
    /* 0x1A06 */ u8 gravity_mode;
};

/* Used by hero_idle_look_mp. */
struct HeroIdleLookRecord {
    /* 0x0000 */ u8 unk_00[0x208];
    /* 0x0208 */ f32 wall_probe_distance;
    /* 0x020C */ u8 unk_20C[0x118];
    /* 0x0324 */ s32 unk_324;
    /* 0x0328 */ u8 unk_328[0xc];
    /* 0x0334 */ s16 timer;
    /* 0x0336 */ u8 unk_336[0x13e];
    /* 0x0474 */ s32 unk_474;
    /* 0x0478 */ s32 item_in_hand;
    /* 0x047C */ u8 unk_47C[0x3f8];
    /* 0x0874 */ f32 unk_874;
    /* 0x0878 */ f32 unk_878;
    /* 0x087C */ u8 unk_87C[0x158];
    /* 0x09D4 */ f32 unk_9D4;
    /* 0x09D8 */ f32 unk_9D8;
    /* 0x09DC */ u8 unk_9DC[0x69c];
    /* 0x1078 */ s32 hand_gun_target;
    /* 0x107C */ u8 unk_107C[0x18];
    /* 0x1094 */ f32 idle_look_pitch;
    /* 0x1098 */ f32 idle_look_yaw;
    /* 0x109C */ u8 unk_109C[4];
    /* 0x10A0 */ s32 idle_look_timer;
    /* 0x10A4 */ f32 idle_look_rate;
    /* 0x10A8 */ f32 idle_look_damping;
    /* 0x10AC */ u8 unk_10AC[0x938];
    /* 0x19E4 */ u8 unk_19E4[0x23];
    /* 0x1A07 */ u8 firing;
    /* 0x1A08 */ u8 unk_1A08[0xa4c];
    /* 0x2454 */ s32 unk_2454;
    /* 0x2458 */ u8 unk_2458[0xcc];
    /* 0x2524 */ void *body_moby;
};

/* Used by hero_init_mp. */
struct HeroRecord {
    /* 0x0000 */ u8 unk_00[0xa0];
    /* 0x00A0 */ vu0_v4 position;
    /* 0x00B0 */ vu0_v4 rotation;
    /* 0x00C0 */ u8 unk_C0[0x364];
    /* 0x0424 */ void *unk_424;
    /* 0x0428 */ u8 unk_428[0xb78];
    /* 0x0FA0 */ f32 unk_FA0;
    /* 0x0FA4 */ u8 unk_FA4[0xfc];
    /* 0x10A0 */ s32 idle_look_timer;
    /* 0x10A4 */ f32 idle_look_rate;
    /* 0x10A8 */ f32 idle_look_damping;
    /* 0x10AC */ u8 unk_10AC[0x1b4];
    /* 0x1260 */ f32 unk_1260;
    /* 0x1264 */ u8 unk_1264[4];
    /* 0x1268 */ s32 unk_1268;
    /* 0x126C */ u8 unk_126C[0x14];
    /* 0x1280 */ u16 look_cam_flags;
    /* 0x1282 */ u8 unk_1282[2];
    /* 0x1284 */ void *unk_1284;
    /* 0x1288 */ void *unk_1288;
    /* 0x128C */ void *unk_128C;
    /* 0x1290 */ u8 unk_1290[0x34];
    /* 0x12C4 */ f32 look_cam_offset_len;
    /* 0x12C8 */ u8 unk_12C8[4];
    /* 0x12CC */ s32 unk_12CC;
    /* 0x12D0 */ void *unk_12D0;
    /* 0x12D4 */ u8 unk_12D4[4];
    /* 0x12D8 */ s32 unk_12D8;
    /* 0x12DC */ u8 unk_12DC[0x50];
    /* 0x132C */ f32 look_eye_height;
    /* 0x1330 */ u8 unk_1330[0x5a0];
    /* 0x18D0 */ s32 unk_18D0;
    /* 0x18D4 */ u8 unk_18D4[0x140];
    /* 0x1A14 */ u8 is_local;
    /* 0x1A15 */ u8 unk_1A15[0xa63];
    /* 0x2478 */ f32 unk_2478;
    /* 0x247C */ f32 unk_247C;
    /* 0x2480 */ s16 unk_2480;
    /* 0x2482 */ u8 unk_2482[0x16];
    /* 0x2498 */ f32 jump_height_override;
    /* 0x249C */ f32 pull_length;
    /* 0x24A0 */ u8 unk_24A0[0xc];
    /* 0x24AC */ s32 unk_24AC;
    /* 0x24B0 */ u8 unk_24B0[4];
    /* 0x24B4 */ s32 unk_24B4;
    /* 0x24B8 */ u8 unk_24B8[0x11];
    /* 0x24C9 */ u8 local_player;
    /* 0x24CA */ u8 unk_24CA[0xe];
    /* 0x24D8 */ s8 unk_24D8;
    /* 0x24D9 */ u8 unk_24D9[0x29];
    /* 0x2502 */ s8 team;
    /* 0x2503 */ u8 unk_2503[8];
    /* 0x250B */ u8 unk_250B;
    /* 0x250C */ u8 unk_250C[4];
    /* 0x2510 */ s16 unk_2510;
    /* 0x2512 */ s16 unk_2512;
    /* 0x2514 */ u8 unk_2514[0x10];
    /* 0x2524 */ void *body_moby;
    /* 0x2528 */ u8 unk_2528[0x1c];
    /* 0x2544 */ s32 player_index;
};

/* Used by hero_joint_spring_step. */
struct HeroJointSpringRecord {
    /* 0x00 */ u8 unk_00[1];
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02[0xe];
    /* 0x10 */ u8 quat[0x10];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ u8 unk_2C[4];
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ f32 angle_x;
    /* 0x44 */ f32 angle2_x;
    /* 0x48 */ f32 angle3_x;
    /* 0x4C */ u8 unk_4C[4];
    /* 0x50 */ u8 unk_50[4];
    /* 0x54 */ u8 unk_54[4];
    /* 0x58 */ u8 unk_58[8];
    /* 0x60 */ vu0_v4 direction;
    /* 0x70 */ vu0_v4 unk_70;
    /* 0x80 */ u8 unk_80[4];
    /* 0x84 */ u8 unk_84[4];
    /* 0x88 */ u8 unk_88[8];
    /* 0x90 */ vu0_v4 target;
    /* 0xA0 */ s16 point;
    /* 0xA2 */ s16 kind;
    /* 0xA4 */ f32 gain;
    /* 0xA8 */ f32 damping;
    /* 0xAC */ f32 unk_AC;
};

/* Used by hero_l39_update_state_mp. */
struct HeroStateRecord {
    /* 0x00 */ u8 unk_00[0xc];
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ u8 unk_10[4];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
};

/* Used by hero_look_at_target_mp. */
struct HeroLookAtRecord {
    /* 0x0000 */ u8 unk_00[0xa0];
    /* 0x00A0 */ f32 unk_A0;
    /* 0x00A4 */ f32 unk_A4;
    /* 0x00A8 */ f32 unk_A8;
    /* 0x00AC */ u8 unk_AC[0xc];
    /* 0x00B8 */ f32 angle;
    /* 0x00BC */ u8 unk_BC[0x255];
    /* 0x0311 */ u8 unk_311[0xcf];
    /* 0x03E0 */ s32 lockon_target;
    /* 0x03E4 */ u8 unk_3E4[0x490];
    /* 0x0874 */ f32 unk_874;
    /* 0x0878 */ u8 unk_878[0xb0];
    /* 0x0928 */ f32 yaw;
    /* 0x092C */ u8 unk_92C[0xa8];
    /* 0x09D4 */ f32 unk_9D4;
    /* 0x09D8 */ f32 unk_9D8;
    /* 0x09DC */ u8 unk_9DC[0x69c];
    /* 0x1078 */ s32 hand_gun_target;
    /* 0x107C */ u8 unk_107C[0x96a];
    /* 0x19E6 */ u8 state_type[0xa6e];
    /* 0x2454 */ void *best;
    /* 0x2458 */ u8 unk_2458[0xec];
    /* 0x2544 */ s32 player_index;
    /* 0x2548 */ s32 team;
};

/* Used by hero_move_to. */
struct HeroMoveToRatchet {
    /* 0x0000 */ u8 unk_00[0x1b4c];
    /* 0x1B4C */ f32 yaw;
    /* 0x1B50 */ s32 pose_target_quick;
    /* 0x1B54 */ u8 unk_1B54[0xa70];
    /* 0x25C4 */ s32 state;
};

/* Used by hero_place_attached_mobys. */
struct HeroPlaceAttachedFirst {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[4];
    /* 0x24 */ s32 moby_class;
    /* 0x28 */ u8 unk_28[0x18];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ u8 unk_48[0x10];
    /* 0x58 */ void *unk_58;
    /* 0x5C */ void *unk_5C;
    /* 0x60 */ u8 unk_60[0x60];
    /* 0xC0 */ vu0_v4 unk_C0;
};

/* Used by hero_place_item_mobys. */
struct HeroPlaceItemPack {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 unk_10[0x24];
    /* 0x34 */ u8 unk_34;
    /* 0x35 */ u8 unk_35[3];
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ u8 unk_3C[0x3c];
    /* 0x78 */ s32 unk_78;
    /* 0x7C */ u8 unk_7C[0x44];
    /* 0xC0 */ vu0_v4 unk_C0;
};

/* Used by hero_position_message_send_mp_us. */
struct HeroPositionMessageObject {
    /* 0x0000 */ u8 unk_00[0x2544];
    /* 0x2544 */ u8 unk_2544;
    /* 0x2545 */ u8 unk_2545[0x1fa8];
    /* 0x44ED */ u8 unk_44ED;
    /* 0x44EE */ u8 base_flag;
};

/* Used by hero_remote_apply_events_mp. */
struct HeroRemoteApplyEvent {
    /* 0x00 */ u8 unk_00[1];
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 clear_pad;
    /* 0x03 */ u8 event_frame;
    /* 0x04 */ u8 unk_04[0x18];
    /* 0x1C */ s16 new_state;
    /* 0x1E */ u8 unk_1E;
};

/* Used by hero_remote_input_mp. */
struct HeroRemoteInputPacket {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u16 unk_10;
    /* 0x12 */ u16 unk_12;
    /* 0x14 */ u32 unk_14;
    /* 0x18 */ u8 unk_18[0x50];
    /* 0x68 */ u8 unk_68[4];
    /* 0x6C */ u8 unk_6C;
    /* 0x6D */ u8 unk_6D[0x10];
};

/* Used by hero_remote_input_mp and mp_quick_select_open. */
struct MpQuickSelectRecord {
    /* 0x000 */ u8 unk_00[0x1b0];
    /* 0x1B0 */ s32 unk_1B0;
    /* 0x1B4 */ u8 unk_1B4[0xc];
    /* 0x1C0 */ u32 unk_1C0;
    /* 0x1C4 */ s32 unk_1C4;
};

/* Used by hero_remote_sync_mp. */
struct HeroRemoteSyncNextPacket {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u16 unk_10;
    /* 0x12 */ u16 unk_12;
    /* 0x14 */ u32 unk_14;
    /* 0x18 */ u8 unk_18[0x50];
    /* 0x68 */ u8 unk_68[4];
    /* 0x6C */ u8 next_state;
    /* 0x6D */ u8 unk_6D[0x10];
};

/* Used by hero_remove_items_mp. */
struct HeroRemoveItemsRecord {
    /* 0x000 */ u8 unk_00[0x450];
    /* 0x450 */ void *unk_450;
    /* 0x454 */ void *unk_454;
    /* 0x458 */ u8 unk_458[0x12];
    /* 0x46A */ u8 unk_46A;
};

/* Used by hero_scale_update. */
struct HeroScaleSlotRow {
    /* 0x0000 */ u8 unk_00[0x1200];
    /* 0x1200 */ void *item_1200;
    /* 0x1204 */ void *item_1204;
    /* 0x1208 */ void *item_1208;
};

/* Used by hero_squash_stretch_mp. */
struct HeroSquashStretchRecord {
    /* 0x0000 */ u8 unk_00[0x20];
    /* 0x0020 */ u8 unk_20[0x40];
    /* 0x0060 */ u8 unk_60[0x40];
    /* 0x00A0 */ vu0_v4 position;
    /* 0x00B0 */ u8 unk_B0[0x40];
    /* 0x00F0 */ vu0_v4 unk_F0;
    /* 0x0100 */ u8 unk_100[0x2388];
    /* 0x2488 */ s16 unk_2488;
    /* 0x248A */ u8 unk_248A[0x9a];
    /* 0x2524 */ s32 unk_2524;
};

/* Used by hero_stop_motion. */
struct HeroStopMotionRatchet {
    /* 0x000 */ u8 unk_00[0x170];
    /* 0x170 */ s32 unk_170;
    /* 0x174 */ u8 unk_174[4];
    /* 0x178 */ s32 unk_178;
    /* 0x17C */ u8 unk_17C[0x28];
    /* 0x1A4 */ s32 unk_1A4;
};

/* Used by hero_strafe_update_mp. */
struct HeroStrafeRecord {
    /* 0x000 */ u8 unk_00[0x3d0];
    /* 0x3D0 */ vu0_v4 unk_3D0;
    /* 0x3E0 */ u8 unk_3E0[7];
    /* 0x3E7 */ u8 side;
    /* 0x3E8 */ f32 unk_3E8;
    /* 0x3EC */ u8 unk_3EC[0xc];
    /* 0x3F8 */ s16 timer;
    /* 0x3FA */ s16 right_timer;
    /* 0x3FC */ u8 unk_3FC[0xbb8];
    /* 0xFB4 */ f32 unk_FB4;
    /* 0xFB8 */ u8 unk_FB8[8];
    /* 0xFC0 */ vu0_v4 unk_FC0;
    /* 0xFD0 */ f32 unk_FD0;
    /* 0xFD4 */ s32 unk_FD4;
    /* 0xFD8 */ s32 unk_FD8;
};

/* Used by hero_transitions. */
struct HeroTransitionsRecord {
    /* 0x00 */ u8 unk_00[0xc];
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 lim;
    /* 0x1C */ u8 unk_1C[0x28];
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 sequence;
    /* 0x4C */ u8 unk_4C[0x10];
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ s32 unk_60;
};

/* Used by hero_transitions_vidcomic. */
struct HeroTransitionsVidcomicRecord {
    /* 0x00 */ u8 unk_00[0xc];
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 lim;
    /* 0x1C */ u8 unk_1C[0x28];
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 sequence;
    /* 0x4C */ u8 unk_4C[0x10];
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ s32 unk_60;
};

/* Used by hero_turn_towards_mp_us. */
struct HeroTurnTowardsRecord {
    /* 0x0000 */ u8 unk_00[0xfd0];
    /* 0x0FD0 */ f32 move_yaw;
    /* 0x0FD4 */ u8 unk_FD4[4];
    /* 0x0FD8 */ f32 yaw_error;
    /* 0x0FDC */ u8 unk_FDC[0x334];
    /* 0x1310 */ s32 look_cam_mode;
    /* 0x1314 */ u8 unk_1314[0x6f2];
    /* 0x1A06 */ u8 gravity_mode;
    /* 0x1A07 */ u8 unk_1A07[0xb2d];
    /* 0x2534 */ void *unk_2534;
};

/* Used by hero_update_state. */
struct HeroStateIdleBody {
    /* 0x00 */ u8 unk_00[0x41];
    /* 0x41 */ u8 unk_41;
    /* 0x42 */ u8 unk_42;
    /* 0x43 */ u8 unk_43;
};

/* Used by hero_update_state_us. */
struct HeroStateRecord2 {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 unk_18[0x2b];
    /* 0x43 */ u8 unk_43;
};

/* Used by hero_update_state_vidcomic_us. */
struct HeroUpdateStateRecord5 {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 unk_18[0x2b];
    /* 0x43 */ u8 unk_43;
};

/* Used by hook_gadget_hook_spawn. */
struct HookGadgetHookOwner {
    /* 0x00 */ u8 unk_00[0xc0];
    /* 0xC0 */ vu0_v4 unk_C0;
    /* 0xD0 */ vu0_v4 unk_D0;
    /* 0xE0 */ vu0_v4 unk_E0;
};

/* Used by hook_gadget_update. */
struct HookGadgetRecord {
    /* 0x00 */ u8 unk_00[0xc0];
    /* 0xC0 */ vu0_v4 unk_C0;
    /* 0xD0 */ vu0_v4 unk_D0;
    /* 0xE0 */ vu0_v4 unk_E0;
};

/* Used by mp_player_nametags_draw. */
struct MpPlayerNametagsRatchet {
    /* 0x0000 */ u8 unk_00[0xa8];
    /* 0x00A8 */ f32 unk_A8;
    /* 0x00AC */ u8 unk_AC[0x296];
    /* 0x0342 */ s16 timer;
    /* 0x0344 */ u8 unk_344[0xee8];
    /* 0x122C */ void *unk_122C;
    /* 0x1230 */ u8 unk_1230[0x20];
    /* 0x1250 */ f32 look_cam_weight;
    /* 0x1254 */ u8 unk_1254[0x78c];
    /* 0x19E0 */ s16 unk_19E0;
    /* 0x19E2 */ u8 unk_19E2[0xae7];
    /* 0x24C9 */ u8 local_player;
    /* 0x24CA */ u8 unk_24CA[0x1e];
    /* 0x24E8 */ void *unk_24E8;
    /* 0x24EC */ u8 unk_24EC[0x58];
    /* 0x2544 */ s32 player_index;
};

/* Used by player_start_vehicle_board. */
struct PlayerStartVehicleRecord {
    /* 0x0000 */ u8 unk_00[0x14];
    /* 0x0014 */ void *unk_14;
    /* 0x0018 */ u8 unk_18[0x13a8];
    /* 0x13C0 */ vu0_v4 unk_13C0;
    /* 0x13D0 */ s32 unk_13D0;
    /* 0x13D4 */ s32 unk_13D4;
    /* 0x13D8 */ s32 board_kind;
    /* 0x13DC */ s32 vehicle;
    /* 0x13E0 */ u8 unk_13E0[0x604];
    /* 0x19E4 */ u8 unk_19E4[0x10];
};

/* Used by sync_hero_mapped_moby_animation_frames. */
struct SyncHeroMappedFollower {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ void *unk_24;
    /* 0x28 */ u8 unk_28[0x18];
    /* 0x40 */ u8 unk_40;
    /* 0x41 */ u8 unk_41;
    /* 0x42 */ u8 class_anim_index;
    /* 0x43 */ u8 class_anim_index2;
    /* 0x44 */ f32 anim_time;
    /* 0x48 */ u8 unk_48[4];
    /* 0x4C */ f32 anim_key_rate;
    /* 0x50 */ u8 unk_50[8];
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ s32 unk_5C;
};

/* Used by target_score_first_person. */
struct TargetScoreFirstRatchet {
    /* 0x0000 */ u8 unk_00[0x2f0];
    /* 0x02F0 */ vu0_v4 ground_point;
    /* 0x0300 */ u8 unk_300[0x38];
    /* 0x0338 */ f32 ground_z;
    /* 0x033C */ u8 unk_33C[0x2288];
    /* 0x25C4 */ s32 state;
};

/* Used by wrench_sync_anim_mp. */
struct WrenchSyncAnimRecord {
    /* 0x00 */ u8 unk_00[0x40];
    /* 0x40 */ u8 flag;
    /* 0x41 */ u8 flag2;
    /* 0x42 */ u8 wrench_anim_42;
    /* 0x43 */ u8 wrench_anim_43;
    /* 0x44 */ f32 anim_time;
    /* 0x48 */ u8 unk_48[0x48];
    /* 0x90 */ s32 uid;
};

/* Used by wrench_update. */
struct WrenchRecord {
    /* 0x00 */ u8 unk_00[2];
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04[6];
    /* 0x0A */ s16 unk_0A;
};

/* Used by hero_anim_advance. */
struct HeroAnimAdvanceSlot {
    /* 0x00 */ u8 unk_00[0xca];
    /* 0xCA */ s16 unk_CA;
    /* 0xCC */ u8 unk_CC[0x10];
    /* 0xDC */ void *unk_DC;
};

/* Used by hero_anim_update. */
struct HeroAnimRow {
    /* 0x00 */ u8 unk_00[0xca];
    /* 0xCA */ s16 unk_CA;
    /* 0xCC */ u8 unk_CC[0x10];
    /* 0xDC */ void *unk_DC;
};

/* Used by hero_arm_layers_update. */
struct HeroArmLayersWeaponRow {
    /* 0x00 */ u8 unk_00[0x28];
    /* 0x28 */ s32 sequence;
    /* 0x2C */ s32 sequence2;
};

/* Used by hero_edge_stop. */
struct HeroEdgeStopHeroBase2 {
    /* 0x0000 */ u8 unk_00[0x214];
    /* 0x0214 */ s16 unk_214;
    /* 0x0216 */ u8 unk_216[0x1263];
    /* 0x1479 */ u8 walk_slow_flag;
    /* 0x147A */ u8 unk_147A[0x1152];
    /* 0x25CC */ s32 state_type;
    /* 0x25D0 */ u8 unk_25D0[0x268];
    /* 0x2838 */ f32 stick_mag;
};

/* Used by hero_fire_anim_pairs_clear. */
struct HeroFireAnimPairsClearRatchet {
    /* 0x0000 */ u8 unk_00[0x10];
    /* 0x0010 */ u8 unk_10[0x1084];
    /* 0x1094 */ s32 unk_1094;
    /* 0x1098 */ s32 unk_1098;
    /* 0x109C */ u8 unk_109C[0x18];
    /* 0x10B4 */ s32 unk_10B4;
    /* 0x10B8 */ s32 unk_10B8;
};

/* Used by hero_frame_length_xy. */
struct HeroFrameLengthXyRatchet {
    /* 0x0000 */ u8 unk_00[0x25c0];
    /* 0x25C0 */ void *body_moby;
    /* 0x25C4 */ u8 unk_25C4[0x30];
    /* 0x25F4 */ u8 unk_25F4;
};

/* Used by hero_glance_reset. */
struct HeroGlanceResetPair {
    /* 0x0000 */ u8 unk_00[0x10];
    /* 0x0010 */ u8 unk_10[0x1184];
    /* 0x1194 */ s32 unk_1194;
    /* 0x1198 */ s32 unk_1198;
};

/* Used by hero_ground_probe. */
struct HeroGroundProbeRecord {
    /* 0x00 */ u8 unk_00[0x1e];
    /* 0x1E */ u16 unk_1E;
    /* 0x20 */ u8 unk_20[0x1c];
    /* 0x3C */ u32 unk_3C;
};

/* Used by hero_gun_update. */
struct HeroGunCamera {
    /* 0x000 */ u8 unk_00[0xf8];
    /* 0x0F8 */ f32 yaw;
    /* 0x0FC */ u8 unk_FC[0xac];
    /* 0x1A8 */ f32 angle;
};

/* Used by camera_place_behind_hero and hero_hand_item_restore. */
struct HeroHandItemRestoreSaved {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ u8 unk_40[0xb0];
    /* 0xF0 */ s32 unk_F0;
};

/* Used by hero_l04_ground_probe. */
struct HeroL04GroundProbeRecord {
    /* 0x00 */ u8 unk_00[0x1e];
    /* 0x1E */ u16 unk_1E;
    /* 0x20 */ u8 unk_20[0x1c];
    /* 0x3C */ s32 unk_3C;
};

/* Used by hero_marker_spawn. */
struct HeroMarkerSpawnHero {
    /* 0x0000 */ u8 unk_00[0x1a14];
    /* 0x1A14 */ u8 unk_1A14;
    /* 0x1A15 */ u8 unk_1A15[0xb33];
    /* 0x2548 */ s32 unk_2548;
};

/* Used by hero_place_item_mobys. */
struct HeroPlaceItemMobysSlot {
    /* 0x0000 */ u8 unk_00[0x1200];
    /* 0x1200 */ void *item;
    /* 0x1204 */ void *unk_1204;
    /* 0x1208 */ void *unk_1208;
};

/* Used by hero_push_send. */
struct HeroPushSendObject {
    /* 0x0000 */ u8 unk_00[0x2544];
    /* 0x2544 */ u8 unk_2544;
    /* 0x2545 */ u8 unk_2545[0x13];
    /* 0x2558 */ void *net_data;
};

/* Used by hero_remote_apply_events. */
struct HeroRemoteApplyEventsNetData {
    /* 0x000 */ u8 unk_00[0x1ac];
    /* 0x1AC */ s32 unk_1AC;
    /* 0x1B0 */ u8 unk_1B0[0x20];
    /* 0x1D0 */ u8 unk_1D0[0xA64];
    /* 0xC34 */ s32 unk_C34;
};

/* Used by hero_shadow_update, nanotech_holder_update and 1 more. */
struct HeroShadowHERO0063F0C8 {
    /* 0x000 */ u8 unk_00[0xc];
    /* 0x00C */ f32 unk_0C;
    /* 0x010 */ vu0_v4 position;
    /* 0x020 */ u8 unk_20;
    /* 0x021 */ u8 unk_21[0x13];
    /* 0x034 */ u16 unk_34;
    /* 0x036 */ u8 unk_36[0x3a];
    /* 0x070 */ f32 unk_70;
    /* 0x074 */ f32 depth;
    /* 0x078 */ u8 unk_78[0x70];
    /* 0x0E8 */ f32 unk_E8;
    /* 0x0EC */ u8 unk_EC[0x70];
    /* 0x15C */ s16 unk_15C;
    /* 0x15E */ u8 unk_15E[0x102];
    /* 0x260 */ u8 unk_260[0x10];
};

/* Used by hero_shadow_update. */
struct HeroShadowRecord2 {
    /* 0x0000 */ u8 unk_00[0x2a8];
    /* 0x02A8 */ f32 ground_z;
    /* 0x02AC */ u8 unk_2AC[0x14];
    /* 0x02C0 */ f32 water_height;
    /* 0x02C4 */ f32 quicksand_height;
    /* 0x02C8 */ u8 unk_2C8[0x16];
    /* 0x02DE */ s16 air_frames;
    /* 0x02E0 */ u8 unk_2E0[0xcc0];
    /* 0x0FA0 */ f32 unk_FA0;
    /* 0x0FA4 */ u8 unk_FA4[0x36c];
    /* 0x1310 */ s32 look_cam_mode;
    /* 0x1314 */ u8 unk_1314[0xc0];
    /* 0x13D4 */ s32 unk_13D4;
    /* 0x13D8 */ u8 unk_13D8[0x63c];
    /* 0x1A14 */ u8 is_local;
    /* 0x1A15 */ u8 unk_1A15[0xb0f];
    /* 0x2524 */ void *body_moby;
    /* 0x2528 */ u8 unk_2528[0x1c];
    /* 0x2544 */ u8 unk_2544;
};

/* Used by hero_show_back_mobys. */
struct HeroShowBackMobysRatchet {
    /* 0x0000 */ u8 unk_00[0x12f0];
    /* 0x12F0 */ void *unk_12F0;
    /* 0x12F4 */ void *unk_12F4;
    /* 0x12F8 */ u8 unk_12F8[0x70c];
    /* 0x1A04 */ s32 unk_1A04;
};

/* Used by hero_sink_smoke. */
struct HeroSinkSmokeRatchet {
    /* 0x000 */ u8 unk_00[0x284];
    /* 0x284 */ f32 unk_284;
    /* 0x288 */ u8 unk_288[0xcc];
    /* 0x354 */ f32 unk_354;
};

/* Used by hero_slot_has_paired_item. */
struct HeroSlotHasPairedItemEntry {
    /* 0x000 */ u8 unk_00[0x474];
    /* 0x474 */ s32 unk_474;
    /* 0x478 */ s32 unk_478;
};

/* Used by hero_store_camera_settings. */
struct HeroStoreCameraSettingsObject {
    /* 0x0000 */ u8 unk_00[0x2544];
    /* 0x2544 */ s32 player_index;
    /* 0x2548 */ u8 unk_2548[0x10];
    /* 0x2558 */ void *net_data;
};

/* Used by hero_update_timers. */
struct HeroUpdateTimersGroundGuber {
    /* 0x000 */ u8 unk_00[0x2d8];
    /* 0x2D8 */ void *hands_off_stick;
    /* 0x2DC */ u8 unk_2DC[0x34];
    /* 0x310 */ f32 unk_310;
};

/* Used by hero_wall_slide. */
struct HeroWallSlideHeroBase {
    /* 0x0000 */ u8 unk_00[0x25cc];
    /* 0x25CC */ s32 state_type;
    /* 0x25D0 */ u8 unk_25D0[0x14];
    /* 0x25E4 */ u8 body_kind;
};

/* Used by wrench_sparks. */
struct WrenchSparksRecord {
    /* 0x0000 */ u8 unk_00[0x1a14];
    /* 0x1A14 */ u8 is_local;
    /* 0x1A15 */ u8 unk_1A15[0x98b];
    /* 0x23A0 */ vu0_v4 camera_pos;
    /* 0x23B0 */ u8 unk_23B0[0x180];
    /* 0x2530 */ void *own_camera;
};

/* Used by hand_slots_update. */
struct HandSlotsHeroAgain {
    /* 0x0000 */ u8 unk_00[0x1228 + DISC_TOC_SHIFT];
    /* 0x1228 */ s32 unk_1228;
    /* 0x122C */ u8 unk_122C[0x484];
    /* 0x16B0 */ s32 unk_16B0;
};

/* Used by hero_camera_look_blocked, hero_camera_option_active and 6 more. */
struct HeroCameraRecord {
    /* 0x000 */ u8 unk_00[0x10];
    /* 0x010 */ vu0_v4 unk_10;
    /* 0x020 */ u8 unk_20[0x30];
    /* 0x050 */ void *cam_target;
    /* 0x054 */ u8 unk_54[0x2c];
    /* 0x080 */ vu0_v4 unk_80;
    /* 0x090 */ u8 unk_90[0x300];
    /* 0x390 */ vu0_v4 cam;
    /* 0x3A0 */ u8 unk_3A0[0xb0];
    /* 0x450 */ s32 unk_450;
};

/* Used by hero_change_state. */
struct HeroChangeStateRecord2 {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
};

/* Used by hero_count_weapon_kill, mp_player_nametags_draw and 1 more. */
struct HeroCountWeaponKillMpPlayerObjects {
    /* 0x0000 */ u8 unk_00[0x2524];
    /* 0x2524 */ void *unk_2524;
    /* 0x2528 */ void *unk_2528;
    /* 0x252C */ u8 unk_252C[0x1c];
    /* 0x2548 */ s32 unk_2548;
};

/* Used by hero_extra_layer_update. */
struct HeroExtraLayerOverlayE80 {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 unk_0C[0x2c];
    /* 0x38 */ void *unk_38;
    /* 0x3C */ void *unk_3C;
};

/* Used by hero_guise_spawn. */
struct HeroGuiseSpawnUnkBFC {
    /* 0x00 */ u8 unk_00[0x32];
    /* 0x32 */ s16 unk_32;
    /* 0x34 */ u8 unk_34[0x44];
    /* 0x78 */ s32 unk_78;
    /* 0x7C */ u8 unk_7C[0x74];
    /* 0xF0 */ vu0_v4 unk_F0;
};

/* Used by hero_gun_update. */
struct HeroGunHands {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 unk_0C[0x1c];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ u8 unk_2C[0xc];
    /* 0x38 */ void *unk_38;
    /* 0x3C */ void *unk_3C;
};

/* Used by hero_item_in_slot and hero_item_moby_in_slot. */
struct HeroItemInSlotSlotBase {
    /* 0x0000 */ u8 unk_00[0x1200];
    /* 0x1200 */ s32 unk_1200;
    /* 0x1204 */ u8 unk_1204[0x20];
    /* 0x1224 */ s32 unk_1224;
    /* 0x1228 */ s32 unk_1228;
};

/* Used by hero_joint5_attachment_update and update_hero_joint_effect. */
struct HeroJoint5AttachmentEffect {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x4];
    /* 0x24 */ void *unk_24;
    /* 0x28 */ u8 unk_28[0x4];
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ u8 unk_30[0x2];
    /* 0x32 */ s16 unk_32;
    /* 0x34 */ s16 unk_34;
    /* 0x36 */ u8 unk_36[0x2];
    /* 0x38 */ unsigned long light;
    /* 0x40 */ u8 unk_40[0x38];
    /* 0x78 */ s32 color;
    /* 0x7C */ u8 unk_7C[0x74];
    /* 0xF0 */ vu0_v4 unk_F0;
};

/* Used by hero_place_item_mobys. */
struct HeroPlaceItemMobysPack {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 unk_10[0x22];
    /* 0x32 */ u16 unk_32;
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0x8A];
    /* 0xC0 */ vu0_v4 unk_C0;
};

/* Used by hero_remote_apply_events. */
struct HeroRemoteApplyEventsNetData2 {
    /* 0x000 */ u8 unk_00[0x4];
    /* 0x004 */ void *unk_04;
    /* 0x008 */ u8 unk_08[0x158];
    /* 0x160 */ s32 unk_160;
    /* 0x164 */ s32 unk_164;
    /* 0x168 */ u8 unk_168[0x4];
    /* 0x16C */ s32 unk_16C;
    /* 0x170 */ vu0_v4 unk_170;
    /* 0x180 */ vu0_v4 unk_180;
    /* 0x190 */ vu0_v4 unk_190;
};

/* Used by hero_camera_look_blocked and hero_face_camera. */
struct HeroFaceCameraRecord {
    /* 0x00 */ u8 unk_00[0x86];
    /* 0x86 */ s16 unk_86;
    /* 0x88 */ u8 unk_88[0xc];
    /* 0x94 */ s32 player;
};

#endif
