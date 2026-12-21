#include "common.h"

/* localdecomp:start func_L43_0041F848 */
#include "vu0.h"
typedef struct {
    u8 pad00[0x68];
    u8 *p68;
    u8 pad6C[0x94];
} M_0041F848;
extern M_0041F848 *D_001DCCCC_sda;
extern u8 D_001FE020[];
typedef struct {
    u8 pad00[0xD0];
    u8 bD0;
    u8 padD1[0xB];
    u8 *wDC;
} Slot_0041F848;
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_L01_00445438(void *, void *, void *, f32);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_L39_005F33E0(s32, s32, void *);
extern void func_L39_005F3088(s32);
extern s32 func_L01_004461B8(f32 *, f32 *, f32, f32, f32);

typedef struct {
    u8 pad00[0x80];
    s32 f80;
    u8 pad84[4];
    f32 f88;
    s32 f8C;
    vu0_q q90;
    vu0_q qA0;
    f32 fB0;
    f32 fB4;
    f32 fB8;
    f32 fBC;
    s32 fC0;
} O_0041F848;

/* crank_platform_update: update of a moving platform driven by a crank: state 0 sets its two end points (its start, and a point pVar +0xBC away along its heading, turned 90 or 270 degrees) and the starting fraction from the crank moby's progress (the crank's pVar +0x4);
 * state 1 moves it with limited acceleration (+0xB0), speed (+0xB8) and a stopping distance test (quadratic_solve) towards the target fraction of the crank, plays its moving sound while it travels and stops it at rest.
 * @param moby the platform */
void func_L43_0041F848(u8 *moby) {
    O_0041F848 *vars = *(O_0041F848 **)(moby + 0x68);
    vu0_v4 v;
    f32 r0;
    f32 r1;
    f32 ang;
    f32 target;
    f32 step;
    f32 a;
    f32 b;
    f32 ratio;
    s32 i;
    s32 idx;
    u8 *pos;
    u8 *dst;
    u8 *prev;

    switch (*(u8 *)(moby + 0x20)) {
    case 0:
        vars->fB4 = 0.0f;
        vars->fC0 = -1;
        dst = (u8 *)&vars->qA0;
        pos = moby + 0x10;
        *(vu0_q *)dst = *(vu0_q *)pos;
        ang = func_0038DAB8(*(f32 *)(moby + 0xF8), vars->f80 != 0 ? 4.712389f : 1.5707964f);
        v.x = func_0038D098(ang) * vars->fBC;
        v.y = func_0038D0B0(ang) * vars->fBC;
        v.z = 0.0f;
        prev = (u8 *)&vars->q90;
        vec_add_ab(moby + 0x10, moby + 0x10, &v);
        *(vu0_q *)prev = *(vu0_q *)(moby + 0x10);
        vars->fB8 = vars->fB8 * 0.020000001f;
        vars->fB0 = vars->fB0 * 0.020000001f;
        *(u8 *)(moby + 0x30) = 0xFF;
        vars->f88 = 0.0f;
        if (vars->f8C >= 0) {
            vars->f88 = *(f32 *)(D_001DCCCC_sda[vars->f8C].p68 + 4) * vars->fBC;
        }
        func_L01_00445438(pos, prev, dst, vars->f88 / vars->fBC);
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        if (vars->f8C == -1) {
            break;
        }
        target = *(f32 *)(D_001DCCCC_sda[vars->f8C].p68 + 4) * vars->fBC;
        if (vars->f88 != target) {
        {
        s32 snd = vars->fC0;
        if (snd == -1 || ((Slot_0041F848 *)(D_001FE020 + (snd << 7)))->wDC != moby || ((Slot_0041F848 *)(D_001FE020 + (snd << 7)))->bD0 == 0) {
            vars->fC0 = func_L39_005F33E0(0, 4, moby);
        }
        }
        step = vars->fB0;
        if (target < vars->f88) {
            step = -step;
        }
        if (vars->fB4 != 0.0f) {
            a = fabs_asm(target - vars->f88);
            b = fabs_asm(vars->fB4);
            ratio = a / b;
            r0 = 0.0f;
            r1 = 0.0f;
            if (func_L01_004461B8(&r0, &r1, vars->fB0 * -0.5f, b, -a) > 0) {
                if (r0 > 0.0f && ratio < r0) {
                    step = -step;
                }
            }
        }
        vars->fB4 = vars->fB4 + step;
        if (vars->fB4 > vars->fB8) {
            vars->fB4 = vars->fB8;
        }
        if (vars->fB4 < -vars->fB8) {
            vars->fB4 = -vars->fB8;
        }
        vars->f88 = vars->f88 + vars->fB4;
        if (vars->f88 > vars->fBC) {
            vars->f88 = vars->fBC;
        }
        if (vars->f88 < 0.0f) {
            vars->f88 = 0.0f;
        }
        if ((vars->fB4 < 0.0f && vars->f88 < target) ||
            (vars->fB4 > 0.0f && vars->f88 > target)) {
            vars->f88 = target;
        }
        func_L01_00445438(moby + 0x10, &vars->q90, &vars->qA0, vars->f88 / vars->fBC);
        } else {
            vars->fB4 = 0.0f;
            idx = vars->fC0;
            if (idx != -1 && ((Slot_0041F848 *)(D_001FE020 + (idx << 7)))->wDC == moby && ((Slot_0041F848 *)(D_001FE020 + (idx << 7)))->bD0 != 0) {
                func_L39_005F3088(idx);
            }
            vars->fC0 = -1;
        }
        break;
    }
}
/* localdecomp:end func_L43_0041F848 */
