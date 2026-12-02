/* NTSC-U counterpart of func_L01_0038B280 (src/levels/shared/L01_00386B38.c). */
#include "common.h"

/* localdecomp:start func_L01_00389F58 */
#include "vu0.h"

typedef struct {
    u8 pad_0[0x10];
    u8 landing[0x10];          /* 0x10 */
    f32 timer;                 /* 0x20 */
    s32 w24;                   /* 0x24 */
    u8 pad_28[4];
    s32 rumble;                /* 0x2C */
} InfVars_38B280_0038B280;
typedef struct {
    u8 pad_0[0x10];
    vu0_v4 pos;                /* 0x10 */
    u8 phase;                  /* 0x20 */
    u8 pad_21[0x42 - 0x21];
    u8 b42;                    /* 0x42 */
    u8 b43;                    /* 0x43 */
    u8 pad_44[0x60 - 0x44];
    u8 b60;                    /* 0x60 */
    u8 pad_61[0x68 - 0x61];
    InfVars_38B280_0038B280 *vars;      /* 0x68 */
    u8 pad_6C[0xC0 - 0x6C];
    u8 matrix[0x10];           /* 0xC0 */
    u8 forward[0x10];          /* 0xD0 */
} Inf_38B280_0038B280;
typedef struct { u8 pad_0[0x50]; f32 rate; u8 pad_54[0xF0 - 0x54]; } Row_38B280_0038B280;
typedef struct { s32 w[5]; } Skip_38B280_0038B280;

typedef struct {
    u8 pad_0[0x80];
    vu0_v4 pos;                /* 0x80 */
    u8 pad_90[0x1D8 - 0x90];
    s32 i1D8;                  /* 0x1D8 */
    u8 pad_1DC[0x6F0 - 0x1DC];
    vu0_v4 aim;                /* 0x6F0 */
    u8 pad_700[0x1210 - 0x700];
    s32 fire_button;           /* 0x1210 */
    u8 pad_1214[0x1220 - 0x1214];
    s32 i1220;                 /* 0x1220 */
    u8 pad_1224[0x1430 - 0x1224];
    u8 *lockon_target;         /* 0x1430 */
    u8 pad_1434[0x16B0 - 0x1434];
    s32 mode;                  /* 0x16B0 */
    u8 pad_16B4[0x25C0 - 0x16B4];
    u8 *camera;                /* 0x25C0 */
    s32 state;                 /* 0x25C4 */
    u8 pad_25C8[0x25E9 - 0x25C8];
    u8 b25E9;                  /* 0x25E9 */
    u8 pad_25EA[0x25ED - 0x25EA];
    u8 no_firing;              /* 0x25ED */
    u8 pad_25EE[0x2874 - 0x25EE];
    s16 h2874;                 /* 0x2874 */
    u8 pad_2876[0x28BC - 0x2876];
    s32 aiming_fire_wait;      /* 0x28BC */
} Hero_38B280_0038B280;
extern Hero_38B280_0038B280 D_001A4BE0;
extern u8 *D_001D52FC;
extern u8 D_001425F7[];
extern s32 D_L01_001D673C_00389F58;
extern s32 D_L01_001E1F94_00389F58;
extern f32 D_L01_001DDF30_00389F58;
__asm__(".extern D_L01_001DDF30_00389F58, 4");
extern f32 D_L01_001DDF34_00389F58;
__asm__(".extern D_L01_001DDF34_00389F58, 4");
extern f32 D_L01_001DDF38_00389F58;
__asm__(".extern D_L01_001DDF38_00389F58, 4");
extern f32 D_L01_001DDF3C_00389F58;
__asm__(".extern D_L01_001DDF3C_00389F58, 4");
extern f32 D_L01_001DDF40_00389F58[2];
__asm__(".extern D_L01_001DDF40_00389F58, 8");
extern Skip_38B280_0038B280 D_L01_001DDF50_00389F58;
extern u8 D_L01_002B3D60_00389F58[];
extern Row_38B280_0038B280 D_L01_002C5640_00389F58[];
extern u8 D_L01_001D66B0_00389F58[8];
extern u8 *D_L01_002212BC_00389F58[];

