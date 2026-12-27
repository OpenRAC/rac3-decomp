#ifndef STRUCTS_AQUATOS_SEWERS_RECORDS_H
#define STRUCTS_AQUATOS_SEWERS_RECORDS_H

/* Records that the aquatos sewers code reads and writes and that no other header has.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"

struct Moby;

/* Used by ambush_enemy_update_us. */
struct AmbushEnemyRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 unk_10[0x10];
    /* 0x20 */ u8 state;
    /* 0x21 */ u8 unk_21[3];
    /* 0x24 */ void *unk_24;
    /* 0x28 */ u8 unk_28[0x6c];
    /* 0x94 */ u8 unk_94;
    /* 0x95 */ u8 state2;
    /* 0x96 */ u16 unk_96;
};

/* Used by amoeboid_large_update. */
struct AmoeboidLargeSelf {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 goal;
    /* 0x20 */ u8 state;
    /* 0x21 */ u8 unk_21[0x3];
    /* 0x24 */ void *class_data;
    /* 0x28 */ u8 unk_28[0x4];
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ u8 unk_30[0x4];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0xc];
    /* 0x42 */ u8 unk_42;
    /* 0x43 */ u8 unk_43;
    /* 0x44 */ u8 unk_44[0x1c];
    /* 0x60 */ u8 unk_60;
    /* 0x61 */ u8 unk_61[0x7];
    /* 0x68 */ void *pvars;
    /* 0x6C */ u8 unk_6C[0x28];
    /* 0x94 */ u8 state2;
    /* 0x95 */ u8 unk_95;
    /* 0x96 */ u16 unk_96;
    /* 0x98 */ s32 collision;
    /* 0x9C */ u8 unk_9C[0x20];
    /* 0xBC */ u8 unk_BC;
    /* 0xBD */ u8 unk_BD[0x3];
    /* 0xC0 */ vu0_v4 unk_C0;
    /* 0xD0 */ u8 unk_D0[0x10];
    /* 0xE0 */ vu0_v4 unk_E0;
    /* 0xF0 */ u8 unk_F0[0x8];
    /* 0xF8 */ f32 angle;
};

/* Used by amoeboid_large_take_hit. */
struct AmoeboidLargeTakeHitVars {
    /* 0x000 */ u8 unk_00[0x3e];
    /* 0x03E */ u8 unk_3E;
    /* 0x03F */ u8 unk_3F[0x1f];
    /* 0x05E */ u8 unk_5E;
    /* 0x05F */ u8 unk_5F;
    /* 0x060 */ u8 unk_60[0x260];
    /* 0x2C0 */ s32 zone;
    /* 0x2C4 */ f32 scale;
    /* 0x2C8 */ s32 zone2;
    /* 0x2CC */ f32 scale2;
    /* 0x2D0 */ u8 unk_2D0[0x8];
    /* 0x2D8 */ f32 unk_2D8;
};

/* Used by amoeboid_large_init. */
struct AmoeboidLargeVars2 {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ s16 unk_34;
    /* 0x036 */ u8 unk_36[0x3];
    /* 0x039 */ u8 unk_39;
    /* 0x03A */ u8 unk_3A[0x4];
    /* 0x03E */ u8 unk_3E;
    /* 0x03F */ u8 unk_3F;
    /* 0x040 */ f32 unk_40;
    /* 0x044 */ u8 unk_44[0x14];
    /* 0x058 */ u8 unk_58;
    /* 0x059 */ u8 unk_59;
    /* 0x05A */ u8 unk_5A;
    /* 0x05B */ u8 unk_5B[0x15];
    /* 0x070 */ f32 unk_70;
    /* 0x074 */ f32 unk_74;
    /* 0x078 */ f32 unk_78;
    /* 0x07C */ f32 unk_7C;
    /* 0x080 */ f32 unk_80;
    /* 0x084 */ u8 unk_84[0x18];
    /* 0x09C */ f32 unk_9C;
    /* 0x0A0 */ f32 unk_A0;
    /* 0x0A4 */ u8 unk_A4[0x4];
    /* 0x0A8 */ s32 unk_A8;
    /* 0x0AC */ u8 unk_AC[0xc4];
    /* 0x170 */ u8 unk_170;
    /* 0x171 */ u8 unk_171[0x1f];
    /* 0x190 */ f32 unk_190;
    /* 0x194 */ f32 unk_194;
    /* 0x198 */ u8 unk_198[0x4];
    /* 0x19C */ f32 unk_19C;
    /* 0x1A0 */ u8 unk_1A0[0x8];
    /* 0x1A8 */ u8 unk_1A8;
    /* 0x1A9 */ u8 unk_1A9[0x2e];
    /* 0x1D7 */ u8 unk_1D7;
    /* 0x1D8 */ u8 unk_1D8;
    /* 0x1D9 */ u8 unk_1D9;
    /* 0x1DA */ u8 unk_1DA;
    /* 0x1DB */ u8 unk_1DB;
    /* 0x1DC */ u8 unk_1DC[0xf4];
    /* 0x2D0 */ vu0_v4 position;
    /* 0x2E0 */ u8 unk_2E0[0x10];
    /* 0x2F0 */ s32 unk_2F0;
    /* 0x2F4 */ u8 unk_2F4[0x4];
    /* 0x2F8 */ s32 unk_2F8;
};

