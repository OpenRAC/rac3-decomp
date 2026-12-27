#ifndef PVARS_INSOMNIAC_MUSEUM_H
#define PVARS_INSOMNIAC_MUSEUM_H

/* Pvars, the own data behind Moby.pvars, of the moby classes in the insomniac museum code.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"
#include "structs/enemy.h"

struct Moby;

/* Used by award_bolts_on_trigger. */
struct AwardBoltsOnTriggerVars {
    /* 0x00 */ s32 unk_00;
};

/* Used by bomb_game_bomb_update and bomb_game_spawn_bomb. */
struct BombGameBombVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 timer;
    /* 0x08 */ f32 blast_size;
};

/* Used by bomb_game_player1_beams_draw, bomb_game_player1_common_update and 2 more. */
struct BombGamePlayer1Vars {
    /* 0x000 */ u8 unk_00[0x2c0];
    /* 0x2C0 */ u8 unk_2C0[0x200];
    /* 0x4C0 */ u8 unk_4C0[0x200];
    /* 0x6C0 */ vu0_v4 unk_6C0;
    /* 0x6D0 */ vu0_v4 unk_6D0;
    /* 0x6E0 */ u8 unk_6E0[0x1fc];
    /* 0x8DC */ struct Moby *owner;
    /* 0x8E0 */ f32 scroll;
    /* 0x8E4 */ f32 unk_8E4;
    /* 0x8E8 */ f32 unk_8E8;
    /* 0x8EC */ s32 unk_8EC;
    /* 0x8F0 */ s32 color1;
    /* 0x8F4 */ s32 tex;
    /* 0x8F8 */ f32 color0;
    /* 0x8FC */ s32 steps;
    /* 0x900 */ s32 unk_900;
    /* 0x904 */ u8 unk_904[8];
    /* 0x90C */ s32 max_items;
    /* 0x910 */ u8 unk_910[0x20];
    /* 0x930 */ f32 item_value;
    /* 0x934 */ u8 unk_934[4];
    /* 0x938 */ s32 unk_938;
};

/* Used by bomb_game_player2_update. */
struct BombGamePlayer2Vars {
    /* 0x000 */ u8 unk_00[0x124];
    /* 0x124 */ s32 max_items;
    /* 0x128 */ f32 item_value;
    /* 0x12C */ u8 unk_12C[4];
    /* 0x130 */ u8 items[1];
};

/* Used by bomb_game_player3_update. */
struct BombGamePlayer3Vars {
    /* 0x000 */ u8 unk_00[0x300];
    /* 0x300 */ vu0_v4 unk_300;
    /* 0x310 */ u8 unk_310[0x62c];
    /* 0x93C */ s32 max_items;
    /* 0x940 */ u8 unk_940[0x20];
    /* 0x960 */ f32 item_value;
};

/* Used by bomb_game_player4_update. */
struct BombGamePlayer4Vars {
    /* 0x000 */ u8 unk_00[0x168];
    /* 0x168 */ s32 max_items;
    /* 0x16C */ f32 item_value;
    /* 0x170 */ u8 items[0x20];
    /* 0x190 */ vu0_v4 position;
};

/* Used by chain_arm_walker_damage, chain_arm_walker_kill and 4 more. */
struct ChainVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ u8 unk_34[2];
    /* 0x036 */ u8 unk_36[0x12a];
    /* 0x160 */ struct HitReaction reaction;
    /* 0x220 */ u8 unk_220[0x14];
    /* 0x234 */ s16 unk_234;
    /* 0x236 */ u8 unk_236[0x26a];
    /* 0x4A0 */ s32 range;
    /* 0x4A4 */ u8 unk_4A4[0xc];
    /* 0x4B0 */ s32 unk_4B0;
    /* 0x4B4 */ u8 unk_4B4[4];
    /* 0x4B8 */ s32 unk_4B8;
    /* 0x4BC */ u8 unk_4BC[0x84];
    /* 0x540 */ struct Moby *part_540;
    /* 0x544 */ u8 unk_544[0x1c];
    /* 0x560 */ struct Moby *part_560;
    /* 0x564 */ u8 unk_564[0x20];
    /* 0x584 */ f32 unk_584;
    /* 0x588 */ s32 unk_588;
    /* 0x58C */ f32 unk_58C;
};

