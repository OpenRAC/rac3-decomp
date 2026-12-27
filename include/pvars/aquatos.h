#ifndef PVARS_AQUATOS_H
#define PVARS_AQUATOS_H

/* Pvars, the own data behind Moby.pvars, of the moby classes in the aquatos code.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "structs/cuboid.h"
#include "vu0.h"
#include "structs/enemy.h"

struct Moby;

/* Used by amoeboid_spit. */
struct AmoeboidSpitVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ void *owner;
    /* 0x14 */ f32 damage;
    /* 0x18 */ f32 angle;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s32 target;
    /* 0x28 */ s32 sound_slot;
};

/* Used by amoeboid_update and rec_of. */
struct AmoeboidVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ u8 unk_34[0x10];
    /* 0x044 */ u8 damage;
    /* 0x045 */ u8 damage2;
    /* 0x046 */ u8 unk_46[0x62];
    /* 0x0A8 */ s32 unk_A8;
    /* 0x0AC */ s32 unk_AC;
    /* 0x0B0 */ u8 unk_B0[0x40];
    /* 0x0F0 */ s32 unk_F0;
    /* 0x0F4 */ u8 unk_F4[0x6c];
    /* 0x160 */ struct HitReaction reaction;
    /* 0x220 */ vu0_v4 point;
    /* 0x230 */ s32 unk_230;
    /* 0x234 */ s16 unk_234;
    /* 0x236 */ u8 unk_236[0x9a];
    /* 0x2D0 */ s32 unk_2D0;
    /* 0x2D4 */ u8 unk_2D4[2];
    /* 0x2D6 */ s16 timer_2D6;
    /* 0x2D8 */ s32 unk_2D8;
    /* 0x2DC */ s32 unk_2DC;
    /* 0x2E0 */ vu0_v4 target2;
    /* 0x2F0 */ vu0_v4 target;
    /* 0x300 */ u8 top[4];
    /* 0x304 */ s32 timer_304;
    /* 0x308 */ s32 unk_308;
    /* 0x30C */ s32 zone;
    /* 0x310 */ u8 unk_310[8];
    /* 0x318 */ s32 unk_318;
    /* 0x31C */ u8 unk_31C[4];
    /* 0x320 */ s32 unk_320;
    /* 0x324 */ u8 unk_324[4];
    /* 0x328 */ s32 unk_328;
    /* 0x32C */ u8 unk_32C[4];
    /* 0x330 */ s32 unk_330;
    /* 0x334 */ s32 unk_334;
    /* 0x338 */ s32 unk_338;
    /* 0x33C */ u8 unk_33C[4];
    /* 0x340 */ s32 unk_340;
    /* 0x344 */ s32 unk_344;
    /* 0x348 */ s16 timer_348;
    /* 0x34A */ s16 unk_34A;
    /* 0x34C */ void *first_cuboid;
    /* 0x350 */ u8 unk_350[0x80];
    /* 0x3D0 */ s32 unk_3D0;
};

/* Used by aquatos_actor_command_fight, aquatos_actor_command_jump and 8 more. */
struct AquatosActorCommandVars {
    /* 0x000 */ u8 unk_00[0x47c];
    /* 0x47C */ s32 blend_ticks;
    /* 0x480 */ u8 unk_480[0x10];
    /* 0x490 */ u8 report_done;
    /* 0x491 */ u8 unk_491[0xf];
    /* 0x4A0 */ vu0_v4 unk_4A0;
};

