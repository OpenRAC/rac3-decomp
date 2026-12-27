#ifndef STRUCTS_SHARED_COLLISION_RECORDS_H
#define STRUCTS_SHARED_COLLISION_RECORDS_H

/* Records that the shared collision code reads and writes and that no other header has.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"

struct Moby;

/* Used by agent_update. */
struct AgentRecord {
    /* 0x00 */ u8 unk_00[2];
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04[0xb4];
    /* 0xB8 */ s32 parent;
};

/* Used by ball_bot_spawner_handle_messages, ball_bot_spawner_net_update and 11 more. */
struct GuberRecord {
    /* 0x0000 */ s32 guber_uid;
    /* 0x0004 */ u8 unk_04[0x14];
    /* 0x0018 */ s32 team_code;
    /* 0x001C */ u8 unk_1C[0x14];
    /* 0x0030 */ u8 unk_30;
    /* 0x0031 */ u8 unk_31;
    /* 0x0032 */ u8 unk_32[6];
    /* 0x0038 */ void *msg;
    /* 0x003C */ u8 unk_3C[0x248d];
    /* 0x24C9 */ u8 local_index;
};

/* In camera_state. Used by blast_effect_burst and cuboid_field_update. */
struct CameraStateRecord {
    /* 0x000 */ u8 unk_00[0x140];
    /* 0x140 */ f32 unk_140;
    /* 0x144 */ f32 unk_144;
    /* 0x148 */ u8 unk_148[0x18];
    /* 0x160 */ f32 unk_160;
    /* 0x164 */ f32 unk_164;
};

/* Used by collision_load and level_load_resources. */
struct LevelLoadResourcesHeader {
    /* 0x00 */ s32 header;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
};

/* Used by fx_l01_quad_init_plain. */
struct FxQuadInitRecord4 {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ u8 unk_40[0x30];
    /* 0x70 */ long unk_70;
    /* 0x78 */ u8 unk_78[8];
    /* 0x80 */ long unk_80;
};

/* Used by fx_l01_quad_init_unit. */
struct FxQuadInitRecord {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ u8 unk_40[0x10];
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ long unk_70;
    /* 0x78 */ u8 unk_78[8];
    /* 0x80 */ long unk_80;
};

/* Used by fx_l01_quad_init_upright. */
struct FxQuadInitRecord5 {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ u8 unk_40[0x30];
    /* 0x70 */ long unk_70;
    /* 0x78 */ u8 unk_78[8];
    /* 0x80 */ long unk_80;
};

/* Used by line_sound_set_source. */
struct LineSoundSetFound {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 owner;
    /* 0x18 */ s32 unk_18;
};

/* Used by shield_trails_draw_mp. */
struct ShieldTrailsParticle {
    /* 0x00 */ u8 unk_00[2];
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03[1];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[4];
    /* 0x0C */ f32 unk_0C;
};

/* Used by ship_flight_start, transport_flight_update and 3 more. */
struct TransportRecord {
    /* 0x000 */ u8 unk_00[0xc0];
    /* 0x0C0 */ s32 path_index;
    /* 0x0C4 */ f32 unk_C4;
    /* 0x0C8 */ u8 unk_C8[0x68];
    /* 0x130 */ vu0_v4 unk_130;
    /* 0x140 */ vu0_v4 unk_140;
    /* 0x150 */ vu0_v4 position;
    /* 0x160 */ vu0_v4 unk_160;
};

/* Used by transport_parts_save_pose. */
struct TransportPartsSavePart {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x48];
    /* 0x68 */ void *part_vars;
    /* 0x6C */ u8 unk_6C[0x84];
    /* 0xF0 */ vu0_v4 unk_F0;
};

/* Used by whip_rope_hit_us. */
struct WhipRopeHitRecord {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 unk_18[8];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 unk_24[8];
    /* 0x2C */ s32 unk_2C;
};

