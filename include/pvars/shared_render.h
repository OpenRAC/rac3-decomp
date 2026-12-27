#ifndef PVARS_SHARED_RENDER_H
#define PVARS_SHARED_RENDER_H

/* Pvars, the own data behind Moby.pvars, of the moby classes in the shared render code.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"
#include "structs/enemy.h"

struct Moby;

/* Used by agent_pod_flight, agent_pod_open and agent_pod_spawn. */
struct AgentPodVars {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ u8 unk_10[0x10];
    /* 0x20 */ s32 bounces;
    /* 0x24 */ s32 landed;
    /* 0x28 */ s32 countdown;
    /* 0x2C */ s32 shadow;
    /* 0x30 */ s32 sound;
};

/* Used by agents_glove_update. */
struct AgentsGloveVars {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 unk_10[0x10];
    /* 0x20 */ s32 timer;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 armed;
    /* 0x2C */ u8 unk_2C[4];
    /* 0x30 */ s32 delay;
};

/* Used by color_pulse_controller_update. */
struct ColorPulseControllerVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 counter;
    /* 0x28 */ s32 color_a;
    /* 0x2C */ s32 color_b;
    /* 0x30 */ s32 unk_30;
};

/* Used by deployable_10a9_draw_flying_mp. */
struct Deployable10a9DrawFlyingVars {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 angle;
};

/* Used by find_open_move_point, probe_ledge_ahead and 8 more. */
struct SharpshooterVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ f32 unk_70;
    /* 0x074 */ f32 short_time_74;
    /* 0x078 */ f32 unk_78;
    /* 0x07C */ f32 unk_7C;
    /* 0x080 */ f32 unk_80;
    /* 0x084 */ u8 unk_84[0x18];
    /* 0x09C */ f32 unk_9C;
    /* 0x0A0 */ f32 unk_A0;
    /* 0x0A4 */ f32 unk_A4;
    /* 0x0A8 */ u8 unk_A8[0xb8];
    /* 0x160 */ u8 unk_160[0x10];
    /* 0x170 */ u8 unk_170;
    /* 0x171 */ u8 unk_171;
    /* 0x172 */ u8 unk_172;
    /* 0x173 */ u8 unk_173[3];
    /* 0x176 */ u8 unk_176;
    /* 0x177 */ u8 unk_177[5];
    /* 0x17C */ f32 unk_17C;
    /* 0x180 */ f32 unk_180;
    /* 0x184 */ f32 unk_184;
    /* 0x188 */ f32 unk_188;
    /* 0x18C */ f32 unk_18C;
    /* 0x190 */ f32 half_time_190;
    /* 0x194 */ f32 half_time_194;
    /* 0x198 */ s16 unk_198;
    /* 0x19A */ u8 unk_19A[2];
    /* 0x19C */ f32 long_time_19C;
    /* 0x1A0 */ u8 unk_1A0[8];
    /* 0x1A8 */ u8 unk_1A8;
    /* 0x1A9 */ u8 unk_1A9;
    /* 0x1AA */ u8 unk_1AA[0xe];
    /* 0x1B8 */ f32 short_time_1B8;
    /* 0x1BC */ f32 long_time_1BC;
    /* 0x1C0 */ u8 unk_1C0[0xc];
    /* 0x1CC */ u8 unk_1CC;
    /* 0x1CD */ u8 unk_1CD;
    /* 0x1CE */ u8 unk_1CE;
    /* 0x1CF */ u8 unk_1CF;
    /* 0x1D0 */ u8 unk_1D0[2];
    /* 0x1D2 */ u8 unk_1D2;
    /* 0x1D3 */ u8 unk_1D3;
    /* 0x1D4 */ u8 unk_1D4[3];
    /* 0x1D7 */ u8 unk_1D7;
    /* 0x1D8 */ u8 unk_1D8;
    /* 0x1D9 */ u8 unk_1D9;
    /* 0x1DA */ u8 unk_1DA;
    /* 0x1DB */ u8 unk_1DB;
    /* 0x1DC */ u8 unk_1DC[0x44];
    /* 0x220 */ vu0_v4 target_pos;
    /* 0x230 */ struct Moby *unk_230;
    /* 0x234 */ s16 unk_234;
    /* 0x236 */ u8 unk_236[0xa];
    /* 0x240 */ u8 layer[0x80];
    /* 0x2C0 */ s32 zone_2C0;
    /* 0x2C4 */ f32 position_2C4;
    /* 0x2C8 */ s32 zone_2C8;
    /* 0x2CC */ f32 position_2CC;
    /* 0x2D0 */ s32 timer_2D0;
    /* 0x2D4 */ u8 unk_2D4[2];
    /* 0x2D6 */ u8 unk_2D6[2];
    /* 0x2D8 */ s32 unk_2D8;
    /* 0x2DC */ u8 unk_2DC[4];
    /* 0x2E0 */ s32 duration;
    /* 0x2E4 */ s32 timer_2E4;
    /* 0x2E8 */ f32 hit_distance;
    /* 0x2EC */ s32 sound_slot;
    /* 0x2F0 */ vu0_v4 target_pos2;
    /* 0x300 */ vu0_v4 target_pos3;
    /* 0x310 */ vu0_v4 unk_310;
    /* 0x320 */ vu0_v4 unk_320;
    /* 0x330 */ vu0_v4 unk_330;
    /* 0x340 */ s32 pts;
    /* 0x344 */ u8 unk_344[0x3c];
    /* 0x380 */ s32 unk_380;
    /* 0x384 */ s32 unk_384;
    /* 0x388 */ u8 unk_388[8];
    /* 0x390 */ vu0_v4 unk_390;
    /* 0x3A0 */ s32 unk_3A0;
    /* 0x3A4 */ u8 unk_3A4[4];
    /* 0x3A8 */ s32 unk_3A8;
    /* 0x3AC */ f32 ground_z;
    /* 0x3B0 */ vu0_v4 position;
    /* 0x3C0 */ s32 ids;
    /* 0x3C4 */ u8 unk_3C4[0xc];
    /* 0x3D0 */ s16 unk_3D0;
    /* 0x3D2 */ s16 unk_3D2;
    /* 0x3D4 */ s32 unk_3D4;
    /* 0x3D8 */ u8 unk_3D8[4];
    /* 0x3DC */ s32 unk_3DC;
};

