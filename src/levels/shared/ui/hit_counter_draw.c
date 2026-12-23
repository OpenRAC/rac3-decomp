#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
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
} HitCounterRingUv;

extern f32 camera_yaw_thran[];
extern f32 hit_counter_ring_scale;
extern f32 hit_counter_ring_height;
extern f32 hit_counter_ring_scroll;
extern f32 hit_counter_pulse_phase;
__asm__(".extern D_L19_001DD72C, 4");
__asm__(".extern D_L19_001DD730, 4");
__asm__(".extern D_L19_001DD734, 4");
__asm__(".extern D_L19_001DD738, 4");
__asm__(".extern D_L19_001DD6C8, 4");
__asm__(".extern D_L19_001DD708, 4");
extern s32 hit_counter_ring_quad_indices[4][4] __attribute__((section(".sdata")));
extern s32 hit_counter_ring_colours[] __attribute__((section(".sdata")));
extern vu0_v4 hit_counter_ring_corners[];
extern HitCounterRingUv hit_counter_ring_uvs[];

extern void mat3_from_euler_vu0(void *, void *);
extern long fx_tex0(s32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_scale(void *, void *, f32);
extern void fx_quad_draw(void *, void *, s32);

/* Draw callback for the object: a box-like ring of four textured quads turned with the camera's
   yaw, with a scrolling texture, plus one quad that grows and fades out in a loop. The fade
   value at pvars +0x24 scales the width. */
void hit_counter_draw(u8 *moby) {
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
    angles.z = camera_yaw_thran[0];
    mat3_from_euler_vu0(rotation, &angles);

    hit_counter_ring_scroll += 0.01f;
    if (hit_counter_ring_scroll > 1.0f) {
        hit_counter_ring_scroll -= 1.0f;
    }
    hit_counter_pulse_phase += 0.02f;
    if (hit_counter_pulse_phase > 1.0f) {
        hit_counter_pulse_phase = 0.0f;
    }

    quad.x80 = 1;
    quad.x88 = 0x4000000044L;
    quad.x70 = 0;
    quad.tex = fx_tex0(0x18);
    for (i = 0; i < 4; i++) {
        vec_rotate_by_matrix(&corners[0], &hit_counter_ring_corners[hit_counter_ring_quad_indices[i][0]], rotation);
        vec_rotate_by_matrix(&corners[1], &hit_counter_ring_corners[hit_counter_ring_quad_indices[i][1]], rotation);
        vec_rotate_by_matrix(&corners[2], &hit_counter_ring_corners[hit_counter_ring_quad_indices[i][2]], rotation);
        vec_rotate_by_matrix(&corners[3], &hit_counter_ring_corners[hit_counter_ring_quad_indices[i][3]], rotation);
        for (j = 0; j < 4; j++) {
            vec_scale(&corners[j], &corners[j], hit_counter_ring_scale);
        }
        quad.corner[0].x = *(f32 *)(moby + 0x10) + corners[0].x * *(f32 *)(pvars + 0x24);
        quad.corner[0].y = *(f32 *)(moby + 0x14) + corners[0].y * *(f32 *)(pvars + 0x24);
        quad.corner[0].z = *(f32 *)(moby + 0x18) + corners[0].z - 1.0f + hit_counter_ring_height;
        quad.corner[1].x = *(f32 *)(moby + 0x10) + corners[1].x * *(f32 *)(pvars + 0x24);
        quad.corner[1].y = *(f32 *)(moby + 0x14) + corners[1].y * *(f32 *)(pvars + 0x24);
        quad.corner[1].z = *(f32 *)(moby + 0x18) + corners[1].z - 1.0f + hit_counter_ring_height;
        quad.corner[2].x = *(f32 *)(moby + 0x10) + corners[2].x * *(f32 *)(pvars + 0x24);
        quad.corner[2].y = *(f32 *)(moby + 0x14) + corners[2].y * *(f32 *)(pvars + 0x24);
        quad.corner[2].z = *(f32 *)(moby + 0x18) + corners[2].z - 1.0f + hit_counter_ring_height;
        quad.corner[3].x = *(f32 *)(moby + 0x10) + corners[3].x * *(f32 *)(pvars + 0x24);
        quad.corner[3].y = *(f32 *)(moby + 0x14) + corners[3].y * *(f32 *)(pvars + 0x24);
        quad.corner[3].z = *(f32 *)(moby + 0x18) + corners[3].z - 1.0f + hit_counter_ring_height;
        quad.colour[0] = hit_counter_ring_colours[hit_counter_ring_quad_indices[i][0]];
        quad.colour[1] = hit_counter_ring_colours[hit_counter_ring_quad_indices[i][1]];
        quad.colour[2] = hit_counter_ring_colours[hit_counter_ring_quad_indices[i][2]];
        quad.colour[3] = hit_counter_ring_colours[hit_counter_ring_quad_indices[i][3]];
        quad.uv[0][0] = hit_counter_ring_uvs[hit_counter_ring_quad_indices[i][0]].u;
        quad.uv[0][1] = hit_counter_ring_uvs[hit_counter_ring_quad_indices[i][0]].v + hit_counter_ring_scroll;
        quad.uv[1][0] = hit_counter_ring_uvs[hit_counter_ring_quad_indices[i][1]].u;
        quad.uv[1][1] = hit_counter_ring_uvs[hit_counter_ring_quad_indices[i][1]].v + hit_counter_ring_scroll;
        quad.uv[2][0] = hit_counter_ring_uvs[hit_counter_ring_quad_indices[i][2]].u;
        quad.uv[2][1] = hit_counter_ring_uvs[hit_counter_ring_quad_indices[i][2]].v + hit_counter_ring_scroll;
        quad.uv[3][0] = hit_counter_ring_uvs[hit_counter_ring_quad_indices[i][3]].u;
        quad.uv[3][1] = hit_counter_ring_uvs[hit_counter_ring_quad_indices[i][3]].v + hit_counter_ring_scroll;
        fx_quad_draw(&quad, 0, 1);
    }

    /* The second effect: one quad that expands with the phase, its alpha falling as 1 - phase
       squared. */
    quad.tex = fx_tex0(0x1B);
    phase = hit_counter_pulse_phase;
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
        vec_rotate_by_matrix(&corners[0], &local_corners[0], rotation);
        vec_rotate_by_matrix(&corners[1], &local_corners[1], rotation);
        vec_rotate_by_matrix(&corners[2], &local_corners[2], rotation);
        vec_rotate_by_matrix(&corners[3], &local_corners[3], rotation);
    }
    for (k = 0; k < 4; k++) {
        vec_scale(&corners[k], &corners[k], hit_counter_ring_scale);
    }
    colour = ((s32)((1.0f - hit_counter_pulse_phase * hit_counter_pulse_phase) * 255.0f) << 24) | 0x204080;
    quad.corner[0].x = *(f32 *)(moby + 0x10) + corners[0].x;
    quad.corner[0].y = *(f32 *)(moby + 0x14) + corners[0].y;
    quad.corner[0].z = *(f32 *)(moby + 0x18) + corners[0].z - 1.0f + hit_counter_ring_height;
    quad.corner[1].x = *(f32 *)(moby + 0x10) + corners[1].x;
    quad.corner[1].y = *(f32 *)(moby + 0x14) + corners[1].y;
    quad.corner[1].z = *(f32 *)(moby + 0x18) + corners[1].z - 1.0f + hit_counter_ring_height;
    quad.corner[2].x = *(f32 *)(moby + 0x10) + corners[2].x;
    quad.corner[2].y = *(f32 *)(moby + 0x14) + corners[2].y;
    quad.corner[2].z = *(f32 *)(moby + 0x18) + corners[2].z - 1.0f + hit_counter_ring_height;
    quad.corner[3].x = *(f32 *)(moby + 0x10) + corners[3].x;
    quad.corner[3].y = *(f32 *)(moby + 0x14) + corners[3].y;
    quad.corner[3].z = *(f32 *)(moby + 0x18) + corners[3].z - 1.0f + hit_counter_ring_height;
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
    fx_quad_draw(&quad, 0, 1);
}
/* localdecomp:end func_L19_003557B0 */
