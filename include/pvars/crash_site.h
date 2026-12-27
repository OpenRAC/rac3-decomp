#ifndef PVARS_CRASH_SITE_H
#define PVARS_CRASH_SITE_H

/* Pvars, the own data behind Moby.pvars, of the moby classes in the crash site code.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"
#include "structs/enemy.h"

struct Moby;

/* Used by breakable_health_update_crash_site. */
struct BreakableHealthUpdateCrashSiteVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 health;
    /* 0x034 */ s16 max_health;
    /* 0x036 */ u8 unk_36[0x11a];
    /* 0x150 */ s32 timer2;
    /* 0x154 */ f32 unk_154;
    /* 0x158 */ s32 timer;
};

/* Used by hero_set_up_toward_cuboid_line. */
struct HeroSetUpTowardCuboidLineVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 cuboids_crash_site_index;
};

/* Used by moving_l17_platform_place_on_path and moving_l17_platform_update. */
struct MovingPlatformVars {
    /* 0x00 */ u8 unk_00[0x6c];
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ vu0_v4 home;
    /* 0x80 */ vu0_v4 homerot;
    /* 0x90 */ f32 travel_frames;
    /* 0x94 */ f32 progress;
    /* 0x98 */ s8 start_idle_seq;
    /* 0x99 */ s8 depart_seq;
    /* 0x9A */ s8 end_idle_seq;
    /* 0x9B */ s8 return_seq;
    /* 0x9C */ u8 triggered;
    /* 0x9D */ u8 ride_count;
    /* 0x9E */ u8 move_sound;
    /* 0x9F */ u8 sound_loops;
    /* 0xA0 */ s32 sound_slot;
};

#endif
