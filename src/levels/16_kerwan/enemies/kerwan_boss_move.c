#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_16.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L16_003CBC88 */
#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_003CBC88;

typedef struct {
    u8 pad0[0x50];
    f32 f50;
    u8 pad54[0x34];
    f32 f88;
    f32 f8C;
    f32 f90;
    u8 pad94[0x18];
    f32 fAC;
    u8 padB0[8];
    s32 wB8;
    u8 padBC[0xDC];
    f32 f198;
    u8 pad19C[0x18];
    s32 w1B4;
    u8 pad1B8[4];
    s32 w1BC;
    u8 pad1C0[0x48];
    s32 w208;
} KerwanBossMoveVars;

extern u8 sound_slots_base[];
extern f32 D_001DE920;
extern f32 D_001DE914;
extern f32 D_001DE924;
__asm__(".extern D_001DE914, 4");
__asm__(".extern D_001DE920, 4");
__asm__(".extern D_001DE924, 4");
extern s32 moby_play_sound(s32, s32, void *);
extern void sound_stop(s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern f32 vec_distance_xy(void *, void *);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern void walker_step_facing_point(void *, void *);
extern s32 walker_turn_towards(void *, f32);
extern s32 walker_step(void *, void *, f32);

/* Moves the Kerwan boss towards a goal point and turns it to a yaw, according to its movement
   mode: mode 2 hovers (with a looping sound and a height that depends on the distance), mode 0
   walks, any other only stops the sound. */
void kerwan_boss_move(u8 *moby, V_003CBC88 *goal_in, f32 yaw)
{
    V_003CBC88 goal = *goal_in;
    KerwanBossMoveVars *pvars = *(KerwanBossMoveVars **)(moby + 0x68);
    s32 sound_slot;
    u8 *sound_entry;

    if (pvars->w1BC == 2) {
        s32 slot = pvars->w208;
        if (slot < 0) {
            if (slot == -1 || *(u8 **)((sound_entry = sound_slots_base + (slot << 7)) + 0xDC) != moby || sound_entry[0xD0] == 0) {
                pvars->w208 = moby_play_sound(10, 4, moby);
            }
        }
        if (pvars->w1BC != pvars->w1B4) {
            pvars->fAC = 0.0f;
            pvars->f8C = pvars->f88 = 20.0f;
            pvars->wB8 = 0x415;
            pvars->f90 = 1.5707964f;
            walker_set_params(moby, 0.012f, 0.6f, 0.0050265486f, 0.25132743f);
            pvars->f50 = D_001DE920;
        }
        if (moby[0x20] == 6) {
            walker_set_params(moby, 0.024f, 1.2f, 0.0050265486f, 0.25132743f);
        }
        pvars->f198 = sqrt_asm(vec_distance_xy(moby + 0x10, &goal));
        /* The hover height follows the ground under the goal, raised by the square root of the
           planar distance. */
        goal.z = raycast_down_height_front(&goal, 0, 0, 0.5f) + pvars->f198;
        if (goal.z < 100.0f) {
            goal.z = *(f32 *)(moby + 0x18);
        }
        walker_step_facing_point(moby, &goal);
        walker_turn_towards(moby, yaw);
    } else if (pvars->w1BC == 0) {
        sound_slot = pvars->w208;
        if (sound_slot >= 0) {
            if (sound_slot != -1) {
                sound_entry = sound_slots_base + (sound_slot << 7);
                if (*(u8 **)(sound_entry + 0xDC) == moby && sound_entry[0xD0] != 0) {
                    sound_stop(sound_slot);
                }
            }
            pvars->w208 = -1;
        }
        if (pvars->w1BC != pvars->w1B4) {
            pvars->wB8 = 0;
            pvars->f88 = 1.5f;
            pvars->fAC = D_001DE914;
            pvars->f8C = 1.5f;
            pvars->f90 = 1.3962634f;
            pvars->f50 = D_001DE924;
        }
        walker_step(moby, &goal, yaw);
    } else {
        sound_slot = pvars->w208;
        if (sound_slot >= 0) {
            if (sound_slot != -1) {
                sound_entry = sound_slots_base + (sound_slot << 7);
                if (*(u8 **)(sound_entry + 0xDC) == moby && sound_entry[0xD0] != 0) {
                    sound_stop(sound_slot);
                }
            }
            pvars->w208 = -1;
        }
    }
    pvars->w1B4 = pvars->w1BC;
}
/* localdecomp:end func_L16_003CBC88 */
