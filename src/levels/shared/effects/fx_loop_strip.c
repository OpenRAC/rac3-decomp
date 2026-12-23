#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e29c0.h"

/* localdecomp:start func_L01_00409598 */
/* Passes its ten arguments on to `teleport_fade_spawn` and returns its result. */
s32 teleport_fade_start(s32 a, s32 b, s32 c, u8 d, s32 e, s32 f, s32 g, s32 h, s32 i, s32 j) {
    extern void *teleport_fade_spawn(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
    return teleport_fade_spawn(a, b, c, d, e, f, g, h, i, j);
}
/* localdecomp:end func_L01_00409598 */

/* localdecomp:start func_L01_004095C8 */
typedef s32 (*Fn004071B0)(s32, s32, s32, s32, s32);
extern s32 class_vtable_get(s32, s32, s32);
/* Calls the first function of class 7721's interface table with the five arguments and returns
   its result, or 0 when the class has none. */
s32 materialize_fx_spawn_via_class(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0) {
    Fn004071B0 *f = class_vtable_get(7721, 0, 4);
    if (f == 0) {
        return 0;
    }
    return (*f)(a0, a1, a2, a3, t0);
}
/* localdecomp:end func_L01_004095C8 */

/* localdecomp:start func_L01_00409658 */
#include "vu0.h"

typedef struct {
    vu0_q pos[4];
    s32 color[4];
    f32 uv[4][2];
    u8 data[32];
} RibbonQuad;

extern vu0_v4 camera_position;

/* Draws a camera-facing ribbon through the points as two strips, a core of half-width
   points[i].w and a glow scale times as wide. When closed is set, the last quad joins back to
   the first. */
void fx_loop_strip(vu0_v4 *points, s32 texture, s32 texture2,
    s32 count, s32 color, s32 color2, s32 closed, f32 unused, f32 scale, f32 scroll) {
    extern void fx_quad_setup(void *, s32, s32, s32);
    extern void vec3_cross(void *, void *, void *);
    extern void vec_set_length(void *, void *, f32);
    extern void vec_scale(void *, void *, f32);
    extern void fx_quad_draw(void *, s32, s32);
    RibbonQuad core, glow;
    vu0_v4 normal, offset, camera, direction;
    vu0_q first[2], first2[2];
    vu0_v4 *p;
    f32 zero, start, end;
    s32 i;

    fx_quad_setup(&core, texture, 1, 128);
    *(s32 *)&core.uv[0][0] = 0;
    zero = core.uv[0][0];
    end = scroll + 1.0f;
    start = scroll + zero;
    core.color[3] = color;
    core.color[2] = color;
    core.color[1] = color;
    core.color[0] = color;
    *(s32 *)&core.uv[0][1] = 0;
    core.uv[1][1] = 1.0f;
    *(s32 *)&core.uv[2][1] = 0;
    core.uv[3][1] = 1.0f;
    core.uv[1][0] = start;
    core.uv[0][0] = start;
    core.uv[3][0] = end;
    core.uv[2][0] = end;
    fx_quad_setup(&glow, texture2, 1, 128);
    glow.color[3] = color2;
    glow.color[2] = color2;
    glow.color[1] = color2;
    glow.color[0] = color2;
    glow.uv[0][1] = zero;
    glow.uv[1][1] = 1.0f;
    glow.uv[2][1] = zero;
    glow.uv[3][1] = 1.0f;
    glow.uv[1][0] = start;
    glow.uv[0][0] = start;
    glow.uv[3][0] = end;
    glow.uv[2][0] = end;
    vec_sub_ab(&camera, &points[0], &camera_position);
    vec_sub_ab(&direction, &points[1], &points[0]);
    vec3_cross(&normal, &direction, &camera);
    vec_set_length(&offset, &normal, points[0].w);
    vec_add_ba(&core.pos[0], &points[0], &offset);
    vec_sub_ab(&core.pos[1], &points[0], &offset);
    first[0] = core.pos[0];
    first[1] = core.pos[1];
    vec_scale(&offset, &offset, scale);
    vec_add_ba(&glow.pos[0], &points[0], &offset);
    vec_sub_ab(&glow.pos[1], &points[0], &offset);
    first2[0] = glow.pos[0];
    first2[1] = glow.pos[1];
    for (i = 1; i < count; i++) {
        p = &points[i];
        if (i >= count - 1 && closed == 0) continue;
        {
            vec_sub_ab(&camera, p, &camera_position);
            vec_sub_ab(&direction, p, p - 1);
            vec3_cross(&normal, &direction, &camera);
            vec_set_length(&offset, &normal, p->w);
            vec_add_ba(&core.pos[2], p, &offset);
            vec_sub_ab(&core.pos[3], p, &offset);
            vec_scale(&offset, &offset, scale);
            vec_add_ba(&glow.pos[2], p, &offset);
            vec_sub_ab(&glow.pos[3], p, &offset);
            if (i == count - 1) {
                core.pos[2] = first[0]; core.pos[3] = first[1];
                glow.pos[2] = first2[0]; glow.pos[3] = first2[1];
            }
            fx_quad_draw(&core, 0, 0);
            fx_quad_draw(&glow, 0, 0);
            core.pos[0] = core.pos[2]; core.pos[1] = core.pos[3];
            glow.pos[0] = glow.pos[2]; glow.pos[1] = glow.pos[3];
        }
    }
}
/* localdecomp:end func_L01_00409658 */
