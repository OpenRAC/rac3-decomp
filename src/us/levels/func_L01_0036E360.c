/* NTSC-U counterpart of func_L01_0036F330 (src/levels/shared/L01_0036B670.c). */
#include "common.h"
#include "vu0.h"
extern u8 D_001425C0[];
#include "vu0.h"
extern void func_00389158(void *, void *, void *, f32);
#include "vu0.h"
extern void func_003BDA38(s32, s32, void *);
#include "vu0.h"
#include "vu0.h"
extern void func_00389158(void *, void *, void *, f32);
#include "vu0.h"
extern u8 *D_001D52FC;
extern u8 D_00142A60[];
#include "vu0.h"


/* localdecomp:start func_L01_0036E360 */
#include "vu0.h"
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec_0036F330;
typedef struct { s32 w[6]; } Skip_0036F330;
typedef struct {
    u8 pad_0[0x1D8];
    s32 i1D8;                  /* 0x1D8 */
    u8 pad_1DC[0x6F0 - 0x1DC];
    Vec_0036F330 aim;          /* 0x6F0 */
    u8 pad_700[0x1210 - 0x700];
    s32 fire_button;           /* 0x1210 */
    u8 pad_1214[0x1220 - 0x1214];
    s32 i1220;                 /* 0x1220 */
    u8 pad_1224[0x1430 - 0x1224];
    u8 *lockon_target;         /* 0x1430 */
    u8 pad_1434[0x25C0 - 0x1434];
    u8 *moby;                  /* 0x25C0 */
    s32 state;                 /* 0x25C4 */
    u8 pad_25C8[0x25E9 - 0x25C8];
    u8 b25E9;                  /* 0x25E9 */
    u8 pad_25EA[0x25ED - 0x25EA];
    u8 no_firing;              /* 0x25ED */
    u8 pad_25EE[0x28BC - 0x25EE];
    s32 aiming_fire_wait;      /* 0x28BC */
} Hero_0036F330;
typedef struct {
    u8 pad_0[0x10];
    u8 landing[0x10];          /* 0x10 */
    f32 timer;                 /* 0x20 */
    s32 w24;                   /* 0x24 */
    s32 w28;                   /* 0x28 */
    s32 rumble;                /* 0x2C */
} Vars_0036F330;
typedef struct {
    u8 pad_0[0x10];
    Vec_0036F330 pos;          /* 0x10 */
    u8 phase;                  /* 0x20 */
    u8 pad_21[0x42 - 0x21];
    u8 b42;                    /* 0x42 */
    u8 b43;                    /* 0x43 */
    u8 pad_44[0x60 - 0x44];
    u8 b60;                    /* 0x60 */
    u8 pad_61[0x68 - 0x61];
    Vars_0036F330 *vars;       /* 0x68 */
    u8 pad_6C[0x7C - 0x6C];
    s16 h7C;                   /* 0x7C */
} Moby_0036F330;
typedef struct { u8 pad_0; u8 kind; u8 pad_2[0x50 - 2]; f32 rate; u8 pad_54[0xF0 - 0x54]; } Row_0036F330;
extern Hero_0036F330 D_001A4BE0;
extern u8 *D_001D52FC;
extern s32 D_001D545C;
extern u8 D_001425C0[];
extern u8 D_00142A60[];
extern u8 D_L01_001DB030;
extern s32 D_L01_001D673C;
extern s32 D_L01_001E1DA8_0036E360;
extern f32 D_L01_001DD940;
__asm__(".extern D_L01_001DD940, 4");
extern f32 D_L01_001DD944;
__asm__(".extern D_L01_001DD944, 4");
extern f32 D_L01_001DD948;
__asm__(".extern D_L01_001DD948, 4");
extern f32 D_L01_001DD94C;
__asm__(".extern D_L01_001DD94C, 4");
extern Skip_0036F330 D_L01_001DD950;
extern Skip_0036F330 D_L01_001DD968;
extern u8 D_L01_002B3A40[];
extern Row_0036F330 D_L01_002C5640[];

