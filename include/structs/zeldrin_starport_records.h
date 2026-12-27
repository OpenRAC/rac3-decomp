#ifndef STRUCTS_ZELDRIN_STARPORT_RECORDS_H
#define STRUCTS_ZELDRIN_STARPORT_RECORDS_H

/* Records that the zeldrin starport code reads and writes and that no other header has.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"

struct Moby;

/* Used by armed_walker_update. */
struct ArmedWalkerRecord {
    /* 0x00 */ u8 unk_00[0x2c];
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ u8 unk_30[0x12];
    /* 0x42 */ u8 unk_42;
    /* 0x43 */ u8 unk_43[5];
    /* 0x48 */ f32 anim_speed;
    /* 0x4C */ u8 unk_4C[0x14];
    /* 0x60 */ u8 unk_60;
};

/* Used by moby_knockback_start and moby_process_hit. */
struct MobyKnockbackStartKnock {
    /* 0x00 */ u8 unk_00[7];
    /* 0x07 */ u8 unk_07;
    /* 0x08 */ u8 unk_08[8];
    /* 0x10 */ u8 state;
    /* 0x11 */ u8 sequence_11;
    /* 0x12 */ u8 sequence_12;
    /* 0x13 */ u8 unk_13[3];
    /* 0x16 */ u8 sequence_16;
    /* 0x17 */ u8 sequence_17;
    /* 0x18 */ u8 unk_18[2];
    /* 0x1A */ u8 unk_1A;
    /* 0x1B */ u8 unk_1B[1];
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ u8 unk_30[8];
    /* 0x38 */ u16 unk_38;
    /* 0x3A */ u8 unk_3A[0xa];
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ u8 substate;
    /* 0x49 */ u8 unk_49[3];
    /* 0x4C */ f32 unk_4C;
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 minus_one;
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ f32 minus_one2;
    /* 0x64 */ f32 angle;
    /* 0x68 */ u8 unk_68[4];
    /* 0x6C */ s8 unk_6C;
    /* 0x6D */ s8 unk_6D;
    /* 0x6E */ s8 unk_6E;
    /* 0x6F */ s8 unk_6F;
    /* 0x70 */ s16 unk_70;
    /* 0x72 */ s8 unk_72;
    /* 0x73 */ s8 unk_73;
    /* 0x74 */ u8 unk_74[1];
    /* 0x75 */ u8 unk_75;
    /* 0x76 */ u8 unk_76;
    /* 0x77 */ u8 unk_77;
    /* 0x78 */ u8 unk_78[8];
    /* 0x80 */ vu0_v4 unk_80;
    /* 0x90 */ f32 unk_90;
    /* 0x94 */ f32 unk_94;
    /* 0x98 */ u8 unk_98[0x10];
    /* 0xA8 */ f32 unk_A8;
    /* 0xAC */ f32 unk_AC;
};

/* Used by moby_process_hit. */
struct MobyProcessHitDamage {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 length;
    /* 0x20 */ void *unk_20;
    /* 0x24 */ u8 unk_24[8];
    /* 0x2C */ f32 raw_amount;
    /* 0x30 */ s32 unk_30;
};

/* Used by moby_process_hit. */
struct MobyProcessHitHealth {
    /* 0x00 */ f32 health;
    /* 0x04 */ u16 unk_04;
    /* 0x06 */ u8 unk_06[0x11];
    /* 0x17 */ u8 unk_17;
};

/* Used by moby_spawn_remains_random_turn. */
struct MobySpawnRemainsCopy {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0xc];
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ u8 unk_30;
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ s16 unk_32;
    /* 0x34 */ s16 unk_34;
    /* 0x36 */ u8 unk_36[2];
    /* 0x38 */ long light;
};

/* Used by starport_countdown_controller_update. */
struct StarportCountdownControllerRecord {
    /* 0x000 */ u8 unk_00[8];
    /* 0x008 */ s32 unk_08;
    /* 0x00C */ u8 unk_0C[0x64];
    /* 0x070 */ vu0_v4 unk_70;
    /* 0x080 */ vu0_v4 unk_80;
    /* 0x090 */ s32 unk_90;
    /* 0x094 */ u8 unk_94[0xb];
    /* 0x09F */ u8 unk_9F;
    /* 0x0A0 */ u8 unk_A0[0x23c];
    /* 0x2DC */ void *unk_2DC;
    /* 0x2E0 */ u8 unk_2E0[0x5c];
    /* 0x33C */ s32 unk_33C;
    /* 0x340 */ u8 unk_340[0x64];
    /* 0x3A4 */ s32 unk_3A4;
    /* 0x3A8 */ u8 unk_3A8[0x20];
    /* 0x3C8 */ s32 unk_3C8;
    /* 0x3CC */ u8 unk_3CC[0x20];
    /* 0x3EC */ void *unk_3EC;
    /* 0x3F0 */ u8 unk_3F0[0x568];
    /* 0x958 */ s32 unk_958;
};

/* Used by auto_aim_find_target. */
struct AutoAimFindTargetList {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ void *unk_24;
    /* 0x28 */ u8 unk_28[0x70];
    /* 0x98 */ s32 unk_98;
};

#endif
