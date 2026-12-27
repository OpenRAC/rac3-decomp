#ifndef PVARS_SHARED_COLLISION_H
#define PVARS_SHARED_COLLISION_H

/* Pvars, the own data behind Moby.pvars, of the moby classes in the shared collision code.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"
#include "structs/enemy.h"

struct Moby;

/* Used by agent_drop_check. */
struct AgentDropVars {
    /* 0x000 */ u8 unk_00[0x3c];
    /* 0x03C */ f32 unk_3C;
    /* 0x040 */ u8 unk_40[0x120];
    /* 0x160 */ vu0_v4 unk_160;
    /* 0x170 */ u8 unk_170[0x5c];
    /* 0x1CC */ f32 ground_z;
};

/* Used by agent_remove and agent_spawn. */
struct AgentVars {
    /* 0x000 */ u8 unk_00[0x1c];
    /* 0x01C */ void *settings;
    /* 0x020 */ u8 unk_20[0x10];
    /* 0x030 */ f32 scale;
    /* 0x034 */ f32 unk_34;
    /* 0x038 */ f32 unk_38;
    /* 0x03C */ f32 unk_3C;
    /* 0x040 */ f32 unk_40;
    /* 0x044 */ u8 unk_44[0x18];
    /* 0x05C */ f32 unk_5C;
    /* 0x060 */ f32 unk_60;
    /* 0x064 */ f32 unk_64;
    /* 0x068 */ s32 flags;
    /* 0x06C */ s32 unk_6C;
    /* 0x070 */ u8 unk_70[0xcc];
    /* 0x13C */ s32 mode;
    /* 0x140 */ void *target;
    /* 0x144 */ s32 unk_144;
    /* 0x148 */ f32 unk_148;
    /* 0x14C */ u8 unk_14C[4];
    /* 0x150 */ f32 unk_150;
    /* 0x154 */ u8 unk_154[4];
    /* 0x158 */ s32 unk_158;
    /* 0x15C */ s16 hero_side_point_index;
    /* 0x15E */ s16 unk_15E;
    /* 0x160 */ u8 unk_160[0x10];
    /* 0x170 */ vu0_v4 unk_170;
    /* 0x180 */ vu0_v4 unk_180;
    /* 0x190 */ vu0_v4 unk_190;
    /* 0x1A0 */ vu0_v4 unk_1A0;
    /* 0x1B0 */ u8 unk_1B0[0x20];
    /* 0x1D0 */ void *attacked;
    /* 0x1D4 */ u8 unk_1D4[0x134];
    /* 0x308 */ s32 slot;
    /* 0x30C */ s32 unk_30C;
    /* 0x310 */ f32 unk_310;
    /* 0x314 */ f32 unk_314;
    /* 0x318 */ s32 unk_318;
    /* 0x31C */ u8 unk_31C[0x20];
    /* 0x33C */ s32 unk_33C;
    /* 0x340 */ u8 unk_340[4];
    /* 0x344 */ s32 unk_344;
};

/* Used by agent_tick. */
struct AgentTickVars {
    /* 0x000 */ u8 unk_00[0x13c];
    /* 0x13C */ s32 unk_13C;
    /* 0x140 */ struct Moby *target;
    /* 0x144 */ u8 unk_144[0xc];
    /* 0x150 */ f32 angle;
    /* 0x154 */ f32 angle2;
    /* 0x158 */ s32 timer;
    /* 0x15C */ s16 slot;
    /* 0x15E */ u16 unk_15E;
    /* 0x160 */ u8 unk_160[0x70];
    /* 0x1D0 */ void *bsphere;
    /* 0x1D4 */ u8 unk_1D4[0x2c];
    /* 0x200 */ u8 layer2[0x60];
    /* 0x260 */ vu0_v4 target2;
    /* 0x270 */ f32 unk_270;
    /* 0x274 */ u8 unk_274[0xc];
    /* 0x280 */ struct SpringJointLayer layer;
    /* 0x300 */ struct Moby *unk_300;
    /* 0x304 */ u8 unk_304[4];
    /* 0x308 */ s32 slot2;
    /* 0x30C */ u8 unk_30C[0xc];
    /* 0x318 */ s32 unk_318;
    /* 0x31C */ u8 unk_31C[0x24];
    /* 0x340 */ s32 unk_340;
    /* 0x344 */ s32 unk_344;
};

