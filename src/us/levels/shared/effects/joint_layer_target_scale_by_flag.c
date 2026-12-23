#include "common.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L01_0044EB78 */
extern u8 joint_layer_scale_enabled_us;
extern void joint_layer_drive(void *, void *, s32, f32, f32);

/* Sets the object's value at +0x70 to the given value when global `joint_layer_scale_enabled_us` is set (else 1.0), and
 * when flag is set and it differs from +0x20, drives the joint layer toward it. */
void joint_layer_target_scale_by_flag_us(void *a0, u8 *obj, s32 a2, s32 flag, f32 value) {
    if (joint_layer_scale_enabled_us != 0) {
        *(f32 *)(obj + 0x70) = value;
    } else {
        *(f32 *)(obj + 0x70) = 1.0f;
    }
    if (flag != 0) {
        if (*(f32 *)(obj + 0x70) != *(f32 *)(obj + 0x20)) {
            joint_layer_drive(a0, obj, a2, 0.0299999993f, 0.300000012f);
        }
    }
}
/* localdecomp:end func_L01_0044EB78 */
