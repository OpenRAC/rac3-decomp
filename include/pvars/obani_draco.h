#ifndef PVARS_OBANI_DRACO_H
#define PVARS_OBANI_DRACO_H

/* Pvars, the own data behind Moby.pvars, of the moby classes in the obani draco code.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"
#include "structs/enemy.h"

struct Moby;

/* Used by boss_fight_boss_move_next_spot, boss_fight_boss_place_opposite_hero and 13 more. */
struct BossFightVars {
    /* 0x00 */ u8 wanted_0;
    /* 0x01 */ u8 wanted_1;
    /* 0x02 */ u8 percent_2;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04[4];
    /* 0x08 */ u8 wanted_8;
    /* 0x09 */ u8 wanted_9;
    /* 0x0A */ u8 percent_A;
    /* 0x0B */ u8 unk_0B[5];
    /* 0x10 */ u8 wanted_10;
    /* 0x11 */ u8 wanted_11;
    /* 0x12 */ u8 counts;
    /* 0x13 */ u8 unk_13[5];
    /* 0x18 */ u8 counter;
    /* 0x19 */ u8 counter2;
    /* 0x1A */ s16 timer_1A;
    /* 0x1C */ u8 unk_1C[4];
    /* 0x20 */ s32 cuboid_index;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 idx;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 list;
    /* 0x34 */ u8 unk_34[8];
    /* 0x3C */ s32 level_moby_group_index;
    /* 0x40 */ u8 unk_40[0x18];
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ u8 positions[0x18];
    /* 0x78 */ s16 timer_78;
    /* 0x7A */ u8 unk_7A;
    /* 0x7B */ u8 unk_7B;
    /* 0x7C */ u8 unk_7C;
    /* 0x7D */ u8 unk_7D;
    /* 0x7E */ u8 unk_7E;
    /* 0x7F */ u8 unk_7F;
    /* 0x80 */ u8 unk_80[0x4c];
    /* 0xCC */ s32 unk_CC;
    /* 0xD0 */ s32 cuboid_index2;
    /* 0xD4 */ s32 track_D4;
    /* 0xD8 */ s32 track_D8;
};

/* Used by boss_fight_group_follow_health. */
struct BossFightGroupFollowHealthVars {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ u8 unk_28[0xc];
    /* 0x34 */ s32 level_moby_group_index;
};

/* Used by boss_fight_line_finished, boss_fight_line_start and boss_fight_line_stop. */
struct BossFightLineVars {
    /* 0x00 */ u8 unk_00[0x1c];
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ u8 unk_20[0xac];
    /* 0xCC */ s32 unk_CC;
};

/* Used by boss_fight_tally_fighters. */
struct BossFightTallyFightersVars {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ s16 unk_34;
};

/* Used by func_L21_003AA258. */
struct ClassL21_003aa258Vars {
    /* 0x00 */ u8 unk_00[0xec];
    /* 0xEC */ f32 unk_EC;
    /* 0xF0 */ f32 unk_F0;
};

/* Used by func_L21_003BE250. */
struct ClassL21_003be250Vars {
    /* 0x00 */ u8 unk_00[0x6c];
    /* 0x6C */ u32 unk_6C;
};

/* Used by obani_boss_appear. */
struct ObaniBossAppearVars {
    /* 0x000 */ u8 unk_00[0x301];
    /* 0x301 */ s8 order;
};

/* Used by obani_boss_get_order. */
struct ObaniBossGetOrderVars {
    /* 0x000 */ u8 unk_00[0x301];
    /* 0x301 */ s8 unk_301;
};

/* Used by obani_boss_get_spot. */
struct ObaniBossGetSpotVars {
    /* 0x000 */ u8 unk_00[0x302];
    /* 0x302 */ s8 unk_302;
};

/* Used by obani_boss_get_status. */
struct ObaniBossGetStatusVars {
    /* 0x000 */ u8 unk_00[0x300];
    /* 0x300 */ s8 unk_300;
};

