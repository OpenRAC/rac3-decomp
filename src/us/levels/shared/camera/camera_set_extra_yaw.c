#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L01_003E6E60 */
extern u8 camera_transform_us[];

/* Sets the angle and the scaled vertical and horizontal values (converted from degrees) in the
 * parts block of the object of table entry `index`, only when that object's field at 134 is 0. */
void camera_set_extra_yaw(s32 index, f32 angle, f32 vertical, f32 horizontal) {
    u8 *entry = camera_transform_us + index * 1120;
    u8 *object = *(u8 **)(entry + 80);
    if (*(s16 *)(object + 134) == 0) {
        u8 *parts = *(u8 **)(object + 112) + 32;
        *(f32 *)(parts + 44) = angle;
        *(f32 *)(parts + 52) = vertical * 0.0174532925f * 0.0002777777845f;
        *(f32 *)(parts + 56) = horizontal * 0.0174532925f * 0.0002777777845f;
    }
}
/* localdecomp:end func_L01_003E6E60 */