/* Used by amoeboid_medium_take_hit. */
struct AmoeboidMediumTakeHitAttack {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ void *moby;
    /* 0x24 */ u8 unk_24[0x8];
    /* 0x2C */ f32 unk_2C;
};

/* Used by amoeboid_medium_take_hit. */
struct AmoeboidMediumTakeHitVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ u8 unk_34[0x2];
    /* 0x036 */ s16 unk_36;
    /* 0x038 */ u8 unk_38[0x6];
    /* 0x03E */ u8 unk_3E;
    /* 0x03F */ u8 unk_3F[0x8];
    /* 0x047 */ u8 unk_47;
    /* 0x048 */ u8 unk_48[0x16];
    /* 0x05E */ u8 unk_5E;
    /* 0x05F */ u8 unk_5F;
    /* 0x060 */ u8 unk_60[0x130];
    /* 0x190 */ s32 zone;
    /* 0x194 */ f32 scale;
    /* 0x198 */ s32 zone2;
    /* 0x19C */ f32 scale2;
    /* 0x1A0 */ u8 unk_1A0[0x8];
    /* 0x1A8 */ f32 unk_1A8;
};

/* Used by amoeboid_medium_init. */
struct AmoeboidMediumVars2 {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ s16 unk_34;
    /* 0x036 */ u8 unk_36[0x3];
    /* 0x039 */ u8 unk_39;
    /* 0x03A */ u8 unk_3A[0x4];
    /* 0x03E */ u8 unk_3E;
    /* 0x03F */ u8 unk_3F;
    /* 0x040 */ f32 unk_40;
    /* 0x044 */ u8 unk_44[0x14];
    /* 0x058 */ u8 unk_58;
    /* 0x059 */ u8 unk_59;
    /* 0x05A */ u8 unk_5A;
    /* 0x05B */ u8 unk_5B[0x9];
    /* 0x064 */ u8 unk_64;
    /* 0x065 */ u8 unk_65[0xb];
    /* 0x070 */ f32 unk_70;
    /* 0x074 */ f32 unk_74;
    /* 0x078 */ f32 unk_78;
    /* 0x07C */ f32 unk_7C;
    /* 0x080 */ f32 unk_80;
    /* 0x084 */ u8 unk_84[0x18];
    /* 0x09C */ f32 unk_9C;
    /* 0x0A0 */ f32 unk_A0;
    /* 0x0A4 */ u8 unk_A4[0x4];
    /* 0x0A8 */ s32 unk_A8;
    /* 0x0AC */ u8 unk_AC[0xf4];
    /* 0x1A0 */ vu0_v4 position;
    /* 0x1B0 */ u8 unk_1B0[0x10];
    /* 0x1C0 */ s32 unk_1C0;
    /* 0x1C4 */ u8 unk_1C4[0x4];
    /* 0x1C8 */ s32 unk_1C8;
};

/* Used by amoeboid_small_take_hit. */
struct AmoeboidSmallTakeHitVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ u8 unk_34[0x2];
    /* 0x036 */ s16 unk_36;
    /* 0x038 */ u8 unk_38[0x6];
    /* 0x03E */ u8 unk_3E;
    /* 0x03F */ u8 unk_3F[0x8];
    /* 0x047 */ u8 unk_47;
    /* 0x048 */ u8 unk_48[0x16];
    /* 0x05E */ u8 unk_5E;
    /* 0x05F */ u8 unk_5F;
    /* 0x060 */ u8 unk_60[0x120];
    /* 0x180 */ s32 zone;
    /* 0x184 */ f32 scale;
    /* 0x188 */ s32 zone2;
    /* 0x18C */ f32 scale2;
    /* 0x190 */ u8 unk_190[0x8];
    /* 0x198 */ f32 unk_198;
};

