#ifndef STRUCTS_MARCADIA_RECORDS_H
#define STRUCTS_MARCADIA_RECORDS_H

/* Records that the marcadia code reads and writes and that no other header has.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"

struct Moby;

/* Used by beam_follower_init_us. */
struct BeamFollowerRecord {
    /* 0x000 */ u8 unk_00[0x120];
    /* 0x120 */ s32 moby_group;
    /* 0x124 */ u8 unk_124[8];
    /* 0x12C */ void *unk_12C;
    /* 0x130 */ s32 unk_130;
    /* 0x134 */ u8 speed[4];
    /* 0x138 */ u8 angle[4];
    /* 0x13C */ s32 unk_13C;
    /* 0x140 */ u8 joint_mod[0x40];
    /* 0x180 */ u8 links[0x140];
    /* 0x2C0 */ vu0_v4 unk_2C0;
    /* 0x2D0 */ u8 unk_2D0[0x10];
    /* 0x2E0 */ vu0_v4 unk_2E0;
    /* 0x2F0 */ vu0_v4 unk_2F0;
    /* 0x300 */ s32 unk_300;
};

/* Used by beam_follower_init_us. */
struct BeamFollowerRecord2 {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x10];
    /* 0x30 */ u8 unk_30;
    /* 0x31 */ u8 unk_31[1];
    /* 0x32 */ u16 unk_32;
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0x7a];
    /* 0xB0 */ u8 unk_B0;
    /* 0xB1 */ u8 unk_B1[0xf];
    /* 0xC0 */ u8 unk_C0[0x30];
    /* 0xF0 */ vu0_v4 pos;
};

/* Used by galactic_ranger_solo_copy_settings. */
struct GalacticRangerSoloRecord {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ f32 unk_0C;
};

/* Used by galactic_ranger_solo_knockback_setup and galactic_ranger_solo_take_damage. */
struct GalacticRangerSoloReactArg {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 state;
    /* 0x11 */ u8 unk_11[9];
    /* 0x1A */ u8 unk_1A;
    /* 0x1B */ u8 unk_1B[0x1d];
    /* 0x38 */ u16 unk_38;
    /* 0x3A */ u8 unk_3A[0xa];
    /* 0x44 */ s32 frame_counter_marcadia;
    /* 0x48 */ u8 substate;
    /* 0x49 */ u8 unk_49[0xf];
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ u8 unk_60[0x10];
    /* 0x70 */ s16 unk_70;
    /* 0x72 */ u8 unk_72[3];
    /* 0x75 */ u8 unk_75;
    /* 0x76 */ u8 unk_76[1];
    /* 0x77 */ u8 unk_77;
    /* 0x78 */ u8 unk_78[0x30];
    /* 0xA8 */ f32 unk_A8;
    /* 0xAC */ f32 unk_AC;
};

/* Used by galactic_ranger_solo_prelude. */
struct GalacticRangerSoloTorso {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x11];
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ u8 unk_32[6];
    /* 0x38 */ long light;
};

/* Used by galactic_ranger_solo_take_damage. */
struct GalacticRangerSoloQueuedHit {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 length;
    /* 0x20 */ void *unk_20;
    /* 0x24 */ u8 unk_24[8];
    /* 0x2C */ f32 raw_damage;
    /* 0x30 */ s32 unk_30;
};

/* Used by galactic_ranger_solo_take_damage. */
struct GalacticRangerSoloDamageRecord {
    /* 0x00 */ f32 health;
    /* 0x04 */ u16 unk_04;
    /* 0x06 */ u8 unk_06[0x11];
    /* 0x17 */ u8 unk_17;
};

