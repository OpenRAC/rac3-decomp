#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L03_003B68D8 */
typedef struct {
    vu0_v4 end;
    vu0_v4 start;
    f32 speed;
    f32 progress;
    s32 ring;
    u8 pad2C[4];
    s32 joint;
    u8 pad34[0x48 - 0x34];
    f32 sink;
} V_003B68D8;

extern void func_003C2F58(s32, s32, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern f32 func_0038CE68(void *, void *);
extern void func_003C48A8(void *, void *);
extern f32 func_0038DAB8(f32, f32);
extern void func_0038D308(void *, void *);
extern f32 func_0038CF38(void *, void *);
extern void func_L03_003B7458(u8 *);
extern void func_L03_003B6F98(void *);
extern void func_L03_003ADB38(u8 *);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L01_00404808(void *, void *);
extern s32 func_L01_004561B8(void *);
extern void func_003C2880(void *);
__asm__(".extern D_L03_001DEA3C, 4");
extern s32 D_L03_001DEA3C;
__asm__(".extern D_L03_001DEA40, 4");
extern s32 D_L03_001DEA40;
__asm__(".extern D_L03_001DEA44, 4");
extern s32 D_L03_001DEA44;
__asm__(".extern D_L03_001DEA48, 4");
extern f32 D_L03_001DEA48;
__asm__(".extern D_L03_001DEA4C, 4");
extern f32 D_L03_001DEA4C;
__asm__(".extern D_L03_001DEA50, 4");
extern f32 D_L03_001DEA50;
__asm__(".extern D_L03_001DEA54, 4");
extern f32 D_L03_001DEA54;
__asm__(".extern D_L03_001DEA58, 4");
extern s32 D_L03_001DEA58;
__asm__(".extern D_L03_001DEA5C, 4");
extern f32 D_L03_001DEA5C;
__asm__(".extern D_L03_001DEA60, 4");
extern f32 D_L03_001DEA60;

/* Update of a ring blocker (class 0x1C06): rises into its lane, travels along it oriented to the
   ring, then sinks and is removed at the end. */
void func_L03_003B68D8(u8 *moby) {
    V_003B68D8 *vars;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 c;
    vu0_v4 d;
    vu0_v4 t;
    vu0_v4 basis[3];
    u8 *p;

    vars = *(V_003B68D8 **)(moby + 0x68);
    switch (moby[0x20]) {
    /* Rising. */
    case 5:
        func_L03_003B7458(moby);
        *(vu0_q *)&a = *(vu0_q *)(moby + 0xE0);
        func_0038CF68(&a, &a, -D_L03_001DEA54);
        vec_add_ba(moby + 0x10, &a, moby + 0x10);
        *(vu0_q *)&b = *(vu0_q *)(moby + 0xE0);
        vars->sink += D_L03_001DEA5C;
        func_0038CF68(&b, &b, vars->sink);
        vec_add_ba(moby + 0x10, &b, moby + 0x10);
        if (*(u16 *)(moby + 0x96) >= D_L03_001DEA58) {
            vars->sink = 0.0f;
            func_L01_004450F0(moby, 0, -1);
        }
        func_L01_00404808(func_L03_003B6F98, moby);
        break;
    case 0:
        func_003C2F58(vars->ring, vars->joint, &vars->start);
        func_003C2F58(vars->ring, vars->joint + 0x20, vars);
        vars->progress += vars->speed;
        func_003C2F58(vars->ring, 0x40, &t);
        vec_sub_ab(&b, &t, &vars->start);
        func_0038CF68(&b, &b, D_L03_001DEA4C);
        vec_sub_ab(&a, vars, &vars->start);
        func_0038CF68(&c, &a, D_L03_001DEA48);
        func_0038CF68(&a, &a, vars->progress);
        vec_add_ba(moby + 0x10, &vars->start, &a);
        func_0038CE90(&d, &b, &c);
        func_0038CF68(&d, &d, D_L03_001DEA50);
        func_0038CE68(&b, &c);
        func_0038CE68(&c, &d);
        func_0038CE68(&d, &b);
        *(vu0_q *)&basis[D_L03_001DEA3C] = *(vu0_q *)&c;
        *(vu0_q *)&basis[D_L03_001DEA40] = *(vu0_q *)&b;
        *(vu0_q *)&basis[D_L03_001DEA44] = *(vu0_q *)&d;
        func_003C48A8(basis, moby + 0xF0);
        *(f32 *)(moby + 0xF0) = func_0038DAB8(*(f32 *)(moby + 0xF0), 1.5707964f);
        func_0038D308(moby + 0xC0, moby + 0xF0);
        if (func_0038CF38(moby + 0x10, vars) <= vars->speed * 0.88f) {
            func_L01_004450F0(moby, 6, -1);
        }
        moby[0xA8] = 0xFF;
        func_L01_00404808(func_L03_003B6F98, moby);
        break;
    case 1:
        if (func_L01_004561B8(moby) != 0) {
            *(s32 *)(moby + 0x98) = 0;
        }
        func_L01_00404808(func_L03_003B6F98, moby);
        break;
    case 4:
        moby[0x31] = 1;
        *(u16 *)(moby + 0x34) &= 0xFFFE;
        func_L01_004450F0(moby, 0, -1);
        break;
    case 2:
        p = *(u8 **)(moby + 0xB8);
        if (p != 0 && *(s16 *)(p + 0xAA) == 0x1AE0) {
            func_L03_003ADB38(p);
        }
        func_003C2880(moby);
        return;
    case 6:
        func_L03_003B7458(moby);
        *(vu0_q *)&a = *(vu0_q *)(moby + 0xE0);
        vars->sink -= D_L03_001DEA60;
        func_0038CF68(&a, &a, vars->sink);
        vec_add_ba(moby + 0x10, &a, vars);
        if (*(u16 *)(moby + 0x96) >= D_L03_001DEA58) {
            vars->sink = 0.0f;
            func_003C2880(moby);
            return;
        }
        func_L01_00404808(func_L03_003B6F98, moby);
        break;
    }
    *(u16 *)(moby + 0x96) += 1;
}
/* localdecomp:end func_L03_003B68D8 */

/* localdecomp:start func_L03_003B6CB8 */
#include "vu0.h"

typedef int s128 __attribute__((mode(TI)));

typedef struct S_3B6CB8o_003B6CB8 {
    u8 pad0[0xF0];
    f32 fF0;
} S_3B6CB8o_003B6CB8;

typedef struct {
    S_3B6CB8o_003B6CB8 *owner;
} S_3B6CB8p_003B6CB8;

typedef struct {
    u8 pad0[0x10];
    s128 pos;
    f32 f20;
    s32 w24;
    S_3B6CB8o_003B6CB8 *p28;
    u8 pad2C[4];
    s32 w30;
    s32 w34;
    f32 f38;
    f32 f3C;
    u8 pad40[4];
    f32 f44;
    s32 w48;
} S_3B6CB8v_003B6CB8;

typedef struct {
    u8 pad0[0x10];
    s128 pos;
    u8 b20;
    u8 pad21[0xF];
    u8 b30;
    u8 b31;
    s16 h32;
    u8 pad34[0x68 - 0x34];
    void *vars;
    u8 pad6C[0x96 - 0x6C];
    s16 h96;
    u8 pad98[0xB8 - 0x98];
    void *pB8;
} S_3B6CB8m_003B6CB8;

extern void *func_003C24B0(s32, s32);
extern void func_003C2F58(s32, s32, void *);
extern void func_L03_0034B218_003B6CB8(u8 *, s32, s32, f32, s32, void *);
extern void func_L03_003B7190_003B6CB8(void);
extern s32 D_L03_001E1DE8_003B6CB8;
__asm__(".extern D_L03_001DEA68_003B6CB8, 4");
extern f32 D_L03_001DEA68_003B6CB8;
__asm__(".extern D_L03_001DEA64_003B6CB8, 4");
extern f32 D_L03_001DEA64_003B6CB8;
__asm__(".extern D_L03_001DEA38_003B6CB8, 4");
extern s32 D_L03_001DEA38_003B6CB8;

/* Spawns a ring blocker (class 0x1C06) on a lane with the given speed, starting in the rising
   state, and creates the shared particle emitter on first use. */
S_3B6CB8m_003B6CB8 *func_L03_003B6CB8(S_3B6CB8m_003B6CB8 *owner, s32 joint, f32 speed)
{
    S_3B6CB8m_003B6CB8 *blocker = func_003C24B0(0x1C06, 0x80);
    if (blocker != 0) {
        S_3B6CB8v_003B6CB8 *vars;
        S_3B6CB8p_003B6CB8 *owner_vars;
        blocker->b30 = 0xFF;
        blocker->b31 = 1;
        blocker->b20 = 5;
        vars = blocker->vars;
        blocker->h32 = 0x40;
        blocker->pB8 = owner;
        blocker->h96 = 0;
        vars->f20 = speed * 0.020000001f;
        vars->f38 = D_L03_001DEA68_003B6CB8;
        vars->f3C = D_L03_001DEA64_003B6CB8;
        vars->w24 = 0;
        vars->w30 = joint;
        vars->w34 = 0;
        vars->w48 = 0;
        owner_vars = owner->vars;
        func_003C2F58((s32)owner_vars->owner, joint, &vars->pos);
        func_003C2F58((s32)owner_vars->owner, joint + 0x20, vars);
        vars->f44 = owner_vars->owner->fF0;
        vars->p28 = owner_vars->owner;
        blocker->pos = vars->pos;
    }
    if (D_L03_001DEA38_003B6CB8 == 0) {
        D_L03_001DEA38_003B6CB8 = 1;
        func_L03_0034B218_003B6CB8((u8 *)&D_L03_001E1DE8_003B6CB8, 0x19, 0x11, 2.1f, 0, func_L03_003B7190_003B6CB8);
    }
    return blocker;
}
/* localdecomp:end func_L03_003B6CB8 */

/* localdecomp:start func_L03_003B6DF8 */
typedef struct S_003B6DF8 {
    vu0_v4 v[4];
    s32 c[4];
    f32 z0;
    f32 z1;
    f32 z2;
    f32 g0;
    f32 g1;
    f32 z3;
    f32 g2;
    f32 g3;
    u8 pad70[0x20];
} S_003B6DF8;
extern void func_003D93B0(void *, s32, s32, s32);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038D308(void *, void *);
extern void func_0038D5F0(void *, void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038D028(void *, void *, void *);
extern void func_003D2DA0(void *, s32, s32);
extern vu0_v4 D_L03_001D7C90[];
__asm__(".extern D_L03_001DEA70, 4");
extern f32 D_L03_001DEA70;

/* Draws a textured square of the given size in the moby's frame, set back along one axis,
   shifted along another and rolled by an angle. */
void func_L03_003B6DF8(u8 *moby, s32 texture, s32 color, s32 a3, f32 size, f32 offset, f32 roll) {
    S_003B6DF8 quad;
    vu0_v4 frame[4];
    vu0_v4 set_back;
    vu0_v4 tmp;
    vu0_v4 roll_matrix[3];
    s32 i;

    func_003D93B0(&quad, texture, a3, 0x80);
    quad.c[3] = color;
    quad.c[2] = color;
    quad.c[1] = color;
    quad.c[0] = color;
    quad.z0 = 0.0f;
    quad.z1 = 0.0f;
    quad.z2 = 0.0f;
    quad.g0 = 1.0f;
    quad.g1 = 1.0f;
    quad.z3 = 0.0f;
    quad.g2 = 1.0f;
    quad.g3 = 1.0f;
    *(vu0_q *)&frame[3] = *(vu0_q *)(moby + 0x10);
    *(vu0_q *)&frame[0] = *(vu0_q *)(moby + 0xD0);
    *(vu0_q *)&frame[1] = *(vu0_q *)(moby + 0xC0);
    *(vu0_q *)&frame[2] = *(vu0_q *)(moby + 0xE0);
    *(vu0_q *)&set_back = *(vu0_q *)(moby + 0xE0);
    func_0038CF68(&set_back, &set_back, D_L03_001DEA70);
    vec_add_ab(&frame[3], &set_back, &frame[3]);
    if (roll != 0.0f) {
        *(vu0_q *)&tmp = 0;
        tmp.x = roll;
        func_0038D308(roll_matrix, &tmp);
        func_0038D5F0(frame, frame, roll_matrix);
    }
    func_0038CE20(&tmp, frame, offset);
    vec_add_ab(&frame[3], &frame[3], &tmp);
    for (i = 0; i < 4; i++) {
        func_0038CE20(&quad.v[i], &D_L03_001D7C90[i], size);
        func_0038D028(&quad.v[i], &quad.v[i], frame);
    }
    func_003D2DA0(&quad, 0, 1);
}
/* localdecomp:end func_L03_003B6DF8 */

/* localdecomp:start func_L03_003B6F98 */
typedef struct { u8 p0[0x34]; f32 f34; f32 f38; f32 f3C; } S_003B6F98;
typedef struct { u8 p0[0x20]; u8 b20; u8 p21[0x47]; S_003B6F98 *st; u8 p6C[0x96 - 0x6C]; u16 h96; } O_003B6F98;
extern f32 func_003C4138(void *, f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern void func_L03_003B6DF8(u8 *, s32, s32, s32, f32, f32, f32);
__asm__(".extern D_L03_001DEA6C, 4");
extern f32 D_L03_001DEA6C;
__asm__(".extern D_L03_001DEA64, 4");
extern f32 D_L03_001DEA64;
__asm__(".extern D_L03_001DEA68, 4");
extern f32 D_L03_001DEA68;
__asm__(".extern D_L03_001DEA74, 4");
extern u32 D_L03_001DEA74;
__asm__(".extern D_L03_001DEA78, 4");
extern u32 D_L03_001DEA78;
__asm__(".extern D_L03_001DEA7C, 4");
extern s32 D_L03_001DEA7C;
__asm__(".extern D_L03_001DEA80, 4");
extern s32 D_L03_001DEA80;
__asm__(".extern D_L03_001DEA84, 4");
extern f32 D_L03_001DEA84;

/* Draw callback of a ring blocker: two counter-rolling quads whose size pulses, fading out while
   the blocker sinks (state 6). */
void func_L03_003B6F98(void *moby_ptr) {
    O_003B6F98 *moby = (O_003B6F98 *)moby_ptr;
    S_003B6F98 *vars;
    f32 roll;
    u32 color_a;
    u32 color_b;
    s32 alpha;
    u32 r;
    u32 g;
    u32 blue;

    vars = moby->st;
    if (func_003C4138(&vars->f38, vars->f3C, D_L03_001DEA6C) == 0.0f) {
        if (vars->f3C == D_L03_001DEA64) {
            vars->f3C = D_L03_001DEA68;
        } else {
            vars->f3C = D_L03_001DEA64;
        }
    }
    roll = func_0038DAB8(0.0f, vars->f34 * 0.017453292f);
    if (moby->b20 == 6) {
        color_a = D_L03_001DEA74;
        color_b = D_L03_001DEA78;
        r = color_a & 0xFF;
        g = (color_a >> 8) & 0xFF;
        blue = (color_a >> 16) & 0xFF;
        alpha = color_a >> 24;
        alpha -= moby->h96 * 5;
        if (alpha < 0) {
            alpha = 0;
        }
        color_a = (alpha << 24) | (blue << 16) | (g << 8) | r;
        r = color_b & 0xFF;
        g = (color_b >> 8) & 0xFF;
        blue = (color_b >> 16) & 0xFF;
        alpha = color_b >> 24;
        alpha -= moby->h96 * 5;
        if (alpha < 0) {
            alpha = 0;
        }
        color_b = (alpha << 24) | (blue << 16) | (g << 8) | r;
        func_L03_003B6DF8((u8 *)moby, D_L03_001DEA80, color_b, 1, vars->f38, D_L03_001DEA84, -roll);
        func_L03_003B6DF8((u8 *)moby, D_L03_001DEA7C, color_a, 1, vars->f38, D_L03_001DEA84, roll);
    } else {
        func_L03_003B6DF8((u8 *)moby, D_L03_001DEA80, D_L03_001DEA78, 1, vars->f38, D_L03_001DEA84, -roll);
        func_L03_003B6DF8((u8 *)moby, D_L03_001DEA7C, D_L03_001DEA74, 1, vars->f38, D_L03_001DEA84, roll);
    }
    vars->f34 = vars->f34 + 1.0f;
    if (vars->f34 > 359.0f) {
        vars->f34 = 0.0f;
    } else if (vars->f34 < 0.0f) {
        vars->f34 = 359.0f;
    }
}
/* localdecomp:end func_L03_003B6F98 */

/* localdecomp:start func_L03_003B7190 */
extern f32 func_003824E0(f32, f32);
extern f32 func_0038DB48(f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_L03_0034B148(s32, s32, f32);
extern f32 func_003C4088(f32, f32, f32);

/* Particle update for a ring blocker's sparks: places a new particle near the blocker, then each
   frame fades it and moves it along with the blocker. */
void func_L03_003B7190(u8 *particle, u8 *source) {
    u8 *moby;
    s32 n;
    f32 zero;
    f32 angle;
    f32 radius;
    u16 e;
    f32 lo;
    f32 hi;

    if (source == 0) {
        return;
    }
    moby = *(u8 **)source;
    n = *(s32 *)(source + 4);
    if (moby == 0 || n == 0) {
        return;
    }
    if ((u8)(moby[0x20] + 2) < 2) {
        *(s16 *)(particle + 0xA) = 0;
        return;
    }
    if (*(u16 *)(source + 0xA) & 1) {
        zero = 0.0f;
        angle = func_0038DB48(func_003824E0(zero, 6.2831855f));
        radius = func_003824E0(0.25f, 0.6f);
        *(vu0_q *)(particle + 0x10) = *(vu0_q *)(moby + 0x10);
        *(f32 *)(particle + 0x10) += radius * func_0038D098(angle);
        *(f32 *)(particle + 0x14) += radius * func_0038D098(angle);
        *(f32 *)(particle + 0x18) += radius * func_0038D0B0(angle);
        *(f32 *)(source + 0x10) = *(f32 *)(moby + 0x10);
        *(f32 *)(source + 0x14) = *(f32 *)(moby + 0x14);
        *(f32 *)(source + 0x18) = *(f32 *)(moby + 0x18);
        *(s32 *)(particle + 4) = 0x88880220;
        *(s32 *)(particle + 4) = ((s32)((f32)*(s16 *)(particle + 0xA) * 128.0f / (f32)*(s16 *)(source + 8)) << 24) | 0x880220;
        e = *(u16 *)(source + 0xE);
        lo = (f32)(e & 0xFF);
        hi = lo + (f32)*(s16 *)(source + 8) * (f32)(e >> 8) * 0.00390625f;
        particle[8] = (s32)func_003C4088(lo, hi, func_L03_0034B148(*(s16 *)(particle + 0xA), *(s16 *)(source + 8), zero));
        *(f32 *)(particle + 0xC) = 210000.0f;
    }
    *(s32 *)(particle + 4) = (*(s32 *)(particle + 4) & 0xFFFFFF) | ((s32)((f32)*(s16 *)(particle + 0xA) * 128.0f / (f32)*(s16 *)(source + 8)) << 24);
    *(f32 *)(particle + 0x10) += *(f32 *)(moby + 0x10) - *(f32 *)(source + 0x10);
    *(f32 *)(source + 0x10) = *(f32 *)(moby + 0x10);
    *(f32 *)(particle + 0x14) += *(f32 *)(moby + 0x14) - *(f32 *)(source + 0x14);
    *(f32 *)(source + 0x14) = *(f32 *)(moby + 0x14);
    *(f32 *)(particle + 0x18) += *(f32 *)(moby + 0x18) - *(f32 *)(source + 0x18);
    *(f32 *)(source + 0x18) = *(f32 *)(moby + 0x18);
}
/* localdecomp:end func_L03_003B7190 */

/* localdecomp:start func_L03_003B7458 */
extern void func_003C2F58(s32, s32, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern f32 func_0038CE68(void *, void *);
extern void func_003C48A8(void *, void *);
extern f32 func_0038DAB8(f32, f32);
extern void func_0038D308(void *, void *);
__asm__(".extern D_L03_001DEA3C, 4");
extern s32 D_L03_001DEA3C;
__asm__(".extern D_L03_001DEA40, 4");
extern s32 D_L03_001DEA40;
__asm__(".extern D_L03_001DEA44, 4");
extern s32 D_L03_001DEA44;
__asm__(".extern D_L03_001DEA48, 4");
extern f32 D_L03_001DEA48;
__asm__(".extern D_L03_001DEA4C, 4");
extern f32 D_L03_001DEA4C;
__asm__(".extern D_L03_001DEA50, 4");
extern f32 D_L03_001DEA50;

/* Advances a ring blocker along its lane and orients it to the ring, using the joints it travels
   between. */
void func_L03_003B7458(u8 *moby) {
    u8 *vars;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 c;
    vu0_v4 d;
    vu0_v4 t;
    vu0_v4 basis[3];

    vars = *(u8 **)(moby + 0x68);
    func_003C2F58(*(s32 *)(vars + 0x28), *(s32 *)(vars + 0x30), vars + 0x10);
    func_003C2F58(*(s32 *)(vars + 0x28), *(s32 *)(vars + 0x30) + 0x20, vars);
    *(f32 *)(vars + 0x24) += *(f32 *)(vars + 0x20);
    func_003C2F58(*(s32 *)(vars + 0x28), 0x40, &t);
    vec_sub_ab(&b, &t, vars + 0x10);
    func_0038CF68(&b, &b, D_L03_001DEA4C);
    vec_sub_ab(&a, vars, vars + 0x10);
    func_0038CF68(&c, &a, D_L03_001DEA48);
    func_0038CF68(&a, &a, *(f32 *)(vars + 0x24));
    vec_add_ba(moby + 0x10, vars + 0x10, &a);
    func_0038CE90(&d, &b, &c);
    func_0038CF68(&d, &d, D_L03_001DEA50);
    func_0038CE68(&b, &c);
    func_0038CE68(&c, &d);
    func_0038CE68(&d, &b);
    *(vu0_q *)&basis[D_L03_001DEA3C] = *(vu0_q *)&c;
    *(vu0_q *)&basis[D_L03_001DEA40] = *(vu0_q *)&b;
    *(vu0_q *)&basis[D_L03_001DEA44] = *(vu0_q *)&d;
    func_003C48A8(basis, moby + 0xF0);
    *(f32 *)(moby + 0xF0) = func_0038DAB8(*(f32 *)(moby + 0xF0), 1.5707964f);
    func_0038D308(moby + 0xC0, moby + 0xF0);
}
/* localdecomp:end func_L03_003B7458 */
