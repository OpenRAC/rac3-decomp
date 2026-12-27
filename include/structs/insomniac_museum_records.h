#ifndef STRUCTS_INSOMNIAC_MUSEUM_RECORDS_H
#define STRUCTS_INSOMNIAC_MUSEUM_RECORDS_H

/* Records that the insomniac museum code reads and writes and that no other header has.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"

struct Moby;

/* Used by chain_link_place. */
struct ChainLinkPlaceValues {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ vu0_v4 unk_40;
};

/* Used by hit_reaction_start. */
struct HitReactionKnockback {
    /* 0x00 */ u8 unk_00[7];
    /* 0x07 */ u8 unk_07;
    /* 0x08 */ u8 unk_08[9];
    /* 0x11 */ u8 unk_11;
    /* 0x12 */ u8 unk_12;
    /* 0x13 */ u8 unk_13[1];
    /* 0x14 */ u8 unk_14;
    /* 0x15 */ u8 unk_15[1];
    /* 0x16 */ u8 unk_16;
    /* 0x17 */ u8 unk_17;
    /* 0x18 */ u8 unk_18[4];
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ u16 unk_38;
    /* 0x3A */ u8 unk_3A[0x12];
    /* 0x4C */ f32 unk_4C;
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ u8 unk_58[8];
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ f32 angle;
    /* 0x68 */ u8 unk_68[4];
    /* 0x6C */ u8 unk_6C;
    /* 0x6D */ u8 unk_6D;
    /* 0x6E */ u8 unk_6E;
    /* 0x6F */ u8 unk_6F;
    /* 0x70 */ u8 unk_70[2];
    /* 0x72 */ u8 unk_72;
    /* 0x73 */ u8 unk_73;
    /* 0x74 */ u8 unk_74[2];
    /* 0x76 */ u8 unk_76;
    /* 0x77 */ u8 unk_77[1];
    /* 0x78 */ u8 unk_78;
    /* 0x79 */ u8 unk_79;
    /* 0x7A */ u8 unk_7A;
    /* 0x7B */ u8 unk_7B[5];
    /* 0x80 */ vu0_v4 unk_80;
    /* 0x90 */ f32 unk_90;
    /* 0x94 */ f32 unk_94;
};

/* Used by hit_reaction_start and side_fighter_take_hit. */
struct SideFighterTakeRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 state;
    /* 0x11 */ u8 unk_11[9];
    /* 0x1A */ u8 unk_1A;
    /* 0x1B */ u8 unk_1B[0x1d];
    /* 0x38 */ u16 unk_38;
    /* 0x3A */ u8 unk_3A[0xa];
    /* 0x44 */ s32 unk_44;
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

/* Used by hit_reaction_start and side_fighter_spawn_block_sparks. */
struct SideFighterSpawnRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 unk_10[0x24];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0xe];
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ u8 unk_48[4];
    /* 0x4C */ f32 unk_4C;
    /* 0x50 */ u8 unk_50[0x48];
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ u8 unk_9C[0x24];
    /* 0xC0 */ vu0_v4 unk_C0;
};

/* Used by homing_l24_missile_update and mover_step. */
struct HomingMissileHit {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ void *touched;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ vu0_v4 position;
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ vu0_v4 unk_40;
};

/* Used by hover_enemy_reset_attack_timers. */
struct HoverEnemyResetVars {
    /* 0x000 */ u8 unk_00[0x220];
    /* 0x220 */ s16 unk_220;
    /* 0x222 */ s16 unk_222;
    /* 0x224 */ s16 unk_224;
};

/* Used by mover_set_limits. */
struct MoverSetLimitsRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 top_speed;
    /* 0x14 */ f32 accel;
    /* 0x18 */ f32 decel;
    /* 0x1C */ u8 unk_1C[8];
    /* 0x24 */ f32 turn_top;
    /* 0x28 */ f32 turn_accel;
    /* 0x2C */ f32 turn_decel;
};

/* Used by mover_step. */
struct MoverStepRecord {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ f32 max_speed;
    /* 0x14 */ f32 accel2;
    /* 0x18 */ f32 decel;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 rate;
    /* 0x24 */ f32 mode;
    /* 0x28 */ f32 accel;
    /* 0x2C */ f32 top;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ f32 above;
    /* 0x44 */ f32 below;
    /* 0x48 */ f32 angle;
    /* 0x4C */ f32 unk_4C;
    /* 0x50 */ void *ignored;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ u8 mode2;
    /* 0x5D */ u8 unk_5D;
};

/* Used by mover_stop_and_fall. */
struct MoverStopAndRecord {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ u8 unk_10[0xc];
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ u8 unk_24[0x1c];
    /* 0x40 */ f32 above;
    /* 0x44 */ f32 below;
};

/* Used by museum_teleporter_update_us. */
struct MuseumTeleporterRecord {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ void *unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 unk_18[8];
    /* 0x20 */ vu0_v4 position;
    /* 0x30 */ vu0_v4 rotation;
};

/* Used by popup_menu_spawn. */
struct PopupMenuRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x10];
    /* 0x30 */ u8 unk_30;
    /* 0x31 */ u8 unk_31[0x87];
    /* 0xB8 */ void *owner;
};

/* Used by side_fighter_take_hit. */
struct SideFighterTakeDamage {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 length;
    /* 0x20 */ void *unk_20;
    /* 0x24 */ u8 unk_24[8];
    /* 0x2C */ f32 raw_amount;
    /* 0x30 */ s32 unk_30;
};

/* Used by side_fighter_take_hit. */
struct SideFighterTakeHealth {
    /* 0x00 */ f32 health;
    /* 0x04 */ u16 unk_04;
    /* 0x06 */ u8 unk_06[0x11];
    /* 0x17 */ u8 unk_17;
};

