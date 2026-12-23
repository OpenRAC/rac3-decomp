#include "common.h"
#include "names/us/levels/level_21.h"

/* NTSC-U counterpart of func_L21_003B0068 (src/levels/21_obani_draco/L21_003AEB70.c) */
/* localdecomp:start func_L21_003AE518 */
/* Sets two floats in the object's state to 0.25 and 1/60 when arg1 is nonzero, and clears both to 0
 * otherwise. */
void obani_teleporter_set_movement_us(void *arg0, s32 arg1) {
    u8 *p = *(u8 **)((u8 *)arg0 + 0x68);
    if (arg1 != 0) {
        *(f32 *)(p + 0xEC) = 0.25f;
        *(f32 *)(p + 0xF0) = 0.016666668f;
    } else {
        *(s32 *)(p + 0xEC) = 0;
        *(s32 *)(p + 0xF0) = 0;
    }
}
/* localdecomp:end func_L21_003AE518 */
