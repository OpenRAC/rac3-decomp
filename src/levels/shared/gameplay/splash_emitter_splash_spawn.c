#include "common.h"

typedef struct S_L02_003532F0 {
    f32 x;
    f32 y;
    u8 pad08[0xC];
    s32 stage;
    f32 time;
    f32 time_step;
} S_L02_003532F0;
typedef struct T_L02_003532F0 {
    f32 duration;
    f32 pad[6];
} T_L02_003532F0;
typedef struct O_L02_003532F0 {
    u8 pad00[0x20];
    s32 splash_max;
    u8 pad24[0xC];
    f32 drift_x;
    f32 drift_y;
} O_L02_003532F0;

typedef struct B_L02_00352C80 {
    s32 id;
    u8 pad04[0x1C];
    s32 cnt20;
    s32 a24;
    s32 a28;
    s32 r2C;
    u8 pad30[0x10];
    s32 cnt40;
    s32 a44;
    s32 a48;
    s32 r4C;
    s32 flag50;
    f32 f54;
    f32 f58;
} B_L02_00352C80;
typedef struct A_L02_00352C80 {
    u8 pad00[0x20];
    u8 b20;
    u8 pad21[0x47];
    B_L02_00352C80 *sub;
} A_L02_00352C80;

/* declared by functions of L02_00352C80.c, which this file was cut from */
extern s32 func_L02_00353208(A_L02_00352C80 *, B_L02_00352C80 *);
extern void func_L02_003532F0();

/* localdecomp:start func_L02_00353208 */
typedef struct {
    u8 b[16];
} __attribute__((aligned(16))) V16_00353208;

extern s32 func_L02_00352F60(A_L02_00352C80 *, B_L02_00352C80 *, V16_00353208 *, f32);
extern f32 func_003824E0(f32, f32);
extern const f32 D_L02_001DCF84;
extern const f32 D_L02_001DCF88;

/* Starts a splash in a free slot of the emitter's pool, with a random size and animation speed.
   Returns 1 if it did, or if the chosen point was out of view, and 0 otherwise. */
s32 func_L02_00353208(A_L02_00352C80 *moby, B_L02_00352C80 *pvars) {
    V16_00353208 point;
    S_L02_003532F0 *splash;
    s32 r;
    s32 i;

    r = func_L02_00352F60(moby, pvars, &point, 1.0f);
    if (r != 0) {
        if (r == -1) {
            return 1;
        }
        for (i = 0; i < pvars->cnt20; i++) {
            if (((S_L02_003532F0 *)((u8 *)pvars + 0x60))[i].stage == -1) {
                break;
            }
        }
        if (i < pvars->cnt20) {
            splash = &((S_L02_003532F0 *)((u8 *)pvars + 0x60))[i];
            *(V16_00353208 *)splash = point;
            *(f32 *)(splash->pad08 + 8) = func_003824E0(*(f32 *)((u8 *)pvars + 0x38), *(f32 *)((u8 *)pvars + 0x3C));
            {
                f32 lo = D_L02_001DCF84;
                f32 hi = D_L02_001DCF88;
                splash->stage = 0;
                splash->time = 0.0f;
                splash->time_step = func_003824E0(lo, hi);
            }
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L02_00353208 */

/* localdecomp:start func_L02_003532F0 */
extern T_L02_003532F0 D_L02_002B0E50[];

/* Advances every live splash of the emitter: moves it by the drift, steps through the five
   animation stages and frees it after the last. */
void func_L02_003532F0(s32 unused, O_L02_003532F0 *pvars) {
    S_L02_003532F0 *splash;
    s32 i;
    s32 stage;
    s32 next_stage;
    f32 overshoot;

    splash = (S_L02_003532F0 *)((u8 *)pvars + 0x60);
    for (i = 0; i < pvars->splash_max; i++) {
        stage = splash->stage;
        if (stage != -1) {
            splash->time = splash->time + splash->time_step;
            if (D_L02_002B0E50[stage].duration < splash->time) {
                next_stage = stage + 1;
                overshoot = splash->time - D_L02_002B0E50[stage].duration;
                splash->stage = next_stage;
                splash->time = overshoot;
                if (next_stage >= 5) {
                    splash->stage = -1;
                }
            }
            splash->x = splash->x + pvars->drift_x;
            splash->y = splash->y + pvars->drift_y;
        }
        splash++;
    }
}
/* localdecomp:end func_L02_003532F0 */
