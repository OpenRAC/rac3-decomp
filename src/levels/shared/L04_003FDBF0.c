#include "common.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L04_003FDBF0 */
typedef struct {
    u8 pad0[80];
    u8 *p50;
    u8 pad54[1120 - 84];
} S_3FB828;

extern S_3FB828 camera_transform_marcadia[];
extern u8 *camera_find_by_class(s32 a0, s32 a1);

/* Sets two floats in the variables of a viewport's class 5 camera, using the current camera if
   it already is one. */
void func_L04_003FDBF0(s32 viewport, f32 value_a, f32 value_b) {
    S_3FB828 *camera_state = &camera_transform_marcadia[viewport];
    u8 *camera;

    if (*(s16 *)(camera_state->p50 + 134) != 5) {
        camera = camera_find_by_class(viewport, 5);
    } else {
        camera = camera_state->p50;
    }
    camera = *(u8 **)(camera + 112) + 224;
    *(f32 *)(camera + 68) = value_a;
    *(f32 *)(camera + 72) = value_b;
}
/* localdecomp:end func_L04_003FDBF0 */
