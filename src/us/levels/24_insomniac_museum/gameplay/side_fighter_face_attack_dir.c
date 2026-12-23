#include "common.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L24_00356100 (src/levels/24_insomniac_museum/L24_00356100.c): 0.314159 -> 0.261799; 0.349066 -> 0.290888 */
/* localdecomp:start func_L24_003550C8 */
extern void angle_approach(void *, void *, s32, f32, f32, f32, f32);

/* Eases the moby's angle at +0xF8 toward 180 deg when the data counter at +0x8E0 is positive, else
 * toward 0, using `angle_approach` with fixed step limits. */
void side_fighter_face_attack_dir(u8 *a0, u8 *a1) {
    if (*(s32 *)(a1 + 0x8E0) > 0) {
        *(f32 *)(a1 + 0x8EC) = 3.1415927f;
    } else {
        *(f32 *)(a1 + 0x8EC) = 0.0f;
    }
    angle_approach(a0 + 0xF8, a1 + 0x8E8, 0, *(f32 *)(a1 + 0x8EC), 0.261799395f, 0.261799395f, 0.29088822f);
}
/* localdecomp:end func_L24_003550C8 */
