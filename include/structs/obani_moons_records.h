#ifndef STRUCTS_OBANI_MOONS_RECORDS_H
#define STRUCTS_OBANI_MOONS_RECORDS_H

/* Records that the obani moons code reads and writes and that no other header has.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "structs/shared_gameplay_records.h"
#include "structs/enemy.h"
#include "common.h"
#include "vu0.h"

struct Moby;

/* Used by blast_effect_burst. */
struct BlastEffectBurstRecord {
    /* 0x000 */ u8 unk_00[0x2];
    /* 0x002 */ u8 unk_02;
    /* 0x003 */ u8 unk_03;
    /* 0x004 */ s32 flag;
    /* 0x008 */ u8 unk_08;
    /* 0x009 */ u8 unk_09;
    /* 0x00A */ s16 unk_0A;
    /* 0x00C */ s32 flag2;
    /* 0x010 */ u8 unk_10[0x10];
    /* 0x020 */ u8 unk_20[0x120];
    /* 0x140 */ f32 unk_140;
    /* 0x144 */ f32 unk_144;
};

/* Used by obani_force_field_draw_us. */
struct ObaniForceFieldRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x48];
    /* 0x68 */ void *pvar;
    /* 0x6C */ u8 unk_6C[0x54];
    /* 0xC0 */ vu0_v4 unk_C0;
    /* 0xD0 */ vu0_v4 unk_D0;
    /* 0xE0 */ vu0_v4 unk_E0;
};

/* Used by obani_path_enemy_init_us. */
struct ObaniPathEnemyRecord {
    /* 0x000 */ struct EnemyBlocks blocks;
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ struct WalkerRecord walker;
    /* 0x160 */ struct HitReaction reaction;
};

/* Used by obani_path_enemy_init_us. */
struct ObaniPathEnemyRecord2 {
    /* 0x00 */ u8 unk_00[0x43];
    /* 0x43 */ u8 unk_43;
    /* 0x44 */ u8 unk_44[0x24];
    /* 0x68 */ void *unk_68;
    /* 0x6C */ u8 unk_6C[0x10];
    /* 0x7C */ u16 unk_7C;
};

/* Used by obani_sparkling_sound_update_us. */
struct ObaniSparklingSoundRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x48];
    /* 0x68 */ void *pvar;
    /* 0x6C */ u8 unk_6C[0x2a];
    /* 0x96 */ u16 state_time;
};

/* Used by follow_camera_set_lateral_spring. */
struct FollowCameraSetLateralSpring {
    /* 0x00 */ u8 unk_00[0x1c];
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 damping;
};

#endif
