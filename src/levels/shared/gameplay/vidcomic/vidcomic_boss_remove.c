#include "common.h"

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    f32 f24;
} Vec_00349D18;
typedef struct {
    u8 pad[0x68];
    Vec_00349D18 *w68;
} Obj_00349D18;

extern f32 D_L31_001DD018;
extern float D_L31_001DD09C;
extern float D_L31_001DD0A0;
extern u8 D_L31_001D66B0[8];
extern void func_L30_0034CB68(s32, u8 *, s32, s32, s32, s32, float, float);

/* localdecomp:start func_L31_0034CC30 */
typedef struct {
    u8 pad[0x40];
} S_0034CC30;

typedef struct {
    u8 pad0[0xE8];
    s32 xE8;
    u8 padEC[0x154 - 0xEC];
    s32 x154;
    u8 pad158[0x15C - 0x158];
    s32 x15C;
} V_0034CC30;

typedef struct {
    u8 pad0[0x68];
    V_0034CC30 *vars;
    u8 pad6C[0x94 - 0x6C];
    u8 b94;
} M_0034CC30;

extern S_0034CC30 D_L31_00284110[];
extern void *D_L31_001E12D0[] __attribute__((section(".sdata")));
extern u8 *D_L31_001DF79C;
extern u8 D_00142660[];
extern void func_003C2C98(void *, void *);
extern void func_L01_00456230(void *, s32);
extern void func_L31_0034D390(void *, s32);
extern void func_003C2880(void *);

/* Removes the boss: detaches its 31 joint layers and forgets the thrown-off pieces. If the byte
   at +0x94 is set, it also clears a linked moby's trigger and, unless the boss was marked as
   already dying (+0x154), records it as beaten. */
void func_L31_0034CC30(M_0034CC30 *moby) {
    V_0034CC30 *vars = moby->vars;
    s32 joint;
    s32 piece;

    for (joint = 0; joint < 31; joint++) {
        func_003C2C98(moby, &D_L31_00284110[joint]);
    }
    for (piece = 13; piece >= 0; piece--) {
        D_L31_001E12D0[piece] = 0;
    }
    vars->x15C = 0;
    if (moby->b94) {
        if (vars->xE8 != -1) {
            func_L01_00456230(D_L31_001DF79C + vars->xE8 * 0x100, 0);
        }
        if (vars->x154 == 0) {
            D_00142660[0x77] |= 0x10;
            func_L31_0034D390(moby, 0);
        }
    }
    func_003C2880(moby);
}
/* localdecomp:end func_L31_0034CC30 */

/* localdecomp:start func_L31_0034CD18 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x80];
    s32 x80[0x12];
    s32 xC8;
    u8 padCC[0xF8 - 0xCC];
    s32 xF8;
    u8 padFC[0x130 - 0xFC];
    f32 x130;
    f32 x134;
    u8 pad138[0x140 - 0x138];
    u8 x140[0x10];
    s32 x150;
    s32 x154;
} V_0034CD18;
typedef struct {
    u8 pad0[0x68];
    V_0034CD18 *x68;
    u8 pad6C[0xF8 - 0x6C];
    f32 xF8;
} M_0034CD18;
typedef struct {
    s32 n;
    u8 pad4[0xC];
    struct {
        f32 x;
        u8 pad4[0xC];
    } e[1];
} K_0034CD18;

typedef struct {
    u8 pad0[0x80];
} S80_0034CD18;
extern S80_0034CD18 *D_L31_001DF880_0034CD18;
extern f32 D_L31_00284A10_0034CD18[];
extern f32 D_L31_001E12B4_0034CD18;
extern s32 D_L31_001E12B0_0034CD18;
extern K_0034CD18 *D_L31_0021D740_0034CD18[];
__asm__(".extern D_L31_001DD1C0_0034CD18, 4");
__asm__(".extern D_L31_001DD1AC_0034CD18, 4");
extern f32 D_L31_001DD1C0_0034CD18;
extern s32 D_L31_001DD1AC_0034CD18;
extern f32 D_001A4C60[];
extern void func_L30_0034CCD0_0034CD18(void *, f32 *, f32 *, f32 *, f32 *);
extern void func_L31_0034B850_0034CD18(M_0034CD18 *, f32 *, f32);
extern f32 func_0038CF00(void *, void *);
extern f32 func_003C4088(f32, f32, f32);
extern s32 func_00382498(s32, s32);
extern void *func_L31_0034E0F0_0034CD18(void *, s32, s32, s32, s32);

/* Starts the boss on its current spline: builds the table of cumulative path lengths, finds the
   path fractions where it crosses the two side edges of the arena cuboid, sets the travel
   direction and, unless already done, spawns a class 0x1677 moby near the middle of the arena. */
