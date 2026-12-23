#include "common.h"

/* localdecomp:start func_L03_003D02A0 */
#include "vu0.h"
typedef int Q_003D02A0 __attribute__((mode(TI)));
extern f32 D_L01_001D66B0;
extern void func_003A52A0(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void func_L02_00429840(void *, void *, s32, s32, void *, s32, s32, s32, f32, f32, f32, f32);
extern void func_L02_003E2E38(void *, void *, f32, void *, s32, s32, f32, f32, f32, f32, s32);
extern s32 func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00451E78(void *, s32, f32);
extern void func_003C2880(void *);
extern void func_0038CF68(void *, void *, f32);
extern u8 *func_L03_003D0190(u8 *, s32, s32);
/* Destroys a breakable moby: plays its sound 0, throws its debris, optionally spawns a
   replacement moby, and adds any of glint pieces, a particle spray and an explosion at a point
   offset along one axis of its matrix (both offsets scale with the moby). It then drops bolts
   and deletes the moby. */
void func_L03_003D02A0(u8 *moby, s32 debris_mask, s32 axis_row, s32 spawn_class, s32 with_glints, s32 with_spray, s32 with_explosion, s32 flip, s32 color, f32 forward_offset, f32 height_offset) {
    f32 pos[4];
    f32 offset[4];
    s16 r = axis_row;
    f32 *origin_ptr;
    func_003A52A0(0, 0, moby);
    func_L01_00451FE0(moby, debris_mask, &D_L01_001D66B0, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
    if (spawn_class) {
        func_L03_003D0190(moby, spawn_class, flip);
    }
    origin_ptr = pos;
    *(Q_003D02A0 *)origin_ptr = *(Q_003D02A0 *)(moby + 0x10);
    *(Q_003D02A0 *)offset = ((Q_003D02A0 *)moby)[r + 12];
    func_0038CF68(offset, offset, *(f32 *)(moby + 0x2C) / (*(f32 **)(moby + 0x24))[0x24 / 4] * forward_offset);
    pos[2] += *(f32 *)(moby + 0x2C) / (*(f32 **)(moby + 0x24))[0x24 / 4] * height_offset;
    vec_add_ab(origin_ptr, origin_ptr, offset);
    if (with_glints) {
        func_L02_00429840(moby, origin_ptr, 0x14, 0, &D_L01_001D66B0, color, 0, 0x4B, 4.0f, 0.2000000179f, 0.7f, 1.3f);
    }
    if (with_spray) {
        func_L02_003E2E38(moby, origin_ptr, 1.0f, &D_L01_001D66B0, 0xF, 0, 0.0500000045f, 2.5f, 5.0f, 1.0f, 1);
    }
    if (with_explosion) {
        func_L01_003303B8(origin_ptr, 0, 0, 0, 0, 2, 5, 0, 1.0f, 0.0f, 0.0f, 0.0f,
                          0, 1, 0, 0, 0, 0, 0x1000000, 0, 0x7FD68F, 0xFF8400, 0, 0, 0, 0, 0x7F60A0FF, 0x280000FF, 0, 0);
    }
    func_L01_00451E78(moby, 1, 0.0f);
    func_003C2880(moby);
}
/* localdecomp:end func_L03_003D02A0 */