/* Used by trailed_projectile_trail_emit. */
struct TrailedProjectileTrailRecord {
    /* 0x00 */ u8 unk_00[2];
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04[0x28];
    /* 0x2C */ f32 unk_2C;
};

/* Used by walker_thrower_post_update_us. */
struct WalkerThrowerRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x11];
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ u8 unk_32[0x36];
    /* 0x68 */ void *unk_68;
    /* 0x6C */ u8 unk_6C[3];
    /* 0x6F */ u8 unk_6F;
    /* 0x70 */ u8 unk_70[0x26];
    /* 0x96 */ u16 unk_96;
};

/* Used by hit_reaction_start. */
struct HitReactionStartKnockback {
    /* 0x00 */ u8 unk_00[0x7];
    /* 0x07 */ u8 unk_07;
    /* 0x08 */ u8 unk_08[0x9];
    /* 0x11 */ u8 unk_11;
    /* 0x12 */ u8 unk_12;
    /* 0x13 */ u8 unk_13;
    /* 0x14 */ u8 unk_14;
    /* 0x15 */ u8 unk_15;
    /* 0x16 */ u8 unk_16;
    /* 0x17 */ u8 unk_17;
    /* 0x18 */ u8 unk_18[0x4];
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ u16 unk_38;
    /* 0x3A */ u8 unk_3A[0x12];
    /* 0x4C */ f32 unk_4C;
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ u8 unk_58[0x8];
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ f32 angle;
    /* 0x68 */ u8 unk_68[0x4];
    /* 0x6C */ u8 unk_6C;
    /* 0x6D */ u8 unk_6D;
    /* 0x6E */ u8 unk_6E;
    /* 0x6F */ u8 unk_6F;
    /* 0x70 */ u8 unk_70[0x2];
    /* 0x72 */ u8 unk_72;
    /* 0x73 */ u8 unk_73;
    /* 0x74 */ u8 unk_74[0x2];
    /* 0x76 */ u8 unk_76;
    /* 0x77 */ u8 unk_77;
    /* 0x78 */ u8 start_key;
    /* 0x79 */ u8 start_key2;
    /* 0x7A */ u8 start_key3;
    /* 0x7B */ u8 unk_7B[0x5];
    /* 0x80 */ f32 unk_80;
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ f32 unk_88;
    /* 0x8C */ u8 unk_8C[0x4];
    /* 0x90 */ f32 unk_90;
    /* 0x94 */ f32 unk_94;
};

/* Used by museum_teleporter_update. */
struct MuseumTeleporterVars2 {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ void *linked_moby;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 unk_18[0x8];
    /* 0x20 */ vu0_v4 position;
    /* 0x30 */ vu0_v4 rotation;
};

/* Used by vehicle_flamethrower_fire. */
struct VehicleFlamethrowerFireParticle {
    /* 0x00 */ u8 unk_00[0xa];
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ u8 unk_0C[0x31];
    /* 0x3D */ u8 unk_3D;
};

/* Used by vehicle_flamethrower_fire. */
struct VehicleFlamethrowerFireRecord {
    /* 0x00 */ u8 unk_00[0xa];
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ u8 unk_0C[0x31];
    /* 0x3D */ u8 unk_3D;
};

/* Used by vehicle_l24_damage_update. */
struct VehicleL24DamageHit {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ void *attacker;
    /* 0x24 */ u8 unk_24[0x8];
    /* 0x2C */ f32 unk_2C;
};

/* Used by walker_find_throwable. */
struct WalkerFindThrowableAreaEntry {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ s16 unk_30;
    /* 0x32 */ u8 unk_32[0xa];
    /* 0x3C */ s32 *unk_3C;
};

/* Used by walker_thrower_post_update. */
struct WalkerThrowerPostRecord {
    /* 0x00 */ u8 unk_00[0xf0];
    /* 0xF0 */ s32 unk_F0;
    /* 0xF4 */ void *unk_F4;
};

/* Used by bomb_game_player1_init. */
struct BombGamePlayer1Record {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 collision;
    /* 0x14 */ u8 unk_14[0x10];
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ u8 unk_28[0x1c];
    /* 0x44 */ u16 unk_44;
};

/* Used by bomb_game_player1_update. */
struct BombGamePlayer1Record2 {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 collision;
    /* 0x14 */ u8 unk_14[0x30];
    /* 0x44 */ u16 unk_44;
};

/* Used by bomb_game_player_pad_control. */
struct BombGamePlayerPadControlItems {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 unk_18[0x80];
    /* 0x98 */ s32 unk_98;
};

/* Used by bomb_game_player_pad_control. */
struct BombGamePlayerPadControlSlots {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 unk_18[0x80];
    /* 0x98 */ s32 unk_98;
};

/* Used by chain_arms_create. */
struct ChainArmsCreateLeftLinks {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ void *unk_24;
    /* 0x28 */ u8 unk_28[0x4];
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ u8 unk_30[0x4];
    /* 0x34 */ u16 unk_34;
};

/* Used by chain_arms_create. */
struct ChainArmsCreateRightLinks {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ void *unk_24;
    /* 0x28 */ u8 unk_28[0x4];
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ u8 unk_30[0x4];
    /* 0x34 */ u16 unk_34;
};

/* Used by hit_reaction_start and side_fighter_reset_position. */
struct HitReactionStartVars {
    /* 0x000 */ u8 unk_00[0x1c];
    /* 0x01C */ void *unk_1C;
    /* 0x020 */ u8 unk_20[0x880];
    /* 0x8A0 */ vu0_v4 unk_8A0;
};

/* Used by trailed_projectile_update. */
struct TrailedProjectileRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0xc];
    /* 0x2C */ f32 unk_2C;
};

#endif