/* Used by held_10a5_draw and held_10a5_fire_message_fill. */
struct Held10a5Vars {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 normal[0x10];
    /* 0x20 */ f32 velocity_x;
    /* 0x24 */ u8 unk_24[0x20];
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ u8 unk_4C[4];
    /* 0x50 */ void *player;
    /* 0x54 */ f32 angle;
};

/* Used by infector_update. */
struct InfectorVars {
    /* 0x00 */ s32 timer;
    /* 0x04 */ u8 unk_04[8];
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ u8 unk_10[8];
    /* 0x18 */ s32 unk_18;
};

/* Used by light_beam_draw. */
struct LightBeamVars {
    /* 0x00 */ u8 unk_00[0x44];
    /* 0x44 */ s32 colour_index;
};

/* Used by light_moby_spawn. */
struct LightMobyVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ u8 unk_10[0xc];
    /* 0x1C */ u8 unk_1C;
    /* 0x1D */ u8 unk_1D[3];
    /* 0x20 */ s32 parent;
    /* 0x24 */ u8 unk_24;
    /* 0x25 */ u8 unk_25;
    /* 0x26 */ u8 unk_26;
    /* 0x27 */ u8 unk_27;
    /* 0x28 */ u8 unk_28;
    /* 0x29 */ u8 unk_29;
    /* 0x2A */ u8 unk_2A;
    /* 0x2B */ u8 unk_2B;
    /* 0x2C */ u8 unk_2C;
    /* 0x2D */ u8 unk_2D;
    /* 0x2E */ u8 unk_2E;
    /* 0x2F */ u8 unk_2F;
    /* 0x30 */ u8 unk_30;
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ u8 unk_32;
    /* 0x33 */ u8 unk_33;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ u8 unk_50[0x14];
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ u8 unk_68;
    /* 0x69 */ u8 unk_69;
    /* 0x6A */ u8 unk_6A;
    /* 0x6B */ u8 unk_6B;
    /* 0x6C */ u16 unk_6C;
    /* 0x6E */ u16 unk_6E;
    /* 0x70 */ u16 unk_70;
    /* 0x72 */ u16 unk_72;
};

