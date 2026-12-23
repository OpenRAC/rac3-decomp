#include "common.h"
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
} S_003CD7E0;

/* During animation id, while frame x is between lo and hi, moves the moby along one of its axes
   (vector idx, direction n) and raises it up to h above the ground, rising until mid and falling
   after. */
void func_L07_003CD7E0(S_003CD7E0 *moby, s32 anim, s32 axis, s32 direction, f32 frame, f32 length, f32 height, f32 start_frame,
                       f32 end_frame, f32 peak_frame) {
    extern void func_0038CF68(void *, void *, f32);
    extern f32 func_003C3D30(void *, s32, s32, f32);
    extern f32 func_003C3BE8(f32, f32, f32);
    extern void func_L01_0045AA30(void *, void *);
    V4_003CD7E0 next_pos;
    V4_003CD7E0 step;
    V4_003CD7E0 delta;
    f32 t;
    f32 ground;

    if (moby->b42 == anim && start_frame <= frame && frame < end_frame) {
        *(Q_003CD7E0 *)&next_pos = *(Q_003CD7E0 *)&moby->pos;
        func_0038CF68(&step, &moby->v[axis], (f32)direction * length / (end_frame - start_frame));
        vec_add_ab(&next_pos, &next_pos, &step);
        if (frame < 16.0f) {
            t = (frame - start_frame) / (peak_frame - start_frame);
        } else {
            t = 1.0f - (frame - peak_frame) / (end_frame - peak_frame);
        }
        ground = func_003C3D30(&next_pos, 0, 0, 0.5f);
        next_pos.z = func_003C3BE8(ground, ground + height, t);
        vec_sub_ba(&delta, &next_pos, &moby->pos);
        func_L01_0045AA30(moby, &delta);
    }
}
/* localdecomp:end func_L07_003CD7E0 */
