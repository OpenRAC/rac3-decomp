#ifndef PVARS_KOROS_H
#define PVARS_KOROS_H

/* Pvars, the own data behind Moby.pvars, of the moby classes in the koros code.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"
#include "structs/enemy.h"

struct Moby;

/* Used by battledrone_dismiss_signal_koros and megabot_dismiss_signal_koros. */
struct BattledroneDismissSignalKorosVars {
    /* 0x000 */ u8 unk_00[0x26c];
    /* 0x26C */ s32 unk_26C;
    /* 0x270 */ u8 unk_270[0x60];
    /* 0x2D0 */ s32 unk_2D0;
};

/* Used by beam_cannon_beam_draw and beam_cannon_get_muzzle. */
struct BeamCannonBeamVars {
    /* 0x000 */ u8 unk_00[0x14];
    /* 0x014 */ s32 unk_14;
    /* 0x018 */ u8 unk_18[0x1c];
    /* 0x034 */ s32 unk_34;
    /* 0x038 */ f32 scroll0;
    /* 0x03C */ f32 scroll1;
    /* 0x040 */ f32 scroll2;
    /* 0x044 */ f32 scroll3;
    /* 0x048 */ u8 unk_48[0x1b8];
    /* 0x200 */ f32 unk_200;
    /* 0x204 */ u8 unk_204[0x2c];
    /* 0x230 */ vu0_v4 unk_230;
};

/* Used by cuboid_flag_trigger_update_koros. */
struct CuboidFlagTriggerUpdateKorosVars {
    /* 0x00 */ s32 unk_00;
};

/* Used by koros_carrier_dismiss_group, koros_carrier_hero_in_trigger and 3 more. */
struct KorosCarrierVars {
    /* 0x00 */ s32 cuboid;
    /* 0x04 */ s32 moby_group_index;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 lift_index;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ f32 position_z;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ vu0_v4 position;
};

/* Used by koros_carrier_raise_lift. */
struct KorosCarrierRaiseLiftVars {
    /* 0x00 */ u8 unk_00[0x1c];
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ u8 unk_20[4];
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 pos_x;
    /* 0x2C */ u8 vel[1];
};

/* Used by koros_carrier_slide. */
struct KorosCarrierSlideVars {
    /* 0x00 */ u8 unk_00[0xc];
    /* 0x0C */ u8 vel[4];
    /* 0x10 */ f32 target;
    /* 0x14 */ f32 scale;
    /* 0x18 */ u8 unk_18[0x18];
    /* 0x30 */ vu0_v4 unk_30;
};

/* Used by koros_glow_pair_update, koros_glow_quads_draw and koros_glow_sprites_update. */
struct KorosGlowVars {
    /* 0x00 */ f32 phase;
    /* 0x04 */ void *points;
    /* 0x08 */ s32 sizes;
    /* 0x0C */ s32 count;
    /* 0x10 */ void *unk_10;
    /* 0x14 */ void *unk_14;
    /* 0x18 */ s32 near_color_18;
    /* 0x1C */ s32 far_color;
    /* 0x20 */ s32 near_color_20;
};

/* Used by koros_moby_blow_up. */
struct KorosMobyBlowUpVars {
    /* 0x000 */ u8 unk_00[0x1d0];
    /* 0x1D0 */ vu0_v4 unk_1D0;
};

/* Used by koros_single_glow_update. */
struct KorosSingleGlowVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
};

/* Used by koros_six_glow_update. */
struct KorosSixGlowVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 near_color_18;
    /* 0x1C */ s32 far_color;
    /* 0x20 */ s32 near_color_20;
};

/* Used by megabot_show_koros. */
struct MegabotShowKorosVars {
    /* 0x000 */ u8 unk_00[0x260];
    /* 0x260 */ void *unk_260;
};

/* Used by triggered_rotator_update. */
struct TriggeredRotatorVars {
    /* 0x00 */ s32 zone;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ s16 timer2;
    /* 0x12 */ s16 timer;
    /* 0x14 */ f32 rotation_x;
    /* 0x18 */ f32 rotation_y;
    /* 0x1C */ f32 rotation_z;
    /* 0x20 */ s32 unk_20;
};

#endif