/* Used by obani_boss_init. */
struct ObaniBossVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ u8 unk_70[0x70];
    /* 0x0E0 */ u8 unk_E0;
    /* 0x0E1 */ u8 unk_E1;
    /* 0x0E2 */ u8 unk_E2;
    /* 0x0E3 */ u8 unk_E3[3];
    /* 0x0E6 */ u8 unk_E6;
    /* 0x0E7 */ u8 unk_E7[5];
    /* 0x0EC */ f32 unk_EC;
    /* 0x0F0 */ f32 unk_F0;
    /* 0x0F4 */ f32 unk_F4;
    /* 0x0F8 */ f32 unk_F8;
    /* 0x0FC */ f32 unk_FC;
    /* 0x100 */ f32 unk_100;
    /* 0x104 */ f32 unk_104;
    /* 0x108 */ s16 unk_108;
    /* 0x10A */ u8 unk_10A[2];
    /* 0x10C */ f32 unk_10C;
    /* 0x110 */ f32 unk_110;
    /* 0x114 */ u8 unk_114[4];
    /* 0x118 */ u8 unk_118;
    /* 0x119 */ u8 unk_119[0xf];
    /* 0x128 */ f32 unk_128;
    /* 0x12C */ f32 unk_12C;
    /* 0x130 */ u8 unk_130[0x12];
    /* 0x142 */ u8 unk_142;
    /* 0x143 */ u8 unk_143;
    /* 0x144 */ u8 unk_144[3];
    /* 0x147 */ u8 unk_147;
    /* 0x148 */ u8 unk_148;
    /* 0x149 */ u8 unk_149;
    /* 0x14A */ u8 unk_14A;
    /* 0x14B */ u8 unk_14B;
    /* 0x14C */ u8 unk_14C[0x30];
    /* 0x17C */ f32 unk_17C;
    /* 0x180 */ f32 unk_180;
    /* 0x184 */ u8 unk_184[0xc];
    /* 0x190 */ f32 unk_190;
    /* 0x194 */ f32 unk_194;
    /* 0x198 */ f32 unk_198;
    /* 0x19C */ f32 unk_19C;
    /* 0x1A0 */ f32 unk_1A0;
    /* 0x1A4 */ u8 unk_1A4[0x18];
    /* 0x1BC */ f32 unk_1BC;
    /* 0x1C0 */ f32 unk_1C0;
    /* 0x1C4 */ f32 unk_1C4;
    /* 0x1C8 */ u8 unk_1C8[0x138];
    /* 0x300 */ u8 unk_300;
};

/* Used by obani_boss_is_defeated. */
struct ObaniBossIsDefeatedVars {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ f32 unk_30;
};

/* Used by obani_boss_set_health_floor. */
struct ObaniBossSetHealthFloorVars {
    /* 0x000 */ u8 unk_00[0x304];
    /* 0x304 */ s16 unk_304;
};

/* Used by obani_boss_set_order. */
struct ObaniBossSetOrderVars {
    /* 0x000 */ u8 unk_00[0x301];
    /* 0x301 */ s8 order;
};

/* Used by obani_boss_set_spot. */
struct ObaniBossSetSpotVars {
    /* 0x000 */ u8 unk_00[0x302];
    /* 0x302 */ s8 unk_302;
};

/* Used by obani_boss_set_status. */
struct ObaniBossSetStatusVars {
    /* 0x000 */ u8 unk_00[0x300];
    /* 0x300 */ s8 unk_300;
};

/* Used by obani_boss_start_attack. */
struct ObaniBossStartAttackVars {
    /* 0x000 */ u8 unk_00[0x303];
    /* 0x303 */ s8 mode;
};

/* Used by obani_boss_upkeep. */
struct ObaniBossUpkeepVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 health;
    /* 0x034 */ s16 unk_34;
    /* 0x036 */ u8 unk_36[0xab];
    /* 0x0E1 */ u8 unk_E1;
    /* 0x0E2 */ u8 unk_E2;
    /* 0x0E3 */ u8 unk_E3[0x221];
    /* 0x304 */ s16 unk_304;
    /* 0x306 */ u8 unk_306[8];
    /* 0x30E */ s16 timer;
};

/* Used by obani_boss_vanish. */
struct ObaniBossVanishVars {
    /* 0x000 */ u8 unk_00[0x301];
    /* 0x301 */ s8 order;
};

/* Used by obani_breakable_emit_sparks and obani_sparking_breakable_update. */
struct ObaniBreakableEmitSparksVars {
    /* 0x00 */ s32 timer;
    /* 0x04 */ s32 timer2;
};

/* Used by obani_bullet_spawn and obani_bullet_update. */
struct ObaniBulletVars {
    /* 0x00 */ vu0_v4 pos;
    /* 0x10 */ vu0_v4 dir;
    /* 0x20 */ s32 target;
    /* 0x24 */ f32 damage;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ s32 age;
};

/* Used by obani_float_lamp_aim, obani_float_lamp_blink and 2 more. */
struct ObaniFloatLampVars {
    /* 0x00 */ struct JointLayer layer;
    /* 0x40 */ vu0_v4 from;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ f32 fraction;
    /* 0x58 */ s32 unk_58;
};

/* Used by obani_help_zone_trigger_update. */
struct ObaniHelpZoneTriggerVars {
    /* 0x00 */ s32 cuboid_index;
    /* 0x04 */ s32 cuboid_index2;
    /* 0x08 */ s32 zone;
};

