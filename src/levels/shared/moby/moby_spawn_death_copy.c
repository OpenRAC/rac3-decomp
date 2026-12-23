#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L31_003A4280 */
typedef int u128_t __attribute__((mode(TI)));

extern s32 D_L31_001DE910;
__asm__(".extern D_L31_001DE910, 4");
extern s32 D_L31_001DE930;
__asm__(".extern D_L31_001DE930, 4");
extern void *func_003C24B0(s32, s32);
extern void func_L01_00445F40(void *, s32);
extern void func_L01_00456160(void *, s32);
extern void func_0038D308(void *, void *);
extern void func_003C7DD8(void *);
extern void func_003C29B0(void *);
extern void func_003C6FE0(void *);
extern void func_L01_004AAC98(s32, s32, void *, s32);

/* Spawns a class 0x1A94 copy of a moby, with the same model, position, size and animation pose,
   that remembers the original and lasts for duration frames (a default when -1). Probably the
   fading body left when an enemy dies. */
s32 func_L31_003A4280(u8 *source, s32 duration) {
    u8 *copy;
    u8 *vars;
    u8 *weight;
    u8 *copy_angles;
    u8 anim;
    s32 i;

    if (source == 0) {
        return 0;
    }
    copy = func_003C24B0(0x1A94, 0x80);
    if (copy == 0) {
        return 0;
    }
    *(u128_t *)(copy + 0x10) = *(u128_t *)(source + 0x10);
    copy_angles = copy + 0xF0;
    *(u128_t *)(copy + 0xF0) = *(u128_t *)(source + 0xF0);
    func_L01_00445F40(copy, *(s16 *)(source + 0xAA));
    func_L01_00456160(copy, 0);
    func_0038D308(copy + 0xC0, copy_angles);
    *(f32 *)(copy + 0x2C) = *(f32 *)(*(u8 **)(copy + 0x24) + 0x24) * (*(f32 *)(source + 0x2C) / *(f32 *)(*(u8 **)(source + 0x24) + 0x24));
    func_003C7DD8(copy);
    *(u16 *)(copy + 0x34) = *(u16 *)(copy + 0x34) & 0xFEDE;
    *(s32 *)(copy + 0x98) = 0;
    anim = *(u8 *)(source + 0x43);
    *(u8 *)(copy + 0x43) = anim;
    *(u8 *)(copy + 0x42) = anim;
    *(u8 *)(copy + 0x40) = *(u8 *)(source + 0x40);
    *(u8 *)(copy + 0x41) = *(u8 *)(source + 0x41);
    func_003C29B0(copy);
    *(s32 *)(copy + 0x48) = 0;
    *(s32 *)(source + 0x48) = 0;
    *(s32 *)(copy + 0x44) = 0;
    func_003C6FE0(copy);
    vars = *(u8 **)(copy + 0x68);
    *(u8 **)vars = source;
    i = 3;
    weight = vars + 0x24;
    do {
        *(s32 *)(weight - 0x20) = 0;
        i--;
        *(s32 *)(weight - 0x10) = 0;
        *(f32 *)weight = 1.0f;
        weight += 4;
    } while (i >= 0);
    *(s32 *)(vars + 0x34) = D_L31_001DE910;
    if (duration == -1) {
        *(s32 *)(vars + 0x38) = D_L31_001DE930;
    } else {
        *(s32 *)(vars + 0x38) = duration;
    }
    *(s32 *)(vars + 0x44) = 1;
    *(s32 *)(vars + 0x3C) = *(s32 *)(vars + 0x38);
    *(s32 *)(vars + 0x40) = 0;
    *(s32 *)(vars + 0x48) = *(s16 *)(*(u8 **)vars + 0xAA);
    func_L01_004AAC98(0, 0, copy, 0x1A94);
    return (s32)copy;
}
/* localdecomp:end func_L31_003A4280 */

/* localdecomp:start func_L31_003A4410 */
/* func_L31_003A4410: the vidcomic enemy's state machine (switch on the moby's state byte).
   Needs -mvu0-use-vf0-vf2 (vec_sub_ba/vec_add_ab in state 4) and --as ps2as (inline lui/ori float
   constants; the $gp floats then need their .extern size hints), plus the div.s nop row 2 2 2 0 2 1.
   Log: first draft with locals for &s->v180 / &a0->pos / &s->v160 gave other registers (no $s5);
   writing the expressions in place gave gcse's copies as retail has them. The query struct of
   state 4 is 0x30 bytes (frame 0xC0). Its store order is the scheduler's: equal-priority stores
   come out last-written first, and the load of s->b14 waits for the stores written before it. */