/* Used by hero_change_state_marcadia. */
struct HeroChangeStateAnchorVars {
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

/* Used by hero_change_state_marcadia. */
struct HeroChangeStateAttackInfo4d {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
};

/* Used by hero_update_state_marcadia. */
struct HeroUpdateStateIdleBody {
    /* 0x00 */ u8 unk_00[0x41];
    /* 0x41 */ u8 unk_41;
    /* 0x42 */ u8 unk_42;
    /* 0x43 */ u8 unk_43;
};

/* Used by hero_update_state_marcadia_us. */
struct HeroUpdateStateRecord6 {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 unk_18[0x2b];
    /* 0x43 */ u8 unk_43;
};

/* Used by light_bridge_draw. */
struct LightBridgeSegment {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x22];
    /* 0x42 */ u8 unk_42;
    /* 0x43 */ u8 unk_43[0x25];
    /* 0x68 */ void *pvars;
};

/* Used by light_bridge_segment_index. */
struct LightBridgeSegmentMobyBytes {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[1];
    /* 0x21 */ u8 moby_group_index;
};

/* Used by marcadia_help_director_update_us. */
struct MarcadiaHelpDirectorRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[8];
    /* 0x28 */ void *unk_28;
    /* 0x2C */ u8 unk_2C[0x7e];
    /* 0xAA */ s16 class_id;
};

/* Used by laser_l04_beam_trace. */
struct LaserL04BeamTraceHitPvars {
    /* 0x000 */ u8 unk_00[0x12c];
    /* 0x12C */ void *unk_12C;
    /* 0x130 */ u8 unk_130[0xc];
    /* 0x13C */ s32 unk_13C;
};

/* Used by laser_l04_beam_trace. */
struct LaserL04BeamTraceRecord {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ void *unk_18;
    /* 0x1C */ s16 unk_1C;
};

/* Used by light_bridge_draw. */
struct LightBridgeVars {
    /* 0x00 */ u8 unk_00[0x7c];
    /* 0x7C */ f32 unk_7C;
    /* 0x80 */ u8 unk_80[0xc];
    /* 0x8C */ f32 unk_8C;
};

/* Used by light_bridge_draw. */
struct LightBridgeView {
    /* 0x000 */ u8 unk_00[0x154];
    /* 0x154 */ f32 unk_154;
    /* 0x158 */ f32 unk_158;
};

/* Used by galactic_ranger_solo_order_takeoff and galactic_ranger_solo_set_home. */
struct GalacticRangerSoloOrderTakeoffVars {
    /* 0x000 */ u8 unk_00[0x2d0];
    /* 0x2D0 */ vu0_v4 unk_2D0;
    /* 0x2E0 */ u8 unk_2E0[0x14];
    /* 0x2F4 */ s32 unk_2F4;
};

/* Used by galactic_ranger_update_l04. */
struct GalacticRangerUpdateL04ClassData {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 collision;
    /* 0x14 */ u8 unk_14[0x30];
    /* 0x44 */ u16 unk_44;
};

/* Used by galactic_ranger_update_l04. */
struct GalacticRangerUpdateL04Record {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x48];
    /* 0x68 */ void *unk_68;
    /* 0x6C */ u8 unk_6C[0x46];
    /* 0xB2 */ s16 unk_B2;
    /* 0xB4 */ u8 unk_B4[0x4];
    /* 0xB8 */ void *unk_B8;
    /* 0xBC */ u8 unk_BC[0x34];
    /* 0xF0 */ vu0_v4 unk_F0;
};

/* Used by galactic_ranger_update_l04. */
struct GalacticRangerUpdateL04Record2 {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 unk_14[0x30];
    /* 0x44 */ u16 unk_44;
};

/* Used by galactic_ranger_update_l04. */
struct GalacticRangerUpdateL04Record3 {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ void *unk_24;
    /* 0x28 */ u8 unk_28[0xc];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0x62];
    /* 0x98 */ s32 unk_98;
};

/* Used by marcadia_auto_aim_find_target. */
struct MarcadiaAutoAimFindTargetIgnored {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ void *unk_24;
    /* 0x28 */ u8 unk_28[0x70];
    /* 0x98 */ s32 unk_98;
};

#endif
