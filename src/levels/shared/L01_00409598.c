#include "common.h"

/* localdecomp:start func_L01_00409598 */
/* Passes its ten arguments on to func_L01_003CC9C8 and returns its result. */
s32 func_L01_00409598(s32 a, s32 b, s32 c, u8 d, s32 e, s32 f, s32 g, s32 h, s32 i, s32 j) {
    extern void *func_L01_003CC9C8(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
    return func_L01_003CC9C8(a, b, c, d, e, f, g, h, i, j);
}
/* localdecomp:end func_L01_00409598 */

/* localdecomp:start func_L01_004095C8 */
typedef s32 (*Fn004071B0)(s32, s32, s32, s32, s32);
extern s32 func_L01_0043B568(s32, s32, s32);
/* Calls the first function of class 7721's interface table with the five arguments and returns
   its result, or 0 when the class has none. */
s32 func_L01_004095C8(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0) {
    Fn004071B0 *f = func_L01_0043B568(7721, 0, 4);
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
} Packet_00409658;

extern vu0_v4 D_L01_001E29C0;

/* Draws a camera-facing ribbon through the points as two strips, a core of half-width
   points[i].w and a glow scale times as wide. When closed is set, the last quad joins back to
   the first. */
void func_L01_00409658(vu0_v4 *points, s32 texture, s32 texture2,
    s32 count, s32 color, s32 color2, s32 closed, f32 unused, f32 scale, f32 scroll) {
    extern void func_003D93B0(void *, s32, s32, s32);
    extern void func_0038CE90(void *, void *, void *);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_0038CE20(void *, void *, f32);
    extern void func_003D2DA0(void *, s32, s32);
    Packet_00409658 core, glow;
    vu0_v4 normal, offset, camera, direction;
    vu0_q first[2], first2[2];
    vu0_v4 *p;
    f32 zero, start, end;
    s32 i;

    func_003D93B0(&core, texture, 1, 128);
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
    func_003D93B0(&glow, texture2, 1, 128);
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
    vec_sub_ab(&camera, &points[0], &D_L01_001E29C0);
    vec_sub_ab(&direction, &points[1], &points[0]);
    func_0038CE90(&normal, &direction, &camera);
    func_0038CF68(&offset, &normal, points[0].w);
    vec_add_ba(&core.pos[0], &points[0], &offset);
    vec_sub_ab(&core.pos[1], &points[0], &offset);
    first[0] = core.pos[0];
    first[1] = core.pos[1];
    func_0038CE20(&offset, &offset, scale);
    vec_add_ba(&glow.pos[0], &points[0], &offset);
    vec_sub_ab(&glow.pos[1], &points[0], &offset);
    first2[0] = glow.pos[0];
    first2[1] = glow.pos[1];
    for (i = 1; i < count; i++) {
        p = &points[i];
        if (i >= count - 1 && closed == 0) continue;
        {
            vec_sub_ab(&camera, p, &D_L01_001E29C0);
            vec_sub_ab(&direction, p, p - 1);
            func_0038CE90(&normal, &direction, &camera);
            func_0038CF68(&offset, &normal, p->w);
            vec_add_ba(&core.pos[2], p, &offset);
            vec_sub_ab(&core.pos[3], p, &offset);
            func_0038CE20(&offset, &offset, scale);
            vec_add_ba(&glow.pos[2], p, &offset);
            vec_sub_ab(&glow.pos[3], p, &offset);
            if (i == count - 1) {
                core.pos[2] = first[0]; core.pos[3] = first[1];
                glow.pos[2] = first2[0]; glow.pos[3] = first2[1];
            }
            func_003D2DA0(&core, 0, 0);
            func_003D2DA0(&glow, 0, 0);
            core.pos[0] = core.pos[2]; core.pos[1] = core.pos[3];
            glow.pos[0] = glow.pos[2]; glow.pos[1] = glow.pos[3];
        }
    }
}
/* localdecomp:end func_L01_00409658 */
