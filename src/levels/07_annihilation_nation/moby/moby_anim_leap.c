#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_003CD7E0 */
/* j-form VU0 helpers (include/vu0.h): they need this file's
   -mvu0-use-vf0-vf2, and @ps2as keeps the final jal's empty delay slot. */


/* During animation id, while frame x is between lo and hi, moves the moby along one of its axes
   (vector idx, direction n) and raises it up to h above the ground, rising until mid and falling
   after. */
void moby_anim_leap(struct Moby *moby, s32 anim, s32 axis, s32 direction, f32 frame, f32 length, f32 height, f32 start_frame,
                       f32 end_frame, f32 peak_frame) {
    extern void vec_set_length(void *, void *, f32);
    extern f32 raycast_down_height_front(void *, s32, s32, f32);
    extern f32 cosine_ease(f32, f32, f32);
    extern void walker_move_by(void *, void *);
    vu0_v4 next_pos;
    vu0_v4 step;
    vu0_v4 delta;
    f32 t;
    f32 ground;

    if (moby->prev_seq == anim && start_frame <= frame && frame < end_frame) {
        next_pos = moby->position;
        vec_set_length(&step, &moby->matrix[axis], (f32)direction * length / (end_frame - start_frame));
        vec_add_ab(&next_pos, &next_pos, &step);
        if (frame < 16.0f) {
            t = (frame - start_frame) / (peak_frame - start_frame);
        } else {
            t = 1.0f - (frame - peak_frame) / (end_frame - peak_frame);
        }
        ground = raycast_down_height_front(&next_pos, 0, 0, 0.5f);
        next_pos.z = cosine_ease(ground, ground + height, t);
        vec_sub_ba(&delta, &next_pos, &moby->position);
        walker_move_by(moby, &delta);
    }
}
/* localdecomp:end func_L07_003CD7E0 */
