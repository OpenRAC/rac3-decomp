#include "common.h"

/* declared by functions of L30_0034EB98.c, which this file was cut from */
extern void func_L01_004450F0(void *, s32, s32);
typedef struct { u8 pad[0x4]; s32 x4; f32 x8; f32 xC; u8 pad10[0x30 - 0x10]; u8 x30[1]; } V_3501B0;
typedef struct { u8 pad[0x10]; u8 x10[0x10]; u8 x20; u8 pad21[0x34 - 0x21]; u16 x34; u8 pad36[0x68 - 0x36]; V_3501B0 *x68; u8 pad6C[0x98 - 0x6C]; s32 x98; } O_3501B0;
extern void func_L30_003509A8(O_3501B0 *);

/* localdecomp:start func_L30_00350A30 */
#include "vu0.h"
typedef struct {
    f32 angle;
    s32 x4;
    f32 first_accumulator;
    f32 second_accumulator;
    u8 p10[0x20];
    u8 velocity[0x10];
} V_00350A30;
typedef struct {
    u8 p0[0x10];
    u8 x10[0x10];
    u8 p20[0x48];
    V_00350A30 *x68;
    u8 p6C[0x84];
    f32 xF0;
    f32 xF4;
} O_00350A30;
__asm__(".extern D_L30_001DD74C, 4");
__asm__(".extern D_L30_001DD75C, 4");
__asm__(".extern D_L30_001DD760, 4");
__asm__(".extern D_L30_001DD764, 4");
__asm__(".extern D_L30_001DD768, 4");
__asm__(".extern D_L30_001DD76C, 4");
__asm__(".extern D_L30_001DD770, 4");
__asm__(".extern D_L30_001DD774, 4");
__asm__(".extern D_L30_001DD778, 4");
__asm__(".extern D_L30_001DD77C, 4");
__asm__(".extern D_L30_001DD780, 4");
__asm__(".extern D_L30_001DD784, 4");
__asm__(".extern D_L30_001DD788, 4");
__asm__(".extern D_L30_001DD78C, 4");
__asm__(".extern D_L30_001DD790, 4");
__asm__(".extern D_L30_001DD794, 4");
__asm__(".extern D_L30_001DD798, 4");
__asm__(".extern D_L30_001DD79C, 4");
__asm__(".extern D_L30_001DD7A0, 4");
__asm__(".extern D_L30_001DD7A4, 4");
__asm__(".extern D_L30_001DD7A8, 1");
__asm__(".extern D_L30_001DD7AC, 4");
__asm__(".extern D_L30_001DD7B0, 4");
__asm__(".extern D_L30_001DD7B4, 4");
__asm__(".extern D_L30_001DD7B8, 4");
__asm__(".extern D_L30_001DD7BC, 4");
__asm__(".extern D_L30_001DD7C0, 4");
__asm__(".extern D_L30_001DD7C4, 4");
__asm__(".extern D_L30_001DD7C8, 4");
__asm__(".extern D_L30_001DD7CC, 4");
__asm__(".extern D_L30_001DD7D0, 4");
extern f32 D_L30_001DD74C;
extern s32 D_L30_001DD75C;
extern s32 D_L30_001DD760;
extern s32 D_L30_001DD764;
extern s32 D_L30_001DD768;
extern s32 D_L30_001DD76C;
extern s32 D_L30_001DD770;
extern s32 D_L30_001DD774;
extern f32 D_L30_001DD778;
extern f32 D_L30_001DD77C;
extern f32 D_L30_001DD780;
extern f32 D_L30_001DD784;
extern s32 D_L30_001DD788;
extern f32 D_L30_001DD78C;
extern f32 D_L30_001DD790;
extern f32 D_L30_001DD794;
extern f32 D_L30_001DD798;
extern s32 D_L30_001DD79C;
extern s32 D_L30_001DD7A0;
extern s32 D_L30_001DD7A4;
extern u8 D_L30_001DD7A8;
extern s32 D_L30_001DD7AC;
extern s32 D_L30_001DD7B0;
extern s32 D_L30_001DD7B4;
extern f32 D_L30_001DD7B8;
extern f32 D_L30_001DD7BC;
extern f32 D_L30_001DD7C0;
extern f32 D_L30_001DD7C4;
extern s32 D_L30_001DD7C8;
extern f32 D_L30_001DD7CC;
extern f32 D_L30_001DD7D0;
extern u8 *D_L30_0021F098[];
extern f32 func_0038DAB8(f32, f32);
extern f32 func_003824E0(f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE20(void *, void *, f32);
extern s32 func_00382498(s32, s32);
extern s32 func_0038DBD8(s32, s32, f32);
extern u8 *func_L01_00475C60(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);
extern f32 func_0038D098(f32);
extern f32 func_0038CEA8(void *);
extern f32 func_0038D0B0(f32);

/* Spins the flying shot and emits its trail: two particle streams, each fed by its own
   accumulator so that the rate can be fractional. */
void func_L30_00350A30(O_3501B0 *moby) {
    O_00350A30 *self = (O_00350A30 *)moby;
    V_00350A30 *vars = self->x68;

    self->xF4 = -vars->angle;
    self->xF0 = func_0038DAB8(self->xF0, D_L30_001DD74C);
    vars->first_accumulator += D_L30_001DD784;
    if (vars->first_accumulator > 1.0f) {
        do {
            f32 a[4] __attribute__((aligned(16)));
            f32 b[4] __attribute__((aligned(16)));
            s32 c0;
            s32 c1;
            s32 c2;
            s32 c3;
            f32 t;
            u8 *r;

            vars->first_accumulator -= 1.0f;
            func_0038CF68(a, vars->velocity, func_003824E0(D_L30_001DD794, D_L30_001DD790));
            vec_add_ab(a, a, self->x10);
            func_0038CE20(b, vars->velocity, D_L30_001DD78C);
            c0 = func_00382498(D_L30_001DD770, D_L30_001DD76C);
            c1 = func_00382498(-D_L30_001DD774, D_L30_001DD774);
            t = func_003824E0(0.0f, 1.0f);
            c2 = func_0038DBD8(D_L30_001DD760, D_L30_001DD768, t);
            c3 = func_0038DBD8(D_L30_001DD75C, D_L30_001DD764, t);
            r = func_L01_00475C60(a, b, c0, c1, c2, c3,
                                  D_L30_001DD778, D_L30_001DD778 * func_003824E0(D_L30_001DD780, D_L30_001DD77C), 0.0f, 0);
            if (r != 0) {
                r[2] = D_L30_0021F098[117][D_L30_001DD788];
                r[3] = 0x48;
            }
        } while (vars->first_accumulator > 1.0f);
    }
    vars->second_accumulator += D_L30_001DD7C4;
    if (vars->second_accumulator > 1.0f) {
        do {
            f32 a[4] __attribute__((aligned(16)));
            f32 b[4] __attribute__((aligned(16)));
            s32 c0;
            s32 c1;
            s32 c2;
            f32 ang;
            f32 scale;
            u8 *r;

            vars->second_accumulator -= 1.0f;
            ang = func_0038DAB8(vars->angle, func_003824E0(-D_L30_001DD798, D_L30_001DD798));
            func_0038CF68(a, vars->velocity, D_L30_001DD7D0);
            vec_add_ab(a, a, self->x10);
            b[0] = func_0038D098(ang) * func_0038CEA8(vars->velocity) * D_L30_001DD7CC;
            b[2] = func_0038D0B0(ang) * func_0038CEA8(vars->velocity) * D_L30_001DD7CC;
            b[1] = 0.0f;
            c0 = func_00382498(D_L30_001DD7B0, D_L30_001DD7AC);
            c1 = func_00382498(-D_L30_001DD7B4, D_L30_001DD7B4);
            c2 = func_0038DBD8(D_L30_001DD79C, D_L30_001DD7A0, func_003824E0(0.0f, 1.0f));
            scale = func_003824E0(D_L30_001DD7C0, D_L30_001DD7BC);
            r = func_L01_00475C60(a, b, c0, c1, c2, D_L30_001DD7A4, D_L30_001DD7B8, D_L30_001DD7B8 * scale, 0.0f, 0);
            if (r != 0) {
                r[2] = D_L30_0021F098[117][D_L30_001DD7C8];
                r[3] = D_L30_001DD7A8;
            }
        } while (vars->second_accumulator > 1.0f);
    }
}
/* localdecomp:end func_L30_00350A30 */

/* localdecomp:start func_L30_00350DB0 */
typedef int q_00350DB0 __attribute__((mode(TI)));
__asm__(".extern D_L30_001DD744, 4");
__asm__(".extern D_L30_001DD748, 4");
__asm__(".extern D_L30_001DD750, 4");
__asm__(".extern D_L30_001DD820, 4");
__asm__(".extern D_L30_001DD824, 4");
__asm__(".extern D_L30_001DD848, 4");
__asm__(".extern D_L30_001DD84C, 4");
extern s32 D_L30_001DD744;
extern f32 D_L30_001DD748;
extern f32 D_L30_001DD750;
extern s32 D_L30_001DD820;
extern s32 D_L30_001DD824;
extern f32 D_L30_001DD848;
extern s32 D_L30_001DD84C;
extern u8 D_L30_001E1340[] __attribute__((section(".sdata")));
extern s32 D_L30_001E1350;
extern u8 D_L30_001E9020[];
extern void *func_003C24B0(s32, s32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_L30_003502D0();
extern void func_L03_0034B218(void *, s32, s32, f32, s32, void *);
extern s32 func_L30_0034DB30(void *);
extern void func_L01_004450F0(void *, s32, s32);

/* Spawns a vid-comic exploding shot at the given position, traveling at angle f in the x/z
   plane, and returns it (0 if no moby slot is free). If something lies between it and the hero's
   x it starts at the hit point and explodes at once; the first call also sets up the blast's
   particle emitter. */
void *func_L30_00350DB0(u8 *position, f32 angle) {
    u8 *shot;
    u8 *vars;
    f32 velocity_z;
    s32 emitter_ready;
    shot = func_003C24B0(0x1679, 0x80);
    if (shot == 0) {
        return 0;
    }
    *(q_00350DB0 *)(shot + 0x10) = *(q_00350DB0 *)position;
    shot[0x30] = 0xFF;
    *(u16 *)(shot + 0x32) = 0x40;
    *(f32 *)(shot + 0x2C) = D_L30_001DD748 * *(f32 *)(*(u8 **)(shot + 0x24) + 0x24);
    vars = *(u8 **)(shot + 0x68);
    *(f32 *)vars = angle;
    *(s32 *)(vars + 0x10) = -1;
    *(f32 *)(vars + 0x30) = func_0038D098(angle) * D_L30_001DD750;
    velocity_z = func_0038D0B0(*(f32 *)vars) * D_L30_001DD750;
    emitter_ready = D_L30_001DD744;
    *(s32 *)(vars + 0x34) = 0;
    *(f32 *)(vars + 0x38) = velocity_z;
    if (emitter_ready == 0) {
        D_L30_001DD744 = 1;
        func_L03_0034B218(D_L30_001E1340, D_L30_001DD820, D_L30_001DD824, D_L30_001DD848, D_L30_001DD84C, func_L30_003502D0);
        D_L30_001E1350 = 0x44;
    }
    if (func_L30_0034DB30(shot)) {
        *(q_00350DB0 *)(shot + 0x10) = *(q_00350DB0 *)D_L30_001E9020;
        func_L01_004450F0(shot, 1, -1);
    } else {
        func_L01_004450F0(shot, 0, -1);
    }
    return shot;
}
/* localdecomp:end func_L30_00350DB0 */
