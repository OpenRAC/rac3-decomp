#ifndef STRUCTS_KOROS_RECORDS_H
#define STRUCTS_KOROS_RECORDS_H

/* Records that the koros code reads and writes and that no other header has.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"

struct Moby;

/* Used by beam_cannon_get_flash_point, beam_cannon_init, beam_cannon_find_beam_end and
   beam_cannon_fire. */
struct BeamCannonVars {
    /* 0x000 */ s32 tie_group;
    /* 0x004 */ s32 unk_04;
    /* 0x008 */ s32 unk_08;
    /* 0x00C */ u8 unk_0C[0x8];
    /* 0x014 */ s32 frames_left;
    /* 0x018 */ u8 unk_18[0x8];
    /* 0x020 */ s32 unk_20;
    /* 0x024 */ s32 unk_24;
    /* 0x028 */ s32 unk_28;
    /* 0x02C */ s32 glow;
    /* 0x030 */ s32 glow2;
    /* 0x034 */ u8 unk_34[0x4];
    /* 0x038 */ s32 unk_38;
    /* 0x03C */ s32 unk_3C;
    /* 0x040 */ s32 unk_40;
    /* 0x044 */ s32 unk_44;
    /* 0x048 */ s32 unk_48;
    /* 0x04C */ u8 unk_4C[0x14];
    /* 0x060 */ u8 links[0x4d];
    /* 0x0AD */ u8 unk_AD;
    /* 0x0AE */ u8 unk_AE[0x142];
    /* 0x1F0 */ u8 unk_1F0[0x10];
    /* 0x200 */ f32 unk_200;
    /* 0x204 */ u8 unk_204[0xC];
    /* 0x210 */ u8 unk_210[0x10];
    /* 0x220 */ f32 unk_220;
    /* 0x224 */ u8 unk_224[0xc];
    /* 0x230 */ vu0_v4 trace_end;
};

/* Used by beam_cannon_mode_update and beam_cannon_pick_random_aim. */
struct BeamCannonModeVars {
    /* 0x000 */ u8 unk_00[0xc];
    /* 0x00C */ f32 unk_0C;
    /* 0x010 */ f32 unk_10;
    /* 0x014 */ u8 unk_14[4];
    /* 0x018 */ f32 angle;
    /* 0x01C */ f32 yaw;
    /* 0x020 */ s32 unk_20;
    /* 0x024 */ s32 unk_24;
    /* 0x028 */ u8 unk_28[0x28];
    /* 0x050 */ f32 unk_50;
    /* 0x054 */ f32 unk_54;
    /* 0x058 */ u8 unk_58[0x19c];
    /* 0x1F4 */ f32 angle2;
    /* 0x1F8 */ u8 unk_1F8[0x1c];
    /* 0x214 */ f32 angle22;
};

/* Used by beam_cannon_mode_update_us. */
struct BeamCannonModeRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 unk_21[0x9f];
    /* 0xC0 */ u8 unk_C0[0x30];
    /* 0xF0 */ u8 unk_F0[8];
    /* 0xF8 */ f32 unk_F8;
};

/* Used by beam_cannon_turn_to_aim. */
struct BeamCannonTurnVars {
    /* 0x000 */ u8 unk_00[0x18];
    /* 0x018 */ f32 slew_18;
    /* 0x01C */ f32 slew_1C;
    /* 0x020 */ s32 rate_20;
    /* 0x024 */ s32 rate_24;
    /* 0x028 */ u8 unk_28[0x20];
    /* 0x048 */ s32 sound_slot;
    /* 0x04C */ u8 unk_4C[0x1a8];
    /* 0x1F4 */ f32 unk_1F4;
    /* 0x1F8 */ u8 unk_1F8[0x1c];
    /* 0x214 */ f32 unk_214;
};

/* Used by func_L14_00352EE8. */
struct ClassL14_00352ee8Record {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 state;
    /* 0x21 */ u8 unk_21[0x10];
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ u8 unk_32[2];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0x39];
    /* 0x6F */ u8 unk_6F;
    /* 0x70 */ u8 unk_70[0x26];
    /* 0x96 */ u16 unk_96;
    /* 0x98 */ s32 unk_98;
};

