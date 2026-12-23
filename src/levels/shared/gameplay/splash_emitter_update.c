#include "common.h"

typedef struct S_L02_003532F0 {
    f32 x;
    f32 y;
    u8 pad08[0xC];
    s32 state;
    f32 t18;
    f32 t1C;
} S_L02_003532F0;
typedef struct T_L02_003532F0 {
    f32 thr;
    f32 pad[6];
} T_L02_003532F0;
typedef struct O_L02_003532F0 {
    u8 pad00[0x20];
    s32 count;
    u8 pad24[0xC];
    f32 vx;
    f32 vy;
} O_L02_003532F0;

typedef struct B_L02_00352C80 {
    s32 chunk;
    u8 pad04[0x1C];
    s32 splash_max;
    s32 splash_delay_min;
    s32 splash_delay_max;
    s32 splash_timer;
    u8 pad30[0x10];
    s32 debris_max;
    s32 debris_delay_min;
    s32 debris_delay_max;
    s32 debris_timer;
    s32 flames_enabled;
    f32 flame_rate;
    f32 flame_accum;
} B_L02_00352C80;
typedef struct A_L02_00352C80 {
    u8 pad00[0x20];
    u8 b20;
    u8 pad21[0x47];
    B_L02_00352C80 *sub;
} A_L02_00352C80;

/* localdecomp:start func_L02_00352C80 */
extern s32 D_L02_001F1580[];
extern void func_L02_00352DF0(A_L02_00352C80 *, B_L02_00352C80 *);
extern s32 func_0038CAD0(void *);
extern s32 func_L02_00353208(A_L02_00352C80 *, B_L02_00352C80 *);
extern s32 func_00382498(s32, s32);
extern void func_L02_003532F0();
extern s32 func_L02_00353398(A_L02_00352C80 *, B_L02_00352C80 *);
extern s32 func_L02_003534D8(A_L02_00352C80 *, B_L02_00352C80 *);
extern void func_L02_003536B8(u8 *);
extern void func_L01_004048D0(void (*)(u8 *), void *);

/* Update function of an effect emitter (probably splashes on a liquid surface). While its level
   chunk is current it spawns splashes and thrown debris on random delays and flame particles at
   a steady rate, and queues the splash drawing. */
void func_L02_00352C80(A_L02_00352C80 *moby) {
    B_L02_00352C80 *pvars = moby->sub;

    if (moby->b20 == 0) {
        func_L02_00352DF0(moby, pvars);
    }
    if (D_L02_001F1580[0] != pvars->chunk) {
        return;
    }
    if (pvars->splash_max > 0) {
        if (func_0038CAD0((u8 *)pvars + 0x2C) != 0) {
            if (func_L02_00353208(moby, pvars) != 0) {
                pvars->splash_timer = func_00382498(pvars->splash_delay_min, pvars->splash_delay_max);
            }
        }
        func_L02_003532F0(moby, pvars);
    }
    if (pvars->debris_max > 0) {
        if (func_0038CAD0((u8 *)pvars + 0x4C) != 0) {
            if (func_L02_00353398(moby, pvars) != 0) {
                pvars->debris_timer = func_00382498(pvars->debris_delay_min, pvars->debris_delay_max);
            }
        }
    }
    if (pvars->flames_enabled != 0) {
        pvars->flame_accum = pvars->flame_accum + pvars->flame_rate;
        if (pvars->flame_accum > 1.0f) {
            do {
                if (func_L02_003534D8(moby, pvars) != 0) {
                    pvars->flame_accum = pvars->flame_accum - 1.0f;
                } else {
                    pvars->flame_accum = pvars->flame_accum - 0.25f;
                }
            } while (pvars->flame_accum > 1.0f);
        }
    }
    func_L01_004048D0(func_L02_003536B8, moby);
}
/* localdecomp:end func_L02_00352C80 */
