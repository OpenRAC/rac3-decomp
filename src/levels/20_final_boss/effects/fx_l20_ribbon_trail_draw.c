#include "common.h"
#include "vu0.h"

/* declared by functions of L20_003D6F30.c, which this file was cut from */
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_003D93B0(void *, s32, s32, s32);
extern void func_003D2DA0(void *, void *, s32);
extern void func_003A9440(s32 reg, long value);
extern f32 D_L20_001E2E00[];

/* localdecomp:start func_L20_003D7CE0 */

typedef struct {
    vu0_v4 v[4];
    s32 col[4];
    f32 uv[4][2];
    u8 p70[0x20];
} Q_003D7CE0;

/* Draws a trail through a ring buffer of n points from index start to end: first a camera-facing
   ribbon blending from color c1 to c0, then a second layer of short quads along the line of
   sight blending from c3 to c2. w0 and w1 are the widths and w2 lengthens each quad. */
void func_L20_003D7CE0(vu0_v4 *points, s32 n, s32 ribbon_texture, s32 streak_texture, s32 c0, s32 c1, s32 c2, s32 c3,
                       s32 start, s32 end, s32 cnt, f32 w0, f32 w1, f32 w2) {
    extern s32 func_0038DBD8(s32, s32, f32);
    extern f32 func_0038CEA8(void *);
    Q_003D7CE0 ribbon;
    Q_003D7CE0 streak;
    vu0_v4 X;
    vu0_v4 Y;
    vu0_v4 A;
    vu0_v4 B;
    vu0_v4 E;
    vu0_v4 F;
    vu0_v4 S;
    vu0_v4 R;
    vu0_v4 H;
    vu0_v4 T1;
    vu0_v4 T2;
    vu0_v4 G;
    s32 current;
    s32 prev;
    s32 next;
    s32 col;
    f32 t;
    f32 step;
    f32 previous_distance;
    f32 current_distance;

    func_003D93B0(&ribbon, ribbon_texture, 1, 0x80);
    ribbon.col[3] = c1;
    ribbon.col[2] = c1;
    ribbon.col[1] = c1;
    ribbon.col[0] = c1;
    ribbon.uv[0][0] = 0.0f;
    ribbon.uv[0][1] = 0.0f;
    ribbon.uv[1][0] = 0.0f;
    ribbon.uv[1][1] = 1.0f;
    ribbon.uv[2][0] = 1.0f;
    ribbon.uv[2][1] = 0.0f;
    ribbon.uv[3][0] = 1.0f;
    ribbon.uv[3][1] = 1.0f;
    func_003D93B0(&streak, streak_texture, 1, 0x80);
    streak.col[3] = c3;
    streak.col[2] = c3;
    streak.col[1] = c3;
    streak.col[0] = c3;
    streak.uv[0][0] = 0.0f;
    streak.uv[0][1] = 0.0f;
    streak.uv[1][0] = 0.0f;
    streak.uv[1][1] = 1.0f;
    streak.uv[2][0] = 1.0f;
    streak.uv[2][1] = 0.0f;
    streak.uv[3][0] = 1.0f;
    streak.uv[3][1] = 1.0f;

    next = (start + 1) % n;
    vec_sub_ba(&A, &points[start], D_L20_001E2E00);
    vec_sub_ba(&B, &points[next], &points[start]);
    func_0038CE90(&X, &B, &A);
    func_0038CF68(&X, &X, w0);
    step = 1.0f / (f32)(cnt - 1);
    vec_add_ba(&ribbon.v[0], &points[start], &X);
    vec_sub_ba(&ribbon.v[1], &points[start], &X);
    t = step;
    prev = start;
    for (current = next; current != end; current = (current + 1) % n) {
        vec_sub_ab(&A, &points[current], D_L20_001E2E00);
        vec_sub_ab(&B, &points[current], &points[prev]);
        func_0038CE90(&X, &B, &A);
        func_0038CF68(&X, &X, w0);
        vec_add_ba(&ribbon.v[2], &points[current], &X);
        vec_sub_ab(&ribbon.v[3], &points[current], &X);
        col = func_0038DBD8(c1, c0, t);
        t += step;
        ribbon.col[3] = col;
        ribbon.col[2] = col;
        func_003D2DA0(&ribbon, 0, 0);
        prev = current;
        ribbon.v[0] = ribbon.v[2];
        ribbon.v[1] = ribbon.v[3];
        ribbon.col[1] = ribbon.col[2];
        ribbon.col[0] = ribbon.col[2];
    }

    vec_sub_ba(&R, &points[start], D_L20_001E2E00);
    t = step;
    previous_distance = func_0038CEA8(&R);
    for (current = next; current != end; current = (current + 1) % n) {
        vec_sub_ba(&S, &points[current], D_L20_001E2E00);
        current_distance = func_0038CEA8(&S);
        if (previous_distance < current_distance) {
            if (previous_distance == 0.0f) {
                T1 = S;
            } else {
                func_0038CE20(&T1, &R, current_distance / previous_distance);
            }
            vec_add_ba(&E, D_L20_001E2E00, &S);
            vec_add_ab(&F, D_L20_001E2E00, &T1);
        } else {
            if (current_distance == 0.0f) {
                T2 = R;
            } else {
                func_0038CE20(&T2, &S, previous_distance / current_distance);
            }
            vec_add_ba(&E, D_L20_001E2E00, &T2);
            vec_add_ab(&F, D_L20_001E2E00, &R);
        }
        vec_sub_ab(&B, &F, &E);
        previous_distance = current_distance;
        func_0038CE20(&G, &B, w2);
        vec_sub_ab(&E, &E, &G);
        vec_add_ab(&F, &F, &G);
        vec_sub_ab(&H, D_L20_001E2E00, &E);
        func_0038CE90(&X, &H, &B);
        func_0038CF68(&Y, &X, w1);
        vec_add_ab(&streak.v[0], &E, &Y);
        vec_sub_ab(&streak.v[1], &E, &Y);
        vec_add_ba(&streak.v[2], &F, &Y);
        vec_sub_ab(&streak.v[3], &F, &Y);
        col = func_0038DBD8(c3, c2, t);
        t += step;
        streak.col[3] = col;
        streak.col[2] = col;
        func_003D2DA0(&streak, 0, 0);
        R = S;
        streak.col[1] = streak.col[2];
        streak.col[0] = streak.col[2];
    }
    func_003A9440(0x47, 0x5360B);
}
/* localdecomp:end func_L20_003D7CE0 */