typedef int q_003A4410 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x14];
    u8 b14;
    u8 pad15[0x50 - 0x15];
    u8 a50[0xB8 - 0x50];
    f32 fB8;
    u8 padBC[0xD0 - 0xBC];
    u8 aD0[0x138 - 0xD0];
    f32 f138;
    u8 pad13C[0x160 - 0x13C];
    f32 v160[4];
    u8 pad170[0x180 - 0x170];
    f32 v180[4];
    u8 pad190[0x1B0 - 0x190];
    s32 w1B0;
    u8 pad1B4[4];
    s32 w1B8;
    u8 pad1BC[4];
    s32 w1C0;
    u8 a1C4[4];
    s32 w1C8;
    s32 w1CC;
    f32 f1D0;
    s32 w1D4;
} Vars_003A4410;

typedef struct {
    u8 pad0[0x10];
    f32 pos[4];
    u8 state;
    u8 pad21[0x43 - 0x21];
    u8 b43;
    u8 pad44[4];
    f32 f48;
    u8 pad4C[0x60 - 0x4C];
    u8 b60;
    u8 pad61[0x68 - 0x61];
    Vars_003A4410 *vars;
    u8 pad6C[0x98 - 0x6C];
    s32 w98;
    u8 pad9C[0xAA - 0x9C];
    u16 hAA;
    u8 padAC[0xF8 - 0xAC];
    f32 fF8;
} Moby_003A4410;

typedef struct {
    u8 pad0[0x80];
    f32 pos[4];
} Player_003A4410;

typedef struct {
    u8 pad0[0x10];
    void *moby;
    s32 mask;
    u8 b18;
    u8 b19;
    u16 h1A;
    f32 f1C;
    u8 pad20[0x10];
} Query_003A4410;

extern Player_003A4410 D_001A4BE0_003A4410;
extern f32 D_001A4C60[4];

extern f32 D_L31_001DE958;
extern f32 D_L31_001DE95C;
extern f32 D_L31_001DE960;
extern f32 D_L31_001DE964;
extern f32 D_L31_001DE968;
extern f32 D_L31_001DE978;
extern f32 D_L31_001DE97C;
extern f32 D_L31_001DE988;
extern f32 D_L31_001DE99C;
extern f32 D_L31_001DE9B0;
extern s32 D_L31_001DE9B4;
extern f32 D_L31_001DE9BC;
extern f32 D_L31_001DE9C0;
extern f32 D_L31_001DE9C4;
extern f32 D_L31_001DE9C8;
extern f32 D_L31_001DE9CC;
extern s32 D_L31_001DE9D0;
extern f32 D_L31_001DE9D4;
extern f32 D_L31_001DE9D8;
extern f32 D_L31_001DE9E0;
extern f32 D_L31_001DE9E4;
extern f32 D_L31_001DE9E8;
extern f32 D_L31_001DE9EC;
extern f32 D_L31_001DE9F0;
extern f32 D_L31_001DE9F8;
extern f32 D_L31_001DE9FC;
extern f32 D_L31_001DEA04;
extern f32 D_L31_001DEA08;
extern f32 D_L31_001DEA0C;
extern f32 D_L31_001DEA10;
extern f32 D_L31_001DEA14;

