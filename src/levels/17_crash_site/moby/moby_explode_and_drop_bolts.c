#include "common.h"
#include "vu0.h"

typedef struct S_003BED98 {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0x75];
    u16 f96;
} S_003BED98;

/* localdecomp:start func_L17_003BE8C8 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3BE8C8;
extern s32 D_L17_001D66B0[2];
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L01_00451FE0(void *m, s32 a, void *b, f32 x1, f32 x2, f32 x3, f32 x4, s32 e,
                              f32 x5, f32 x6, s32 f, s32 g, s32 c, s32 d, f32 x0, f32 one,
                              s32 h, s32 k);
extern void func_L05_003DC520(void *, s32);
extern void func_0038CF68(void *, void *, f32);
extern void func_L02_00429840(void *, void *, f32, s32, s32, void *, f32, f32, f32, s32, void *, s32);
extern void func_L02_003E2E38(void *, void *, f32, void *, s32, s32, f32, f32, f32, f32, s32);
extern s32 func_L01_003303B8(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00451E78(void *, s32, f32);
extern void func_003C2880(void *);

/* Destroys a moby with effects: plays its sound 0, throws the pieces in piece_mask, spawns a
   wreck moby of wreck_class (if nonzero) and, as the three switches ask, glint debris, a
   particle spray and an explosion at a point offset along its up axis. Then drops its bolts and
   deletes it. */
void func_L17_003BE8C8(u8 *moby, s32 piece_mask, s32 wreck_class, f32 offset, f32 blast_size, s32 with_glints, s32 with_spray, s32 with_explosion, s32 glint_color, s32 color_a, s32 color_b, s32 color_c, s32 color_d, u8 flag) {
    V4_3BE8C8 center, up;
    V4_3BE8C8 *center_ptr;

    func_003A52A0(0, 0, moby);
    func_L01_00451FE0(moby, piece_mask, D_L17_001D66B0, 3.0f, 6.0f, 3.0f, 6.0f, 255, -1.0f, -1.0f, 180, 0, 0, 35, 1.0f, 1.0f, 0, 3);
    if (wreck_class != 0) func_L05_003DC520(moby, wreck_class);
    center_ptr = &center;
    center = *(V4_3BE8C8 *)(moby + 0x10);
    up = *(V4_3BE8C8 *)(moby + 0xE0);
    func_0038CF68(&up, &up, *(f32 *)(moby + 0x2C) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * offset);
    vec_add_ab(&center, &center, &up);
    if (with_glints != 0) {
        func_L02_00429840(moby, center_ptr, *(f32 *)(moby + 0x2C) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 4.0f, 0x14, 0,
                          D_L17_001D66B0, 0.20000002f, 1.0f, 1.5f, glint_color, 0, 0x4B);
    }
    if (with_spray != 0) {
        func_L02_003E2E38(moby, center_ptr, 1.0f, D_L17_001D66B0, 0xF, 0, 0.050000004f, 2.5f, 5.0f, 1.0f, 1);
    }
    if (with_explosion != 0) {
        func_L01_003303B8((u8 *)center_ptr, 0, 0, 0, 0, 4, 5, 0,
                          *(f32 *)(moby + 0x2C) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * blast_size, 0.0f, 0.0f, 0.0f,
                          flag, 1, 0, 0, 0, 0, 0x1000000, 0, color_a, color_b, 0, 0, 0, 0, color_c, color_d, 0, 0);
    }
    func_L01_00451E78(moby, 1, 0.0f);
    func_003C2880(moby);
}
/* localdecomp:end func_L17_003BE8C8 */
