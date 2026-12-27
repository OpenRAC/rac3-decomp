#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_22.h"
#include "names/us/levels/shared.h"
#include "structs/mylon_records.h"

/*
 * NTSC-U version of `moby_l22_flame_jet_update` in src/levels/22_mylon/moby/moby_l22_spawn_copy.c:
 * 351 frames for 293, 20 for 17.
 */
/* localdecomp:start func_L22_003E83C8 */
#include "vu0.h"
extern void moby_set_state(void *, s32, s32);
extern void mat3_from_euler_vu0_us(void *, void *);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern void vec_jitter_us(void *, f32);
extern f32 rand_range_us(f32, f32);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern u8 moby_l22_smoke_offset[8];
__asm__(".extern D_L22_001DF3D0, 8");

/*
 * Emits flame and smoke from a point on the moby each frame and changes the moby's state after 350
 * frames.
 */
void moby_l22_timed_smoke_emit(struct MobyTimedSmokeRecord *a0) {
    vu0_v4 v;
    vu0_v4 w;
    vu0_v4 t;
    u8 *q;
    f32 f20, f21, f22, f23;
    if (a0->unk_20 == 0) {
        s32 n = a0->unk_96 + 1;
        a0->unk_96 = n;
        if ((u16)n >= 0x15F) {
            moby_set_state(a0, 1, -1);
            return;
        }
        q = (u8 *)a0 + 0xC0;
        mat3_from_euler_vu0_us(q, (u8 *)a0 + 0xF0);
        f20 = -0.051f;
        vec_rotate_by_matrix_us(&t, moby_l22_smoke_offset, q);
        vec_add_ba(&v, &a0->unk_10, &t);
        vec_set_length_us(&w, q, f20);
        w.z += f20;
        vec_jitter_us(&v, 0.01f);
        vec_jitter_us(&w, 0.02f);
        vec_rotate_by_matrix_us(&w, &w, q);
        f22 = 210000.0f;
        f21 = rand_range_us(0.25f, 0.35f) * f22;
        f23 = rand_range_us(0.7f, 0.9f) * f22;
        particle_spawn_flame(&v, &w, 20, 0x808080, 30, 96, 32, f21, f23, rand_range_us(-0.007f, -0.01f), 0);
    }
}
/* localdecomp:end func_L22_003E83C8 */
