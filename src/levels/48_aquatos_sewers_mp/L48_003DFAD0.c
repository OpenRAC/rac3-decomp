#include "common.h"

/* localdecomp:start func_L48_003DFAD0 */
#include "vu0.h"
typedef struct { f32 x, y; } F2_3DFAD0;
typedef struct { f32 x, y, z; } F3_3DFAD0;
typedef struct {
    u8 p0[3]; u8 b3; u8 p4[4];
    u8 col0[4]; u8 col1[4];
    s32 w10; s32 layer_count; f32 cell_size; s32 texture_base; f32 f20; u8 p24[4]; f32 f28; f32 height;
    u8 p30[0x20]; s32 w50;
} S_3DFAD0;
typedef struct { u8 p0[0x68]; S_3DFAD0 *s; } M_3DFAD0;
typedef struct { u8 p0[0x140]; f32 x, y, z; } C_3DFAD0;
typedef struct { u8 p0[0x238]; f32 f238; f32 f23C; } G_3DFAD0;
__asm__(".extern D_L48_002412DC, 16");
extern s32 D_L48_002412DC;
__asm__(".extern D_L48_002424A8, 16");
extern u8 D_L48_002424A8;
extern G_3DFAD0 D_L48_00259500;
extern C_3DFAD0 D_L48_00249A00;
extern vu0_v4 D_L48_00249B40;
extern F2_3DFAD0 D_L48_00246A40[1];
__asm__(".extern D_L48_00246A40, 8");
extern F2_3DFAD0 D_L48_00246A60[1];
__asm__(".extern D_L48_00246A60, 8");
extern f32 D_L48_002469B0[2];
__asm__(".extern D_L48_002469B0, 8");
extern f32 D_L48_002469C0[2];
__asm__(".extern D_L48_002469C0, 8");
extern f32 D_L48_00246A10[2];
__asm__(".extern D_L48_00246A10, 8");
extern f32 D_L48_00246A20[2];
__asm__(".extern D_L48_00246A20, 8");
extern f32 D_L48_00246A30[2];
__asm__(".extern D_L48_00246A30, 8");
extern F3_3DFAD0 D_L48_003973A0[];
extern s32 D_L48_00249330[] __attribute__((section(".sdata")));
extern F2_3DFAD0 D_L48_00249310[1];
extern F2_3DFAD0 D_L48_00397B30[];
extern f32 D_L48_00397460[][2];
extern f32 D_L48_00397640[];
extern F3_3DFAD0 D_L48_00397730[];
extern s32 D_L48_00397A30[];
extern F2_3DFAD0 D_L48_00397BB0[];
extern void func_003A9440(s32, unsigned long);
extern long func_L39_00589890(s32);
extern void func_0038C750(void);
extern void func_L02_00326FC0(void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038CC88(void *, void *, s32);
extern void func_003D3A24(s32, void *, void *, void *, s32);
extern s32 func_0038DBD8(u32, u32, f32);

/* from func_L02_00327038 (src/levels/shared/L02_00326C90.c), the same routine in 18 single-player levels */
/* water_plane_draw_sewers: draw callback of the sewers' water plane (from func_L02_00327038, shared by 18 single-player levels): a strip of 6 quads in front of the camera, then up to pVar +0x14 layers of a 60-vertex disc around the camera,
 * textured by layer (+0x1C + 100 + j) and scrolled by D_L48_00249310, fading with the camera's height above the plane. Does nothing in level 5.
 * @param moby the plane */
void func_L48_003DFAD0(M_3DFAD0 *moby) {
    S_3DFAD0 *pvars;
    vu0_v4 t;
    vu0_v4 forward;
    vu0_v4 side;
    vu0_v4 corners[4];
    vu0_v4 near_edge;
    vu0_v4 far_edge;
    vu0_v4 skew;
    u32 color0;
    u32 color1;
    f32 *layer_scales;
    F2_3DFAD0 *corner_offsets;
    F2_3DFAD0 *scroll;
    f32 (*grid)[2];
    f32 saved_fog_far;
    f32 saved_fog_near;
    f32 height_dist;
    f32 size;
    f32 cell_size;
    f32 lift;
    f32 layer_alpha;
    f32 f;
    f32 uv_scale;
    f32 xy_scale;
    s32 i;
    s32 layer;
    s32 vertex;

    if (D_L48_002412DC == 5) return;
    saved_fog_near = D_L48_00259500.f238;
    saved_fog_far = D_L48_00259500.f23C;
    pvars = moby->s;
    if (D_L48_002424A8 == 0) {
        D_L48_00259500.f238 = 255.0f;
        D_L48_00259500.f23C = 249.9f;
    }
    func_003A9440(0x42, 0x3200000044UL);
    func_003A9440(8, 0);
    func_003A9440(0x14, 0xFF9000000260UL);
    if (pvars->b3 & 0x80) {
        func_003A9440(0x47, 0x5310B);
    } else {
        func_003A9440(0x47, 0x513F1);
    }
    func_003A9440(6, func_L39_00589890(0x16));
    func_0038C750();
    func_L02_00326FC0(&forward, &side);
    corner_offsets = D_L48_00246A40;
    if (D_L48_00249A00.z - pvars->f20 > 200.0f) {
        corner_offsets = D_L48_00246A60;
    }
    for (i = 0; i < 4; i++) {
        func_0038CE20(&corners[i], &forward, corner_offsets[i].x);
        func_0038CE20(&t, &side, corner_offsets[i].y);
        if (i & 1) {
            func_0038CE20(&skew, &forward, pvars->f28);
            vec_add_ab(&t, &skew, &t);
        }
        vec_add_ab(&corners[i], &corners[i], &t);
    }
    for (i = 0; i < 4; i++) {
        vec_add_ab(&corners[i], &corners[i], &D_L48_00249B40);
        corners[i].z = pvars->height;
    }
    vec_sub_ba(&near_edge, &corners[1], &corners[0]);
    vec_sub_ab(&far_edge, &corners[3], &corners[2]);
    for (i = 0; i < 12; i += 2) {
        f = i;
        f /= 10.0f;
        func_0038CE20(&t, &near_edge, f);
        vec_add_ab(&t, &t, &corners[0]);
        func_0038CC88(&D_L48_003973A0[i], &t, 12);
        func_0038CE20(&t, &far_edge, f);
        vec_add_ab(&t, &t, &corners[2]);
        func_0038CC88(&D_L48_003973A0[i + 1], &t, 12);
    }
    func_003D3A24(12, D_L48_003973A0, D_L48_00249330, D_L48_00397B30, 1);
    color0 = (pvars->col0[3] << 24) | (pvars->col0[2] << 16) | (pvars->col0[1] << 8) | pvars->col0[0];
    color1 = (pvars->col1[3] << 24) | (pvars->col1[2] << 16) | (pvars->col1[1] << 8) | pvars->col1[0];
    if (pvars->w10 != 0 && pvars->layer_count >= 3) {
        layer_scales = D_L48_002469C0;
    } else {
        layer_scales = D_L48_002469B0;
    }
    if (pvars->w10 != 0) {
        func_003A9440(6, func_L39_00589890(pvars->texture_base + 100));
    } else {
        func_003A9440(0x42, 0x8000000048UL);
    }
    func_003A9440(8, 0);
    func_003A9440(0x14, 0xFF9000000260UL);
    func_003A9440(0x47, 0x513F1);
    height_dist = fabs_asm(D_L48_00249A00.z - pvars->height);
    cell_size = pvars->cell_size;
    size = cell_size * 2.5f;
    if (height_dist < 10.0f) {
        height_dist = 10.0f;
    }
    if (pvars->b3 & 0x80) {
        lift = height_dist * cell_size * 2e-5f * 1.05f;
        if (lift < 0.15f) lift = 0.15f;
    } else {
        lift = height_dist * cell_size * 2e-5f;
        if (lift < 0.125f) lift = 0.125f;
    }
    if (D_L48_00249A00.z < pvars->height) {
        lift = -lift;
    }
    for (layer = 0; layer < pvars->layer_count; layer++) {
        if (D_L48_00246A10[layer] < height_dist) continue;
        layer_alpha = (1.0f - height_dist / D_L48_00246A10[layer]) * D_L48_00246A20[layer];
        if (1.0f < layer_alpha) {
            layer_alpha = 1.0f;
        } else if (layer_alpha < 0.0f) {
            layer_alpha = 0.0f;
        }
        color1 = (color1 & 0xFFFFFF) | ((s32)(pvars->col1[3] * layer_alpha) << 24);
        if (pvars->w10 != 0 && (layer & 1)) {
            ((u8 *)&color0)[3] = 0;
            ((u8 *)&color1)[3] = 0;
        } else {
            ((u8 *)&color0)[3] = pvars->col0[3];
            ((u8 *)&color1)[3] = pvars->col1[3];
        }
        if (pvars->w10 != 0) {
            /* With layer textures on, the unpaired last layer of an odd count is not drawn. */
            if ((pvars->layer_count & 1) && layer == pvars->layer_count - 1) continue;
            if (layer & 1) {
                if (pvars->w50 != 0) {
                    func_003A9440(0x42, 0x8000000051UL);
                } else {
                    func_003A9440(0x42, 0x8000000058UL);
                }
            } else {
                func_003A9440(0x42, 0x800000006AUL);
            }
        } else {
            func_003A9440(6, func_L39_00589890(pvars->texture_base + 100 + layer));
        }
        uv_scale = layer_scales[layer] / size;
        xy_scale = D_L48_00246A30[layer];
        scroll = &D_L48_00249310[layer];
        grid = D_L48_00397460;
        for (vertex = 0; vertex < 60; vertex++) {
            s32 vertex_color = func_0038DBD8(color1, color0, D_L48_00397640[vertex] * layer_alpha);
            f32 x = grid[vertex][0];
            f32 y = grid[vertex][1];
            D_L48_00397A30[vertex] = vertex_color;
            D_L48_00397BB0[vertex].x = x * uv_scale + scroll->x;
            D_L48_00397BB0[vertex].y = y * uv_scale + scroll->y;
            D_L48_00397730[vertex].x = x * xy_scale + D_L48_00249A00.x;
            D_L48_00397730[vertex].y = y * xy_scale + D_L48_00249A00.y;
            D_L48_00397730[vertex].z = pvars->height + lift;
        }
        func_003D3A24(60, D_L48_00397730, D_L48_00397A30, D_L48_00397BB0, 1);
    }
    D_L48_00259500.f238 = saved_fog_near;
    D_L48_00259500.f23C = saved_fog_far;
    func_003A9440(0x47, 0x5360B);
}
/* localdecomp:end func_L48_003DFAD0 */
