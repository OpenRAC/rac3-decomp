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

/* localdecomp:start func_L31_00349380 */
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) V_00349380;
typedef struct {
    u8 pad0[0xB0];
    f32 fB0;
    f32 fB4;
} S_00349380;
typedef struct {
    u8 pad0[0x10];
    V_00349380 pos;
    u8 b20;
    u8 pad21[0x68 - 0x21];
    S_00349380 *p68;
    u8 pad6C[0xAA - 0x6C];
    s16 hAA;
} M_00349380;

extern f32 D_L31_001DD090;
extern f32 D_L31_001DD094;
extern M_00349380 *D_L31_001E9198 __attribute__((section(".data")));
extern u8 D_001A4C60[];
extern f32 func_0038CF00(void *, void *);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);

/* Returns the x a walking enemy should head for (its patrol target, or the hero's x when
   chasing), stopped short of another enemy of class 0x1644 found in the way. */
f32 func_L31_00349380(M_00349380 *moby) {
    V_00349380 from;
    V_00349380 goal;
    S_00349380 *vars;
    M_00349380 *blocker;
    f32 gap;
    f32 e;
    f32 stop_x;

    from = moby->pos;
    vars = moby->p68;
    from.z += vars->fB4;
    goal = from;
    if (moby->b20 == 6) {
        goal.x = vars->fB0;
    } else if (moby->b20 == 8) {
        goal.x = *(f32 *)D_001A4C60;
    }
    if (!(func_0038CF00(&from, &goal) < D_L31_001DD090)) {
        if (from.x < goal.x) {
            from.x += D_L31_001DD090;
        } else {
            gap = -D_L31_001DD090;
            from.x += gap;
        }
        if (func_003D3CB0(&from, &goal, 1, moby, 0) != 0 && (blocker = D_L31_001E9198) != 0 && blocker->hAA == 0x1644) {
            gap = D_L31_001DD090 + D_L31_001DD094;
            if (moby->pos.x < blocker->pos.x) {
                e = -gap;
                stop_x = blocker->pos.x + e;
            } else {
                stop_x = blocker->pos.x + gap;
            }
            return stop_x;
        }
    }
    return goal.x;
}
/* localdecomp:end func_L31_00349380 */
