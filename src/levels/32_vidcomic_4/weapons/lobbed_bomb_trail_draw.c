#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L32_003B3A20 */
extern f32 lobbed_bomb_trail_half_width;
__asm__(".extern D_L32_001DED40, 4");
extern s32 lobbed_bomb_trail_widest_point;
__asm__(".extern D_L32_001DED48, 4");
extern f32 lobbed_bomb_trail_u_left;
__asm__(".extern D_L32_001DED38, 4");
extern f32 lobbed_bomb_trail_u_right;
extern s32 lobbed_bomb_trail_color_flagged;
__asm__(".extern D_L32_001DED1C, 4");
extern s32 lobbed_bomb_trail_color_plain;
__asm__(".extern D_L32_001DED20, 4");
extern s32 lobbed_bomb_trail_color_fade_start;
__asm__(".extern D_L32_001DED4C, 4");
extern s32 lobbed_bomb_trail_color_tail;
__asm__(".extern D_L32_001DED18, 4");
extern f32 lobbed_bomb_trail_v_scale;
__asm__(".extern D_L32_001DED28, 4");
extern f32 lobbed_bomb_trail_vertices[];
extern s32 lobbed_bomb_trail_vertex_colors[];
extern f32 lobbed_bomb_trail_uvs[];
extern f32 lerp(f32, f32, f32);
extern s32 colour_lerp(s32, s32, f32);
extern void vec3_cross(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void fx_strip(s32, void *, void *, void *, s32);
extern void lobbed_bomb_arc_point(void *arg0, void *arg1, f32 arg2, f32 arg3, f32 *arg4);

typedef struct {
    u8 pad0[0x34];
    f32 f34;
    f32 f38;
    f32 f3C;
    s32 f40;
    f32 f44;
    f32 f48;
} LobbedBombTrailVars;

/* Draws the projectile's trail: a 16-point ribbon along the last stretch of its arc, tapering
   round at the head, with a color that fades along it and a scrolling texture. */
void lobbed_bomb_trail_draw(u8 *moby) {
    LobbedBombTrailVars *pvars = *(LobbedBombTrailVars **)(moby + 0x68);
    vu0_v4 points[16];
    vu0_v4 up;
    vu0_v4 diff;
    vu0_v4 side;
    f32 t;
    f32 tail_t;
    f32 previous_t;
    f32 half_width;
    f32 along;
    f32 f;
    f32 fi;
    f32 a;
    s32 i;
    s32 n;
    s32 m;
    s32 k;
    s32 end_color;
    s32 color;

    tail_t = pvars->f34 - pvars->f3C;
    tail_t = (tail_t < 0.0f) ? 0.0f : tail_t;
    previous_t = -1.0f;
    for (i = 0; i < 16; i++) {
        t = lerp(tail_t, pvars->f34, (f32)i / 15.0f);
        lobbed_bomb_arc_point(moby, &points[i], previous_t, fabs_asm(pvars->f34 - tail_t) * 0.03125f, &t);
        previous_t = t;
    }
    qzero(&up);
    up.y = 1.0f;
    for (i = 0, k = 0; i < 16; k += 6, i++) {
        fi = (f32)i;
        along = fi / 15.0f;
        n = lobbed_bomb_trail_widest_point;
        if (i < n) {
            half_width = lobbed_bomb_trail_half_width * fi / (f32)n;
        } else {
            f = (f32)(i - n) / (f32)(15 - n);
            half_width = lobbed_bomb_trail_half_width * sqrt_asm(1.0f - f * f);
        }
        if (i > 0) {
            vec_sub_ab(&diff, &points[i], &points[i - 1]);
        } else {
            vec_sub_ab(&diff, &points[1], &points[0]);
        }
        vec3_cross(&side, &diff, &up);
        vec_set_length(&side, &side, half_width);
        lobbed_bomb_trail_vertices[k] = points[i].x + side.x;
        lobbed_bomb_trail_vertices[k + 1] = points[i].y + side.y;
        lobbed_bomb_trail_vertices[k + 2] = points[i].z + side.z;
        lobbed_bomb_trail_vertices[k + 3] = points[i].x - side.x;
        lobbed_bomb_trail_vertices[k + 4] = points[i].y - side.y;
        lobbed_bomb_trail_vertices[k + 5] = points[i].z - side.z;
        if (pvars->f40 != 0) {
            end_color = lobbed_bomb_trail_color_flagged;
        } else {
            end_color = lobbed_bomb_trail_color_plain;
        }
        m = lobbed_bomb_trail_color_fade_start;
        a = (f32)(i - m) / (f32)(16 - m);
        color = colour_lerp(lobbed_bomb_trail_color_tail, end_color, (a < 0.0f) ? 0.0f : a);
        lobbed_bomb_trail_vertex_colors[i * 2] = color;
        lobbed_bomb_trail_vertex_colors[i * 2 + 1] = color;
        lobbed_bomb_trail_uvs[i * 4] = lobbed_bomb_trail_u_left;
        lobbed_bomb_trail_uvs[i * 4 + 2] = lobbed_bomb_trail_u_right;
        lobbed_bomb_trail_uvs[i * 4 + 1] = lobbed_bomb_trail_uvs[i * 4 + 3] = pvars->f48 + lobbed_bomb_trail_v_scale * along;
    }
    fx_strip(0x20, lobbed_bomb_trail_vertices, lobbed_bomb_trail_vertex_colors, lobbed_bomb_trail_uvs, 1);
}
/* localdecomp:end func_L32_003B3A20 */

/* localdecomp:start func_L32_003B3D88 */
extern f32 lobbed_bomb_offset_trail_half_width;
__asm__(".extern D_L32_001DED44, 4");
extern s32 lobbed_bomb_trail_widest_point;
__asm__(".extern D_L32_001DED48, 4");
extern f32 lobbed_bomb_offset_trail_y_offset;
__asm__(".extern D_L32_001DECE8, 4");
extern s32 lobbed_bomb_trail_color_flagged;
__asm__(".extern D_L32_001DED1C, 4");
extern s32 lobbed_bomb_trail_color_plain;
__asm__(".extern D_L32_001DED20, 4");
extern s32 lobbed_bomb_trail_color_fade_start;
__asm__(".extern D_L32_001DED4C, 4");
extern s32 lobbed_bomb_trail_color_tail;
__asm__(".extern D_L32_001DED18, 4");
extern f32 lobbed_bomb_trail_v_scale;
__asm__(".extern D_L32_001DED28, 4");
extern f32 lobbed_bomb_offset_trail_vertices[];
extern s32 lobbed_bomb_trail_vertex_colors[];
extern f32 lobbed_bomb_offset_trail_uvs[];
extern f32 lerp(f32, f32, f32);
extern s32 colour_lerp(s32, s32, f32);
extern void vec3_cross(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void fx_strip(s32, void *, void *, void *, s32);
extern void lobbed_bomb_arc_point(void *arg0, void *arg1, f32 arg2, f32 arg3, f32 *arg4);

typedef struct {
    u8 pad0[0x34];
    f32 f34;
    f32 f38;
    f32 f3C;
    s32 f40;
} LobbedBombOffsetTrailVars;

/* Draws a second ribbon along the projectile's trail, offset in y by `lobbed_bomb_offset_trail_y_offset`, with its
   own width and texture coordinates that do not scroll. */
void lobbed_bomb_offset_trail_draw(u8 *moby) {
    LobbedBombOffsetTrailVars *pvars = *(LobbedBombOffsetTrailVars **)(moby + 0x68);
    vu0_v4 points[16];
    vu0_v4 up;
    vu0_v4 diff;
    vu0_v4 side;
    f32 t;
    f32 tail_t;
    f32 previous_t;
    f32 half_width;
    f32 along;
    f32 f;
    f32 fi;
    f32 a;
    s32 i;
    s32 n;
    s32 m;
    s32 k;
    s32 end_color;
    s32 color;

    tail_t = pvars->f34 - pvars->f3C;
    tail_t = (tail_t < 0.0f) ? 0.0f : tail_t;
    previous_t = -1.0f;
    for (i = 0; i < 16; i++) {
        t = lerp(tail_t, pvars->f34, (f32)i / 15.0f);
        lobbed_bomb_arc_point(moby, &points[i], previous_t, fabs_asm(pvars->f34 - tail_t) * 0.03125f, &t);
        previous_t = t;
    }
    qzero(&up);
    up.y = 1.0f;
    for (i = 0, k = 0; i < 16; k += 6, i++) {
        fi = (f32)i;
        along = fi / 15.0f;
        n = lobbed_bomb_trail_widest_point;
        if (i < n) {
            half_width = lobbed_bomb_offset_trail_half_width * fi / (f32)n;
        } else {
            f = (f32)(i - n) / (f32)(15 - n);
            half_width = lobbed_bomb_offset_trail_half_width * sqrt_asm(1.0f - f * f);
        }
        if (i > 0) {
            vec_sub_ab(&diff, &points[i], &points[i - 1]);
        } else {
            vec_sub_ab(&diff, &points[1], &points[0]);
        }
        vec3_cross(&side, &diff, &up);
        vec_set_length(&side, &side, half_width);
        lobbed_bomb_offset_trail_vertices[k] = points[i].x + side.x;
        lobbed_bomb_offset_trail_vertices[k + 1] = points[i].y + side.y + lobbed_bomb_offset_trail_y_offset;
        lobbed_bomb_offset_trail_vertices[k + 2] = points[i].z + side.z;
        lobbed_bomb_offset_trail_vertices[k + 3] = points[i].x - side.x;
        lobbed_bomb_offset_trail_vertices[k + 4] = points[i].y - side.y + lobbed_bomb_offset_trail_y_offset;
        lobbed_bomb_offset_trail_vertices[k + 5] = points[i].z - side.z;
        if (pvars->f40 != 0) {
            end_color = lobbed_bomb_trail_color_flagged;
        } else {
            end_color = lobbed_bomb_trail_color_plain;
        }
        m = lobbed_bomb_trail_color_fade_start;
        a = (f32)(i - m) / (f32)(16 - m);
        color = colour_lerp(lobbed_bomb_trail_color_tail, end_color, (a < 0.0f) ? 0.0f : a);
        lobbed_bomb_trail_vertex_colors[i * 2] = color;
        lobbed_bomb_trail_vertex_colors[i * 2 + 1] = color;
        lobbed_bomb_offset_trail_uvs[i * 4] = 0.0f;
        lobbed_bomb_offset_trail_uvs[i * 4 + 3] = lobbed_bomb_trail_v_scale * along;
        lobbed_bomb_offset_trail_uvs[i * 4 + 2] = 1.0f;
        lobbed_bomb_offset_trail_uvs[i * 4 + 1] = lobbed_bomb_trail_v_scale * along;
    }
    fx_strip(0x20, lobbed_bomb_offset_trail_vertices, lobbed_bomb_trail_vertex_colors, lobbed_bomb_offset_trail_uvs, 1);
}
/* localdecomp:end func_L32_003B3D88 */
