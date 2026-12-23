#include "common.h"

/* localdecomp:start func_L30_00345BD0 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_00345BD0;
typedef struct {
    V4_00345BD0 v[4];
    s32 c[4];
    f32 uv[8];
    u8 p70[0x88 - 0x70];
    unsigned long flags;
} R_00345BD0;
__asm__(".extern D_L30_001DCE90, 4");
extern f32 D_L30_001DCE90;
__asm__(".extern D_L30_001DCED4, 4");
extern f32 D_L30_001DCED4;
__asm__(".extern D_L30_001DCEC4, 4");
extern s32 D_L30_001DCEC4;
__asm__(".extern D_L30_001DCED0, 4");
extern s32 D_L30_001DCED0;
extern V4_00345BD0 D_L30_001E2240;
extern f32 D_L30_001E1148[8] __attribute__((section(".sdata")));
extern f32 D_L30_001E1168[8] __attribute__((section(".sdata")));
extern f32 D_L30_00283B60[8][8];
extern f32 D_L30_00283C60[8][8];
extern void func_L30_00343AC8(u8 *, V4_00345BD0 *, f32 *, f32 *);
extern void func_0038CF68(void *, void *, f32);
extern void func_L30_0034C540(R_00345BD0 *, V4_00345BD0 *, s32, f32, f32, f32);
extern void func_003D93B0(void *, s32, s32, s32);
extern void func_003D2DA0(void *, s32, s32);
extern void func_003A9440(s32, unsigned long);
extern void func_L30_00346080(u8 *, V4_00345BD0 *, f32 *, f32 *, f32, f32, f32, f32);

/* Draw callback for a platform's glow: builds a rectangle around the platform facing the camera,
   draws it once with effect texture 0x3B and then as a 7 by 7 grid that resamples the screen
   with a ripple, probably a heat-haze or hologram distortion. */
void func_L30_00345BD0(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    R_00345BD0 quad;
    V4_00345BD0 center;
    V4_00345BD0 offset;
    V4_00345BD0 to_camera;
    V4_00345BD0 point;
    f32 half_width;
    f32 half_height;
    f32 progress;
    f32 scale;
    f32 extent;
    f32 quad_size;
    f32 ripple_scale;
    f32 left;
    f32 bottom;
    s32 i;
    s32 j;

    func_L30_00343AC8(moby, &offset, &half_width, &half_height);
    *(vu0_q *)&center = *(vu0_q *)(pvars + 0x130);
    if (moby[0x20] == 1) {
        progress = 1.0f - *(f32 *)(pvars + 0x160);
    } else {
        progress = *(f32 *)(pvars + 0x160);
    }
    scale = D_L30_001DCE90 * (1.0f - progress) + 1.0f;
    extent = sqrt_asm(half_width * half_width + half_height * half_height) * scale;
    ripple_scale = half_width * scale;
    vec_sub_ba(&to_camera, &D_L30_001E2240, &center);
    func_0038CF68(&to_camera, &to_camera, D_L30_001DCED4);
    quad_size = extent + extent;
    vec_add_ab(&center, &center, &to_camera);
    func_L30_0034C540(&quad, &center, 0, quad_size, quad_size, 0.0f);
    func_003D93B0(&quad, 0x3B, 1, 0x80);
    quad.flags = 0x800000004A;
    quad.c[3] = D_L30_001DCEC4;
    quad.c[2] = D_L30_001DCEC4;
    quad.c[1] = D_L30_001DCEC4;
    quad.c[0] = D_L30_001DCEC4;
    quad.uv[0] = 0.0f;
    quad.uv[1] = 0.0f;
    quad.uv[2] = 0.0f;
    quad.uv[3] = 1.0f;
    quad.uv[4] = 1.0f;
    quad.uv[5] = 0.0f;
    quad.uv[6] = 1.0f;
    quad.uv[7] = 1.0f;
    func_003A9440(0x47, 0x31001);
    func_003D2DA0(&quad, 0, 0);
    func_003D93B0(&quad, -1, 2, 0x80);
    quad.flags = 0x8000000054;
    func_003A9440(0x47, 0x53001);
    left = center.x - extent;
    bottom = center.z - extent;
    for (i = 0; i < 8; i++) {
        f32 k = quad_size * ((f32)i / 7.0f);
        D_L30_001E1148[i] = left + k;
        D_L30_001E1168[i] = bottom + k;
    }
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 8; j++) {
            point.x = D_L30_001E1148[i];
            point.y = center.y;
            point.z = D_L30_001E1168[j];
            point.w = 1.0f;
            func_L30_00346080(moby, &point, &D_L30_00283B60[i][j], &D_L30_00283C60[i][j], (f32)i / 7.0f, (f32)j / 7.0f, ripple_scale, progress);
        }
    }
    for (i = 0; i < 7; i++) {
        for (j = 0; j < 7; j++) {
            quad.v[2].x = D_L30_001E1148[i];
            quad.v[3].x = D_L30_001E1148[i + 1];
            quad.v[1].z = D_L30_001E1168[j];
            quad.v[3].z = D_L30_001E1168[j + 1];
            quad.v[0].x = D_L30_001E1148[i];
            quad.v[1].x = D_L30_001E1148[i + 1];
            quad.v[0].z = D_L30_001E1168[j];
            quad.v[2].z = D_L30_001E1168[j + 1];
            quad.c[3] = D_L30_001DCED0;
            quad.c[2] = D_L30_001DCED0;
            quad.c[1] = D_L30_001DCED0;
            quad.c[0] = D_L30_001DCED0;
            quad.uv[0] = D_L30_00283B60[i][j];
            quad.uv[1] = D_L30_00283C60[i][j];
            quad.uv[2] = D_L30_00283B60[i + 1][j];
            quad.uv[3] = D_L30_00283C60[i + 1][j];
            quad.uv[4] = D_L30_00283B60[i][j + 1];
            quad.uv[5] = D_L30_00283C60[i][j + 1];
            quad.uv[6] = D_L30_00283B60[i + 1][j + 1];
            quad.uv[7] = D_L30_00283C60[i + 1][j + 1];
            func_003D2DA0(&quad, 0, 0);
        }
    }
    func_003A9440(0x47, 0x5360B);
}
/* localdecomp:end func_L30_00345BD0 */