/* Used by chain_arm_walker_init. */
struct ChainArmWalkerVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ s16 unk_34;
    /* 0x036 */ u8 unk_36[0xa];
    /* 0x040 */ f32 unk_40;
    /* 0x044 */ u8 unk_44[0x2c];
    /* 0x070 */ f32 unk_70;
    /* 0x074 */ f32 unk_74;
    /* 0x078 */ u8 unk_78[8];
    /* 0x080 */ f32 unk_80;
    /* 0x084 */ u8 unk_84[0x18];
    /* 0x09C */ f32 unk_9C;
    /* 0x0A0 */ f32 unk_A0;
    /* 0x0A4 */ f32 unk_A4;
    /* 0x0A8 */ u8 unk_A8[0xc8];
    /* 0x170 */ u8 unk_170;
    /* 0x171 */ u8 unk_171[5];
    /* 0x176 */ u8 unk_176;
    /* 0x177 */ u8 unk_177[0x19];
    /* 0x190 */ f32 unk_190;
    /* 0x194 */ f32 unk_194;
    /* 0x198 */ u8 unk_198[4];
    /* 0x19C */ f32 unk_19C;
    /* 0x1A0 */ u8 unk_1A0[8];
    /* 0x1A8 */ u8 unk_1A8;
    /* 0x1A9 */ u8 unk_1A9[0x2e];
    /* 0x1D7 */ u8 unk_1D7;
    /* 0x1D8 */ u8 unk_1D8[0x3a8];
    /* 0x580 */ s32 unk_580;
    /* 0x584 */ s32 unk_584;
    /* 0x588 */ u8 unk_588[4];
    /* 0x58C */ f32 start_z;
};

/* Used by chain_arms_create. */
struct ChainArmsCreateVars {
    /* 0x000 */ u8 unk_00[0x2c0];
    /* 0x2C0 */ vu0_v4 unk_2C0;
    /* 0x2D0 */ u8 unk_2D0[0x120];
    /* 0x3F0 */ vu0_v4 unk_3F0;
    /* 0x400 */ u8 unk_400[0xc0];
    /* 0x4C0 */ struct JointLayer layer_4C0;
    /* 0x500 */ struct JointLayer layer_500;
    /* 0x540 */ struct Moby *child_540;
    /* 0x544 */ u8 unk_544[0x1c];
    /* 0x560 */ struct Moby *child_560;
};

/* Used by chain_arms_draw and chain_beam_segment_draw. */
struct ChainL24Vars {
    /* 0x000 */ u8 unk_00[0x580];
    /* 0x580 */ f32 scroll;
};

/* Used by chain_arms_points_init. */
struct ChainArmsPointsVars {
    /* 0x000 */ u8 unk_00[0x584];
    /* 0x584 */ f32 unk_584;
};

/* Used by exhibit_animation_viewer_update, exhibit_fighter_adjust_aim and 10 more. */
struct ExhibitFighterVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ s16 unk_34;
    /* 0x036 */ u8 unk_36[3];
    /* 0x039 */ u8 unk_39;
    /* 0x03A */ u8 unk_3A[0x126];
    /* 0x160 */ struct HitReaction reaction;
    /* 0x220 */ u8 unk_220[0x84];
    /* 0x2A4 */ f32 pitch;
    /* 0x2A8 */ f32 unk_2A8;
    /* 0x2AC */ u8 unk_2AC[0x664];
    /* 0x910 */ vu0_v4 unk_910;
    /* 0x920 */ u8 unk_920[0x10];
    /* 0x930 */ s32 dpad_x;
    /* 0x934 */ u8 unk_934[0x10];
    /* 0x944 */ u8 goal[4];
    /* 0x948 */ f32 rate;
    /* 0x94C */ s16 charge_timer;
    /* 0x94E */ s16 unk_94E;
    /* 0x950 */ s32 unk_950;
    /* 0x954 */ s32 anim;
    /* 0x958 */ f32 use_radius;
    /* 0x95C */ s32 charge;
    /* 0x960 */ u8 unk_960[0x10];
    /* 0x970 */ vu0_v4 unk_970;
    /* 0x980 */ s32 power_level;
    /* 0x984 */ s32 power_frames;
    /* 0x988 */ s32 unk_988;
    /* 0x98C */ f32 unk_98C;
    /* 0x990 */ struct SpringJointLayer layer;
};

