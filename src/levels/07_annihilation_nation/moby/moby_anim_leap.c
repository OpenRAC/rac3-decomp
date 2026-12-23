#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L07_003CD7E0 */
/* j-form VU0 helpers (include/vu0.h): they need this file's
   -mvu0-use-vf0-vf2, and @ps2as keeps the final jal's empty delay slot. */

typedef int Q_003CD7E0 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003CD7E0;
typedef struct {
    u8 pad0[0x10];
    V4_003CD7E0 pos;
    u8 pad20[0x22];
    u8 b42;
    u8 pad43[0x7D];
    V4_003CD7E0 v[1];
} LeapingMoby;

/* During animation id, while frame x is between lo and hi, moves the moby along one of its axes
   (vector idx, direction n) and raises it up to h above the ground, rising until mid and falling
   after. */
void moby_anim_leap(LeapingMoby *moby, s32 anim, s32 axis, s32 direction, f32 frame, f32 length, f32 height, f32 start_frame,
                       f32 end_frame, f32 peak_frame) {
    extern void vec_set_length(void *, void *, f32);
    extern f32 raycast_down_height_front(void *, s32, s32, f32);
    extern f32 cosine_ease(f32, f32, f32);
    extern void walker_move_by(void *, void *);
    V4_003CD7E0 next_pos;
    V4_003CD7E0 step;
    V4_003CD7E0 delta;
    f32 t;
    f32 ground;

    if (moby->b42 == anim && start_frame <= frame && frame < end_frame) {
        *(Q_003CD7E0 *)&next_pos = *(Q_003CD7E0 *)&moby->pos;
        vec_set_length(&step, &moby->v[axis], (f32)direction * length / (end_frame - start_frame));
        vec_add_ab(&next_pos, &next_pos, &step);
        if (frame < 16.0f) {
            t = (frame - start_frame) / (peak_frame - start_frame);
        } else {
            t = 1.0f - (frame - peak_frame) / (end_frame - peak_frame);
        }
        ground = raycast_down_height_front(&next_pos, 0, 0, 0.5f);
        next_pos.z = cosine_ease(ground, ground + height, t);
        vec_sub_ba(&delta, &next_pos, &moby->pos);
        walker_move_by(moby, &delta);
    }
}
/* localdecomp:end func_L07_003CD7E0 */