/* Used by ball_bot_check_goal_line, ball_bot_net_update and 2 more. */
struct BallBotVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 health;
    /* 0x034 */ u8 unk_34[0x44];
    /* 0x078 */ f32 unk_78;
    /* 0x07C */ u8 unk_7C[0xcc];
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ u8 unk_14C[0x14];
    /* 0x160 */ u8 hit_block[0xc0];
    /* 0x220 */ vu0_v4 target_position;
    /* 0x230 */ struct Moby *target_moby;
    /* 0x234 */ s16 has_target;
    /* 0x236 */ u8 unk_236[0x1a];
    /* 0x250 */ s32 unk_250;
    /* 0x254 */ u8 unk_254[4];
    /* 0x258 */ s32 unk_258;
    /* 0x25C */ u8 unk_25C[4];
    /* 0x260 */ vu0_v4 waypoint;
    /* 0x270 */ vu0_v4 goal;
    /* 0x280 */ vu0_v4 goal2;
    /* 0x290 */ vu0_v4 unk_290;
    /* 0x2A0 */ u8 unk_2A0[4];
    /* 0x2A4 */ s32 unk_2A4;
    /* 0x2A8 */ f32 hit_distance;
    /* 0x2AC */ s32 team_code;
    /* 0x2B0 */ u8 unk_2B0[8];
    /* 0x2B8 */ s32 team_index;
    /* 0x2BC */ f32 bob_phase;
    /* 0x2C0 */ vu0_v4 home_pos;
    /* 0x2D0 */ f32 bob_height;
    /* 0x2D4 */ f32 grow_step;
    /* 0x2D8 */ f32 full_scale;
    /* 0x2DC */ s32 chase_frames;
};

/* Used by cuboid_field_init and cuboid_field_update. */
struct CuboidFieldVars {
    /* 0x00 */ s32 cuboid_index;
    /* 0x04 */ f32 alpha;
    /* 0x08 */ s32 charge_frames;
    /* 0x0C */ s32 triggered;
    /* 0x10 */ f32 angle;
    /* 0x14 */ s32 sound_slot;
    /* 0x18 */ s32 charge_time;
    /* 0x1C */ u8 rgb_1C;
    /* 0x1D */ u8 rgb_1D;
    /* 0x1E */ u8 rgb_1E;
    /* 0x1F */ u8 unk_1F[5];
    /* 0x24 */ s32 off_group;
    /* 0x28 */ s32 on_group;
};

/* Used by cuboid_mechanism_init and cuboid_mechanism_update. */
struct CuboidMechanismVars {
    /* 0x000 */ u8 unk_00[0x4b0];
    /* 0x4B0 */ f32 extra_4B0;
    /* 0x4B4 */ u8 unk_4B4[0x1c];
    /* 0x4D0 */ f32 extra_4D0;
    /* 0x4D4 */ u8 unk_4D4[0x10];
    /* 0x4E4 */ f32 unk_4E4;
    /* 0x4E8 */ f32 unk_4E8;
    /* 0x4EC */ u8 unk_4EC[4];
    /* 0x4F0 */ s32 moby_group;
    /* 0x4F4 */ s32 tie_group;
    /* 0x4F8 */ u8 unk_4F8[4];
    /* 0x4FC */ f32 unk_4FC;
    /* 0x500 */ s32 unk_500;
    /* 0x504 */ u8 unk_504[4];
    /* 0x508 */ f32 unk_508;
};

/* Used by func_L01_0035A6B0, whip_rope_draw and whip_rope_hit. */
struct WhipRopeVars {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 scroll;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 unk_18[8];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 unk_24[8];
    /* 0x2C */ s32 unk_2C;
};

/* Used by loose_object_update. */
struct LooseObjectVars {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ f32 angle;
};

/* Used by shield_arcs_draw_mp, shield_draw_mp and 2 more. */
struct Shield5Vars {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 unk_0C[0x24];
    /* 0x30 */ vu0_v4 center;
};