/* Used by func_L24_0034BF10 and trailed_projectile_update. */
struct TrailedProjectileVars {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ u8 unk_10[4];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ void *moby;
    /* 0x1C */ void *unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ f32 damage;
};

/* Used by guided_rocket_update. */
struct GuidedRocketVars {
    /* 0x00 */ vu0_v4 vel;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ void *owner;
    /* 0x24 */ f32 size;
    /* 0x28 */ f32 gravity;
    /* 0x2C */ u8 unk_2C[4];
    /* 0x30 */ f32 damage;
    /* 0x34 */ f32 push_scale;
    /* 0x38 */ u8 unk_38;
    /* 0x39 */ u8 unk_39[3];
    /* 0x3C */ u8 unk_3C;
};

/* Used by hit_reaction_start. */
struct HitReactionVars {
    /* 0x00 */ u8 unk_00[0x1c];
    /* 0x1C */ void *unk_1C;
};

/* Used by homing_l24_missile_spawn and homing_l24_missile_update. */
struct HomingMissileVars {
    /* 0x00 */ vu0_v4 position;
    /* 0x10 */ void *owner;
    /* 0x14 */ s32 timer;
    /* 0x18 */ struct Moby *target_18;
    /* 0x1C */ f32 target_height;
    /* 0x20 */ f32 length;
    /* 0x24 */ s32 target_24;
    /* 0x28 */ s32 target_28;
    /* 0x2C */ f32 start_yaw;
    /* 0x30 */ f32 start_pitch;
    /* 0x34 */ s32 oclass;
    /* 0x38 */ f32 damage;
};

