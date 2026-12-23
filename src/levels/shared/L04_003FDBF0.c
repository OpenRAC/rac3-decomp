#include "common.h"

/* localdecomp:start func_L04_003FDBF0 */
typedef struct {
    u8 pad0[80];
    u8 *p50;
    u8 pad54[1120 - 84];
} S_3FB828;

extern S_3FB828 D_L04_001E2840[];
extern u8 *func_L01_003F34E0(s32 a0, s32 a1);

/* Sets two floats in the variables of a viewport's class 5 camera, using the current camera if
   it already is one. */
void func_L04_003FDBF0(s32 viewport, f32 value_a, f32 value_b) {
    S_3FB828 *camera_state = &D_L04_001E2840[viewport];
    u8 *camera;

    if (*(s16 *)(camera_state->p50 + 134) != 5) {
        camera = func_L01_003F34E0(viewport, 5);
    } else {
        camera = camera_state->p50;
    }
    camera = *(u8 **)(camera + 112) + 224;
    *(f32 *)(camera + 68) = value_a;
    *(f32 *)(camera + 72) = value_b;
}
/* localdecomp:end func_L04_003FDBF0 */