/* Used by aquatos_actor_init. */
struct AquatosVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ u8 unk_70[0x70];
    /* 0x0E0 */ u8 unk_E0;
    /* 0x0E1 */ u8 unk_E1;
    /* 0x0E2 */ u8 unk_E2;
    /* 0x0E3 */ u8 unk_E3[3];
    /* 0x0E6 */ u8 unk_E6;
    /* 0x0E7 */ u8 unk_E7[0x19];
    /* 0x100 */ f32 unk_100;
    /* 0x104 */ f32 unk_104;
    /* 0x108 */ s16 unk_108;
    /* 0x10A */ u8 unk_10A[2];
    /* 0x10C */ f32 unk_10C;
    /* 0x110 */ u8 unk_110[8];
    /* 0x118 */ u8 unk_118;
    /* 0x119 */ u8 unk_119[0x2e];
    /* 0x147 */ u8 unk_147;
    /* 0x148 */ u8 unk_148[0x48];
    /* 0x190 */ f32 unk_190;
    /* 0x194 */ f32 unk_194;
    /* 0x198 */ f32 unk_198;
    /* 0x19C */ f32 unk_19C;
    /* 0x1A0 */ f32 unk_1A0;
    /* 0x1A4 */ u8 unk_1A4[0x18];
    /* 0x1BC */ f32 unk_1BC;
    /* 0x1C0 */ f32 unk_1C0;
    /* 0x1C4 */ f32 unk_1C4;
    /* 0x1C8 */ s32 unk_1C8;
    /* 0x1CC */ u8 unk_1CC[0x1e0];
    /* 0x3AC */ s32 unk_3AC;
    /* 0x3B0 */ u8 unk_3B0[0x100];
    /* 0x4B0 */ vu0_v4 unk_4B0;
    /* 0x4C0 */ vu0_v4 rotation;
    /* 0x4D0 */ u8 unk_4D0[0x100];
    /* 0x5D0 */ void *child;
};

/* Used by aquatos_actor_joints_update and aquatos_scripted_actor_update. */
struct AquatosScriptedActorVars {
    /* 0x000 */ u8 unk_00[0xc4];
    /* 0x0C4 */ s16 unk_C4;
    /* 0x0C6 */ u8 unk_C6[0xde];
    /* 0x1A4 */ f32 goal;
    /* 0x1A8 */ f32 slew;
    /* 0x1AC */ f32 accel;
    /* 0x1B0 */ u8 unk_1B0[8];
    /* 0x1B8 */ f32 unk_1B8;
    /* 0x1BC */ u8 unk_1BC[0x24];
    /* 0x1E0 */ vu0_v4 unk_1E0;
    /* 0x1F0 */ u8 unk_1F0[0x28];
    /* 0x218 */ s32 unk_218;
    /* 0x21C */ s32 unk_21C;
    /* 0x220 */ s32 unk_220;
    /* 0x224 */ u8 unk_224[0xc];
    /* 0x230 */ vu0_v4 unk_230;
    /* 0x240 */ f32 unk_240;
    /* 0x244 */ u8 unk_244[0x24];
    /* 0x268 */ s32 unk_268;
    /* 0x26C */ u8 unk_26C[0x14];
    /* 0x280 */ vu0_v4 look;
    /* 0x290 */ u8 unk_290[0x11c];
    /* 0x3AC */ s32 phase;
    /* 0x3B0 */ u8 unk_3B0[0x1c];
    /* 0x3CC */ s32 unk_3CC;
    /* 0x3D0 */ u8 unk_3D0[0xac];
    /* 0x47C */ s32 unk_47C;
    /* 0x480 */ u8 unk_480[0x10];
    /* 0x490 */ u8 unk_490;
    /* 0x491 */ u8 unk_491[0xf];
    /* 0x4A0 */ vu0_v4 unk_4A0;
    /* 0x4B0 */ u8 unk_4B0[0x20];
    /* 0x4D0 */ struct SpringJointLayer layer;
    /* 0x550 */ u8 unk_550[0x70];
    /* 0x5C0 */ f32 unk_5C0;
    /* 0x5C4 */ u8 unk_5C4[0xc];
    /* 0x5D0 */ s32 part;
    /* 0x5D4 */ s16 timer_5D4;
    /* 0x5D6 */ s16 timer_5D6;
    /* 0x5D8 */ f32 unk_5D8;
    /* 0x5DC */ s32 unk_5DC;
    /* 0x5E0 */ s32 unk_5E0;
    /* 0x5E4 */ s32 unk_5E4;
    /* 0x5E8 */ s32 unk_5E8;
    /* 0x5EC */ u8 unk_5EC[0x10];
};