/* Used by hover_enemy_can_see_target, hover_enemy_common_update and 5 more. */
struct HoverEnemyVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ u8 hit_block[0x10];
    /* 0x080 */ u8 unk_80;
    /* 0x081 */ u8 unk_81[5];
    /* 0x086 */ u8 unk_86;
    /* 0x087 */ u8 unk_87[5];
    /* 0x08C */ f32 unk_8C;
    /* 0x090 */ f32 unk_90;
    /* 0x094 */ f32 unk_94;
    /* 0x098 */ f32 unk_98;
    /* 0x09C */ f32 unk_9C;
    /* 0x0A0 */ f32 unk_A0;
    /* 0x0A4 */ f32 unk_A4;
    /* 0x0A8 */ u8 unk_A8[4];
    /* 0x0AC */ f32 unk_AC;
    /* 0x0B0 */ f32 unk_B0;
    /* 0x0B4 */ u8 unk_B4[4];
    /* 0x0B8 */ u8 unk_B8;
    /* 0x0B9 */ u8 unk_B9[0x29];
    /* 0x0E2 */ u8 unk_E2;
    /* 0x0E3 */ u8 unk_E3;
    /* 0x0E4 */ u8 unk_E4[3];
    /* 0x0E7 */ u8 unk_E7;
    /* 0x0E8 */ u8 unk_E8[2];
    /* 0x0EA */ u8 unk_EA;
    /* 0x0EB */ u8 unk_EB[0x2d];
    /* 0x118 */ f32 unk_118;
    /* 0x11C */ u8 unk_11C[0x14];
    /* 0x130 */ vu0_v4 target_130;
    /* 0x140 */ void *unk_140;
    /* 0x144 */ s16 unk_144;
    /* 0x146 */ u8 unk_146[0xa];
    /* 0x150 */ vu0_v4 position;
    /* 0x160 */ vu0_v4 target_160;
    /* 0x170 */ u8 unk_170[0x10];
    /* 0x180 */ s32 zone;
    /* 0x184 */ f32 unk_184;
    /* 0x188 */ u8 unk_188[4];
    /* 0x18C */ f32 unk_18C;
    /* 0x190 */ u8 unk_190[4];
    /* 0x194 */ s16 unk_194;
    /* 0x196 */ s16 timer;
    /* 0x198 */ u8 unk_198;
    /* 0x199 */ u8 unk_199;
    /* 0x19A */ u8 unk_19A[0xe];
    /* 0x1A8 */ f32 unk_1A8;
    /* 0x1AC */ f32 unk_1AC;
    /* 0x1B0 */ u8 unk_1B0[0xc];
    /* 0x1BC */ s32 unk_1BC;
    /* 0x1C0 */ vu0_v4 mover;
    /* 0x1D0 */ u8 unk_1D0[0xc];
    /* 0x1DC */ f32 unk_1DC;
    /* 0x1E0 */ u8 unk_1E0[0x10];
    /* 0x1F0 */ f32 unk_1F0;
    /* 0x1F4 */ f32 unk_1F4;
    /* 0x1F8 */ f32 unk_1F8;
    /* 0x1FC */ f32 unk_1FC;
    /* 0x200 */ f32 unk_200;
    /* 0x204 */ f32 unk_204;
    /* 0x208 */ u8 unk_208[0xc];
    /* 0x214 */ f32 unk_214;
    /* 0x218 */ u8 unk_218[0xa];
    /* 0x222 */ u8 unk_222[4];
    /* 0x226 */ u8 unk_226[1];
};

/* Used by hover_enemy_end_charge. */
struct HoverEnemyEndChargeVars {
    /* 0x000 */ u8 unk_00[0x170];
    /* 0x170 */ vu0_v4 unk_170;
    /* 0x180 */ u8 unk_180[0x3c];
    /* 0x1BC */ f32 unk_1BC;
};

/* Used by hover_enemy_shift_height. */
struct HoverEnemyShiftHeightVars {
    /* 0x000 */ u8 unk_00[0x1bc];
    /* 0x1BC */ f32 unk_1BC;
    /* 0x1C0 */ u8 unk_1C0[0x34];
    /* 0x1F4 */ f32 unk_1F4;
    /* 0x1F8 */ u8 unk_1F8[4];
    /* 0x1FC */ f32 unk_1FC;
};

/* Used by hover_enemy_stagger_group. */
struct HoverEnemyStaggerGroupVars {
    /* 0x000 */ u8 unk_00[0x220];
    /* 0x220 */ s16 ticks_220;
    /* 0x222 */ s16 ticks_222;
    /* 0x224 */ s16 ticks_224;
};

/* Used by hover_enemy_try_change_mode. */
struct HoverEnemyTryChangeModeVars {
    /* 0x000 */ u8 unk_00[0x194];
    /* 0x194 */ u8 unk_194[4];
    /* 0x198 */ u8 unk_198;
};

/* Used by hover_l24_vehicle_update, vehicle_bob and 3 more. */
struct VehicleL24Vars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ struct ColourPulse pulse;
    /* 0x080 */ u8 layer[0x80];
    /* 0x100 */ vu0_v4 direction;
    /* 0x110 */ vu0_v4 unk_110;
    /* 0x120 */ vu0_v4 unk_120;
    /* 0x130 */ f32 old_phase;
    /* 0x134 */ f32 unk_134;
    /* 0x138 */ u8 phase[4];
    /* 0x13C */ u8 turn[4];
    /* 0x140 */ s32 unk_140;
    /* 0x144 */ s32 unk_144;
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ s32 unk_14C;
    /* 0x150 */ f32 last_z;
    /* 0x154 */ f32 unk_154;
    /* 0x158 */ s32 volume;
    /* 0x15C */ s32 target;
    /* 0x160 */ s32 target_height;
    /* 0x164 */ s16 unk_164;
    /* 0x166 */ s16 timer_166;
    /* 0x168 */ s16 timer_168;
    /* 0x16A */ s16 timer_16A;
};