__asm__(".extern D_L31_001DE958, 4");
__asm__(".extern D_L31_001DE95C, 4");
__asm__(".extern D_L31_001DE960, 4");
__asm__(".extern D_L31_001DE964, 4");
__asm__(".extern D_L31_001DE968, 4");
__asm__(".extern D_L31_001DE978, 4");
__asm__(".extern D_L31_001DE97C, 4");
__asm__(".extern D_L31_001DE988, 4");
__asm__(".extern D_L31_001DE99C, 4");
__asm__(".extern D_L31_001DE9B0, 4");
__asm__(".extern D_L31_001DE9B4, 4");
__asm__(".extern D_L31_001DE9BC, 4");
__asm__(".extern D_L31_001DE9C0, 4");
__asm__(".extern D_L31_001DE9C4, 4");
__asm__(".extern D_L31_001DE9C8, 4");
__asm__(".extern D_L31_001DE9CC, 4");
__asm__(".extern D_L31_001DE9D0, 4");
__asm__(".extern D_L31_001DE9D4, 4");
__asm__(".extern D_L31_001DE9D8, 4");
__asm__(".extern D_L31_001DE9E0, 4");
__asm__(".extern D_L31_001DE9E4, 4");
__asm__(".extern D_L31_001DE9E8, 4");
__asm__(".extern D_L31_001DE9EC, 4");
__asm__(".extern D_L31_001DE9F0, 4");
__asm__(".extern D_L31_001DE9F8, 4");
__asm__(".extern D_L31_001DE9FC, 4");
__asm__(".extern D_L31_001DEA04, 4");
__asm__(".extern D_L31_001DEA08, 4");
__asm__(".extern D_L31_001DEA0C, 4");
__asm__(".extern D_L31_001DEA10, 4");
__asm__(".extern D_L31_001DEA14, 4");

