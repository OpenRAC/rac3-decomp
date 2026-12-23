#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_00423690 */
typedef struct {
    vu0_v4 v[4];
    s32 c[4];
    f32 uv[8];
    long x70, x78, x80, x88;
} Quad_00423690;
typedef struct {
    u8 pad0[8];
    s32 f8;
    u8 padC[4];
    s32 f10;
} Tex_00423690;
extern Tex_00423690 *D_L01_001DFE60_00423690;
extern s32 D_L01_001DFE20;
extern s32 D_L01_001DFE30;
extern s32 D_L01_001DFE40_00423690;
extern s32 D_L01_001E6DB4[];
extern u8 D_L01_001D6AF5;
__asm__(".extern D_L01_001D6AF5, 4");
extern s32 D_L01_001D6C14;
__asm__(".extern D_L01_001D6C14, 4");
extern s32 D_L01_001D6C18;
__asm__(".extern D_L01_001D6C18, 4");
extern s32 D_L01_001D6C1C;
__asm__(".extern D_L01_001D6C1C, 4");
extern s32 D_L01_001D6B90;
__asm__(".extern D_L01_001D6B90, 4");
extern void func_003D93B0(void *, s32, s32, s32);
extern void func_003D2DA0(void *, void *, s32);
extern s32 func_00382468(s32);
extern f32 func_0038DB48(f32);
extern f32 func_0038D0B0(f32);
extern void func_0038CE20(void *, void *, f32);

/* Draw callback for the noise quad: draws it as 2 x 2 tiles with a randomly flipped or turned
   texture each frame and a flickering opacity. */
void func_L01_00423690(void) {
    Quad_00423690 quad;
    vu0_v4 half_edge_u;
    vu0_v4 half_edge_v;
    vu0_v4 offset_u;
    vu0_v4 offset_v;
    vu0_v4 corner;
    s32 color, orientation, n, base;
    s32 i, j;
    f32 f;
    f32 half;

    half = 0.5f;
    func_003D93B0(&quad, D_L01_001DFE60_00423690->f8, D_L01_001DFE60_00423690->f10, 0x80);
    if (D_L01_001D6AF5 != 0) {
        color = ((func_00382468(0x1E) + 0x96) << 24) | 0x323232;
    } else {
        f = func_0038D0B0(func_0038DB48((f32)((D_L01_001E6DB4[0] * 5 + 2) / 6) * 0.017453292f));
        base = D_L01_001D6C18;
        f = (f32)D_L01_001D6C14 * fabs_asm(f) + (f32)base;
        color = (((s32)f + func_00382468(base)) << 24) | (D_L01_001D6C1C << 16) | (D_L01_001D6C1C << 8) | D_L01_001D6C1C;
    }
    quad.c[3] = color;
    quad.c[2] = color;
    quad.c[1] = color;
    quad.c[0] = color;
    vec_sub_ab(&half_edge_u, (void *)&D_L01_001DFE40_00423690, (void *)&D_L01_001DFE20);
    func_0038CE20(&half_edge_u, &half_edge_u, half);
    vec_sub_ba(&half_edge_v, (void *)&D_L01_001DFE30, (void *)&D_L01_001DFE20);
    func_0038CE20(&half_edge_v, &half_edge_v, half);
    orientation = func_00382468(4);
    D_L01_001D6B90 = D_L01_001D6B90 + (func_00382468(4) + 1);
    if (D_L01_001D6B90 >= 4) {
        D_L01_001D6B90 = D_L01_001D6B90 - 4;
    }
    switch (orientation) {
    case 0:
        quad.uv[0] = 0.0f; quad.uv[1] = 0.0f; quad.uv[2] = 0.0f; quad.uv[3] = 1.0f; quad.uv[4] = 1.0f; quad.uv[5] = 0.0f; quad.uv[6] = 1.0f; quad.uv[7] = 1.0f;
        break;
    case 1:
        quad.uv[0] = 0.0f; quad.uv[1] = 1.0f; quad.uv[2] = 1.0f; quad.uv[3] = 1.0f; quad.uv[4] = 0.0f; quad.uv[5] = 0.0f; quad.uv[7] = 0.0f; quad.uv[6] = 1.0f;
        break;
    case 2:
        quad.uv[0] = 0.0f; quad.uv[1] = 0.0f; quad.uv[2] = 1.0f; quad.uv[3] = 0.0f; quad.uv[4] = 0.0f; quad.uv[5] = 1.0f; quad.uv[6] = 1.0f; quad.uv[7] = 1.0f;
        break;
    case 3:
        quad.uv[0] = 0.0f; quad.uv[1] = 1.0f; quad.uv[2] = 0.0f; quad.uv[3] = 0.0f; quad.uv[4] = 1.0f; quad.uv[5] = 1.0f; quad.uv[7] = 0.0f; quad.uv[6] = 1.0f;
        break;
    }
    qzero(&offset_u);
    for (i = 0; i < 2; i++) {
        qzero(&offset_v);
        for (j = 0; j < 2; j++) {
            vec_add_ab(&corner, &offset_v, (void *)&D_L01_001DFE20);
            vec_add_ab(&corner, &offset_u, &corner);
            *(vu0_q *)&quad.v[0] = *(vu0_q *)&corner;
            vec_add_ba(&quad.v[1], &half_edge_v, &corner);
            vec_add_ab(&quad.v[2], &half_edge_u, &corner);
            vec_add_ba(&quad.v[3], &half_edge_v, &corner);
            vec_add_ab(&quad.v[3], &half_edge_u, &quad.v[3]);
            func_003D2DA0(&quad, 0, 0);
            vec_add_ab(&offset_v, &half_edge_v, &offset_v);
        }
        vec_add_ab(&offset_u, &half_edge_u, &offset_u);
    }
}
/* localdecomp:end func_L01_00423690 */

LINKER_REMNANT("asm/levels", func_L01_004239F8);