/* Used by linked_hidden_object_update_mp. */
struct LinkedHiddenObject3Vars {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ u8 unk_34[8];
    /* 0x3C */ s32 linked_index;
};

/* Used by megaturret_marker_draw. */
struct MegaturretMarkerVars {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 direction[0x14];
    /* 0x24 */ s32 unk_24;
};

/* Used by megaturret_update. */
struct Megaturret2Vars {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 unk_10[0x10];
    /* 0x20 */ s32 timer;
    /* 0x24 */ s32 unk_24;
};

/* Used by ninjabot_alert_group. */
struct NinjabotAlertGroupVars {
    /* 0x000 */ u8 unk_00[0x3d8];
    /* 0x3D8 */ s16 unk_3D8;
    /* 0x3DA */ u8 unk_3DA[0x4fe];
    /* 0x8D8 */ s32 unk_8D8;
};

/* Used by ninjabot_blade_draw. */
struct NinjabotBladeVars {
    /* 0x000 */ u8 unk_00[0x2c0];
    /* 0x2C0 */ u8 unk_2C0[0x200];
    /* 0x4C0 */ u8 unk_4C0[0x200];
    /* 0x6C0 */ vu0_v4 unk_6C0;
    /* 0x6D0 */ vu0_v4 unk_6D0;
    /* 0x6E0 */ u8 unk_6E0[0x1fc];
    /* 0x8DC */ s32 unk_8DC;
    /* 0x8E0 */ u8 unk_8E0[4];
    /* 0x8E4 */ f32 scroll;
    /* 0x8E8 */ u8 unk_8E8[4];
    /* 0x8EC */ s32 steps;
    /* 0x8F0 */ u32 unk_8F0;
    /* 0x8F4 */ u32 unk_8F4;
    /* 0x8F8 */ s32 color1;
    /* 0x8FC */ s32 tex;
    /* 0x900 */ f32 color0;
};

/* Used by ninjabot_die, ninjabot_init and ninjabot_pre_update. */
struct NinjabotVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ f32 unk_70;
    /* 0x074 */ f32 unk_74;
    /* 0x078 */ f32 unk_78;
    /* 0x07C */ f32 unk_7C;
    /* 0x080 */ f32 unk_80;
    /* 0x084 */ u8 unk_84[0x18];
    /* 0x09C */ f32 unk_9C;
    /* 0x0A0 */ f32 unk_A0;
    /* 0x0A4 */ u8 unk_A4[8];
    /* 0x0AC */ s32 unk_AC;
    /* 0x0B0 */ u8 unk_B0[0xb0];
    /* 0x160 */ u8 unk_160[0x10];
    /* 0x170 */ u8 unk_170;
    /* 0x171 */ u8 unk_171;
    /* 0x172 */ u8 unk_172;
    /* 0x173 */ u8 unk_173[3];
    /* 0x176 */ u8 unk_176;
    /* 0x177 */ u8 unk_177[5];
    /* 0x17C */ f32 unk_17C;
    /* 0x180 */ f32 unk_180;
    /* 0x184 */ f32 unk_184;
    /* 0x188 */ f32 unk_188;
    /* 0x18C */ u8 unk_18C[4];
    /* 0x190 */ f32 unk_190;
    /* 0x194 */ f32 unk_194;
    /* 0x198 */ u8 unk_198[4];
    /* 0x19C */ f32 unk_19C;
    /* 0x1A0 */ u8 unk_1A0[8];
    /* 0x1A8 */ u8 unk_1A8;
    /* 0x1A9 */ u8 unk_1A9;
    /* 0x1AA */ u8 unk_1AA[0x28];
    /* 0x1D2 */ u8 unk_1D2;
    /* 0x1D3 */ u8 unk_1D3;
    /* 0x1D4 */ u8 unk_1D4[3];
    /* 0x1D7 */ u8 unk_1D7;
    /* 0x1D8 */ u8 unk_1D8[0x6e8];
    /* 0x8C0 */ s32 zone_8C0;
    /* 0x8C4 */ f32 position_8C4;
    /* 0x8C8 */ s32 zone_8C8;
    /* 0x8CC */ f32 position_8CC;
    /* 0x8D0 */ u8 unk_8D0[8];
    /* 0x8D8 */ s32 unk_8D8;
    /* 0x8DC */ u8 unk_8DC[0xc];
    /* 0x8E8 */ s32 unk_8E8;
    /* 0x8EC */ u8 unk_8EC[0x24];
    /* 0x910 */ vu0_v4 unk_910;
    /* 0x920 */ u8 unk_920[0x14];
    /* 0x934 */ s32 unk_934;
    /* 0x938 */ u8 unk_938[0xc];
    /* 0x944 */ s32 unk_944;
    /* 0x948 */ u8 unk_948[4];
    /* 0x94C */ s32 unk_94C;
    /* 0x950 */ s32 unk_950;
    /* 0x954 */ s32 unk_954;
    /* 0x958 */ s32 unk_958;
    /* 0x95C */ s32 unk_95C;
    /* 0x960 */ u8 unk_960[0x14];
    /* 0x974 */ s32 unk_974;
    /* 0x978 */ s32 shape_id;
    /* 0x97C */ s32 unk_97C;
    /* 0x980 */ u8 unk_980[0x10];
    /* 0x990 */ s32 unk_990;
    /* 0x994 */ s32 unk_994;
};

