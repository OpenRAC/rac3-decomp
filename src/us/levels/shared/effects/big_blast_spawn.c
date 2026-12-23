#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00349998 (src/levels/shared/L01_00348620.c). */
#include "common.h"

typedef int s128 __attribute__((mode(TI)));

/* localdecomp:start func_L01_00348FF0 */
#include "vu0.h"
typedef struct { f32 v[4]; } __attribute__((aligned(16))) Vector_00349998;
extern u8 camera_transform_us[];
typedef struct { f32 random[6]; f32 height; s16 a1C, a1E; f32 a20, a24; s16 a28, a2A; f32 a2C, a30; s16 a34, a36; f32 a38, a3C; s32 a40; f32 a44; u8 pad48[8]; s32 owner; } BigBlastPvars;
u8 *big_blast_spawn(s32 unused, s128 *position, s128 *direction, f32 height, s32 owner) {
    extern u8 *func_003BCFB0(s32, s32);
    extern void func_L01_0044DF40_00348FF0(void *, f32 *, s32);
    extern void func_00388758(void *, void *, void *);
    extern void func_00388830(void *, void *, f32);
    extern void func_003886E8(f32 *, f32 *, f32);
    extern f32 func_L01_00440978_00348FF0(void);
    extern s32 func_003CE740(void *, void *, s32, s32, s32);
    extern s32 func_L01_004562A0_00348FF0(void *, s32, f32);
    extern void func_L01_003499E8_00348FF0(u8 *, f32 *, s32);
    Vector_00349998 matrix;
    Vector_00349998 offset;
    Vector_00349998 test;
    u8 *m = func_003BCFB0(0xD4E, 0x80);
    BigBlastPvars *v;
    if (m != 0) {
        f32 zero = 0.0f;
        m[0x30] = 255;
        *(s16 *)(m + 0x32) = 255;
        m[0x20] = 0;
        v = *(BigBlastPvars **)(m + 0x68);
        *(s128 *)(m + 0x10) = *position;
        *(f32 *)(m + 0x1C) = 1.0f;
        func_L01_0044DF40_00348FF0(m + 0x10, matrix.v, 1);
        *(s128 *)(m + 0xC0) = *direction;
        func_00388758(m + 0xD0, m + 0xC0, &matrix);
        func_00388830(m + 0xD0, m + 0xD0, 1.0f);
        func_00388758(m + 0xE0, m + 0xD0, m + 0xC0);
        *(f32 *)(m + 0xEC) = zero;
        *(f32 *)(m + 0xDC) = zero;
        *(f32 *)(m + 0xCC) = zero;
        v->owner = owner;
        func_003886E8(offset.v, (f32 *)(m + 0xC0), 0.5f);
        vec_add_ab(m + 0x10, m + 0x10, &offset);
        if (height != zero && *(f32 *)(m + 0x18) - height >= 6.0f) height = zero;
        v->height = height;
        v->random[0] = func_L01_00440978_00348FF0();
        v->random[1] = func_L01_00440978_00348FF0();
        v->random[2] = func_L01_00440978_00348FF0();
        v->random[3] = func_L01_00440978_00348FF0();
        v->random[4] = func_L01_00440978_00348FF0();
        v->random[5] = func_L01_00440978_00348FF0();
        v->a1C = 20;
        v->a1E = 60;
        v->a20 = 0.05f;
        v->a24 = 0.016666668f;
        v->a28 = 17;
        v->a2C = 0.05882353f;
        v->a2A = 40;
        v->a30 = 0.025f;
        if (func_003CE740(m + 0x10, camera_transform_us, 18, 0, 0)) {
            v->a36 = 0;
        } else {
            v->a36 = 16;
            v->a38 = 0.0625f;
            *(s128 *)&test = *(s128 *)(m + 0x10);
            test.v[3] = 1.0f;
            if (func_L01_004562A0_00348FF0(&test, 0, 128.0f) == 1) {
                f32 fade_step = 0.25f;
                s32 fade_time = 4;
                f32 step = 0.06666667f;
                s32 duration = 16;
                v->a34 = fade_time;
                v->a3C = fade_step;
                v->a44 = step;
                v->a40 = duration;
            } else {
                v->a34 = 0;
                v->a40 = 0;
            }
        }
        func_L01_003499E8_00348FF0(m, matrix.v, owner);
    }
    return m;
}
/* localdecomp:end func_L01_00348FF0 */
