#ifndef PVARS_AQUATOS_SEWERS_H
#define PVARS_AQUATOS_SEWERS_H

/* Pvars, the own data behind Moby.pvars, of the moby classes in the aquatos sewers code.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"
#include "structs/enemy.h"

struct Moby;

/* Used by ambush_enemy_check_hit, ambush_enemy_init and 4 more. */
struct AmbushEnemyVars {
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
    /* 0x0A4 */ f32 unk_A4;
    /* 0x0A8 */ s32 unk_A8;
    /* 0x0AC */ u8 unk_AC[0xb4];
    /* 0x160 */ struct HitReaction reaction;
    /* 0x220 */ vu0_v4 target;
    /* 0x230 */ u8 unk_230[4];
    /* 0x234 */ s16 unk_234;
    /* 0x236 */ u8 unk_236[0x2a];
    /* 0x260 */ u8 layer[0x80];
    /* 0x2E0 */ vu0_v4 position;
    /* 0x2F0 */ s32 unk_2F0;
    /* 0x2F4 */ s32 shape_group_2F4;
    /* 0x2F8 */ s32 shape_group_2F8;
    /* 0x2FC */ s32 signal_index_2FC;
    /* 0x300 */ s32 unk_300;
    /* 0x304 */ s32 watched_index_304;
    /* 0x308 */ s32 unk_308;
    /* 0x30C */ s32 shape_group_30C;
    /* 0x310 */ s32 shape_group_310;
    /* 0x314 */ s32 signal_index_314;
    /* 0x318 */ s32 unk_318;
    /* 0x31C */ s32 watched_index_31C;
    /* 0x320 */ u8 unk_320[4];
    /* 0x324 */ s32 zone;
    /* 0x328 */ f32 scale;
    /* 0x32C */ s32 timer;
    /* 0x330 */ s32 unk_330;
    /* 0x334 */ u8 unk_334[4];
    /* 0x338 */ s32 unk_338;
    /* 0x33C */ u8 unk_33C[4];
    /* 0x340 */ s32 unk_340;
    /* 0x344 */ s32 unk_344;
    /* 0x348 */ s32 counter;
    /* 0x34C */ f32 position_z;
};

/* Used by amoeboid_large_init, amoeboid_large_split and 3 more. */
struct AmoeboidLargeVars {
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
    /* 0x0A4 */ f32 saved_a4;
    /* 0x0A8 */ s32 unk_A8;
    /* 0x0AC */ u8 unk_AC[0x80];
    /* 0x12C */ s32 unk_12C;
    /* 0x130 */ u8 unk_130[0x30];
    /* 0x160 */ struct HitReaction reaction;
    /* 0x220 */ vu0_v4 goal;
    /* 0x230 */ s32 unk_230;
    /* 0x234 */ s16 unk_234;
    /* 0x236 */ u8 unk_236[0x8a];
    /* 0x2C0 */ s32 zone_2C0;
    /* 0x2C4 */ f32 scale_2C4;
    /* 0x2C8 */ s32 zone_2C8;
    /* 0x2CC */ f32 scale_2CC;
    /* 0x2D0 */ vu0_v4 position;
    /* 0x2E0 */ vu0_v4 unk_2E0;
    /* 0x2F0 */ s32 linked_index;
    /* 0x2F4 */ u8 unk_2F4[4];
    /* 0x2F8 */ s32 unk_2F8;
    /* 0x2FC */ s32 unk_2FC;
    /* 0x300 */ s32 unk_300;
    /* 0x304 */ u8 unk_304[4];
    /* 0x308 */ f32 unk_308;
    /* 0x30C */ f32 pulse_phase;
};

/* Used by amoeboid_medium_init, amoeboid_medium_split and 3 more. */
struct AmoeboidMediumVars {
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
    /* 0x0A4 */ f32 saved_a4;
    /* 0x0A8 */ s32 unk_A8;
    /* 0x0AC */ u8 unk_AC[0x80];
    /* 0x12C */ s32 unk_12C;
    /* 0x130 */ u8 unk_130[0x30];
    /* 0x160 */ vu0_v4 goal;
    /* 0x170 */ s32 unk_170;
    /* 0x174 */ s16 unk_174;
    /* 0x176 */ u8 unk_176[0xa];
    /* 0x180 */ struct ColourPulse pulse;
    /* 0x190 */ s32 zone_190;
    /* 0x194 */ f32 scale_194;
    /* 0x198 */ s32 zone_198;
    /* 0x19C */ f32 scale_19C;
    /* 0x1A0 */ vu0_v4 position;
    /* 0x1B0 */ vu0_v4 unk_1B0;
    /* 0x1C0 */ s32 linked_index;
    /* 0x1C4 */ u8 unk_1C4[4];
    /* 0x1C8 */ s32 unk_1C8;
    /* 0x1CC */ s32 unk_1CC;
    /* 0x1D0 */ s32 unk_1D0;
    /* 0x1D4 */ u8 unk_1D4[4];
    /* 0x1D8 */ f32 unk_1D8;
    /* 0x1DC */ f32 pulse_phase;
};