extern void func_003BDA38(void *, s32, void *);
extern u8 *func_0037E0B8(void *);
extern s32 func_00388398(void *);
extern u8 *func_L01_0044CF68(void *, void *, f32, f32, f32, f32, void *, s32, s32, s32, f32, s32, void *, s32, s32, s32);
extern void func_L01_004C3888(void *out, void *in, void *target, s32 b, f32 c, f32 d, f32 e, f32 f);
extern s32 func_L01_004C3E68(f32 h, void *a, void *b, void *c, void *d, void *e, s32 f, s32 g);
extern void func_L01_00441E00(u8 *, s32, s32, s32, s32);
extern void func_003886E8(void *, void *, f32);
extern void func_L01_004E6CB0(void);
extern s32 func_L01_0050D8F8(s32, s32);
extern void func_L01_004E6A08(s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern s32 func_L01_003F0118(void *, void *);
extern f32 func_00388770(void *);
extern void func_00388830(void *, void *, f32);
extern void func_L01_0038EE78(void *, void *, void *);
extern s32 func_0039FE80(s32, s32, void *);
extern s32 func_L01_0050DA08(s32);
extern void func_L01_003F0338(s32, void *);
extern void func_003888C8(void *, void *, void *);
extern s32 func_0037E208(s32, s32);
extern u8 *func_L01_0046DCB8(void *, void *, s32, u32, s32, s32, s32, s32, f32, f32, f32);
extern s32 func_0037E1D8(s32);
extern void func_L01_004C41E8(void *, void *);
extern f32 func_0037E250(f32, f32);
extern s32 func_0013D3E0(void);
extern void func_L01_00463938(void *, void *, s32, f32, f32);
extern s32 func_L01_0040BB20(void *);
extern void func_L01_004026A0(void *, void *);
extern void func_L01_0038A610(u8 *);

/* infector_v5_update: the Infector's V5 update: entry 0 to fire, 1 for no ammo */
void func_L01_00389F58(Inf_38B280_0038B280 *inf)
{
    InfVars_38B280_0038B280 *vars = inf->vars;
    u8 *target = 0;
    vu0_v4 from;
    union { Skip_38B280_0038B280 skip; vu0_v4 pos; } u;
    vu0_v4 spot;
    vu0_v4 up;
    vu0_v4 at;
    s32 can_fire;
    s32 life;
    u8 *p;

    func_003BDA38(inf, 0, &from);
    if (D_001A4BE0.lockon_target != 0 && D_001A4BE0.lockon_target[0x20] != 0xFE &&
        D_001A4BE0.lockon_target[0x20] != 0xFD) {
        f32 *health = (f32 *)func_0037E0B8(D_001A4BE0.lockon_target);
        if (health != 0 && 0.0f < *health)
            target = D_001A4BE0.lockon_target;
    }
    can_fire = 1;
    if (D_001A4BE0.state == 0x1D || D_001A4BE0.state == 1) {
        if (func_00388398(&D_001A4BE0.aiming_fire_wait) == 0)
            can_fire = 0;
    } else {
        D_001A4BE0.aiming_fire_wait = 40;
        if (target == 0) {
            u.skip = D_L01_001DDF50_00389F58;
            target = func_L01_0044CF68(&from, &D_001A4BE0.aim, 0.39269909262657166f, 0.7853981852531433f,
                                       11.100000381469727f, 0.0f, &at, 0, 0, 0, 0.0f, 0, &u.skip, 1, -1, 0);
        }
    }
    if (D_L01_001D673C_00389F58 != 0) {
        D_L01_001DDF30_00389F58 = 7.800000190734863f;
        D_L01_001DDF34_00389F58 = 9.999999747378752e-06f;
        D_L01_001DDF38_00389F58 = 12.0f;
        D_L01_001DDF3C_00389F58 = 10.0f;
    } else {
        D_L01_001DDF30_00389F58 = 12.0f;
        D_L01_001DDF34_00389F58 = 9.999999747378752e-06f;
        D_L01_001DDF38_00389F58 = 12.0f;
        D_L01_001DDF3C_00389F58 = 15.0f;
    }
    func_L01_004C3888(&u.pos, &from, target, 0, D_L01_001DDF34_00389F58, D_L01_001DDF30_00389F58,
                      D_L01_001DDF3C_00389F58 * 0.0166666675f, D_L01_001DDF38_00389F58 * 0.000277777785f);
    vars->w24 = func_L01_004C3E68(D_L01_001DDF38_00389F58 * 0.000277777785f, &from, &u.pos, vars, vars->landing,
                                  inf, 0, 0);
    if (inf->b42 == inf->b43 && (inf->b60 & 2))
        func_L01_00441E00((u8 *)inf, 1, 0, 2, 0);
    if (D_001A4BE0.h2874 != 0)
        func_003886E8(&u.pos, inf->forward, -0.241666675f);
    switch (inf->phase) {
    case 0:
        inf->phase = 1;
        vars->rumble = -1;
        vars->timer = 0.0f;
    case 1:
        if (D_001A4BE0.i1D8 >= 21)
            func_L01_004E6CB0();
        if (vars->timer == 0.0f && D_001A4BE0.no_firing == 0 &&
            (*(s32 *)(D_001D52FC + 0x1A0) & D_001A4BE0.fire_button) && can_fire &&
            D_001A4BE0.i1220 >= 23) {
            if (func_L01_0050D8F8(-1, 1)) {
                D_L01_001E1F94_00389F58 = 1;
                func_L01_004E6A08(-1);
                func_003BE4F0(inf, 2, 0, 0);
                vars->rumble = func_L01_003F0118(D_L01_002B3D60_00389F58, 0);
                if (func_00388770(&u.pos) > 0.5f)
                    func_00388830(&u.pos, &u.pos, 0.366666675f);
                func_L01_0038EE78(inf, &from, &u.pos);
                func_0039FE80(0, 0, inf);
                vars->timer = 1.0f / (D_L01_002C5640_00389F58 + D_001425F7[0])->rate;
            } else if ((*(s32 *)(D_001D52FC + 0x1A4) & D_001A4BE0.fire_button) || D_L01_001E1F94_00389F58 == 1) {
                func_0039FE80(1, 0, inf);
                D_L01_001E1F94_00389F58 = 0;
            }
            if (!((*(s32 *)(D_001D52FC + 0x1A0) & D_001A4BE0.fire_button) && func_L01_0050DA08(-1) &&
                  D_001A4BE0.b25E9 != 0) && vars->rumble >= 0) {
                func_L01_003F0338(vars->rumble, 0);
                vars->rumble = -1;
            }
            inf->phase = 1;
        }
        break;
    }
    if (D_001A4BE0.no_firing == 0) {
        func_003888C8(&spot, D_L01_001DDF40_00389F58, inf->matrix);
        vec_add_ab(&spot, &spot, &inf->pos);
        life = func_0037E208(10, 20);
        p = func_L01_0046DCB8(&spot, D_L01_001D66B0_00389F58, life, 0x5A182, func_0037E208(1, 4), 0x30, 0, 0,
                              52500.0f, 157500.0f, 0.000138888892f);
        if (p != 0) {
            p[3] = func_0037E1D8(2) ? 0x48 : 0x44;
            p[2] = D_L01_002212BC_00389F58[0][0];
        }
        func_L01_004C41E8(&D_001A4BE0.pos, &up);
        func_00388830(&up, &up, func_0037E250(0.004999999888241291f, 0.014999999664723873f));
        spot.x += func_0037E250(-0.07500000298023224f, 0.07500000298023224f);
        spot.y += func_0037E250(-0.07500000298023224f, 0.07500000298023224f);
        spot.z += func_0037E250(-0.07500000298023224f, 0.07500000298023224f);
        if (func_0013D3E0() % 12 == 0)
            func_L01_00463938(&spot, &up, 0x4005A182, -1.0f, 0.0f);
    }
    func_L01_0040BB20(&vars->timer);
    func_L01_004026A0(func_L01_0038A610, inf);
}
/* localdecomp:end func_L01_00389F58 */