/* Used by lobbed_shell_spawn. */
struct LobbedShellL24Vars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ void *owner;
    /* 0x14 */ f32 scale;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 unk_1C[4];
    /* 0x20 */ f32 damage;
    /* 0x24 */ f32 push;
    /* 0x28 */ s32 damage_b18;
    /* 0x2C */ s32 damage_b19;
};

/* Used by lobbed_shell_update. */
struct LobbedShellVars {
    /* 0x00 */ vu0_v4 direction;
    /* 0x10 */ void *unk_10;
    /* 0x14 */ f32 scale;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 unk_1C[4];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ u8 unk_28;
    /* 0x29 */ u8 unk_29[3];
    /* 0x2C */ u8 unk_2C;
};

/* Used by museum_anim_exhibit_update. */
struct MuseumAnimExhibitVars {
    /* 0x00 */ s32 counter;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ struct Moby *menu;
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ s32 col;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 unk_18[1];
    /* 0x19 */ u8 unk_19[1];
    /* 0x1A */ u8 unk_1A[1];
    /* 0x1B */ u8 unk_1B[1];
    /* 0x1C */ u8 unk_1C[1];
    /* 0x1D */ u8 unk_1D[1];
    /* 0x1E */ u8 unk_1E[1];
    /* 0x1F */ u8 unk_1F[1];
};

/* Used by museum_choice_terminal_update. */
struct MuseumChoiceTerminalVars {
    /* 0x00 */ s32 menu_moby;
    /* 0x04 */ s32 unk_04;
};

/* Used by museum_enemy_set_state. */
struct MuseumEnemyVars {
    /* 0x000 */ u8 unk_00[0x150];
    /* 0x150 */ vu0_v4 target_point2;
    /* 0x160 */ vu0_v4 target_point;
    /* 0x170 */ vu0_v4 unk_170;
    /* 0x180 */ u8 unk_180[0x18];
    /* 0x198 */ u8 sub_state;
    /* 0x199 */ u8 unk_199[0x23];
    /* 0x1BC */ f32 unk_1BC;
    /* 0x1C0 */ u8 mover[0x68];
    /* 0x228 */ s32 sound_slot;
};

/* Used by museum_exhibit_update. */
struct MuseumExhibitVars {
    /* 0x00 */ s32 anim_index;
    /* 0x04 */ f32 activate_range;
};

/* Used by museum_info_description_draw, museum_info_item_update and 3 more. */
struct MuseumInfoVars {
    /* 0x00 */ s32 variant;
    /* 0x04 */ u8 phase[4];
    /* 0x08 */ u8 offset[4];
    /* 0x0C */ f32 base_z;
    /* 0x10 */ struct Moby *child;
    /* 0x14 */ s32 colour;
    /* 0x18 */ s32 half_colour;
    /* 0x1C */ s32 unk_1C;
};

/* Used by museum_teleporter_update. */
struct MuseumTeleporterVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ struct Moby *linked_moby;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 unk_18[8];
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ vu0_v4 unk_30;
};

