#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_16.h"
#include "names/us/levels/shared.h"
#include "pvars/kerwan.h"
#include "structs/moby.h"
#include "structs/kerwan_records.h"
#include "structs/sound.h"

/* localdecomp:start func_L16_003CA308 */
#include "vu0.h"


extern u8 sound_slots_base_us[];
extern f32 D_L16_001DE960_003CA308;
extern f32 D_L16_001DE954_003CA308;
extern f32 D_L16_001DE964;
__asm__(".extern D_L16_001DE954_003CA308, 4");
__asm__(".extern D_L16_001DE960_003CA308, 4");
__asm__(".extern D_L16_001DE964, 4");
extern s32 moby_play_sound_us(s32, s32, void *);
extern void sound_stop_us(s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern f32 vec_distance_xy_us(void *, void *);
extern f32 raycast_down_height_us(void *, s32, s32, f32);
extern void walker_step_facing_point(void *, void *);
extern s32 walker_turn_towards(void *, f32);
extern void walker_step(void *, void *, f32);

/* Moves the Kerwan boss towards a goal point and turns it to a yaw, according to its movement
   mode: mode 2 hovers (with a looping sound and a height that depends on the distance), mode 0
   walks, any other only stops the sound. */
void kerwan_boss_move_us(struct Moby *a0, vu0_v4 *a1, f32 f)
{
    vu0_v4 v = *a1;
    struct KerwanBossVars *q = a0->pvar;
    s32 h;
    struct SoundSlot *e;

    if (q->unk_1BC == 2) {
        s32 k = q->sound_slot;
        if (k < 0) {
            if (k == -1 || (e = (struct SoundSlot *)(sound_slots_base_us + (k << 7)))->owner != a0 || e->state == 0) {
                q->sound_slot = moby_play_sound_us(10, 4, a0);
            }
        }
        if (q->unk_1BC != q->unk_1B4) {
            q->walker.gravity = 0.0f;
            q->walker.step_down = q->walker.step_up = 20.0f;
            q->walker.flags = 0x415;
            q->walker.max_slope = DEG_TO_RAD(90.0f);
            walker_set_params(a0, 0.008333333767950535f, 0.5f, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
            q->aim_height = D_L16_001DE960_003CA308;
        }
        if (a0->state == 6) {
            walker_set_params(a0, NTSC_FRAME_TIME, 1.0f, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        }
        q->unk_198 = sqrt_asm(vec_distance_xy_us(&a0->position, &v));
        v.z = raycast_down_height_us(&v, 0, 0, 0.5f) + q->unk_198;
        if (v.z < 100.0f) {
            v.z = a0->position.z;
        }
        walker_step_facing_point(a0, &v);
        walker_turn_towards(a0, f);
    } else if (q->unk_1BC == 0) {
        h = q->sound_slot;
        if (h >= 0) {
            if (h != -1) {
                e = (struct SoundSlot *)(sound_slots_base_us + (h << 7));
                if (e->owner == a0 && e->state != 0) {
                    sound_stop_us(h);
                }
            }
            q->sound_slot = -1;
        }
        if (q->unk_1BC != q->unk_1B4) {
            q->walker.flags = 0;
            q->walker.step_up = 1.5f;
            q->walker.gravity = D_L16_001DE954_003CA308;
            q->walker.step_down = 1.5f;
            q->walker.max_slope = DEG_TO_RAD(80.0f);
            q->aim_height = D_L16_001DE964;
        }
        walker_step(a0, &v, f);
    } else {
        h = q->sound_slot;
        if (h >= 0) {
            if (h != -1) {
                e = (struct SoundSlot *)(sound_slots_base_us + (h << 7));
                if (e->owner == a0 && e->state != 0) {
                    sound_stop_us(h);
                }
            }
            q->sound_slot = -1;
        }
    }
    q->unk_1B4 = q->unk_1BC;
}
/* localdecomp:end func_L16_003CA308 */
