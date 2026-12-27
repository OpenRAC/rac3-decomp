#ifndef STRUCTS_OBANI_MOONS_RECORDS_H
#define STRUCTS_OBANI_MOONS_RECORDS_H

/* Records that the obani moons code reads and writes and that no other header has.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"

struct Moby;

/* Used by auto_aim_target_search. */
struct AutoAimTargetRecord {
    /* 0x00 */ u8 unk_00[0xa];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 unk_0B[3];
    /* 0x0E */ u8 unk_0E;
    /* 0x0F */ u8 unk_0F[1];
    /* 0x10 */ f32 scale;
};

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

/* Used by blast_effect_burst. */
struct BlastEffectBurstRecord2 {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[2];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 unk_0B;
    /* 0x0C */ u8 unk_0C[0x10];
    /* 0x1C */ f32 unk_1C;
};

/* Used by obani_force_field_draw_us. */
struct ObaniForceFieldRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x48];
    /* 0x68 */ void *unk_68;
    /* 0x6C */ u8 unk_6C[0x54];
    /* 0xC0 */ vu0_v4 unk_C0;
    /* 0xD0 */ vu0_v4 unk_D0;
    /* 0xE0 */ vu0_v4 unk_E0;
};

/* Used by obani_path_enemy_init_us. */
struct ObaniPathEnemyRecord {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ s16 unk_34;
    /* 0x036 */ u8 unk_36[3];
    /* 0x039 */ u8 unk_39;
    /* 0x03A */ u8 unk_3A[4];
    /* 0x03E */ u8 unk_3E;
    /* 0x03F */ u8 unk_3F[1];
    /* 0x040 */ f32 unk_40;
    /* 0x044 */ u8 unk_44[0x14];
    /* 0x058 */ u8 unk_58;
    /* 0x059 */ u8 unk_59[1];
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
    /* 0x0A4 */ u8 unk_A4[0xcc];
    /* 0x170 */ u8 unk_170;
    /* 0x171 */ u8 unk_171[0x1f];
    /* 0x190 */ f32 unk_190;
    /* 0x194 */ f32 unk_194;
    /* 0x198 */ u8 unk_198[4];
    /* 0x19C */ f32 unk_19C;
    /* 0x1A0 */ u8 unk_1A0[8];
    /* 0x1A8 */ u8 unk_1A8;
    /* 0x1A9 */ u8 unk_1A9[0x2e];
    /* 0x1D7 */ u8 unk_1D7;
    /* 0x1D8 */ u8 unk_1D8;
    /* 0x1D9 */ u8 unk_1D9;
    /* 0x1DA */ u8 unk_1DA;
    /* 0x1DB */ u8 unk_1DB;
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
    /* 0x68 */ void *unk_68;
    /* 0x6C */ u8 unk_6C[0x2a];
    /* 0x96 */ u16 unk_96;
};

/* Used by follow_camera_set_lateral_spring. */
struct FollowCameraSetLateralSpring {
    /* 0x00 */ u8 unk_00[0x1c];
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 damping;
};

/* Used by laser_beam_trace. */
struct LaserBeamTraceRecord {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ void *unk_18;
    /* 0x1C */ s16 unk_1C;
};

#endif
