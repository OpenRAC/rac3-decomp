#ifndef PVARS_SHARED_HERO_H
#define PVARS_SHARED_HERO_H

/* Pvars, the own data behind Moby.pvars, of the moby classes in the shared hero code.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"
#include "structs/enemy.h"

struct Moby;

/* Used by animated_cuboid_platform_update and platform_hero_side. */
struct AnimatedCuboidPlatformVars {
    /* 0x00 */ u8 unk_00[0x6c];
    /* 0x6C */ s32 flags;
    /* 0x70 */ vu0_v4 home;
    /* 0x80 */ vu0_v4 homerot;
    /* 0x90 */ s32 end_cuboid;
    /* 0x94 */ f32 travel_frames;
    /* 0x98 */ f32 unk_98;
    /* 0x9C */ s16 new_class;
    /* 0x9E */ u8 start_at_end;
    /* 0x9F */ u8 one_way;
    /* 0xA0 */ s8 start_anim;
    /* 0xA1 */ s8 leave_start_anim;
    /* 0xA2 */ s8 end_anim;
    /* 0xA3 */ s8 leave_end_anim;
    /* 0xA4 */ u8 fired;
    /* 0xA5 */ u8 ride_frames;
    /* 0xA6 */ u8 sound;
    /* 0xA7 */ u8 sound_loops;
    /* 0xA8 */ s32 sound_slot;
    /* 0xAC */ f32 unk_AC;
};

/* Used by clank_throw_spawn. */
struct ClankThrowVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04[4];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 unk_0C[0x14];
    /* 0x20 */ vu0_v4 unk_20;
};

/* Used by func_L39_0061C460. */
struct ClassL39_0061c460Vars {
    /* 0x00 */ u8 unk_00[0x70];
    /* 0x70 */ s32 unk_70;
};

/* Used by hero_throw_item_mp. */
struct HeroThrowItemVars {
    /* 0x00 */ u8 unk_00[0x60];
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ u8 unk_68[0xe];
    /* 0x76 */ s16 unk_76;
};

/* Used by hook_gadget_hook_spawn. */
struct HookGadgetHookVars {
    /* 0x00 */ void *owner;
    /* 0x04 */ f32 unk_04;
};

/* Used by hook_gadget_update. */
struct HookGadgetVars {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ void *hook;
    /* 0x18 */ f32 wave_phase;
    /* 0x1C */ f32 wave_length;
    /* 0x20 */ f32 wave_amplitude;
    /* 0x24 */ s32 uv_scroll;
};

/* Used by layered_water_init_l02, layered_water_update_l02 and
   layered_water_uses_third_draw_list. */
struct LayeredWaterVars {
    /* 0x00 */ u8 unk_00[3];
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04[0x14];
    /* 0x18 */ f32 cell_size;
    /* 0x1C */ u8 unk_1C[0x40];
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ u8 unk_60[0x38];
    /* 0x98 */ s32 unk_98;
};

/* Used by triggered_swing_update. */
struct TriggeredSwingVars {
    /* 0x00 */ f32 angle;
    /* 0x04 */ s32 total;
    /* 0x08 */ s32 timer;
    /* 0x0C */ f32 rest_angle;
    /* 0x10 */ s32 sound_slot;
    /* 0x14 */ s32 unk_14;
};

/* The target that the swingshot holds; read in hero_update_state. */
struct SwingTargetVars {
    /* 0x00 */ u8 unk_00[0xC];
    /* 0x0C */ f32 least_swing_speed; /* a slower swing speeds up to this */
};

/* Used by vec_sub_ba. */
struct VecSubBaVars {
    /* 0x00 */ vu0_v4 velocity;
};

/* Used by whip_throw. */
struct WhipThrowVars {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ struct Moby *child;
    /* 0x24 */ u8 unk_24[0x1c];
    /* 0x40 */ vu0_v4 dir;
    /* 0x50 */ u8 unk_50[0x10];
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ u8 unk_68[0xe];
    /* 0x76 */ s16 unk_76;
};

/* Used by wrench_swing_trail_draw_mp. */
struct WrenchSwingTrailVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ vu0_v4 position;
    /* 0x40 */ u8 unk_40[0x30];
    /* 0x70 */ f32 age;
    /* 0x74 */ u8 unk_74[4];
    /* 0x78 */ s16 swing_anim;
};

/* Used by wrench_throw. */
struct WrenchThrowVars {
    /* 0x00 */ u8 unk_00[0x60];
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ u8 unk_68[0xe];
    /* 0x76 */ s16 unk_76;
};

/* Used by wrench_update and wrench_update_mp. */
struct WrenchVars {
    /* 0x00 */ u8 pad_00[0x40];
    /* 0x40 */ vu0_v4 throw_direction;
    /* 0x50 */ u8 pad_50[0x10];
    /* 0x60 */ f32 throw_speed;
    /* 0x64 */ f32 throw_pull;
    /* 0x68 */ u8 pad_68[0x4];
    /* 0x6C */ s32 timer;
    /* 0x70 */ f32 trail_age;
    /* 0x74 */ s16 swing;
    /* 0x76 */ s16 throw_hit;
    /* 0x78 */ u8 pad_78[0x4];
    /* 0x7C */ s16 swing_done;
};

#endif