/* Used by whip_scorch_add. */
struct WhipScorchAddRecord {
    /* 0x00 */ u8 unk_00[0x64];
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ u8 unk_68[0xc];
    /* 0x74 */ f32 unk_74;
    /* 0x78 */ f32 unk_78;
    /* 0x7C */ u8 unk_7C[8];
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ u8 unk_88[0xc];
    /* 0x94 */ f32 unk_94;
    /* 0x98 */ f32 unk_98;
};

/* Used by whip_scorch_update. */
struct WhipScorchMark {
    /* 0x000 */ u8 unk_00[0x510];
    /* 0x510 */ f32 unk_510;
    /* 0x514 */ s32 unk_514;
    /* 0x518 */ s32 unk_518;
    /* 0x51C */ u8 unk_51C[4];
    /* 0x520 */ s32 timer;
};

/* Used by cuboid_mechanism_init. */
struct CuboidMechanismLink {
    /* 0x00 */ u8 unk_00[0x48];
    /* 0x48 */ s16 unk_48;
    /* 0x4A */ u8 unk_4A[0x2];
    /* 0x4C */ u8 unk_4C;
};

/* Used by level_load_gameplay. */
struct LevelLoadGameplayRecord5 {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 ship_pos_x;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
};

/* Used by camera_match_start_init, level_data_load and 1 more. */
struct LevelLoadGameplayRecord6 {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 occl;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ vu0_v4 unk_40;
    /* 0x50 */ u8 unk_50[0x20];
    /* 0x70 */ vu0_v4 unk_70;
};

/* Used by line_sound_set_source. */
struct LineSoundSetSourceRecord {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01[0x3];
    /* 0x04 */ u16 unk_04;
};

/* Used by loose_object_update. */
struct LooseObjectHit {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ struct Moby *platform;
    /* 0x1C */ u8 unk_1C[0xc];
    /* 0x28 */ f32 unk_28;
};

/* Used by transport_parts_save_pose. */
struct TransportPartsSavePosePartVars {
    /* 0x00 */ u8 unk_00[0x70];
    /* 0x70 */ vu0_v4 unk_70;
    /* 0x80 */ vu0_v4 unk_80;
};

/* Used by transport_parts_track_motion. */
struct TransportPartsTrackMotionPartVars {
    /* 0x00 */ u8 unk_00[0x70];
    /* 0x70 */ vu0_v4 position;
    /* 0x80 */ vu0_v4 rot;
};

/* Used by transport_seat_hero. */
struct TransportSeatHeroRatchet {
    /* 0x0000 */ u8 unk_00[0x90];
    /* 0x0090 */ vu0_v4 angles;
    /* 0x00A0 */ u8 unk_A0[0x2520];
    /* 0x25C0 */ void *body_moby;
    /* 0x25C4 */ s32 state;
};

/* Used by transport_show and transport_show_at_stop. */
struct TransportShowVars {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ s32 moby_group_index;
    /* 0x28 */ u8 unk_28[0x18];
    /* 0x40 */ void *unk_40;
    /* 0x44 */ void *unk_44;
    /* 0x48 */ void *unk_48;
    /* 0x4C */ u8 unk_4C[0x8];
    /* 0x54 */ void *unk_54;
};

/* Used by agent_on_gravity_surface and transport_teleport_hero_beside. */
struct AgentOnGravitySurfaceVars {
    /* 0x000 */ u8 unk_00[0xe0];
    /* 0x0E0 */ s32 unk_E0;
    /* 0x0E4 */ s32 unk_E4;
    /* 0x0E8 */ u8 unk_E8[0x20];
    /* 0x108 */ s32 unk_108;
};

/* Used by gadget_event_peek, gadget_event_take and 2 more. */
struct LevelLoadGameplayRecord {
    /* 0x00 */ u8 unk_00[0x2];
    /* 0x02 */ u8 slot_id;
    /* 0x03 */ u8 unk_03[0x45];
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 unk_4C;
};

#endif
