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

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_003480E0;
typedef struct {
    u8 pad0[0x44];
    u8 b44;
    u8 pad45[0x4B];
    V4_003480E0 move;
    u8 padA0[0x10];
    f32 fB0;
    f32 fB4;
    s32 fB8;
    s32 fBC;
    s32 fC0;
    f32 fC4;
    u8 fC8[4];
} Vars_003480E0;
typedef struct {
    u8 pad0[0x10];
    V4_003480E0 pos;
    u8 state;
    u8 pad21[0x22];
    u8 b43;
    u8 pad44[4];
    f32 f48;
    u8 pad4C[0x14];
    u8 flags;
    u8 pad61[7];
    Vars_003480E0 *vars;
    u8 pad6C[0x28];
    u8 b94;
    u8 pad95;
    u16 h96;
    s32 f98;
    u8 pad9C[0x24];
    u8 fC0[0x30];
    u8 fF0[8];
    f32 fF8;
} Moby_003480E0;

/* localdecomp:start func_L31_003480E0 */
#include "vu0.h"
/* Vidcomic 1 actor state machine (levels 31 and 36). States 6 and 8 read the hero's x as a float (D_001A4C60_x, another
 * spelling of D_001A4C60) while func_L31_00349350 gets the position vector: two symbols, so gcse does not share one
 * %hi register across those states (retail rebuilds it there; s0 holds it in states 4, 7 and 9). */


extern f32 D_001A4C60[];
extern f32 D_001A4C60_x[];
extern s32 D_L31_001DCFFC;
__asm__(".extern D_L31_001DCFFC, 4");
extern f32 D_L31_001DD000;
__asm__(".extern D_L31_001DD000, 4");
extern f32 D_L31_001DD004;
__asm__(".extern D_L31_001DD004, 4");
extern f32 D_L31_001DD00C;
__asm__(".extern D_L31_001DD00C, 4");
extern f32 D_L31_001DD014;
__asm__(".extern D_L31_001DD014, 4");
extern f32 D_L31_001DD018;
__asm__(".extern D_L31_001DD018, 4");
extern f32 D_L31_001DD024;
__asm__(".extern D_L31_001DD024, 4");
extern f32 D_L31_001DD030;
__asm__(".extern D_L31_001DD030, 4");
extern f32 D_L31_001DD03C;
__asm__(".extern D_L31_001DD03C, 4");
extern f32 D_L31_001DD040;
__asm__(".extern D_L31_001DD040, 4");
extern f32 D_L31_001DD044;
__asm__(".extern D_L31_001DD044, 4");
extern f32 D_L31_001DD068;
__asm__(".extern D_L31_001DD068, 4");
extern f32 D_L31_001DD078;
__asm__(".extern D_L31_001DD078, 4");
extern f32 D_L31_001DD07C;
__asm__(".extern D_L31_001DD07C, 4");
extern f32 D_L31_001DD080;
__asm__(".extern D_L31_001DD080, 4");
extern f32 D_L31_001DD084;
__asm__(".extern D_L31_001DD084, 4");
extern f32 D_L31_001DD088;
__asm__(".extern D_L31_001DD088, 4");
extern f32 D_L31_001DD08C;
__asm__(".extern D_L31_001DD08C, 4");