/* Used by aquatos_actor_release. */
struct AquatosActorReleaseVars {
    /* 0x000 */ u8 unk_00[0x4d0];
    /* 0x4D0 */ u8 unk_4D0[0x100];
    /* 0x5D0 */ s32 helper_moby;
};

/* Used by aquatos_help_terminal_update. */
struct AquatosHelpTerminalVars {
    /* 0x00 */ s32 timer;
    /* 0x04 */ s32 unk_04;
};

/* Used by aquatos_pod_prompt and aquatos_pod_ride. */
struct AquatosPathLiftVars {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ u8 motion[0x40];
    /* 0x70 */ f32 speed;
    /* 0x74 */ s32 path_point;
    /* 0x78 */ s32 path;
    /* 0x7C */ struct Moby *child;
    /* 0x80 */ s32 sound;
    /* 0x84 */ f32 step;
    /* 0x88 */ s32 forward_cuboid;
    /* 0x8C */ s32 backward_cuboid;
    /* 0x90 */ Cuboid *target_cuboid;
    /* 0x94 */ u8 turn_speed[4];
    /* 0x98 */ s32 partner;
    /* 0x9C */ s16 prompt_done;
    /* 0x9E */ s16 partner_ready;
    /* 0xA0 */ u8 unk_A0[4];
    /* 0xA4 */ s32 flythrough;
    /* 0xA8 */ s32 active_colour;
    /* 0xAC */ s32 idle_colour;
    /* 0xB0 */ s32 pulse_timer;
    /* 0xB4 */ s32 target_colour;
    /* 0xB8 */ f32 colour_blend;
    /* 0xBC */ s32 flythrough_done;
};

/* Used by aquatos_teleport_switch_update. */
struct AquatosTeleportSwitchVars {
    /* 0x00 */ u8 unk_00[0xc0];
    /* 0xC0 */ s32 unk_C0;
    /* 0xC4 */ s32 timer;
    /* 0xC8 */ s32 camera_index;
    /* 0xCC */ s32 unk_CC;
};

/* Used by fireball_draw_glow. */
struct FireballDrawGlowVars {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ f32 unk_20;
};

/* Used by fireball_update. */
struct FireballVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ void *attacker;
    /* 0x14 */ f32 second;
    /* 0x18 */ f32 angle;
    /* 0x1C */ f32 angle2;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s32 platform;
    /* 0x28 */ s32 sound_slot;
};

/* Used by floor_button_is_pressed_aquatos. */
struct FloorButtonIsPressedAquatosVars {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 unk_24[0xc];
    /* 0x30 */ s32 level_visited_index;
};

/* Used by level08_script_update. */
struct Level08ScriptVars {
    /* 0x00 */ u8 unk_00[0x38];
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ s32 unk_58;
};

/* Used by nanotech_carrier_bounce_update_aquatos. */
struct NanotechCarrierBounceUpdateAquatosVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 angle;
    /* 0x18 */ void *unk_18;
    /* 0x1C */ struct Moby *carried_moby;
};

/* Used by particle_emitter_emit. */
struct ParticleEmitterEmitVars {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 unk_24[4];
    /* 0x28 */ s32 unk_28;
};

/* Used by particle_l08_emitter_update. */
struct ParticleEmitterVars {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ s32 unk_24;
};

