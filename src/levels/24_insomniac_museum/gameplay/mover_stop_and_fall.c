#include "common.h"

/* localdecomp:start func_L24_003A5360 */
#include "vu0.h"

extern s32 func_L24_0042C1C8(void *, s32, s32, f32, f32);
extern f32 D_L24_001E8F60[];

/* Stops a mover's horizontal motion and lets it drop: snaps the moby to the ground if the probe
   finds it, otherwise applies gravity to the vertical speed. */
void func_L24_003A5360(u8 *mover, u8 *moby) {
    f32 old_vz = *(f32 *)(mover + 8);
    *(f32 *)(mover + 8) = 0;
    *(f32 *)(mover + 0x20) = 0;
    qzero(mover);
    if (func_L24_0042C1C8(moby + 0x10, 0, 0, *(f32 *)(mover + 0x40), *(f32 *)(mover + 0x44)) != 0) {
        *(f32 *)(moby + 0x18) = D_L24_001E8F60[2];
    } else {
        *(f32 *)(mover + 8) = old_vz - *(f32 *)(mover + 0x1C);
        *(f32 *)(moby + 0x18) += *(f32 *)(mover + 8);
    }
}
/* localdecomp:end func_L24_003A5360 */

/* localdecomp:start func_L24_003A53E8 */
/* Sets a mover's limits: top speed, acceleration and deceleration, then top turn rate, turn
   acceleration and turn deceleration. */
void func_L24_003A53E8(u8 *mover, f32 top_speed, f32 accel, f32 decel, f32 turn_top, f32 turn_accel, f32 turn_decel) {
    *(f32 *)(mover + 0x10) = top_speed;
    *(f32 *)(mover + 0x14) = accel;
    *(f32 *)(mover + 0x18) = decel;
    *(f32 *)(mover + 0x24) = turn_top;
    *(f32 *)(mover + 0x28) = turn_accel;
    *(f32 *)(mover + 0x2C) = turn_decel;
}
/* localdecomp:end func_L24_003A53E8 */

/* localdecomp:start func_L24_003A5408 */
extern void *D_001A71A0[];
extern s32 func_L01_00446720(void);

/* Says whether a mover should be pushed away from a touched moby, by filter mode: never for the
   ignored moby; always for no moby or mode 1; mode 0 asks func_L01_00446720 (probably whether it
   can be damaged); mode 3 excludes the moby in D_001A71A0. */
s32 func_L24_003A5408(void *touched, void *ignored, u8 mode) {
    if (ignored != 0 && touched == ignored) {
        return 0;
    }
    if (touched == 0 || mode == 1) {
        return 1;
    }
    if (mode == 0) {
        return func_L01_00446720() != 0;
    }
    if (mode == 3) {
        return touched != D_001A71A0[0];
    }
    return 0;
}
/* localdecomp:end func_L24_003A5408 */