/* Used by koros_blast_breakable_destroy_us. */
struct KorosBlastBreakableRecord2 {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0xa0];
    /* 0xC0 */ vu0_v4 unk_C0;
    /* 0xD0 */ u8 unk_D0[0x10];
    /* 0xE0 */ u8 unk_E0[8];
    /* 0xE8 */ f32 unk_E8;
};

/* Used by koros_blast_breakable_particles_us. */
struct KorosBlastBreakableRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 unk_1C[0xa4];
    /* 0xC0 */ vu0_v4 unk_C0;
    /* 0xD0 */ u8 unk_D0[0x18];
    /* 0xE8 */ f32 unk_E8;
};

/* Used by koros_cone_camera_opacity. */
struct KorosConeCameraRecord {
    /* 0x000 */ u8 unk_00[8];
    /* 0x008 */ f32 radius;
    /* 0x00C */ u8 unk_0C[0xe5c];
    /* 0xE68 */ f32 unk_E68;
    /* 0xE6C */ f32 unk_E6C;
};

/* Used by koros_cutscene_piece_break_off. */
struct KorosCutscenePieceStreak {
    /* 0x00 */ vu0_v4 center;
    /* 0x10 */ u8 unk_10[0x10];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s32 unk_24;
};

/* Used by koros_cutscene_spark_add. */
struct KorosCutsceneSparkRecord {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ s32 unk_10;
};

/* Used by koros_cutscene_sparks_draw and koros_spark_find_free. */
struct KorosCutsceneSparksRecord {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ s32 life;
};

/* Used by koros_cutscene_sparks_draw. */
struct KorosCutsceneSparksStreak {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s32 unk_24;
};

/* Used by koros_vent_break_side_bangle_us. */
struct KorosVentBreakRecord {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ u8 unk_06[0x30];
    /* 0x36 */ s16 unk_36;
    /* 0x38 */ u8 unk_38[0xc];
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
};

/* Used by koros_vent_break_side_bangle_us. */
struct KorosVentBreakRecord2 {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x48];
    /* 0x68 */ void *unk_68;
    /* 0x6C */ u8 unk_6C[0x10];
    /* 0x7C */ u16 mask;
};

/* Used by megabot_show_koros. */
struct MegabotShowKorosRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 collision;
    /* 0x14 */ u8 unk_14[0x10];
    /* 0x24 */ void *unk_24;
    /* 0x28 */ u8 unk_28[0xc];
    /* 0x34 */ u16 flags;
    /* 0x36 */ u8 unk_36[0xe];
    /* 0x44 */ u16 unk_44;
    /* 0x46 */ u8 unk_46[0x52];
    /* 0x98 */ s32 unk_98;
};

/* Used by triggered_rotator_update. */
struct TriggeredRotatorTarget {
    /* 0x00 */ u8 unk_00[0xf0];
    /* 0xF0 */ f32 unk_F0;
    /* 0xF4 */ f32 unk_F4;
    /* 0xF8 */ f32 unk_F8;
};

/* Used by beam_cannon_get_muzzle. */
struct BeamCannonGetMuzzleLink {
    /* 0x00 */ u8 unk_00[0x40];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ u8 unk_44[0x4];
    /* 0x48 */ s16 unk_48;
    /* 0x4A */ u8 unk_4A;
};

/* Used by beam_cannon_init. */
struct BeamCannonLink {
    /* 0x00 */ u8 unk_00[0x12];
    /* 0x12 */ u16 unk_12;
    /* 0x14 */ u8 unk_14[0x9];
    /* 0x1D */ u8 unk_1D;
};

/* Used by koros_cutscene_sparks_draw. */
struct KorosCutsceneSparksSpark {
    /* 0x00 */ u8 unk_00[0xc];
    /* 0x0C */ f32 scale;
    /* 0x10 */ s32 timer;
};

#endif