/* Used by amoeboid_small_init. */
struct AmoeboidSmallVars2 {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ s16 unk_34;
    /* 0x036 */ u8 unk_36[0x3];
    /* 0x039 */ u8 unk_39;
    /* 0x03A */ u8 unk_3A[0x4];
    /* 0x03E */ u8 unk_3E;
    /* 0x03F */ u8 unk_3F;
    /* 0x040 */ f32 unk_40;
    /* 0x044 */ u8 unk_44[0x14];
    /* 0x058 */ u8 unk_58;
    /* 0x059 */ u8 unk_59;
    /* 0x05A */ u8 unk_5A;
    /* 0x05B */ u8 unk_5B[0x9];
    /* 0x064 */ u8 unk_64;
    /* 0x065 */ u8 unk_65[0xb];
    /* 0x070 */ f32 unk_70;
    /* 0x074 */ f32 unk_74;
    /* 0x078 */ f32 unk_78;
    /* 0x07C */ f32 unk_7C;
    /* 0x080 */ f32 unk_80;
    /* 0x084 */ u8 unk_84[0x18];
    /* 0x09C */ f32 unk_9C;
    /* 0x0A0 */ f32 unk_A0;
    /* 0x0A4 */ u8 unk_A4[0x4];
    /* 0x0A8 */ s32 unk_A8;
    /* 0x0AC */ u8 unk_AC[0xe4];
    /* 0x190 */ vu0_v4 position;
    /* 0x1A0 */ u8 unk_1A0[0x10];
    /* 0x1B0 */ s32 unk_1B0;
    /* 0x1B4 */ u8 unk_1B4[0x4];
    /* 0x1B8 */ s32 unk_1B8;
};

/* Used by crystal_buyer_update. */
struct CrystalBuyerHeroBase {
    /* 0x00 */ u8 unk_00[0xe0];
    /* 0xE0 */ f32 unk_E0;
    /* 0xE4 */ f32 unk_E4;
};

/* Used by spawn_0039EDB8. */
struct Spawn0039EDB8PiecePvars {
    /* 0x000 */ void *unk_00;
    /* 0x004 */ u8 unk_04[0x8];
    /* 0x00C */ void *unk_0C;
    /* 0x010 */ u8 unk_10[0xc];
    /* 0x01C */ void *unk_1C;
    /* 0x020 */ u8 unk_20[0x10];
    /* 0x030 */ u8 unk_30[0x6];
    /* 0x036 */ s16 unk_36;
    /* 0x038 */ u8 unk_38[0x38];
    /* 0x070 */ u8 unk_70[0xF0];
    /* 0x160 */ u8 unk_160[0x20];
    /* 0x180 */ s32 unk_180;
    /* 0x184 */ f32 unk_184;
    /* 0x188 */ s32 unk_188;
    /* 0x18C */ f32 unk_18C;
    /* 0x190 */ u8 unk_190[0x2c];
    /* 0x1BC */ s32 unk_1BC;
};

/* Used by spawn_0039EDB8. */
struct Spawn0039EDB8Vars {
    /* 0x000 */ u8 unk_00[0x190];
    /* 0x190 */ s32 unk_190;
    /* 0x194 */ f32 unk_194;
    /* 0x198 */ s32 unk_198;
    /* 0x19C */ f32 unk_19C;
};

/* Used by spawn_003A0B60. */
struct Spawn003A0B60PiecePvars {
    /* 0x000 */ void *unk_00;
    /* 0x004 */ u8 unk_04[0x8];
    /* 0x00C */ void *unk_0C;
    /* 0x010 */ u8 unk_10[0xc];
    /* 0x01C */ void *unk_1C;
    /* 0x020 */ u8 unk_20[0x10];
    /* 0x030 */ u8 unk_30[0x6];
    /* 0x036 */ s16 unk_36;
    /* 0x038 */ u8 unk_38[0x38];
    /* 0x070 */ u8 unk_70[0xF0];
    /* 0x160 */ u8 unk_160[0x30];
    /* 0x190 */ s32 unk_190;
    /* 0x194 */ f32 unk_194;
    /* 0x198 */ s32 unk_198;
    /* 0x19C */ f32 unk_19C;
    /* 0x1A0 */ u8 unk_1A0[0x2c];
    /* 0x1CC */ s32 unk_1CC;
};

/* Used by spawn_003A0B60. */
struct Spawn003A0B60Vars {
    /* 0x000 */ u8 unk_00[0x2c0];
    /* 0x2C0 */ s32 unk_2C0;
    /* 0x2C4 */ f32 unk_2C4;
    /* 0x2C8 */ s32 unk_2C8;
    /* 0x2CC */ f32 unk_2CC;
};

/* Used by water_current_update. */
struct WaterCurrentRecord {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ u8 unk_30;
    /* 0x31 */ u8 unk_31[0x37];
    /* 0x68 */ void *unk_68;
};

#endif