void func_L31_0034CD18(M_0034CD18 *moby) {
    V_0034CD18 *vars = moby->x68;
    f32 point_a[4];
    f32 point_b[4];
    f32 spawn_pos[4];
    f32 left, right, near_edge, far_edge;
    f32 spawn_left, spawn_right, spawn_near, spawn_far;
    s32 i;
    f32 t_a, t_b, step_length, x;
    K_0034CD18 *spline;
    s32 runs_rightwards;

    far_edge = near_edge = right = left = 0.0f;
    if (vars->xF8 != -1) {
        func_L30_0034CCD0_0034CD18(&D_L31_001DF880_0034CD18[vars->xF8], &left, &right, &near_edge, &far_edge);
    }
    vars->x130 = 0.0f;
    vars->x134 = 1.0f;
    D_L31_001E12B4_0034CD18 = 0.0f;
    D_L31_00284A10_0034CD18[0] = 0.0f;
    for (i = 1; i < 0x200; i++) {
        t_a = (f32)(i - 1) / 511.0f;
        func_L31_0034B850_0034CD18(moby, point_a, t_a);
        t_b = (f32)i / 511.0f;
        func_L31_0034B850_0034CD18(moby, point_b, t_b);
        step_length = func_0038CF00(point_a, point_b);
        D_L31_001E12B4_0034CD18 += step_length;
        D_L31_00284A10_0034CD18[i] = D_L31_001E12B4_0034CD18;
        if ((point_a[0] - left) * (point_b[0] - left) < 0.0f) {
            vars->x130 = func_003C4088(t_a, t_b, fabsf(left - point_a[0]) / fabsf(point_b[0] - point_a[0]));
        }
        if ((point_a[0] - right) * (point_b[0] - right) < 0.0f) {
            vars->x134 = func_003C4088(t_a, t_b, fabsf(right - point_a[0]) / fabsf(point_b[0] - point_a[0]));
        }
    }
    spline = D_L31_0021D740_0034CD18[vars->x80[vars->xC8]];
    runs_rightwards = spline->e[0].x < spline->e[spline->n - 1].x;
    D_L31_001E12B0_0034CD18 = runs_rightwards;
    if (runs_rightwards) {
        moby->xF8 = 0.0f;
    } else {
        moby->xF8 = 3.1415927f;
    }
    if (vars->x150 == 0 && vars->x154 == 0) {
        func_L30_0034CCD0_0034CD18(&D_L31_001DF880_0034CD18[vars->xF8], &spawn_left, &spawn_right, &spawn_near, &spawn_far);
        x = (spawn_left + spawn_right) * 0.5f;
        x += func_00382498(0, 1) ? 4.0f : 0.0f;
        spawn_pos[0] = x + (func_00382498(0, 1) ? -4.0f : 0.0f);
        spawn_pos[1] = D_001A4C60[1];
        spawn_pos[2] = spawn_far + D_L31_001DD1C0_0034CD18;
        vars->x150 = func_L31_0034E0F0_0034CD18(spawn_pos, 1, D_L31_001DD1AC_0034CD18, 0, -1);
        qzero(vars->x140);
    }
}
/* localdecomp:end func_L31_0034CD18 */