/* Used by ninjabot_trail_record. */
struct NinjabotTrailRecordVars {
    /* 0x000 */ u8 unk_00[0x8dc];
    /* 0x8DC */ s32 unk_8DC;
    /* 0x8E0 */ u8 unk_8E0[8];
    /* 0x8E8 */ s32 unk_8E8;
    /* 0x8EC */ s32 unk_8EC;
    /* 0x8F0 */ u8 unk_8F0[0x10];
    /* 0x900 */ f32 unk_900;
};

/* Used by refractor_spinner_init. */
struct RefractorSpinner2Vars {
    /* 0x00 */ s32 unk_00;
};

/* Used by refractor_spinner_update. */
struct RefractorSpinnerVars {
    /* 0x00 */ f32 unk_00;
};

/* Used by shield_l12_draw. */
struct Shield3Vars {
    /* 0x00 */ u8 unk_00[0x4c];
    /* 0x4C */ f32 radius;
    /* 0x50 */ s32 rings;
    /* 0x54 */ u8 unk_54[8];
    /* 0x5C */ f32 growth;
};

/* Used by shield_sound_stop. */
struct ShieldSoundStopVars {
    /* 0x00 */ u8 unk_00[0xc];
    /* 0x0C */ s32 sound_slot;
};

/* Used by small_missile_flight. */
struct SmallMissileFlightVars {
    /* 0x00 */ vu0_v4 damage;
    /* 0x10 */ vu0_v4 trail;
    /* 0x20 */ u8 unk_20[0x30];
    /* 0x50 */ struct Moby *target;
    /* 0x54 */ u8 unk_54[4];
    /* 0x58 */ f32 wander_a;
    /* 0x5C */ f32 wander_b;
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ f32 phase64;
    /* 0x68 */ f32 max_speed;
    /* 0x6C */ s16 light;
    /* 0x6E */ s16 light_h;
    /* 0x70 */ f32 accel;
    /* 0x74 */ f32 hit_damage;
    /* 0x78 */ u8 rgba_78;
    /* 0x79 */ u8 rgba_79;
    /* 0x7A */ u8 rgba_7A;
    /* 0x7B */ u8 rgba_7B;
    /* 0x7C */ u8 search;
    /* 0x7D */ u8 trail_timer;
    /* 0x7E */ u16 life;
    /* 0x80 */ u8 weave;
    /* 0x81 */ u8 unk_81;
    /* 0x82 */ u8 unk_82[2];
    /* 0x84 */ f32 weave_phase;
    /* 0x88 */ f32 weave_rate;
};

/* Used by soldier_bot_draw_thruster_glows. */
struct SoldierBotDrawThrusterGlowsVars {
    /* 0x000 */ u8 unk_00[0x3ec];
    /* 0x3EC */ s32 moby;
};

/* Used by spinning_decals_draw_mp. */
struct SpinningDecalsVars {
    /* 0x00 */ vu0_v4 unk_00;
};

/* Used by sprite_jet_emit. */
struct SpriteJetEmitVars {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ f32 unk_14;
};

/* Used by swingshot_cable_draw. */
struct SwingshotCableVars {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ void *player;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ u32 unk_30;
};

#endif