/* Used by obani_homing_shot_draw. */
struct ObaniHomingShotL21Vars {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ f32 angle;
    /* 0x28 */ u8 unk_28[0xc];
    /* 0x34 */ s32 trail_count;
    /* 0x38 */ u8 unk_38[8];
    /* 0x40 */ u8 unk_40[0x40];
    /* 0x80 */ f32 trail_angle;
};

/* Used by obani_homing_shot_spawn and obani_homing_shot_update. */
struct ObaniHomingShotVars {
    /* 0x00 */ vu0_v4 pos;
    /* 0x10 */ vu0_v4 velocity;
    /* 0x20 */ s32 target;
    /* 0x24 */ f32 spin_angle;
    /* 0x28 */ f32 damage;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ s32 timer;
};

/* Used by obani_shockwave_damage, obani_shockwave_draw and 2 more. */
struct ObaniShockwaveVars {
    /* 0x00 */ u8 unk_00[0x70];
    /* 0x70 */ f32 growth;
    /* 0x74 */ void *owner;
    /* 0x78 */ s16 fade_timer;
    /* 0x7A */ s16 age;
    /* 0x7C */ f32 damage;
};

/* Used by obani_teleporter_get_spot and obani_teleporter_set_spot. */
struct ObaniTeleporterL21Vars {
    /* 0x000 */ u8 unk_00[0x302];
    /* 0x302 */ s8 unk_302;
};

/* Used by obani_teleporter_get_status, obani_teleporter_get_wanted_status and 7 more. */
struct ObaniTeleporterVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ u8 unk_70[0x40];
    /* 0x0B0 */ u8 goal[0x20];
    /* 0x0D0 */ u8 hit_block[0x10];
    /* 0x0E0 */ u8 unk_E0;
    /* 0x0E1 */ u8 unk_E1;
    /* 0x0E2 */ u8 unk_E2;
    /* 0x0E3 */ u8 unk_E3[3];
    /* 0x0E6 */ u8 unk_E6;
    /* 0x0E7 */ u8 unk_E7[5];
    /* 0x0EC */ f32 unk_EC;
    /* 0x0F0 */ f32 unk_F0;
    /* 0x0F4 */ f32 unk_F4;
    /* 0x0F8 */ f32 unk_F8;
    /* 0x0FC */ f32 unk_FC;
    /* 0x100 */ f32 unk_100;
    /* 0x104 */ f32 unk_104;
    /* 0x108 */ s16 unk_108;
    /* 0x10A */ u8 unk_10A[2];
    /* 0x10C */ f32 unk_10C;
    /* 0x110 */ f32 unk_110;
    /* 0x114 */ u8 unk_114[4];
    /* 0x118 */ u8 unk_118;
    /* 0x119 */ u8 unk_119[0xf];
    /* 0x128 */ f32 unk_128;
    /* 0x12C */ f32 unk_12C;
    /* 0x130 */ u8 unk_130[0x12];
    /* 0x142 */ u8 unk_142;
    /* 0x143 */ u8 unk_143;
    /* 0x144 */ u8 unk_144[3];
    /* 0x147 */ u8 unk_147;
    /* 0x148 */ u8 unk_148;
    /* 0x149 */ u8 unk_149;
    /* 0x14A */ u8 unk_14A;
    /* 0x14B */ u8 unk_14B;
    /* 0x14C */ u8 unk_14C[0x34];
    /* 0x180 */ f32 unk_180;
    /* 0x184 */ u8 unk_184[0xc];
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
    /* 0x1CC */ u8 unk_1CC[0xb4];
    /* 0x280 */ u8 layer[0x80];
    /* 0x300 */ u8 unk_300;
    /* 0x301 */ u8 order;
    /* 0x302 */ u8 unk_302[2];
    /* 0x304 */ s16 unk_304;
    /* 0x306 */ s16 timer;
    /* 0x308 */ f32 unk_308;
    /* 0x30C */ f32 yaw;
};

/* Used by obani_teleporter_order_attack. */
struct ObaniTeleporterOrderAttackVars {
    /* 0x000 */ u8 unk_00[0x303];
    /* 0x303 */ s8 mode;
};

/* Used by obani_timed_blast_hazard_update. */
struct ObaniTimedBlastHazardVars {
    /* 0x00 */ s32 timer;
    /* 0x04 */ s32 timer2;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ s32 unk_14;
};

/* Used by obani_timed_blast_shot_spawn. */
struct ObaniTimedBlastShotVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ u8 unk_10[4];
    /* 0x14 */ s32 unk_14;
};

#endif