/* Used by amoeboid_small_init, amoeboid_small_take_hit and 2 more. */
struct AmoeboidSmallVars {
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
    /* 0x0A4 */ f32 saved_a4;
    /* 0x0A8 */ s32 unk_A8;
    /* 0x0AC */ u8 unk_AC[0x80];
    /* 0x12C */ s32 unk_12C;
    /* 0x130 */ u8 unk_130[0x30];
    /* 0x160 */ vu0_v4 goal;
    /* 0x170 */ s32 unk_170;
    /* 0x174 */ s16 unk_174;
    /* 0x176 */ u8 unk_176[0xa];
    /* 0x180 */ s32 zone_180;
    /* 0x184 */ f32 scale_184;
    /* 0x188 */ s32 zone_188;
    /* 0x18C */ f32 scale_18C;
    /* 0x190 */ vu0_v4 position;
    /* 0x1A0 */ vu0_v4 unk_1A0;
    /* 0x1B0 */ s32 linked_index;
    /* 0x1B4 */ u8 unk_1B4[4];
    /* 0x1B8 */ s32 unk_1B8;
    /* 0x1BC */ s32 unk_1BC;
    /* 0x1C0 */ s32 unk_1C0;
    /* 0x1C4 */ u8 unk_1C4[4];
    /* 0x1C8 */ f32 unk_1C8;
    /* 0x1CC */ f32 pulse_phase;
};

/* Used by collectible_counter_update. */
struct CollectibleCounterVars {
    /* 0x00 */ s32 held;
    /* 0x04 */ s32 unk_04;
};

/* Used by crystal_buyer_update. */
struct CrystalBuyerVars {
    /* 0x000 */ struct SpringJointLayer layer_0;
    /* 0x080 */ struct SpringJointLayer layer_80;
    /* 0x100 */ vu0_v4 look_point;
    /* 0x110 */ u8 unk_110[4];
    /* 0x114 */ s32 timer_114;
    /* 0x118 */ s32 timer_118;
    /* 0x11C */ s32 timer_11C;
    /* 0x120 */ u8 unk_120[8];
    /* 0x128 */ s32 cuboid_index;
    /* 0x12C */ s32 cuboid_index2;
    /* 0x130 */ s32 unk_130;
};

/* Used by spawn. */
struct SpawnVars {
    /* 0x000 */ void *unk_00;
    /* 0x004 */ u8 unk_04[8];
    /* 0x00C */ void *unk_0C;
    /* 0x010 */ u8 unk_10[0xc];
    /* 0x01C */ void *unk_1C;
    /* 0x020 */ u8 unk_20[0x16];
    /* 0x036 */ s16 unk_36;
    /* 0x038 */ u8 unk_38[0x148];
    /* 0x180 */ s32 unk_180;
    /* 0x184 */ f32 unk_184;
    /* 0x188 */ s32 unk_188;
    /* 0x18C */ f32 unk_18C;
    /* 0x190 */ s32 unk_190;
    /* 0x194 */ f32 unk_194;
    /* 0x198 */ s32 unk_198;
    /* 0x19C */ f32 unk_19C;
    /* 0x1A0 */ u8 unk_1A0[0x1c];
    /* 0x1BC */ s32 unk_1BC;
    /* 0x1C0 */ u8 unk_1C0[0xc];
    /* 0x1CC */ s32 unk_1CC;
};

/* Used by two_hit_breakable_update_aquatos_sewers. */
struct TwoHitBreakableUpdateAquatosSewersVars {
    /* 0x00 */ s32 timer;
};

/* Used by water_current_update. */
struct WaterCurrentVars {
    /* 0x00 */ vu0_v4 vel;
    /* 0x10 */ u8 unk_10[0x10];
    /* 0x20 */ s32 path;
    /* 0x24 */ f32 max_speed;
    /* 0x28 */ f32 range;
    /* 0x2C */ s16 pull_to_path;
    /* 0x2E */ s16 lengths_ready;
};

#endif