extern s32 func_L30_0034D8D8(void *, f32);
extern void func_L31_003478E8(void *, void *, void *, f32, f32, f32, f32, f32, f32, f32, s32);
extern s32 func_L31_003A4280(u8 *, s32);
extern void func_L31_003A5110(u8 *a0);
extern int func_L31_003A5178(void *, f32 *);
extern void func_L31_003A5238(void *);
extern int func_L31_003A53F8(); /* defined below with its own Moby type */
extern void func_L31_003A5488(void *);
extern void func_L31_003A55A0(u8 *a0, s32 a1);
extern void func_L31_003A5818(u8 *a0, f32 a, f32 b, f32 c, f32 d);
extern s32 func_L31_003A5888(u8 *a0, f32 r);
extern void func_L31_003A5948(void *arg0);
extern void func_L31_003A5A88(u8 *a0);
extern f32 func_L31_003A5B00(void *, f32 *);
extern s32 func_L31_003A5B30(void *);
extern s32 func_003D3CB0(void *, void *, s32, void *, void *);
extern f32 func_0038CEA8(void *);
extern f32 func_0038CF00(void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038DB00(f32, f32);
extern f32 func_0038DB48(f32);
extern void func_003C2880(void *);
extern void func_003C2F58(void *, s32, void *);
extern s32 func_00382380(void *, s32, s32);
extern f32 func_003824E0(f32, f32);
extern void func_003C3A10(void *, s32, s32, s32);
extern f32 func_003C4088(f32, f32, f32);
extern void func_L01_00448890(void *, void *, s32, f32, f32, f32, f32);
extern s32 func_L01_0044E1B8(void *, f32);
extern void func_L01_0044E850(void *, void *, s32, f32, f32);
extern s32 func_L01_004561B8(void *);
extern s32 func_L01_00456250(void *);

typedef void (*Fn5818_003A4410)(void *, void *, s32, f32, f32, f32, f32);

/* Update of the side-view vid-comic enemy: a state machine covering walking, chasing the hero
   along x, attacking, idling, turning, being hit and dying. It finishes by driving two joint
   layers. */
void func_L31_003A4410(Moby_003A4410 *moby) {
    Vars_003A4410 *vars = moby->vars;

    if (moby->state == 0) {
        func_L31_003A5488(moby);
        if (vars->w1C0 != 0) {
            func_L31_003A55A0((u8 *)moby, 13);
        } else {
            func_L31_003A5A88((u8 *)moby);
        }
    }
    func_L31_003A5238(moby);

    switch (moby->state) {
    case 1:
        func_L01_004561B8(moby);
        if (fabs_asm(moby->pos[0] - D_001A4BE0_003A4410.pos[0]) < D_L31_001DE9F8 &&
            fabs_asm(moby->pos[2] - D_001A4BE0_003A4410.pos[2]) < D_L31_001DE9F8 &&
            func_L31_003A5178(moby, D_001A4BE0_003A4410.pos) != 0) {
            func_L31_003A55A0((u8 *)moby, 4);
        }
        func_L31_003478E8(moby, moby->pos, vars->v160, D_L31_001DE9BC, D_L31_001DE9B0, 0.0f, 0.0f, 1000.0f, 1.0f, 0.0f, 0);
        if (func_L31_003A5B30(moby) != 0) {
            func_L31_003A55A0((u8 *)moby, 2);
        }
        break;
    case 2:
        if (func_L01_004561B8(moby) != 0) {
            func_L31_003A5948(moby);
        }
        *(q_003A4410 *)vars->v180 = *(q_003A4410 *)D_001A4C60;
        if (func_L31_003A5178(moby, vars->v180) == 0) {
            func_L31_003A55A0((u8 *)moby, 12);
            break;
        }
        if (func_L31_003A5B30(moby) == 0 && vars->w1D4 == 0) {
            func_L31_003A55A0((u8 *)moby, 1);
            break;
        }
        moby->f48 = D_L31_001DE9C0 * func_0038CEA8(vars->v160) / D_L31_001DE9EC;
        ((Fn5818_003A4410)func_L31_003A5818)(moby, vars->v180, 0, D_L31_001DE9F8, D_L31_001DE9EC, D_L31_001DE9E0, D_L31_001DE9E4);
        func_L31_003478E8(moby, moby->pos, vars->v160, D_L31_001DE9BC, D_L31_001DE9B0, D_L31_001DE9EC, D_L31_001DE9EC, 1000.0f, 0.0f, D_L31_001DE9E8, 0);
        if (func_L31_003A53F8(moby) != 0) {
            func_L31_003A55A0((u8 *)moby, 4);
        }
        break;
    case 3:
        func_L01_004561B8(moby);
        func_L31_003478E8(moby, moby->pos, vars->v160, D_L31_001DE9BC, D_L31_001DE9B0, 0.0f, 0.0f, 1000.0f, 1.0f, 0.0f, 0);
        if (func_L01_0044E1B8(moby, D_L31_001DE978) != 0) {
            func_L31_003A55A0((u8 *)moby, 4);
        }
        break;
    case 4: {
        f32 a[4] __attribute__((aligned(16)));
        f32 b[4] __attribute__((aligned(16)));
        f32 alignment[4] __attribute__((aligned(16)));
        Query_003A4410 query __attribute__((aligned(16)));

        func_L01_004561B8(moby);
        func_L31_003478E8(moby, moby->pos, vars->v160, D_L31_001DE9BC, D_L31_001DE9B0, 0.0f, 0.0f, 1000.0f, 1.0f, 0.0f, 0);
        query.mask = 0x1010001;
        query.moby = moby;
        query.f1C = vars->b14;
        query.b18 = 3;
        query.b19 = 2;
        query.h1A = moby->hAA;
        qzero(&query);
        func_003C2F58(moby, 3, a);
        func_003C2F58(moby, 0, b);
        vec_sub_ab(alignment, b, a);
        func_0038CF68(alignment, alignment, D_L31_001DE9FC);
        vec_add_ab(alignment, alignment, b);
        func_003D3CB0(b, alignment, 0x10, moby, &query);
        if (func_L01_0044E1B8(moby, D_L31_001DE97C) == 0) {
            break;
        }
        if (func_L31_003A53F8(moby) != 0) {
            func_L31_003A55A0((u8 *)moby, 3);
        } else {
            func_L31_003A55A0((u8 *)moby, 11);
        }
        break;
    }
    /* State 66 is death. */
    case 66:
        if (func_L01_004561B8(moby) == 0) {
            break;
        }
        if (func_L30_0034D8D8(moby->pos, 1.0f) != 0) {
            func_L31_003A4280((u8 *)moby, -1);
        }
        func_003C2880(moby);
        return;
    case 5:
        if (func_L01_004561B8(moby) != 0) {
            moby->w98 = 0;
            func_L31_003478E8(moby, moby->pos, vars->v160, D_L31_001DE9BC, D_L31_001DE9B0, 0.0f, 0.0f, 1000.0f, 0.0f, D_L31_001DE99C, 0);
        }
        func_L31_003478E8(moby, moby->pos, vars->v160, D_L31_001DE9BC, D_L31_001DE9B0, 0.0f, 0.0f, 1000.0f, 0.0f, D_L31_001DE99C, 0);
        if (moby->b60 & 2) {
            func_L31_003A55A0((u8 *)moby, 66);
        }
        break;
    case 6:
        if (func_L01_004561B8(moby) != 0) {
            func_L31_003A5948(moby);
            if (func_0038CF00(moby->pos, vars->v180) < D_L31_001DE968) {
                func_L31_003A5110((u8 *)moby);
            }
        }
        if (func_L31_003A5178(moby, vars->v180) == 0) {
            func_L31_003A55A0((u8 *)moby, 12);
            break;
        }
        moby->f48 = D_L31_001DE9C0 * func_0038CEA8(vars->v160) / D_L31_001DE9EC;
        ((Fn5818_003A4410)func_L31_003A5818)(moby, vars->v180, 0, D_L31_001DE9F8, D_L31_001DE9EC, D_L31_001DE9E0, D_L31_001DE9E4);
        func_L31_003478E8(moby, moby->pos, vars->v160, D_L31_001DE9BC, D_L31_001DE9B0, D_L31_001DE9EC, D_L31_001DE9EC, 1000.0f, 0.0f, D_L31_001DE9E8, 0);
        if (func_L31_003A53F8(moby) != 0) {
            func_L31_003A55A0((u8 *)moby, 4);
        }
        if (func_L31_003A5178(moby, D_001A4C60) == 0 || func_00382380(D_001A4C60, vars->w1B0, 0) == 0) {
            func_L31_003A55A0((u8 *)moby, 8);
        }
        if (func_L31_003A5888((u8 *)moby, D_L31_001DE9F8) != 0) {
            func_L31_003A55A0((u8 *)moby, 5);
        }
        if (func_0038CF00(moby->pos, vars->v180) < D_L31_001DE968) {
            func_L31_003A55A0((u8 *)moby, 8);
        }
        break;
    case 7:
        func_L01_004561B8(moby);
        func_L31_003478E8(moby, moby->pos, vars->v160, D_L31_001DE9BC, D_L31_001DE9B0, 0.0f, 0.0f, 1000.0f, 1.0f, 0.0f, 0);
        if (moby->b60 & 2) {
            func_L31_003A5A88((u8 *)moby);
        }
        break;
    case 8:
        if (func_L01_004561B8(moby) != 0) {
            func_L31_003A5948(moby);
            if (func_0038CF00(moby->pos, vars->v180) < D_L31_001DE968) {
                func_L31_003A5110((u8 *)moby);
            }
            vars->w1CC = 0;
        }
        vars->w1CC++;
        if (func_L31_003A5178(moby, vars->v180) == 0) {
            func_L31_003A55A0((u8 *)moby, 12);
            break;
        }
        moby->f48 = D_L31_001DE9C0 * func_0038CEA8(vars->v160) / D_L31_001DE9D8;
        ((Fn5818_003A4410)func_L31_003A5818)(moby, vars->v180, 0, D_L31_001DE968, D_L31_001DE9D8, D_L31_001DE9C4, D_L31_001DE9C8);
        func_L31_003478E8(moby, moby->pos, vars->v160, D_L31_001DE9BC, D_L31_001DE9B0, D_L31_001DE9D8, D_L31_001DE9D8, 1000.0f, 0.0f, D_L31_001DE9D4, 0);
        if (func_L31_003A53F8(moby) != 0) {
            func_L31_003A55A0((u8 *)moby, 3);
        }
        if (func_L31_003A5178(moby, D_001A4C60) != 0 && func_00382380(D_001A4C60, vars->w1B0, 0) != 0) {
            func_L31_003A55A0((u8 *)moby, 6);
        }
        vars->f138 = D_L31_001DE9CC * func_0038D0B0((f32)(vars->w1CC % D_L31_001DE9D0) * 6.2831855f / (f32)D_L31_001DE9D0);
        if (func_L31_003A5888((u8 *)moby, D_L31_001DE9F8) != 0) {
            func_L31_003A55A0((u8 *)moby, 5);
        }
        if (func_0038CF00(moby->pos, vars->v180) < D_L31_001DE968) {
            func_L31_003A55A0((u8 *)moby, 8);
        }
        break;
    case 9:
        func_L01_004561B8(moby);
        if (func_L31_003A53F8(moby) != 0) {
            func_L31_003A55A0((u8 *)moby, 3);
        }
        func_L31_003478E8(moby, moby->pos, vars->v160, D_L31_001DE9BC, D_L31_001DE9B0, 0.0f, 0.0f, 1000.0f, 1.0f, 0.0f, 0);
        if (!(moby->b60 & 2)) {
            break;
        }
        if (D_L31_001DE9F0 < func_003824E0(0.0f, 1.0f)) {
            if (moby->b43 == 0) {
                break;
            }
            func_003C3A10(moby, 0, 0, D_L31_001DE9B4);
        } else {
            if (moby->b43 == 1) {
                break;
            }
            func_003C3A10(moby, 1, 0, D_L31_001DE9B4);
        }
        break;
    case 10:
        if (func_L01_004561B8(moby) != 0) {
            func_L31_003478E8(moby, moby->pos, vars->v160, D_L31_001DE9BC, D_L31_001DE9B0, 0.0f, 0.0f, 1000.0f, 0.0f, D_L31_001DE988, 0);
        }
        func_L31_003478E8(moby, moby->pos, vars->v160, D_L31_001DE9BC, D_L31_001DE9B0, 0.0f, 0.0f, 1000.0f, 0.0f, D_L31_001DE988, 0);
        if (moby->b60 & 2) {
            func_L31_003A5A88((u8 *)moby);
        }
        break;
    case 11:
        func_L01_004561B8(moby);
        func_L31_003478E8(moby, moby->pos, vars->v160, D_L31_001DE9BC, D_L31_001DE9B0, 0.0f, 0.0f, 1000.0f, 1.0f, 0.0f, 0);
        if (!(moby->b60 & 2)) {
            break;
        }
        if (vars->w1C8 == 1 && func_00382380(D_001A4C60, vars->w1B0, 0) == 0) {
            func_L31_003A55A0((u8 *)moby, 7);
            break;
        }
        func_L31_003A5A88((u8 *)moby);
        break;
    /* Turn round to face the target. */
    case 12: {
        f32 turn_left;
        f32 max_speed;
        f32 speed_ratio;
        f32 alignment;

        if (func_L01_004561B8(moby) != 0) {
            vars->f1D0 = func_L31_003A5B00(moby, vars->v180);
            vars->v160[0] = 0.0f;
        }
        turn_left = func_0038DB00(vars->f1D0, moby->fF8);
        if (D_L31_001DE960 < fabs_asm(turn_left)) {
            func_L01_00448890(&moby->fF8, vars->a1C4, vars->f1D0 == 0.0f ? 1 : -1, vars->f1D0, D_L31_001DE958, D_L31_001DE95C, D_L31_001DE964);
            if (turn_left > 2.0943952f) {
                turn_left = 2.0943952f;
            } else if (turn_left < -2.0943952f) {
                turn_left = -2.0943952f;
            }
            vars->fB8 = turn_left * 0.5f;
            vars->f138 = turn_left * 0.4f;
        } else {
            func_L31_003A5A88((u8 *)moby);
        }
        if (vars->w1C8 == 0) {
            max_speed = D_L31_001DE9EC;
        } else {
            max_speed = D_L31_001DE9D8;
        }
        speed_ratio = func_0038CEA8(vars->v160) / max_speed;
        alignment = func_0038D098(func_0038DB48(turn_left));
        if (alignment < 0.0f) {
            alignment = 0.0f;
        }
        moby->f48 = func_003C4088(speed_ratio, D_L31_001DEA04, fabs_asm(turn_left) / 2.0943952f);
        max_speed = max_speed * fabs_asm(alignment);
        ((Fn5818_003A4410)func_L31_003A5818)(moby, vars->v180, 0, D_L31_001DE968, D_L31_001DE9D8, D_L31_001DE9C4, D_L31_001DE9C8);
        if (max_speed < vars->v160[0]) {
            vars->v160[0] = max_speed;
        } else if (vars->v160[0] < -max_speed) {
            vars->v160[0] = -max_speed;
        }
        func_L31_003478E8(moby, moby->pos, vars->v160, D_L31_001DE9BC, D_L31_001DE9B0, max_speed, 0.0f, 1000.0f, 1.0f, 0.0f, 0);
        break;
    }
    case 13:
        func_L01_004561B8(moby);
        if (func_L01_00456250(moby) != 0 || func_00382380(D_001A4C60, vars->w1B8, 0) != 0) {
            func_L31_003A5A88((u8 *)moby);
        }
        func_L31_003478E8(moby, moby->pos, vars->v160, D_L31_001DE9BC, D_L31_001DE9B0, 0.0f, 0.0f, 1000.0f, 1.0f, 0.0f, 0);
        break;
    }
    func_L01_0044E850(moby, vars->a50, 1, D_L31_001DEA14, D_L31_001DEA10);
    func_L01_0044E850(moby, vars->aD0, 2, D_L31_001DEA0C, D_L31_001DEA08);
}
/* localdecomp:end func_L31_003A4410 */