/* Used by museum_walker_init_us. */
struct MuseumWalkerVars {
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
    /* 0x0B0 */ u8 unk_B0[0xac];
    /* 0x15C */ f32 unk_15C;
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
    /* 0x190 */ f32 unk_190;
    /* 0x194 */ f32 unk_194;
    /* 0x198 */ u8 unk_198[4];
    /* 0x19C */ f32 unk_19C;
    /* 0x1A0 */ f32 unk_1A0;
    /* 0x1A4 */ u8 unk_1A4[4];
    /* 0x1A8 */ u8 unk_1A8;
    /* 0x1A9 */ u8 unk_1A9;
    /* 0x1AA */ u8 unk_1AA[0x22];
    /* 0x1CC */ u8 unk_1CC;
    /* 0x1CD */ u8 unk_1CD;
    /* 0x1CE */ u8 unk_1CE[4];
    /* 0x1D2 */ u8 unk_1D2;
    /* 0x1D3 */ u8 unk_1D3;
    /* 0x1D4 */ u8 unk_1D4[3];
    /* 0x1D7 */ u8 unk_1D7;
    /* 0x1D8 */ u8 unk_1D8;
    /* 0x1D9 */ u8 unk_1D9;
    /* 0x1DA */ u8 unk_1DA;
    /* 0x1DB */ u8 unk_1DB;
    /* 0x1DC */ s32 unk_1DC;
    /* 0x1E0 */ u8 unk_1E0[0x28];
    /* 0x208 */ f32 unk_208;
    /* 0x20C */ u8 unk_20C[0xd0];
    /* 0x2DC */ s32 unk_2DC;
    /* 0x2E0 */ u8 unk_2E0[4];
    /* 0x2E4 */ s32 unk_2E4;
    /* 0x2E8 */ u8 unk_2E8[4];
    /* 0x2EC */ s32 unk_2EC;
    /* 0x2F0 */ u8 unk_2F0[4];
    /* 0x2F4 */ s32 unk_2F4;
    /* 0x2F8 */ u8 unk_2F8[0x18];
    /* 0x310 */ vu0_v4 position;
    /* 0x320 */ u8 unk_320[0x18];
    /* 0x338 */ s32 unk_338;
    /* 0x33C */ u8 unk_33C[0x14];
    /* 0x350 */ s32 unk_350;
};

/* Used by pick_random_reachable_point. */
struct PickRandomReachablePointVars {
    /* 0x000 */ u8 unk_00[0x160];
    /* 0x160 */ vu0_v4 point;
    /* 0x170 */ u8 unk_170[0x90];
    /* 0x200 */ f32 above;
    /* 0x204 */ f32 below;
};

/* Used by popup_menu_draw and popup_menu_update. */
struct PopupMenuVars {
    /* 0x00 */ s32 cursor;
    /* 0x04 */ s32 count;
    /* 0x08 */ s32 scroll;
};

/* Used by randomise_moby_parts. */
struct RandomiseMobyPartsVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
};

/* Used by side_fighter_draw_beams, side_fighter_end_frame and 8 more. */
struct SideFighterVars {
    /* 0x000 */ void *health;
    /* 0x004 */ u8 unk_04[0x1c];
    /* 0x020 */ void *unk_20;
    /* 0x024 */ u8 unk_24[0xc];
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ f32 unk_70;
    /* 0x074 */ f32 unk_74;
    /* 0x078 */ f32 unk_78;
    /* 0x07C */ f32 unk_7C;
    /* 0x080 */ f32 unk_80;
    /* 0x084 */ u8 unk_84[0x18];
    /* 0x09C */ f32 unk_9C;
    /* 0x0A0 */ f32 unk_A0;
    /* 0x0A4 */ u8 unk_A4[0xbc];
    /* 0x160 */ struct HitReaction reaction;
    /* 0x220 */ u8 unk_220[0x80];
    /* 0x2A0 */ u8 unk_2A0[0x200];
    /* 0x4A0 */ u8 unk_4A0[0x200];
    /* 0x6A0 */ vu0_v4 unk_6A0;
    /* 0x6B0 */ vu0_v4 unk_6B0;
    /* 0x6C0 */ u8 unk_6C0[0x1e0];
    /* 0x8A0 */ vu0_v4 unk_8A0;
    /* 0x8B0 */ s32 unk_8B0;
    /* 0x8B4 */ f32 unk_8B4;
    /* 0x8B8 */ f32 scroll;
    /* 0x8BC */ s32 unk_8BC;
    /* 0x8C0 */ u32 unk_8C0;
    /* 0x8C4 */ u32 unk_8C4;
    /* 0x8C8 */ s32 color1;
    /* 0x8CC */ s32 tex;
    /* 0x8D0 */ f32 color0;
    /* 0x8D4 */ u8 unk_8D4[4];
    /* 0x8D8 */ s32 steps;
    /* 0x8DC */ s32 unk_8DC;
    /* 0x8E0 */ s32 dir;
    /* 0x8E4 */ s32 unk_8E4;
    /* 0x8E8 */ u8 unk_8E8[4];
    /* 0x8EC */ f32 goal;
};

