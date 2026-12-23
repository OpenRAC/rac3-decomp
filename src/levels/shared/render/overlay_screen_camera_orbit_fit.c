#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_00418618 */
typedef int u128_00418618 __attribute__((mode(TI)));
typedef struct {
    vu0_v4 v0;
    vu0_v4 v10;
    u8 pad20[0x10];
    vu0_v4 axis;
    f32 f40;
    f32 f44;
    s32 w48;
    u8 pad4C[4];
    s32 w50;
    f32 f54;
} Probe_00418618;

extern s32 func_003E3DF0(void);
extern u8 D_001D5470[8];
__asm__(".extern D_001D5470, 16");
extern Probe_00418618 D_L01_001EA760_00418618;
extern u8 D_L01_001D66B0[8];
__asm__(".extern D_L01_001D66B0, 16");
extern vu0_v4 D_001A4C60;
extern vu0_v4 D_L01_001E29C0_00418618[];
extern void func_L01_004C7D98(void *, void *);
extern s32 func_L01_00513EF0(void);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_00510AD0(void);
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038CEA8(void *);
extern f32 func_0038DB48(f32);
extern void func_0038D890(void *, void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, s32, s32);

/* Looks for a collision-free circle around the point the camera looks at, level with the hero:
   tries four shrinking radii, casting 15 segments round each, and records in the probe whether
   it hit. Probably sets up an orbiting camera. */
void func_L01_00418618(void) {
    Probe_00418618 *probe;
    vu0_v4 offset;
    vu0_v4 segment_start;
    vu0_v4 segment_end;
    vu0_v4 radius_vector;
    f32 depth;
    f32 f;
    s32 attempt;
    s32 segment;

    if (func_003E3DF0() == 0) {
        return;
    }
    if (D_001D5470[4] == 0) {
        return;
    }
    probe = &D_L01_001EA760_00418618;
    *(u128_00418618 *)probe = *(u128_00418618 *)D_L01_001D66B0;
    f = -probe->f44;
    probe->w48 = 0;
    probe->f44 = f;
    if (f == *(f32 *)&probe->w48) {
        probe->f44 = 1.0f;
    }
    probe->w50 = 0;
    func_L01_004C7D98(&D_001A4C60, &probe->axis);
    if (func_L01_00513EF0() == 2) {
        func_0038CF68(&offset, *(u8 **)((u8 *)&D_001A4C60 + 0x2540) + 0xC0, -4.0f);
        vec_add_ab(&D_L01_001E29C0_00418618[0], &D_L01_001E29C0_00418618[0], &offset);
        func_L01_00510AD0();
    }
    vec_sub_ba(&offset, &D_001A4C60, &D_L01_001E29C0_00418618[0]);
    depth = func_0038CE68(&D_L01_001E29C0_00418618[2], &offset);
    func_0038CF68(probe, &D_L01_001E29C0_00418618[2], depth);
    depth = func_0038CEA8(probe);
    vec_add_ba(&D_L01_001EA760_00418618.v0, &D_L01_001EA760_00418618.v0, &D_L01_001E29C0_00418618[0]);
    D_L01_001EA760_00418618.f40 = depth;
    D_L01_001EA760_00418618.v10 = D_L01_001EA760_00418618.v0;
    for (attempt = 0; attempt < 4; attempt++) {
        D_L01_001EA760_00418618.f54 = depth * (1.0f - (f32)attempt / 7.0f);
        vec_sub_ab(&radius_vector, &D_L01_001E29C0_00418618[0], &D_L01_001EA760_00418618.v10);
        func_0038CF68(&radius_vector, &radius_vector, D_L01_001EA760_00418618.f54);
        D_L01_001EA760_00418618.w50 = 0;
        for (segment = 0; segment < 15; segment++) {
            func_0038D890(&segment_start, &radius_vector, &D_L01_001EA760_00418618.axis, func_0038DB48((f32)segment * 6.2831855f / 15.0f));
            vec_add_ba(&segment_start, &segment_start, &D_L01_001EA760_00418618.v10);
            func_0038D890(&segment_end, &radius_vector, &D_L01_001EA760_00418618.axis, func_0038DB48((f32)(segment + 1) * 6.2831855f / 15.0f));
            vec_add_ba(&segment_end, &segment_end, &D_L01_001EA760_00418618.v10);
            if (func_003D3CB0(&segment_start, &segment_end, 0x80, 0, 0) != 0) {
                D_L01_001EA760_00418618.w50 = 1;
                break;
            }
        }
        if (D_L01_001EA760_00418618.w50 == 0) {
            break;
        }
    }
}
/* localdecomp:end func_L01_00418618 */