void func_L01_0036E360(Moby_0036F330 *m)
{
    extern void func_003BDA38(s32, s32, void *);
    extern void func_L01_00441E00(u8 *, s32, s32, s32, s32);
    extern f32 *func_0037E0B8(void *);
    extern f32 func_003887C8(void *, void *);
    extern s32 func_00388398(void *);
    extern u8 *func_L01_0044CF68(void *, void *, f32, f32, f32, f32, void *, s32, s32, s32, f32, s32, void *, s32, s32, s32);
    extern void func_L01_0036EA80(void *, void *, void *, void *, f32, f32, f32, f32);
    extern s32 func_L01_004C3E68(f32, void *, void *, void *, void *, void *, s32, s32);
    extern void func_L01_004E6CB0(void);
    extern s32 func_L01_0050D8F8(s32, s32);
    extern void func_L01_004E6A08(s32);
    extern s32 func_L01_003F0118(void *, s32);
    extern void func_00389158(void *, void *, void *, f32);
    extern f32 func_00388770(void *);
    extern void func_00388830(void *, void *, f32);
    extern void func_L01_00361880(void *, void *, void *, s32, s32);
    extern void func_0039FE80(s32, s32, void *);
    extern s32 func_L01_0050DA08(s32);
    extern void func_L01_003F0338(s32, s32);
    extern void func_L01_0040BB20(void *);
    extern void func_L01_004026A0(void *, void *);
    extern void func_L01_0036EA28();
    Vars_0036F330 *vars = m->vars;
    u8 *target;
    Vec_0036F330 pos;
    union { Skip_0036F330 skip; Vec_0036F330 dir; } u;
    s32 at;
    s32 at2;
    s32 can_fire;
    u8 kind;

    func_003BDA38((s32)m, 0, &pos);
    if (m->b42 == m->b43 && (m->b60 & 2))
        func_L01_00441E00((u8 *)m, 1, 0, 2, 0);
    target = 0;
    if ((D_L01_002C5640 + D_001425C0[0x77])->kind >= 2)
        D_00142A60[0x77] |= 0x20;
    if (D_001A4BE0.lockon_target != 0 && D_001A4BE0.lockon_target[0x20] != 0xFE &&
        D_001A4BE0.lockon_target[0x20] != 0xFD) {
        f32 *health = func_0037E0B8(D_001A4BE0.lockon_target);
        if (health != 0 && 0.0f < *health &&
            func_003887C8(D_001A4BE0.lockon_target + 0x10, &m->pos) < D_L01_001DD940)
            target = D_001A4BE0.lockon_target;
    }
    kind = (D_L01_002C5640 + D_001425C0[0x77])->kind;
    if (kind == 2)
        m->h7C = 3;
    else if (kind == 1)
        m->h7C = kind;
    else if (kind >= 3)
        m->h7C = 7;
    can_fire = 1;
    if (D_001A4BE0.state == 0x1D || D_001A4BE0.state == 1) {
        if (func_00388398(&D_001A4BE0.aiming_fire_wait) == 0)
            can_fire = 0;
    } else {
        D_001A4BE0.aiming_fire_wait = 0x28;
        if (target == 0) {
            u.skip = D_L01_001DD950;
            target = func_L01_0044CF68(&pos, &D_001A4BE0.aim, 0.39269909262657166f, 1.5707963705062866f,
                                       11.100000381469727f, 0.0f, &at, 0, 0, 0, 0.0f, 0, &u.skip, 1, -1, 0);
        }
    }
    if (D_L01_001DB030 != 0 && D_001D545C == 5) {
        u.skip = D_L01_001DD968;
        target = func_L01_0044CF68(&pos, &D_001A4BE0.aim, 0.8726646304130554f, 1.0471975803375244f,
                                   30.0f, 0.0f, &at2, 0, 0, 0, 0.0f, 0, &u.skip, 1, -1, 0);
        D_L01_001DD940 = 30.0f;
        D_L01_001DD94C = 20.0f;
    } else if (D_L01_001D673C != 0) {
        D_L01_001DD940 = 6.0f;
        D_L01_001DD94C = 12.5f;
    } else {
        D_L01_001DD940 = 12.0f;
        D_L01_001DD94C = 12.5f;
    }
    func_L01_0036EA80(&u.dir, &pos, target, 0, D_L01_001DD944, D_L01_001DD940,
                      D_L01_001DD94C * 0.0166666675f, D_L01_001DD948 * 0.000277777785f);
    vars->w24 = func_L01_004C3E68(0.00361111108f, &pos, &u.dir, vars, vars->landing, m, 0, 0);
    switch (m->phase) {
    case 0:
        m->phase = 1;
        vars->rumble = -1;
        vars->timer = 0.0f;
        vars->w28 = 0;
    case 1:
        if (D_001A4BE0.i1D8 >= 0x15)
            func_L01_004E6CB0();
        if (can_fire && vars->timer == 0.0f && D_001A4BE0.no_firing == 0 &&
            (*(s32 *)(D_001D52FC + 0x1A0) & D_001A4BE0.fire_button) &&
            D_001A4BE0.i1220 >= 0x17) {
            if (func_L01_0050D8F8(-1, 1)) {
                D_L01_001E1DA8_0036E360 = 1;
                func_L01_004E6A08(-1);
                vars->rumble = func_L01_003F0118(D_L01_002B3A40, 0);
                func_L01_00441E00((u8 *)m, 2, 0, 2, 0);
                if (target != 0 && *(s16 *)(target + 0xAA) == 0x1A13 && D_L01_001DB030 != 0) {
                    vec_sub_ab(&u.dir, target + 0x10, &pos);
                    func_00388830(&u.dir, &u.dir, 0.583333373f);
                    func_00389158(&u.dir, &u.dir, D_001A4BE0.moby + 0xD0, -0.15707963705062866f);
                }
                if (D_L01_001DB030 == 0) {
                    if (func_00388770(&u.dir) > 0.5f)
                        func_00388830(&u.dir, &u.dir, 0.366666675f);
                }
                func_L01_00361880(&pos, &u.dir, m, 0, 0);
                func_0039FE80(0, 0, m);
                vars->timer = 1.0f / (D_L01_002C5640 + D_001425C0[0x77])->rate;
            } else if ((*(s32 *)(D_001D52FC + 0x1A4) & D_001A4BE0.fire_button) || D_L01_001E1DA8_0036E360 == 1) {
                func_0039FE80(1, 0, m);
                D_L01_001E1DA8_0036E360 = 0;
            }
            if (!((*(s32 *)(D_001D52FC + 0x1A0) & D_001A4BE0.fire_button) && func_L01_0050DA08(-1) &&
                  D_001A4BE0.b25E9 != 0) && vars->rumble >= 0) {
                func_L01_003F0338(vars->rumble, 0);
                vars->rumble = -1;
            }
        }
        break;
    }
    func_L01_0040BB20(&vars->timer);
    func_L01_004026A0(func_L01_0036EA28, m);
}
/* localdecomp:end func_L01_0036E360 */