/* Used by ship_flight_start, ship_flight_step and 17 more. */
struct TransportVars {
    /* 0x000 */ vu0_v4 vars_addr;
    /* 0x010 */ vu0_v4 unk_10;
    /* 0x020 */ s32 unk_20;
    /* 0x024 */ u8 unk_24[0x24];
    /* 0x048 */ s32 unk_48;
    /* 0x04C */ void *ramp_4C;
    /* 0x050 */ void *ramp_extension_50;
    /* 0x054 */ void *barrier;
    /* 0x058 */ u8 unk_58[0x40];
    /* 0x098 */ f32 goal_98;
    /* 0x09C */ u8 unk_9C[0x4];
    /* 0x0A0 */ s32 sound_slot;
    /* 0x0A4 */ s32 frame;
    /* 0x0A8 */ u8 unk_A8[8];
    /* 0x0B0 */ s32 ramp_state;
    /* 0x0B4 */ u8 unk_B4[0xc];
    /* 0x0C0 */ s32 spline_index;
    /* 0x0C4 */ f32 spline_position;
    /* 0x0C8 */ f32 dist;
    /* 0x0CC */ s32 cuboid;
    /* 0x0D0 */ u8 unk_D0[8];
    /* 0x0D8 */ void *ramp_D8;
    /* 0x0DC */ void *ramp_extension_DC;
    /* 0x0E0 */ s32 unk_E0;
    /* 0x0E4 */ u8 unk_E4[0x14];
    /* 0x0F8 */ f32 unk_F8;
    /* 0x0FC */ f32 unk_FC;
    /* 0x100 */ u8 unk_100[3];
    /* 0x103 */ u8 unk_103;
    /* 0x104 */ s32 unk_104;
    /* 0x108 */ u8 unk_108[8];
    /* 0x110 */ vu0_v4 unk_110;
    /* 0x120 */ vu0_v4 unk_120;
    /* 0x130 */ u8 unk_130[4];
    /* 0x134 */ u8 unk_134[4];
    /* 0x138 */ f32 goal_138;
    /* 0x13C */ u8 unk_13C[4];
    /* 0x140 */ vu0_v4 unk_140;
    /* 0x150 */ vu0_v4 unk_150;
    /* 0x160 */ u8 unk_160[0x10];
    /* 0x170 */ u8 links[0x504];
    /* 0x674 */ f32 wanted_angle;
    /* 0x678 */ u8 unk_678[0x1c];
    /* 0x694 */ f32 unk_694;
    /* 0x698 */ u8 unk_698[0x10];
    /* 0x6A8 */ f32 unk_6A8;
    /* 0x6AC */ u8 unk_6AC[0x10];
    /* 0x6BC */ s32 unk_6BC;
};

/* Used by transport_is_boarded. */
struct TransportIsBoardedVars {
    /* 0x000 */ u8 unk_00[0x103];
    /* 0x103 */ u8 unk_103;
};

/* Used by transport_set_boarded. */
struct TransportSetBoardedVars {
    /* 0x000 */ u8 unk_00[0x103];
    /* 0x103 */ u8 unk_103;
};

/* Used by transport_show_at_stop. */
struct TransportShowAtStopVars {
    /* 0x000 */ u8 unk_00[0x24];
    /* 0x024 */ s32 unk_24;
    /* 0x028 */ u8 unk_28[0x694];
    /* 0x6BC */ s32 idx;
};

/* Used by transport_squad_show. */
struct TransportSquadShowVars {
    /* 0x00 */ u8 unk_00[0x50];
    /* 0x50 */ s32 unk_50;
};

/* Used by transport_squad_show. */
struct TransportSquadShow2Vars {
    /* 0x000 */ u8 unk_00[0x550];
    /* 0x550 */ void *attachment;
};

/* Used by transport_start_stop and transport_stop_unless_start. */
struct Transport3Vars {
    /* 0x000 */ u8 unk_00[0x6b0];
    /* 0x6B0 */ s32 unk_6B0;
    /* 0x6B4 */ s32 unk_6B4;
    /* 0x6B8 */ s32 unk_6B8;
    /* 0x6BC */ s32 stop;
};

/* Used by transport_teleport_hero_beside. */
struct TransportTeleportHeroBesideVars {
    /* 0x00 */ u8 unk_00[0xe0];
    /* 0xE0 */ s32 unk_E0;
    /* 0xE4 */ s32 unk_E4;
};

/* Used by transport_trigger_board. */
struct TransportTriggerBoardVars {
    /* 0x000 */ u8 unk_00[0x103];
    /* 0x103 */ u8 unk_103;
};

#endif
