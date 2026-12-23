#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_0045C510 (src/levels/shared/L01_0045C510.c): 0.016 -> 0.0111111 */
#include "vu0.h"

/* localdecomp:start func_L01_00459208 */
extern void walker_gravity_turn(void *, void *, s32, s32);
extern f32 moby_relative_yaw_abs(void *, s32, s32);
extern f32 func_003887C8(void *, void *);
extern void moby_axis_vector(void *, void *, f32);
extern void moby_vec_set_vertical(void *, void *, void *, f32, s32);
extern f32 func_00388730(void *, void *);
extern void func_003BF640(void *, f32);
extern f32 moby_vec_horizontal_length(void *, void *, s32);
extern f32 gravity_height_at(void *);
extern void moby_offset_along_gravity(void *, void *, void *, f32);
extern f32 func_003BFB80(void *, void *, s32);
extern void func_003BEE20(f32 *, f32, f32, f32, f32);

void walker_gravity_steer(u8 *self, u8 *p, void *tgt, s32 a3, s32 t0, s32 t1, s32 t2) {
    f32 v0[4] __attribute__((aligned(16)));
    f32 v10[4] __attribute__((aligned(16)));
    f32 h;
    f32 f1;
    f32 lo;
    f32 d;
    f32 r;
    f32 lim;
    f32 top;

    if ((*(s32 *)(p + 0x38) & 0x10) == 0) {
        walker_gravity_turn(self, p, a3, t2);
    }
    lo = 0.0f;
    if ((*(s32 *)(p + 0x38) & 0x10) == 0) {
        lo = moby_relative_yaw_abs(self, a3, t2);
    }
    if (*(f32 *)(p + 0x30) < lo) {
        qzero(v0);
    } else {
        d = func_003887C8(self + 0x10, tgt);
        *(f32 *)(p + 0xCC) = d;
        lim = *(f32 *)(p + 0x34);
        if (d <= lim) {
            qzero(v0);
        } else {
            top = *(f32 *)(p + 0x28);
            r = sqrt_asm((d - lim + (d - lim)) * *(f32 *)(p + 0x24));
            if (top < r) {
                r = top;
            }
            moby_axis_vector(self, v0, r);
        }
    }
    vec_sub_ab(v10, v0, p + 0xA0);
    moby_vec_set_vertical(self, v10, v10, 0.0f, t2);
    if (0.0f < func_00388730(v0, p + 0xA0)) {
        func_003BF640(v10, *(f32 *)(p + 0x20));
    } else {
        func_003BF640(v10, *(f32 *)(p + 0x24));
    }
    vec_add_ab(p + 0xA0, p + 0xA0, v10);
    *(f32 *)(p + 0xB0) = moby_vec_horizontal_length(self, p + 0xA0, t2);
    if ((*(s32 *)(p + 0x38) & 4) == 0) {
        f1 = gravity_height_at(self + 0x10);
        if (*(f32 *)(p + 0x90) < f1) {
            moby_offset_along_gravity(self, p + 0xA0, p + 0xA0, *(f32 *)(p + 0x2C));
            if (*(s16 *)(p + 0xC0) == 0) {
                *(s32 *)(p + 0x94) |= 0x20;
            }
        } else {
            h = func_003BFB80(self, p + 0xA0, t2);
            if (*(f32 *)(p + 0x90) - f1 < h) {
                h = *(f32 *)(p + 0x90) - f1;
            } else if (h < 0.0f) {
                h = 0.0f;
            }
            func_003BEE20(&h, *(f32 *)(p + 0x90) - f1, 0.0111111114f, 0.0111111114f, 1.0f);
            moby_vec_set_vertical(self, p + 0xA0, p + 0xA0, h, t2);
        }
    }
}
/* localdecomp:end func_L01_00459208 */
