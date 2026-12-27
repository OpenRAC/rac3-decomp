#ifndef PVARS_SHARED_ANIMATION_H
#define PVARS_SHARED_ANIMATION_H

/* Pvars, the own data behind Moby.pvars, of the moby classes in the shared animation code.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"
#include "structs/enemy.h"

struct Moby;

/* Used by lens_flare_update, lens_flare_visibility and world_to_screen_pixels. */
struct LensFlareVars {
    /* 0x00 */ vu0_v4 unk_00;
};

/* Used by moby_bob. */
struct MobyBobVars {
    /* 0x00 */ f32 angle;
    /* 0x04 */ s32 unk_04;
};

/* Used by soldier_bot_draw_joint_glows. */
struct SoldierBotDrawJointGlowsVars {
    /* 0x000 */ u8 unk_00[0x3ec];
    /* 0x3EC */ s32 moby;
};

#endif
