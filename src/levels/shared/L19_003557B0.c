#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L19_003557B0 */
typedef struct {
    vu0_v4 corner[4];
    s32 colour[4];
    f32 uv[4][2];
    long x70, tex, x80, x88;
} QuadPacket;

typedef struct {
    f32 u, v;
} UV_003557B0;

extern f32 D_L19_001E2098[];
extern f32 D_L19_001DD72C;
extern f32 D_L19_001DD730;
extern f32 D_L19_001DD734;
extern f32 D_L19_001DD738;
__asm__(".extern D_L19_001DD72C, 4");
__asm__(".extern D_L19_001DD730, 4");
__asm__(".extern D_L19_001DD734, 4");
__asm__(".extern D_L19_001DD738, 4");
__asm__(".extern D_L19_001DD6C8, 4");
__asm__(".extern D_L19_001DD708, 4");
extern s32 D_L19_001DD6C8[4][4] __attribute__((section(".sdata")));
extern s32 D_L19_001DD708[] __attribute__((section(".sdata")));
extern vu0_v4 D_L19_002B5750[];
extern UV_003557B0 D_L19_002B57E0[];

extern void func_0038D308(void *, void *);
extern long func_00389598(s32);
extern void func_0038D000(void *, void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_003D2DA0(void *, void *, s32);

/* Draw callback for the object: a box-like ring of four textured quads turned with the camera's
   yaw, with a scrolling texture, plus one quad that grows and fades out in a loop. The fade
   value at pvars +0x24 scales the width. */
void func_L19_003557B0(u8 *moby) {
    vu0_v4 rotation[3];
    vu0_v4 angles;
    QuadPacket quad;
    vu0_v4 corners[4];
    u8 *pvars;
    s32 i;
    s32 j;
    s32 k;
    f32 phase;
    f32 low_edge;
    f32 high_edge;
    f32 z0;
    f32 z1;
    s32 colour;

    pvars = *(u8 **)(moby + 0x68);
    angles.x = 0.0f;
    angles.y = 0.0f;
    angles.z = D_L19_001E2098[0];
    func_0038D308(rotation, &angles);

    D_L19_001DD734 += 0.01f;
    if (D_L19_001DD734 > 1.0f) {
        D_L19_001DD734 -= 1.0f;
    }
    D_L19_001DD738 += 0.02f;
    if (D_L19_001DD738 > 1.0f) {
        D_L19_001DD738 = 0.0f;
    }

    quad.x80 = 1;
    quad.x88 = 0x4000000044L;
    quad.x70 = 0;
    quad.tex = func_00389598(0x18);
    for (i = 0; i < 4; i++) {
        func_0038D000(&corners[0], &D_L19_002B5750[D_L19_001DD6C8[i][0]], rotation);
        func_0038D000(&corners[1], &D_L19_002B5750[D_L19_001DD6C8[i][1]], rotation);
        func_0038D000(&corners[2], &D_L19_002B5750[D_L19_001DD6C8[i][2]], rotation);
        func_0038D000(&corners[3], &D_L19_002B5750[D_L19_001DD6C8[i][3]], rotation);
        for (j = 0; j < 4; j++) {
            func_0038CE20(&corners[j], &corners[j], D_L19_001DD72C);
        }
        quad.corner[0].x = *(f32 *)(moby + 0x10) + corners[0].x * *(f32 *)(pvars + 0x24);
        quad.corner[0].y = *(f32 *)(moby + 0x14) + corners[0].y * *(f32 *)(pvars + 0x24);
        quad.corner[0].z = *(f32 *)(moby + 0x18) + corners[0].z - 1.0f + D_L19_001DD730;
        quad.corner[1].x = *(f32 *)(moby + 0x10) + corners[1].x * *(f32 *)(pvars + 0x24);
        quad.corner[1].y = *(f32 *)(moby + 0x14) + corners[1].y * *(f32 *)(pvars + 0x24);
        quad.corner[1].z = *(f32 *)(moby + 0x18) + corners[1].z - 1.0f + D_L19_001DD730;
        quad.corner[2].x = *(f32 *)(moby + 0x10) + corners[2].x * *(f32 *)(pvars + 0x24);
        quad.corner[2].y = *(f32 *)(moby + 0x14) + corners[2].y * *(f32 *)(pvars + 0x24);
        quad.corner[2].z = *(f32 *)(moby + 0x18) + corners[2].z - 1.0f + D_L19_001DD730;
        quad.corner[3].x = *(f32 *)(moby + 0x10) + corners[3].x * *(f32 *)(pvars + 0x24);
        quad.corner[3].y = *(f32 *)(moby + 0x14) + corners[3].y * *(f32 *)(pvars + 0x24);
        quad.corner[3].z = *(f32 *)(moby + 0x18) + corners[3].z - 1.0f + D_L19_001DD730;
        quad.colour[0] = D_L19_001DD708[D_L19_001DD6C8[i][0]];
        quad.colour[1] = D_L19_001DD708[D_L19_001DD6C8[i][1]];
        quad.colour[2] = D_L19_001DD708[D_L19_001DD6C8[i][2]];
        quad.colour[3] = D_L19_001DD708[D_L19_001DD6C8[i][3]];
        quad.uv[0][0] = D_L19_002B57E0[D_L19_001DD6C8[i][0]].u;
        quad.uv[0][1] = D_L19_002B57E0[D_L19_001DD6C8[i][0]].v + D_L19_001DD734;
        quad.uv[1][0] = D_L19_002B57E0[D_L19_001DD6C8[i][1]].u;
        quad.uv[1][1] = D_L19_002B57E0[D_L19_001DD6C8[i][1]].v + D_L19_001DD734;
        quad.uv[2][0] = D_L19_002B57E0[D_L19_001DD6C8[i][2]].u;
        quad.uv[2][1] = D_L19_002B57E0[D_L19_001DD6C8[i][2]].v + D_L19_001DD734;
        quad.uv[3][0] = D_L19_002B57E0[D_L19_001DD6C8[i][3]].u;
        quad.uv[3][1] = D_L19_002B57E0[D_L19_001DD6C8[i][3]].v + D_L19_001DD734;
        func_003D2DA0(&quad, 0, 1);
    }

    /* The second effect: one quad that expands with the phase, its alpha falling as 1 - phase
       squared. */
    quad.tex = func_00389598(0x1B);
    phase = D_L19_001DD738;
    low_edge = -phase * 1.2f;
    high_edge = phase * 1.2f;
    z0 = phase * 1.4f + 1.1f;
    z1 = z0 - 0.2f;
    {
        vu0_v4 local_corners[4] = {
            { low_edge * *(f32 *)(pvars + 0x24), low_edge * *(f32 *)(pvars + 0x24), z0 },
            { high_edge * *(f32 *)(pvars + 0x24), low_edge * *(f32 *)(pvars + 0x24), z1 },
            { low_edge * *(f32 *)(pvars + 0x24), high_edge * *(f32 *)(pvars + 0x24), z0 },
            { high_edge * *(f32 *)(pvars + 0x24), high_edge * *(f32 *)(pvars + 0x24), z1 },
        };
        func_0038D000(&corners[0], &local_corners[0], rotation);
        func_0038D000(&corners[1], &local_corners[1], rotation);
        func_0038D000(&corners[2], &local_corners[2], rotation);
        func_0038D000(&corners[3], &local_corners[3], rotation);
    }
    for (k = 0; k < 4; k++) {
        func_0038CE20(&corners[k], &corners[k], D_L19_001DD72C);
    }
    colour = ((s32)((1.0f - D_L19_001DD738 * D_L19_001DD738) * 255.0f) << 24) | 0x204080;
    quad.corner[0].x = *(f32 *)(moby + 0x10) + corners[0].x;
    quad.corner[0].y = *(f32 *)(moby + 0x14) + corners[0].y;
    quad.corner[0].z = *(f32 *)(moby + 0x18) + corners[0].z - 1.0f + D_L19_001DD730;
    quad.corner[1].x = *(f32 *)(moby + 0x10) + corners[1].x;
    quad.corner[1].y = *(f32 *)(moby + 0x14) + corners[1].y;
    quad.corner[1].z = *(f32 *)(moby + 0x18) + corners[1].z - 1.0f + D_L19_001DD730;
    quad.corner[2].x = *(f32 *)(moby + 0x10) + corners[2].x;
    quad.corner[2].y = *(f32 *)(moby + 0x14) + corners[2].y;
    quad.corner[2].z = *(f32 *)(moby + 0x18) + corners[2].z - 1.0f + D_L19_001DD730;
    quad.corner[3].x = *(f32 *)(moby + 0x10) + corners[3].x;
    quad.corner[3].y = *(f32 *)(moby + 0x14) + corners[3].y;
    quad.corner[3].z = *(f32 *)(moby + 0x18) + corners[3].z - 1.0f + D_L19_001DD730;
    quad.colour[3] = colour;
    quad.colour[2] = colour;
    quad.colour[1] = colour;
    quad.colour[0] = colour;
    quad.uv[0][0] = 0.0f;
    quad.uv[0][1] = 0.0f;
    quad.uv[1][0] = 1.0f;
    quad.uv[1][1] = 0.0f;
    quad.uv[2][0] = 0.0f;
    quad.uv[2][1] = 1.0f;
    quad.uv[3][0] = 1.0f;
    quad.uv[3][1] = 1.0f;
    func_003D2DA0(&quad, 0, 1);
}
/* localdecomp:end func_L19_003557B0 */