/* Used by splitter_large_split, splitter_large_update and 2 more. */
struct SplitterLargeVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ u8 unk_70[8];
    /* 0x078 */ f32 unk_78;
    /* 0x07C */ f32 unk_7C;
    /* 0x080 */ f32 unk_80;
    /* 0x084 */ u8 unk_84[0x24];
    /* 0x0A8 */ s32 unk_A8;
    /* 0x0AC */ u8 unk_AC[0xb4];
    /* 0x160 */ struct HitReaction reaction;
    /* 0x220 */ vu0_v4 goal;
    /* 0x230 */ s32 unk_230;
    /* 0x234 */ s16 unk_234;
    /* 0x236 */ u8 unk_236[0xa];
    /* 0x240 */ u8 scale[0x80];
    /* 0x2C0 */ s32 zone_2C0;
    /* 0x2C4 */ f32 scale_2C4;
    /* 0x2C8 */ s32 zone_2C8;
    /* 0x2CC */ f32 scale_2CC;
    /* 0x2D0 */ s32 timer_2D0;
    /* 0x2D4 */ s16 timer_2D4;
    /* 0x2D6 */ s16 timer_2D6;
    /* 0x2D8 */ s32 unk_2D8;
    /* 0x2DC */ u8 top[4];
    /* 0x2E0 */ vu0_v4 unk_2E0;
    /* 0x2F0 */ vu0_v4 yaw;
    /* 0x300 */ s32 unk_300;
    /* 0x304 */ s32 unk_304;
    /* 0x308 */ s32 unk_308;
    /* 0x30C */ u8 unk_30C[8];
    /* 0x314 */ s32 unk_314;
    /* 0x318 */ s32 max_speed;
    /* 0x31C */ f32 phase;
    /* 0x320 */ u8 unk_320[4];
    /* 0x324 */ f32 unk_324;
    /* 0x328 */ s32 unk_328;
    /* 0x32C */ u8 unk_32C[4];
    /* 0x330 */ vu0_v4 position;
};

/* Used by splitter_large_split. */
struct SplitterLargeSplitVars {
    /* 0x000 */ void *unk_00;
    /* 0x004 */ u8 unk_04[8];
    /* 0x00C */ void *unk_0C;
    /* 0x010 */ u8 unk_10[0xc];
    /* 0x01C */ void *unk_1C;
    /* 0x020 */ u8 unk_20[0x16];
    /* 0x036 */ s16 unk_36;
    /* 0x038 */ u8 unk_38[0xc];
    /* 0x044 */ u8 unk_44;
    /* 0x045 */ u8 unk_45;
    /* 0x046 */ u8 unk_46[0x13a];
    /* 0x180 */ s32 unk_180;
    /* 0x184 */ f32 unk_184;
    /* 0x188 */ s32 unk_188;
    /* 0x18C */ f32 scale_2CC;
    /* 0x190 */ s32 unk_190;
    /* 0x194 */ u8 unk_194[0x48];
    /* 0x1DC */ s32 unk_1DC;
    /* 0x1E0 */ vu0_v4 position;
};

/* Used by splitter_medium_init, splitter_medium_split and 3 more. */
struct SplitterMediumVars {
    /* 0x000 */ void *damage2;
    /* 0x004 */ u8 unk_04[8];
    /* 0x00C */ void *goal2;
    /* 0x010 */ u8 unk_10[0xc];
    /* 0x01C */ void *unk_1C;
    /* 0x020 */ u8 unk_20[0x10];
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ f32 unk_70;
    /* 0x074 */ f32 unk_74;
    /* 0x078 */ f32 unk_78;
    /* 0x07C */ f32 unk_7C;
    /* 0x080 */ f32 unk_80;
    /* 0x084 */ u8 unk_84[0x18];
    /* 0x09C */ f32 unk_9C;
    /* 0x0A0 */ f32 unk_A0;
    /* 0x0A4 */ u8 unk_A4[4];
    /* 0x0A8 */ s32 unk_A8;
    /* 0x0AC */ u8 unk_AC[0xb4];
    /* 0x160 */ vu0_v4 goal;
    /* 0x170 */ s32 unk_170;
    /* 0x174 */ s16 unk_174;
    /* 0x176 */ u8 unk_176[0xa];
    /* 0x180 */ s32 zone_180;
    /* 0x184 */ f32 scale_184;
    /* 0x188 */ s32 zone_188;
    /* 0x18C */ f32 scale_18C;
    /* 0x190 */ s32 timer_190;
    /* 0x194 */ s16 timer_194;
    /* 0x196 */ s16 timer_196;
    /* 0x198 */ s32 unk_198;
    /* 0x19C */ u8 top[4];
    /* 0x1A0 */ vu0_v4 unk_1A0;
    /* 0x1B0 */ vu0_v4 yaw;
    /* 0x1C0 */ s32 unk_1C0;
    /* 0x1C4 */ s32 unk_1C4;
    /* 0x1C8 */ s32 unk_1C8;
    /* 0x1CC */ u8 unk_1CC[4];
    /* 0x1D0 */ f32 random_angle;
    /* 0x1D4 */ s32 max_speed;
    /* 0x1D8 */ f32 unk_1D8;
    /* 0x1DC */ s32 unk_1DC;
    /* 0x1E0 */ vu0_v4 unk_1E0;
    /* 0x1F0 */ u8 animation[0x10];
    /* 0x200 */ f32 unk_200;
    /* 0x204 */ u8 unk_204[4];
    /* 0x208 */ f32 unk_208;
    /* 0x20C */ f32 unk_20C;
    /* 0x210 */ s32 unk_210;
    /* 0x214 */ s32 unk_214;
    /* 0x218 */ f32 unk_218;
    /* 0x21C */ u8 unk_21C[0x11];
    /* 0x22D */ u8 unk_22D;
    /* 0x22E */ u8 unk_22E[0x12];
    /* 0x240 */ f32 unk_240;
    /* 0x244 */ f32 unk_244;
    /* 0x248 */ u8 unk_248[8];
    /* 0x250 */ s32 unk_250;
};

