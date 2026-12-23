#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_00408C98 */
typedef int Q_00408C98 __attribute__((mode(TI)));
typedef struct {
    Q_00408C98 vertex[4];
    s32 color[4];
    f32 uv[4][2];
    unsigned long tag, texture, mode, clamp;
} TrailRibbonPacket;
extern s32 trail_ribbon_alpha_blend_b;
extern s32 trail_ribbon_alpha_blend_d;
extern f32 trail_ribbon_uv_u;
extern f32 trail_ribbon_uv_v[] __attribute__((section(".sdata")));
/* Draws a trail: a textured ribbon whose cross-section (vertices) is placed at past positions
   and rotations kept in a ring buffer, walking back from index and blending from color0 to
   color1. */
void fx_trail(Q_00408C98 *vertices, s32 count, Q_00408C98 *positions,
    Q_00408C98 *rotations, s32 index, s32 steps, s32 color0, s32 color1, s32 tex, f32 start)
{
    extern s32 colour_lerp(s32, s32, f32);
    extern unsigned long fx_tex0(s32);
    extern void mat4_from_quat_frontbin(void *, void *);
    extern void vec4_transform(void *, void *, void *);
    extern void fx_quad_draw(void *, s32, s32);
    TrailRibbonPacket packets[32];
    Q_00408C98 matrix[4];
    Q_00408C98 *v;
    s32 slot;
    s32 i, j, k;
    s32 idx;
    s32 next;
    s32 color;
    s32 first_color;
    f32 step, t;
    if (steps < 2) return;
    step = 1.0f / (steps - 1);
    t = step * start;
    slot = 2;
    first_color = colour_lerp(color0, color1, step);
    for (i = 0; i < (count >> 1); i = next) {
        packets[i].texture = fx_tex0(tex);
        next = i + 1;
        packets[i].color[1] = first_color;
        packets[i].mode = 0xFF9000000260;
        packets[i].tag = 5;
        packets[i].color[0] = first_color;
        packets[i].clamp = ((unsigned long)trail_ribbon_alpha_blend_b << 2) |
            ((unsigned long)trail_ribbon_alpha_blend_d << 6) | 0x8000000000;
        { s32 u; for (u = 0; u < 4; u++) {
            packets[i].uv[u][0] = (&trail_ribbon_uv_u)[u * 2];
            packets[i].uv[u][1] = trail_ribbon_uv_v[u * 2];
        } }
    }
    idx = index;
    mat4_from_quat_frontbin(&rotations[idx], matrix);
    matrix[3] = positions[idx];
    ((f32 *)&matrix[3])[3] = 1.0f;
    for (i = 0; i < count; i++)
        vec4_transform(&packets[i >> 1].vertex[i & 1], &vertices[i], matrix);
    for (i = 1; i < steps; i++) {
        idx = (idx + steps - 1) % steps;
        mat4_from_quat_frontbin(&rotations[idx], matrix);
        matrix[3] = positions[idx];
        ((f32 *)&matrix[3])[3] = 1.0f;
        color = colour_lerp(color0, color1, t);
        t += step;
        if (t > 1.0f) t = 1.0f;
        for (j = 0; j < count; j++) {
            s32 n = slot + (j & 1);
            vec4_transform(&packets[j >> 1].vertex[n], &vertices[j], matrix);
            packets[j >> 1].color[n] = color;
        }
        slot = (slot + 2) % 4;
        { s32 q; for (q = 0; q < (count >> 1); q++)
            fx_quad_draw(&packets[q], 0, 1); }
    }
}
/* localdecomp:end func_L01_00408C98 */

LINKER_REMNANT("asm/levels", func_L01_00409058);