/* Used by thrown_object_spawn and thrown_object_update. */
struct ThrownObjectVars {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ s32 owner;
    /* 0x14 */ f32 damage;
    /* 0x18 */ u8 unk_18[8];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s32 age;
    /* 0x28 */ u8 unk_28[4];
    /* 0x2C */ s32 damage_type;
};

/* Used by trailed_projectile_glow_draw. */
struct TrailedProjectileGlowVars {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 spin;
};

/* Used by vehicle_aim_marker_draw. */
struct VehicleAimMarkerVars {
    /* 0x000 */ u8 unk_00[0x170];
    /* 0x170 */ u8 position[0x10];
    /* 0x180 */ u8 direction[0x24];
    /* 0x1A4 */ u8 unk_1A4;
};

/* Used by vehicle_aim_shell, vehicle_fire_missile and 3 more. */
struct Vehicle2Vars {
    /* 0x000 */ u8 unk_00[0x100];
    /* 0x100 */ vu0_v4 unk_100;
    /* 0x110 */ u8 unk_110[0x30];
    /* 0x140 */ f32 angle;
    /* 0x144 */ u8 unk_144[4];
    /* 0x148 */ f32 unk_148;
    /* 0x14C */ u8 unk_14C[0x10];
    /* 0x15C */ void *target;
    /* 0x160 */ f32 target_height;
    /* 0x164 */ s16 timer;
    /* 0x166 */ u8 unk_166[2];
    /* 0x168 */ s16 vehicle_shell_fire_delay;
    /* 0x16A */ u8 unk_16A[6];
    /* 0x170 */ vu0_v4 out_direction;
    /* 0x180 */ u8 unk_180[0x20];
    /* 0x1A0 */ struct Moby *unk_1A0;
    /* 0x1A4 */ u8 unk_1A4;
};

/* Used by vehicle_camera_update. */
struct VehicleCameraVars {
    /* 0x000 */ u8 unk_00[0x140];
    /* 0x140 */ f32 angle;
    /* 0x144 */ f32 unk_144;
    /* 0x148 */ f32 unk_148;
    /* 0x14C */ u8 unk_14C[0xc];
    /* 0x158 */ s32 volume;
    /* 0x15C */ u8 unk_15C[0x14];
    /* 0x170 */ vu0_v4 unk_170;
    /* 0x180 */ u8 unk_180[0x10];
    /* 0x190 */ vu0_v4 unk_190;
    /* 0x1A0 */ void *watched;
    /* 0x1A4 */ u8 unk_1A4;
};

/* Used by vehicle_drive and vehicle_hover_physics. */
struct Vehicle3Vars {
    /* 0x000 */ u8 unk_00[0x90];
    /* 0x090 */ u8 unk_90[0x40];
    /* 0x0D0 */ u8 unk_D0[0x30];
    /* 0x100 */ vu0_v4 dest;
    /* 0x110 */ u8 unk_110[8];
    /* 0x118 */ f32 rate;
    /* 0x11C */ u8 unk_11C[0x24];
    /* 0x140 */ f32 yaw;
    /* 0x144 */ f32 yaw_speed;
    /* 0x148 */ f32 angle_x;
    /* 0x14C */ u8 rate2[8];
    /* 0x154 */ f32 scale;
    /* 0x158 */ u8 unk_158[0x48];
    /* 0x1A0 */ void *watched;
};

