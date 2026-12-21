#include "common.h"

/* localdecomp:start func_L40_003DA9A0 */
#include "vu0.h"

typedef int q_003DA9A0 __attribute__((mode(TI)));

typedef struct {
    f32 f0;
    f32 f4;
    s16 s8;
    s16 pad_A;
    f32 fC;
    vu0_v4 pos;
    f32 dir[3];
    f32 f2C;
    u8 *p[4];
    u8 pad_40[2];
    u8 b42;
    u8 b43;
    s16 s44[4];
    u8 pad_4C[4];
    f32 f50[4];
} S_003DA9A0;

extern void *D_L40_00249640_003DA9A0;
extern vu0_v4 D_L40_00249650[8] __attribute__((section(".sdata")));
extern const f32 D_L40_002469A0[] __attribute__((section(".sdata")));
extern vu0_v4 D_L40_00249FC0;

extern void func_0038CF68(void *, void *, f32);
extern f32 func_L39_005B4410(f32, f32);
extern s32 func_L39_005B4398(s32);
extern void func_0038D308(void *, void *);
extern void func_0038CE90(void *, void *, void *);
extern void func_00382760(void *, f32, f32, f32);
extern f32 func_L39_005B4468(f32, f32);
extern void func_003C5278(void *, void *, void *, f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038DAB8(f32, f32);
extern void func_L40_003DA2D0(void);
extern s32 func_L39_005BE900(void *, s32, f32);
extern void func_L01_00404808(void *, void *);
extern f32 func_0038CF38(void *, void *);
extern void func_L01_0039E018(void *, void *, s32);
extern void func_L40_003DA8D8(void *, void *, s32);
extern void func_L40_003DA390(void *);
extern void func_L40_003DAE50(u8 *);

/* glow_update: update of a glow (halo) moby that follows the moby at +0xB8 and wears four sparkles: state 0 sets it up (first one keeps a shared basis in D_L40_00249650),
 * 1 and 2 follow the parent, bob the sparkles and, when on screen (sphere_in_view_mp), queue its draw callback (func_L40_003DAE50) and place the sparkles
 * (glow_sparkle_set); 3 ends it; 4 waits.
 * @param moby the glow moby */
void func_L40_003DA9A0(u8 *moby) {
    S_003DA9A0 *vars = *(S_003DA9A0 **)(moby + 0x68);
    u8 *t;
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    f32 f;
    f32 a;
    vu0_v4 v;
    u8 buf[16];

    switch (moby[0x20]) {
    case 0:
        moby[0x20] = 1;
        *(u16 *)(moby + 0x34) |= 0x41;
        *(void **)(moby + 0x98) = 0;
        moby[0xBC] = 0;
        *(q_003DA9A0 *)(moby + 0x10) = *(q_003DA9A0 *)(*(u8 **)(moby + 0xB8) + 0x10);
        *(q_003DA9A0 *)(moby + 0xF0) = *(q_003DA9A0 *)(*(u8 **)(moby + 0xB8) + 0xF0);
        func_0038CF68(&vars->pos, moby + 0xE0, 0.5f);
        vec_add_ab(&vars->pos, &vars->pos, moby + 0x10);
        *(s32 *)&vars->f0 = 0;
        vars->s8 = 0;
        f = vars->f0;
        vars->f4 = func_L39_005B4410(f, 3.1415927f);
        vars->fC = f;
        vars->b42 = 0;
        for (i = 0; i < 4; i++) {
            vars->f50[i] = func_L39_005B4398(0xFF);
            vars->s44[i] = 0x4B;
        }
        for (j = 3; j >= 0; j--) {
            vars->p[j] = 0;
        }
        if (D_L40_00249640_003DA9A0 == 0) {
            func_0038D308(moby + 0xC0, moby + 0xF0);
            D_L40_00249640_003DA9A0 = moby;
            moby[0x30] = 0xFF;
            func_0038CF68(&D_L40_00249650[0], moby + 0xC0, 0.25f);
            D_L40_00249650[4] = *(vu0_v4 *)(moby + 0xE0);
            func_0038CF68(&D_L40_00249650[1], moby + 0xD0, 0.25f);
            D_L40_00249650[5] = *(vu0_v4 *)(moby + 0xC0);
            func_0038CF68(&D_L40_00249650[2], moby + 0xE0, 0.25f);
            D_L40_00249650[6] = *(vu0_v4 *)(moby + 0xD0);
            vec_add_ab(&D_L40_00249650[3], moby + 0xC0, moby + 0xE0);
            func_0038CF68(&D_L40_00249650[3], &D_L40_00249650[3], 0.25f);
            func_0038CE90(&D_L40_00249650[7], &D_L40_00249650[3], moby + 0xD0);
        }
        a = func_L39_005B4410(0.0f, 6.2831855f);
        func_00382760(vars->dir, 1.0f, a, func_L39_005B4410(-1.5707964f, 1.5707964f));
        vars->f2C = func_L39_005B4468(0.785398f, 1.5707964f);
    case 1:
        t = *(u8 **)(moby + 0xB8);
        *(q_003DA9A0 *)(moby + 0x10) = *(q_003DA9A0 *)(t + 0x10);
        *(q_003DA9A0 *)(&vars->pos) = *(q_003DA9A0 *)(t + 0x10);
        func_003C5278(moby + 0x10, &vars->pos, &vars->pos, -0.5f);
        moby[0x20] = 2;
    case 2:
        *(q_003DA9A0 *)(&vars->pos) = *(q_003DA9A0 *)(moby + 0x10);
        vars->pos.z += 0.5f;
        for (k = 0; k < 4; k++) {
            u8 *p = vars->p[k];
            if (p != 0) {
                p += 0x20;
                *(f32 *)(p + 8) = func_0038D0B0(*(f32 *)(p + 0xC)) * 0.15f + 0.25f;
                *(f32 *)(p + 0xC) = func_0038DAB8(*(f32 *)(p + 0xC), D_L40_002469A0[k]);
            }
        }
        vars->f0 = func_0038D0B0(vars->f4) * 0.06f;
        vars->f4 = func_0038DAB8(vars->f4, 0.034906585f);
        if (D_L40_00249640_003DA9A0 == moby) {
            func_L40_003DA2D0();
        }
        *(q_003DA9A0 *)&v = *(q_003DA9A0 *)(moby + 0x10);
        func_003C5278(moby + 0x10, &v, &v, -0.5f);
        v.w = 1.0f;
        if (func_L39_005BE900(&v, 0, 48.0f) >= 0) {
            func_L01_00404808(func_L40_003DAE50, moby);
            func_0038CF38(moby + 0x10, &D_L40_00249FC0);
            for (n = 0; n < 4; n++) {
                func_L01_0039E018(moby, buf, n);
                func_L40_003DA8D8(moby, buf, n);
            }
        }
        do {
        } while (0); /* an empty macro: its loop note aligns the case 3 label (retail's nop) */
        break;
    case 3:
        func_L40_003DA390(moby);
        break;
    case 4:
        if (D_L40_00249640_003DA9A0 == moby) {
            func_L40_003DA2D0();
        }
        break;
    }
}
/* localdecomp:end func_L40_003DA9A0 */

/* localdecomp:start func_L40_003DAE50 */
#include "vu0.h"

typedef int q_003DAE50 __attribute__((mode(TI)));

typedef struct {
    u8 pad_00[0x40];
    u32 col[4];
    u8 pad_50[0x20];
} P_003DAE50;

typedef struct {
    unsigned long a;
    unsigned long b;
    unsigned long c;
    unsigned long d;
} G_003DAE50;

extern vu0_v4 D_L40_00249F40;

extern long func_L39_00589890(s32);
extern void func_003A9440(s32, unsigned long);
extern void func_003C5278(void *, void *, void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern f32 func_L39_005B4410(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern void func_003D9508(void *, s32, u32, s32, f32, f32, f32);

/* glow_draw: draw callback of a glow moby: sets the GS registers and draws a camera-facing billboard (fx_billboard) coloured by the team byte (+0x43) at the parent's position.
 * @param moby the glow moby */
void func_L40_003DAE50(u8 *moby) {
    u8 *vars;
    u8 *t;
    P_003DAE50 p;
    G_003DAE50 pkt;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 c;
    vu0_v4 pos;
    vu0_v4 dir;
    u32 cc;
    vu0_v4 *pa;
    f32 f;

    vars = *(u8 **)(moby + 0x68);
    if (moby == 0 || vars == 0) {
        return;
    }
    pkt.b = func_L39_00589890(0x15);
    pkt.c = 0xFF9000000260;
    pkt.d = 0x1000000044;
    pkt.a = 0;
    func_003A9440(0x47, 0x53001);
    if (moby[0x20] == 1) {
        t = *(u8 **)(moby + 0xB8);
        *(q_003DAE50 *)(moby + 0x10) = *(q_003DAE50 *)(t + 0x10);
        *(q_003DAE50 *)(vars + 0x10) = *(q_003DAE50 *)(t + 0x10);
        func_003C5278(moby + 0x10, vars + 0x10, vars + 0x10, -0.5f);
    }
    pa = &a;
    pos.x = *(f32 *)(moby + 0x10);
    pos.y = *(f32 *)(moby + 0x14);
    pos.z = *(f32 *)(moby + 0x18);
    func_003C5278(moby + 0x10, &pos, &pos, -0.5f - *(f32 *)vars);
    pos.w = 1.0f;
    vec_sub_ba(&dir, &D_L40_00249F40, &pos);
    func_0038CF68(pa, &dir, 1.0f);
    func_0038CE90(&b, pa, *(u8 **)(moby + 0xB8) + 0xE0);
    func_0038CF68(&b, &b, 1.0f);
    func_0038CE90(&c, &b, pa);
    cc = vars[0x43] ? 0x50804080 : 0x50804040;
    p.col[3] = cc;
    p.col[2] = cc;
    p.col[1] = cc;
    p.col[0] = cc;
    f = func_L39_005B4410(-0.15f, -0.3f);
    *(f32 *)(vars + 0xC) = func_0038DAB8(*(f32 *)(vars + 0xC), f * 0.017453292f);
    func_003D9508(vars + 0x10, 0x43, 0x4FFF4040, 1, 0.4f, 0.0f, *(f32 *)(vars + 0xC));
    func_003A9440(0x47, 0x5360B);
}
/* localdecomp:end func_L40_003DAE50 */
