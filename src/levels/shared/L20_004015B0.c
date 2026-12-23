#include "common.h"

/* localdecomp:start func_L20_004015B0 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x24];
    f32 f24;
} P_004015B0;

typedef struct {
    u8 pad0[0x10];
    vu0_v4 f10;
    u8 pad20[4];
    P_004015B0 *f24;
    u8 pad28[4];
    f32 f2C;
    u8 pad30[0xC0 - 0x30];
    vu0_v4 vC0[1];
} S_004015B0;

extern u8 D_L20_001D66B0[8];
__asm__(".extern D_L20_001D66B0, 16");
extern void func_003A52A0(s32, s32, void *);
extern void func_L01_00451FE0(void *m, s32 a, void *b, f32 x1, f32 x2, f32 x3, f32 x4, s32 e,
                              f32 x5, f32 x6, s32 f, s32 g, s32 c, s32 d, f32 x0, f32 one,
                              s32 h, s32 k);
extern u8 *func_L05_003DC520(void *, s32);
extern void func_0038CF68(void *, void *, f32);
extern void func_L02_00429840(void *, void *, s32, s32, void *, s32, s32, s32, f32, f32, f32, f32);
extern void func_L02_003E2E38(void *, void *, f32, void *, s32, s32, f32, f32, f32, f32, s32);
extern s32 func_L01_003303B8(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00451E78(void *, s32, f32);
extern void func_003C2880(void *);

/* Breaks a moby: plays sound 0 and throws the pieces chosen by piece_mask, then at a point
   offset along one of its axes and above it spawns glints, sprays particles and sets off an
   explosion, drops bolts and removes it. Offsets and blast size scale with the moby's scale. */
void func_L20_004015B0(u8 *moby_ptr, s32 piece_mask, s32 axis, s32 b, s32 glint_colour, f32 axis_offset, f32 height_offset, f32 blast_size) {
    S_004015B0 *moby = (S_004015B0 *)moby_ptr;
    s16 axis_index = axis;
    vu0_v4 point;
    vu0_v4 offset;
    vu0_v4 *origin;

    func_003A52A0(0, 0, moby);
    func_L01_00451FE0(moby, piece_mask, D_L20_001D66B0, 3.0f, 6.0f, 3.0f, 6.0f, 255, -1.0f, -1.0f, 180, 0, 0, 35, 1.0f, 1.0f, 0, 3);
    if (b != 0) {
        func_L05_003DC520(moby, b);
    }
    origin = &point;
    point = moby->f10;
    offset = ((vu0_v4 *)moby_ptr)[axis_index + 12];
    func_0038CF68(&offset, &offset, moby->f2C / moby->f24->f24 * axis_offset);
    point.z += moby->f2C / moby->f24->f24 * height_offset;
    vec_add_ab(&point, &point, &offset);
    func_L02_00429840(moby, origin, 20, 0, D_L20_001D66B0, glint_colour, 0, 75, 0.5f, 20.0f, 0.3f, 0.6f);
    func_L02_003E2E38(moby, origin, 1.0f, D_L20_001D66B0, 15, 0, 0.050000004f, 2.5f, 5.0f, 1.0f, 1);
    func_L01_003303B8((u8 *)origin, 0, 0, 0, 0, 2, 5, 0, moby->f2C / moby->f24->f24 * blast_size, 0.0f, 0.0f, 0.0f,
                      0, 1, 0, 0, 0, 0, 0x1000000, 0, 0x7FD68F, 0xFF8400, 0, 0, 0, 0, 0x7F60A0FF, 0x280000FF, 0, 0);
    func_L01_00451E78(moby, 1, 0.0f);
    func_003C2880(moby);
}
/* localdecomp:end func_L20_004015B0 */