extern void func_L31_00348EE8();
extern void func_L31_00348FE8(void *, s32);
extern void func_L31_00348BD8();
extern s32 func_L01_004561B8(void *);
extern void func_003A52A0(s32, s32, void *);
extern void func_L31_003478E8(void *, void *, void *, f32, f32, f32, f32, f32, f32, f32, s32);
extern s32 func_L01_0044E1B8(void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_L30_0034CB68(void *, void *, s32, s32, s32, s32, f32, f32);
extern void func_L31_003A4280(void *, s32);
extern void func_L30_0034DAC0(void *);
extern void func_003C2880(void *);
extern s32 func_L31_00346800(void *, void *, s32, f32);
extern void func_003C3A10(void *, s32, s32, s32);
extern f32 func_0038DAB8(f32, f32);
extern void func_0038D308(void *, void *);
extern s32 func_L31_00346798(void *, f32, f32, f32);
extern s32 func_L31_00349350(void *, void *);
extern s32 func_00382380(void *, s32, s32);
extern f32 func_L31_00349270(void *);
extern f32 func_L31_00349380(void *);
extern void func_L31_00346B10(void *, f32, f32, f32, f32, f32, void *);
extern s32 func_L31_00427608(void *, f32, f32);
extern s32 func_L01_00456250(void *);
extern s32 func_L01_00456500(void *, s32);

/* State machine of a vid-comic enemy: it sleeps until triggered, falls and lands, waits, turns,
   patrols within its cuboid, chases the hero along x, attacks, reacts to hits and dies. */
void func_L31_003480E0(Moby_003480E0 *moby) {
    Vars_003480E0 *vars = moby->vars;

    if (moby->state == 0) {
        func_L31_00348EE8(moby);
        func_L31_00348FE8(moby, vars->fB8 ? 0xA : 3);
    }
    func_L31_00348BD8(moby);
    switch (moby->state) {
    case 1:
        if (func_L01_004561B8(moby)) {
            func_003A52A0(0, 0, moby);
        }
        if (moby->flags & 2) {
            func_L31_00348FE8(moby, 8);
        }
        func_L31_003478E8(moby, &moby->pos, &vars->move, D_L31_001DD044, vars->fB4, 0.0f, 0.0f, D_L31_001DD088, 1.0f, 0.0f, 1);
        if (func_L01_0044E1B8(moby, D_L31_001DD00C)) {
            V4_003480E0 d;
            vec_sub_ba(&d, D_001A4C60, &moby->pos);
            func_0038CF68(&d, &d, 1.0f);
            func_L30_0034CB68(moby, &d, 1, 2, 0, 0, (f32)vars->b44, vars->fC4);
        }
        break;
    case 0x42:
        if (func_L01_004561B8(moby)) {
            func_L31_003A4280(moby, -1);
            func_L30_0034DAC0(vars->fC8);
            func_003C2880(moby);
        }
        break;
    case 2:
        if (func_L01_004561B8(moby)) {
            moby->f98 = 0;
            func_L31_003478E8(moby, &moby->pos, &vars->move, D_L31_001DD044, vars->fB4, 0.0f, 0.0f, D_L31_001DD088, 0.0f, D_L31_001DD030, 1);
        }
        func_L31_003478E8(moby, &moby->pos, &vars->move, D_L31_001DD044, vars->fB4, 0.0f, 0.0f, D_L31_001DD088, 0.0f, D_L31_001DD030, 1);
        if (moby->flags & 2) {
            func_L31_00348FE8(moby, 0x42);
        }
        break;
    case 3:
        func_L01_004561B8(moby);
        func_L31_003478E8(moby, &moby->pos, &vars->move, D_L31_001DD044, vars->fB4, D_L31_001DD080, D_L31_001DD084, D_L31_001DD088, 0.0f, D_L31_001DD068, 1);
        if (func_L31_00346800(moby, &moby->pos, 1, vars->fB4)) {
            func_L31_00348FE8(moby, 7);
        }
        break;
    case 4:
        func_L01_004561B8(moby);
        func_L31_003478E8(moby, &moby->pos, &vars->move, D_L31_001DD044, vars->fB4, 0.0f, 0.0f, D_L31_001DD088, 1.0f, 0.0f, 1);
        if ((moby->flags & 2) && moby->b43 == 7) {
            func_003C3A10(moby, 1, 0, 1);
            moby->h96 = 0;
        }
        if (moby->b43 == 1 && moby->h96 == 1) {
            moby->fF8 = func_0038DAB8(moby->fF8, 3.1415927f);
            func_0038D308(moby->fC0, moby->fF0);
        }
        if (func_L01_0044E1B8(moby, D_L31_001DD040) && moby->b43 == 1) {
            if (func_L31_00346798(moby, 3.1415927f, 0.0f, D_L31_001DD03C) && func_L31_00349350(moby, D_001A4C60)) {
                func_L31_00348FE8(moby, 8);
            } else if (func_L31_00349350(moby, D_001A4C60)) {
                func_L31_00348FE8(moby, 4);
            } else if (func_00382380(&moby->pos, vars->fC0, 0)) {
                func_L31_00348FE8(moby, 6);
            } else {
                func_L31_00348FE8(moby, 5);
            }
        }
        break;
    case 5:
        func_L01_004561B8(moby);
        func_L31_003478E8(moby, &moby->pos, &vars->move, D_L31_001DD044, vars->fB4, 0.0f, 0.0f, D_L31_001DD088, 1.0f, 0.0f, 1);
        if (func_L31_00346798(moby, 3.1415927f, 0.0f, D_L31_001DD03C) && func_L31_00349350(moby, D_001A4C60)) {
            func_L31_00348FE8(moby, 8);
        }
        if (moby->flags & 2) {
            func_L31_00348FE8(moby, 4);
        }
        break;
    /* Patrol: walk towards a target x, picking a new one on each entry. */
    case 6: {
        f32 a;
        if (func_L01_004561B8(moby)) {
            f32 b;
            if (moby->b94 == 8) {
                b = D_001A4C60_x[0];
            } else {
                b = func_L31_00349270(moby);
            }
            vars->fB0 = b;
        }
        moby->f48 = D_L31_001DD000 * fabs_asm(vars->move.x) / D_L31_001DD080;
        if (!func_00382380(&moby->pos, vars->fC0, 0)) {
            func_L31_00348FE8(moby, 5);
        }
        if (!func_L31_00346800(moby, &moby->pos, 1, vars->fB4)) {
            func_L31_00348FE8(moby, 3);
        }
        a = func_L31_00349380(moby);
        func_L31_00346B10(moby, a, D_L31_001DD004, D_L31_001DD080, D_L31_001DD078, D_L31_001DD07C, &vars->move);
        func_L31_003478E8(moby, &moby->pos, &vars->move, D_L31_001DD044, vars->fB4, D_L31_001DD080, D_L31_001DD084, D_L31_001DD088, 0.0f, D_L31_001DD068, 1);
        if (fabs_asm(vars->move.x) < D_L31_001DD08C && moby->b43 == 6 && a != vars->fB0) {
            func_003C3A10(moby, 1, 0, (D_L31_001DCFFC * 5 + 2) / 6);
        }
        if (D_L31_001DD08C <= fabs_asm(vars->move.x) && moby->b43 != 6) {
            func_003C3A10(moby, 6, 0, (D_L31_001DCFFC * 5 + 2) / 6);
        }
        if (moby->b43 != 6) {
            moby->f48 = 1.0f;
        }
        if (func_L31_00349350(moby, D_001A4C60)) {
            if (func_L31_00346798(moby, 3.1415927f, 0.0f, D_L31_001DD03C)) {
                func_L31_00348FE8(moby, 8);
            } else {
                func_L31_00348FE8(moby, 4);
            }
        }
        if (fabs_asm(vars->fB0 - moby->pos.x) < D_L31_001DD004) {
            func_L31_00348FE8(moby, 4);
        }
        break;
    }
    case 7:
        func_L01_004561B8(moby);
        if (!func_L31_00346800(moby, &moby->pos, 1, vars->fB4)) {
            func_L31_00348FE8(moby, 3);
        }
        if (moby->flags & 2) {
            if (func_L31_00346798(moby, 3.1415927f, 0.0f, D_L31_001DD03C) && func_L31_00349350(moby, D_001A4C60)) {
                func_L31_00348FE8(moby, 8);
            } else if (!func_L31_00349350(moby, D_001A4C60)) {
                func_L31_00348FE8(moby, 6);
            } else {
                func_L31_00348FE8(moby, 4);
            }
        }
        break;
    case 8: {
        f32 a;
        func_L01_004561B8(moby);
        a = func_L31_00349380(moby);
        func_L31_00346B10(moby, a, D_L31_001DD004, D_L31_001DD080, D_L31_001DD078, D_L31_001DD07C, &vars->move);
        func_L31_003478E8(moby, &moby->pos, &vars->move, D_L31_001DD044, vars->fB4, D_L31_001DD080, D_L31_001DD084, D_L31_001DD088, 0.0f, D_L31_001DD068, 1);
        moby->f48 = D_L31_001DD000 * fabs_asm(vars->move.x) / D_L31_001DD080;
        if (fabs_asm(vars->move.x) < D_L31_001DD08C && moby->b43 == 6 && a != D_001A4C60_x[0]) {
            func_003C3A10(moby, 1, 0, (D_L31_001DCFFC * 5 + 2) / 6);
        }
        if (D_L31_001DD08C <= fabs_asm(vars->move.x) && moby->b43 != 6) {
            func_003C3A10(moby, 6, 0, (D_L31_001DCFFC * 5 + 2) / 6);
        }
        if (moby->b43 != 6) {
            moby->f48 = 1.0f;
        }
        if (!func_L31_00346798(moby, 3.1415927f, 0.0f, D_L31_001DD03C)) {
            func_L31_00348FE8(moby, 4);
        }
        if (!func_L31_00349350(moby, D_001A4C60)) {
            func_L31_00348FE8(moby, 6);
        }
        if (func_L31_00427608(moby, D_L31_001DD014, D_L31_001DD018)) {
            func_L31_00348FE8(moby, 1);
        }
        if (!func_L31_00346800(moby, &moby->pos, 1, vars->fB4)) {
            func_L31_00348FE8(moby, 3);
        }
        break;
    }
    case 9:
        if (func_L01_004561B8(moby)) {
            func_L31_003478E8(moby, &moby->pos, &vars->move, D_L31_001DD044, vars->fB4, 0.0f, 0.0f, D_L31_001DD088, 0.0f, D_L31_001DD024, 1);
        }
        func_L31_003478E8(moby, &moby->pos, &vars->move, D_L31_001DD044, vars->fB4, 0.0f, 0.0f, D_L31_001DD088, 0.0f, D_L31_001DD024, 1);
        if (moby->flags & 2) {
            if (func_L31_00346798(moby, 3.1415927f, 0.0f, D_L31_001DD03C) && func_L31_00349350(moby, D_001A4C60)) {
                func_L31_00348FE8(moby, 8);
            } else if (!func_L31_00349350(moby, D_001A4C60)) {
                func_L31_00348FE8(moby, 6);
            } else {
                func_L31_00348FE8(moby, 4);
            }
        }
        break;
    case 10:
        func_L01_004561B8(moby);
        if (func_L01_00456250(moby) || func_L01_00456500(D_001A4C60, vars->fBC)) {
            func_L31_00348FE8(moby, 8);
        }
        func_L31_003478E8(moby, &moby->pos, &vars->move, D_L31_001DD044, vars->fB4, 0.0f, 0.0f, D_L31_001DD088, 1.0f, 0.0f, 1);
        break;
    }
}
/* localdecomp:end func_L31_003480E0 */

/* localdecomp:start func_L31_00348BD8 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_00348BD8;

typedef struct {
    u8 pad0[0x30];
    f32 f30;
    u8 pad34[0x70 - 0x34];
    u8 f70[7];
    u8 f77;
    u8 pad78[0x90 - 0x78];
    V4_00348BD8 f90;
    u8 padA0[4];
    s32 fA4;
    u8 padA8[0xC8 - 0xA8];
    u8 fC8[4];
    s32 fCC;
} P_00348BD8;

typedef struct {
    u8 pad0[0xAA];
    s16 fAA;
} C_00348BD8;

typedef struct {
    u8 pad0[0x10];
    V4_00348BD8 f10;
    C_00348BD8 *f20;
    u8 pad24[0x2C - 0x24];
    f32 f2C;
} T_00348BD8;

typedef struct {
    u8 pad0[0x14];
    f32 f14;
    f32 f18;
    u8 pad1C[4];
    u8 f20;
    u8 pad21[0x68 - 0x21];
    P_00348BD8 *f68;
    u8 pad6C[0x94 - 0x6C];
    u8 f94;
    u8 pad95;
    u16 f96;
    u8 pad98[0xA8 - 0x98];
    u8 fA8;
} M_00348BD8;

extern s32 func_0038CAD0(void *);
extern void func_L01_0044ABD0(void *, void *);
extern void func_003C2F58(void *, s32, void *);
extern f32 func_0038D098(f32);
extern s32 func_0038DBD8(s32, s32, f32);
extern f32 func_003C4088(f32, f32, f32);
extern void func_L30_0034CF28(void *, void *, s32, f32, f32);
extern void *func_L01_00447490(void *, u32, s32);
extern void func_003C4A40(void *, void *);
extern void func_003A52A0(s32, s32, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_L31_00348FE8(void *, s32);
extern void func_L31_003473F0(void *, f32, f32);

extern s32 D_L31_001DF340;
extern s32 D_L31_001DD050;
extern s32 D_L31_001DD048;
extern s32 D_L31_001DD04C;
extern s32 D_L31_001DD064;
extern f32 D_L31_001DD05C;
extern f32 D_L31_001DD060;
extern s32 D_L31_001DD054;
extern s32 D_L31_001DD058;
extern f32 D_L31_001DD02C;
extern f32 D_L31_001DD020;
extern f32 D_L31_001DD074;
extern f32 D_L31_001DD070;
typedef struct {
    u8 pad0[0x84];
    f32 f84;
    u8 pad88[0x25C0 - 0x88];
    C_00348BD8 *f25C0;
} G_00348BD8;
extern G_00348BD8 D_001A4BE0;
__asm__(".extern D_L31_001DD050, 4");
__asm__(".extern D_L31_001DD048, 4");
__asm__(".extern D_L31_001DD04C, 4");
__asm__(".extern D_L31_001DD064, 4");
__asm__(".extern D_L31_001DD05C, 4");
__asm__(".extern D_L31_001DD060, 4");
__asm__(".extern D_L31_001DD054, 4");
__asm__(".extern D_L31_001DD058, 4");
__asm__(".extern D_L31_001DD02C, 4");
__asm__(".extern D_L31_001DD020, 4");
__asm__(".extern D_L31_001DD074, 4");
__asm__(".extern D_L31_001DD070, 4");

/* Per-frame upkeep of a vid-comic enemy: hit flash and glow light, damage handling with
   knockback (state 2 when health runs out, else 9), keeping it on the hero's plane and pushing
   the hero out of its body. */
void func_L31_00348BD8(M_00348BD8 *moby) {
    P_00348BD8 *vars = moby->f68;
    T_00348BD8 *hit;
    V4_00348BD8 knockback;
    V4_00348BD8 light_pos;
    V4_00348BD8 body_pos;
    f32 light_size;

    func_0038CAD0(&vars->fA4);
    func_L01_0044ABD0(moby, vars->f70);
    func_003C2F58(moby, 1, &light_pos);
    vars->fCC = func_0038DBD8(D_L31_001DD048, D_L31_001DD04C,
        func_0038D098((f32)(D_L31_001DF340 % D_L31_001DD050) / (f32)D_L31_001DD050 * 6.2831855f) * 0.5f + 0.5f);
    light_size = func_003C4088(D_L31_001DD05C, D_L31_001DD060,
        func_0038D098((f32)(D_L31_001DF340 % D_L31_001DD064) / (f32)D_L31_001DD064 * 6.2831855f) * 0.5f + 0.5f);
    if (moby->f20 != 0x42) {
        if (moby->f94 != 4 || D_L31_001DD054 < moby->f96 || moby->f96 < D_L31_001DD058) {
            func_L30_0034CF28(&light_pos, vars->fC8, vars->fCC, light_size, 0.0f);
        }
    }
    hit = func_L01_00447490(moby, 0x10000, 0);
    if (hit != 0) {
        moby->fA8 = 0xFF;
        if (0.0f < hit->f2C && hit->f20->fAA != 0x1644 && moby->f20 != 0x42 && moby->f20 != 2 && vars->fA4 <= 0) {
            vars->f77 = 0xFF;
            vars->f30 = 0.0f;
            vars->fA4 = 0xC;
            func_003C4A40(moby, vars->f70);
            func_003A52A0(5, 0, moby);
            if (vars->f30 <= 0.0f) {
                if (hit->f20 == D_001A4BE0.f25C0) {
                    func_0038CF68(&knockback, &hit->f10, D_L31_001DD02C);
                    __asm__ __volatile__(
                        "lqc2 $vf1, 0x90(%0)\n"
                        "lqc2 $vf2, 0(%1)\n"
                        "vadd.xyz $vf1, $vf1, $vf2\n"
                        "sqc2 $vf1, 0x90(%0)\n"
                        : : "r"(vars), "r"(&knockback) : "memory");
                }
                func_L31_00348FE8(moby, 2);
            } else {
                if (hit->f20 == D_001A4BE0.f25C0) {
                    func_0038CF68(&knockback, &hit->f10, D_L31_001DD020);
                    __asm__ __volatile__(
                        "lqc2 $vf1, 0x90(%0)\n"
                        "lqc2 $vf2, 0(%1)\n"
                        "vadd.xyz $vf1, $vf1, $vf2\n"
                        "sqc2 $vf1, 0x90(%0)\n"
                        : : "r"(vars), "r"(&knockback) : "memory");
                }
                func_L31_00348FE8(moby, 9);
            }
        }
    }
    moby->f14 = D_001A4BE0.f84;
    if (moby->f96 <= 0xFFFE) {
        moby->f96++;
    }
    func_003C2F58(moby, 4, &body_pos);
    body_pos.z = moby->f18;
    if (moby->f20 != 0x42 && moby->f20 != 2) {
        func_L31_003473F0(&body_pos, D_L31_001DD074, D_L31_001DD070);
    }
}
/* localdecomp:end func_L31_00348BD8 */

/* localdecomp:start func_L31_00348EE8 */
typedef struct {
    u8 pad0[0x24];
    f32 unk24;
} Cls_00348EE8;

typedef struct {
    u8 pad0[0x30];
    f32 unk30;
    s16 unk34;
    u8 pad36[0x44 - 0x36];
    u8 unk44;
    u8 pad45[0x7C - 0x45];
    s16 unk7C;
    s16 unk7E;
    u8 unk80[0xB4 - 0x80];
    f32 unkB4;
    u8 padB8[0xC4 - 0xB8];
    f32 unkC4;
    s32 unkC8;
    s32 unkCC;
} Vars_00348EE8;

typedef struct {
    u8 pad0[0x24];
    Cls_00348EE8 *cls;
    u8 pad28[0x2C - 0x28];
    f32 scale;
    u8 pad30[0x68 - 0x30];
    Vars_00348EE8 *vars;
} Moby_00348EE8;

__asm__(".extern D_L31_001DD06C, 4");
__asm__(".extern D_L31_001DD010, 4");
__asm__(".extern D_L31_001DD048, 4");
extern f32 D_L31_001DD06C;
extern f32 D_L31_001DD010;
extern s32 D_L31_001DD048;
extern void func_L31_00346998(void *, void *);

/* Initialises a vid-comic enemy's variables: default health 2 and damage 1, the motion record,
   and reach values scaled by the moby's size. */
void func_L31_00348EE8(Moby_00348EE8 *moby) {
    Vars_00348EE8 *vars = moby->vars;

    if (vars->unk34 <= 0.0f) {
        vars->unk34 = 2;
    }
    vars->unk30 = vars->unk34;
    if (vars->unk44 <= 0.0f) {
        vars->unk44 = 1;
    }
    vars->unk7C = 4;
    vars->unk7E = 15;
    func_L31_00346998(moby, vars->unk80);
    vars->unkB4 = D_L31_001DD06C * moby->scale / moby->cls->unk24;
    vars->unkC4 = D_L31_001DD010 * moby->scale / moby->cls->unk24;
    vars->unkC8 = -1;
    vars->unkCC = D_L31_001DD048;
}
/* localdecomp:end func_L31_00348EE8 */