/* Used by splitter_small_init, splitter_small_update and 2 more. */
struct SplitterSmallVars {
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
    /* 0x0A4 */ u8 unk_A4[4];
    /* 0x0A8 */ s32 unk_A8;
    /* 0x0AC */ u8 unk_AC[0xb4];
    /* 0x160 */ vu0_v4 goal;
    /* 0x170 */ s32 unk_170;
    /* 0x174 */ s16 unk_174;
    /* 0x176 */ u8 unk_176[0xa];
    /* 0x180 */ s32 zone_180;
    /* 0x184 */ f32 scale_184;
    /* 0x188 */ s32 zone_188;
    /* 0x18C */ f32 scale_18C;
    /* 0x190 */ s32 timer_190;
    /* 0x194 */ s16 timer_194;
    /* 0x196 */ s16 timer_196;
    /* 0x198 */ s32 unk_198;
    /* 0x19C */ u8 top[4];
    /* 0x1A0 */ vu0_v4 position;
    /* 0x1B0 */ vu0_v4 yaw;
    /* 0x1C0 */ s32 unk_1C0;
    /* 0x1C4 */ s32 unk_1C4;
    /* 0x1C8 */ s32 unk_1C8;
    /* 0x1CC */ u8 unk_1CC[4];
    /* 0x1D0 */ f32 phase;
    /* 0x1D4 */ s32 max_speed;
    /* 0x1D8 */ f32 unk_1D8;
    /* 0x1DC */ s32 unk_1DC;
    /* 0x1E0 */ u8 unk_1E0[0x10];
    /* 0x1F0 */ u8 animation[0x10];
    /* 0x200 */ f32 unk_200;
    /* 0x204 */ u8 unk_204[4];
    /* 0x208 */ f32 unk_208;
    /* 0x20C */ f32 unk_20C;
    /* 0x210 */ s32 unk_210;
    /* 0x214 */ s32 unk_214;
    /* 0x218 */ f32 unk_218;
    /* 0x21C */ u8 unk_21C[0x11];
    /* 0x22D */ u8 unk_22D;
    /* 0x22E */ u8 unk_22E[0x12];
    /* 0x240 */ f32 unk_240;
    /* 0x244 */ f32 unk_244;
    /* 0x248 */ u8 unk_248[8];
    /* 0x250 */ s32 unk_250;
    /* 0x254 */ s32 shape_group;
};

/* Used by sprite_jet_timed_update. */
struct SpriteJetTimedVars {
    /* 0x00 */ vu0_v4 base_velocity;
    /* 0x10 */ s32 timer;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ s32 sound;
};

#endif