/* Used by vehicle_flamethrower_fire. */
struct VehicleFlamethrowerFireVars {
    /* 0x000 */ u8 unk_00[0x100];
    /* 0x100 */ vu0_v4 unk_100;
};

/* Used by walker_check_ledge. */
struct WalkerCheckLedgeVars {
    /* 0x000 */ u8 unk_00[0x7c];
    /* 0x07C */ f32 unk_7C;
    /* 0x080 */ u8 unk_80[0x288];
    /* 0x308 */ f32 ground_z;
};

/* Used by walker_find_throwable. */
struct WalkerFindThrowableVars {
    /* 0x000 */ u8 unk_00[0x2c0];
    /* 0x2C0 */ s32 area;
    /* 0x2C4 */ u8 unk_2C4[0x1c];
    /* 0x2E0 */ void *best;
    /* 0x2E4 */ u8 unk_2E4[0xc];
    /* 0x2F0 */ s32 unk_2F0;
    /* 0x2F4 */ u8 unk_2F4[4];
    /* 0x2F8 */ s32 fallback_area;
};

/* Used by walker_target_line_clear. */
struct WalkerTargetLineClearVars {
    /* 0x000 */ u8 unk_00[0x220];
    /* 0x220 */ vu0_v4 unk_220;
    /* 0x230 */ s32 unk_230;
};

/* Used by walker_thrower_init. */
struct WalkerThrowerVars {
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
    /* 0x0B0 */ u8 unk_B0[0xac];
    /* 0x15C */ f32 unk_15C;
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
    /* 0x190 */ f32 unk_190;
    /* 0x194 */ f32 unk_194;
    /* 0x198 */ u8 unk_198[4];
    /* 0x19C */ f32 unk_19C;
    /* 0x1A0 */ f32 unk_1A0;
    /* 0x1A4 */ u8 unk_1A4[4];
    /* 0x1A8 */ u8 unk_1A8;
    /* 0x1A9 */ u8 unk_1A9;
    /* 0x1AA */ u8 unk_1AA[0x22];
    /* 0x1CC */ u8 unk_1CC;
    /* 0x1CD */ u8 unk_1CD;
    /* 0x1CE */ u8 unk_1CE[4];
    /* 0x1D2 */ u8 unk_1D2;
    /* 0x1D3 */ u8 unk_1D3;
    /* 0x1D4 */ u8 unk_1D4[3];
    /* 0x1D7 */ u8 unk_1D7;
    /* 0x1D8 */ u8 unk_1D8;
    /* 0x1D9 */ u8 unk_1D9;
    /* 0x1DA */ u8 unk_1DA;
    /* 0x1DB */ u8 unk_1DB;
    /* 0x1DC */ s32 unk_1DC;
    /* 0x1E0 */ u8 unk_1E0[0x28];
    /* 0x208 */ f32 unk_208;
    /* 0x20C */ u8 unk_20C[0xd0];
    /* 0x2DC */ s32 unk_2DC;
    /* 0x2E0 */ u8 unk_2E0[4];
    /* 0x2E4 */ s32 unk_2E4;
    /* 0x2E8 */ u8 unk_2E8[4];
    /* 0x2EC */ s32 unk_2EC;
    /* 0x2F0 */ u8 unk_2F0[4];
    /* 0x2F4 */ s32 unk_2F4;
    /* 0x2F8 */ u8 unk_2F8[0x18];
    /* 0x310 */ vu0_v4 position;
    /* 0x320 */ u8 unk_320[0x18];
    /* 0x338 */ s32 unk_338;
    /* 0x33C */ u8 unk_33C[0x14];
    /* 0x350 */ s32 unk_350;
};

/* Used by walker_thrower_post_update. */
struct WalkerThrowerL24Vars {
    /* 0x00 */ u8 unk_00[0xf0];
    /* 0xF0 */ s32 unk_F0;
    /* 0xF4 */ struct Moby *crate;
};

#endif
