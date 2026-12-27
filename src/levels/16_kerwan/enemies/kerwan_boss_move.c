#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_16.h"
#include "names/levels/shared.h"
#include "pvars/kerwan.h"
#include "structs/moby.h"
#include "structs/kerwan_records.h"
#include "structs/sound.h"

/* localdecomp:start func_L16_003CBC88 */
#include "vu0.h"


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
void kerwan_boss_move(struct Moby *moby, vu0_v4 *goal_in, f32 yaw)
{
    vu0_v4 goal = *goal_in;
    struct KerwanBossVars *pvars = moby->pvar;
    s32 sound_slot;
    struct SoundSlot *sound_entry;

    if (pvars->unk_1BC == 2) {
        s32 slot = pvars->sound_slot;
        if (slot < 0) {
            if (slot == -1 || (sound_entry = (struct SoundSlot *)(sound_slots_base + (slot << 7)))->owner != moby || sound_entry->state == 0) {
                pvars->sound_slot = moby_play_sound(10, 4, moby);
            }
        }
        if (pvars->unk_1BC != pvars->unk_1B4) {
            pvars->walker.gravity = 0.0f;
            pvars->walker.step_down = pvars->walker.step_up = 20.0f;
            pvars->walker.flags = 0x415;
            pvars->walker.max_slope = 1.5707964f;
            walker_set_params(moby, 0.012f, 0.6f, 0.0050265486f, 0.25132743f);
            pvars->aim_height = D_001DE920;
        }
        if (moby->state == 6) {
            walker_set_params(moby, 0.024f, 1.2f, 0.0050265486f, 0.25132743f);
        }
        pvars->unk_198 = sqrt_asm(vec_distance_xy(&moby->position, &goal));
        /* The hover height follows the ground under the goal, raised by the square root of the
           planar distance. */
        goal.z = raycast_down_height_front(&goal, 0, 0, 0.5f) + pvars->unk_198;
        if (goal.z < 100.0f) {
            goal.z = moby->position.z;
        }
        walker_step_facing_point(moby, &goal);
        walker_turn_towards(moby, yaw);
    } else if (pvars->unk_1BC == 0) {
        sound_slot = pvars->sound_slot;
        if (sound_slot >= 0) {
            if (sound_slot != -1) {
                sound_entry = (struct SoundSlot *)(sound_slots_base + (sound_slot << 7));
                if (sound_entry->owner == moby && sound_entry->state != 0) {
                    sound_stop(sound_slot);
                }
            }
            pvars->sound_slot = -1;
        }
        if (pvars->unk_1BC != pvars->unk_1B4) {
            pvars->walker.flags = 0;
            pvars->walker.step_up = 1.5f;
            pvars->walker.gravity = D_001DE914;
            pvars->walker.step_down = 1.5f;
            pvars->walker.max_slope = 1.3962634f;
            pvars->aim_height = D_001DE924;
        }
        walker_step(moby, &goal, yaw);
    } else {
        sound_slot = pvars->sound_slot;
        if (sound_slot >= 0) {
            if (sound_slot != -1) {
                sound_entry = (struct SoundSlot *)(sound_slots_base + (sound_slot << 7));
                if (sound_entry->owner == moby && sound_entry->state != 0) {
                    sound_stop(sound_slot);
                }
            }
            pvars->sound_slot = -1;
        }
    }
    pvars->unk_1B4 = pvars->unk_1BC;
}
/* localdecomp:end func_L16_003CBC88 */
