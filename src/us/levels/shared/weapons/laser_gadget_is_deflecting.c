#include "common.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"

/*
 * NTSC-U version of `laser_gadget_is_deflecting`: threshold 9 instead of 7, data at NTSC-U
 * addresses.
 */
/* localdecomp:start func_L04_00376310 */
extern s32 laser_gadget_deflect_emitter_us[];
extern s32 laser_gadget_deflect_active_us[];
extern s32 laser_gadget_deflect_frames_us;

/* Returns 1 when the laser gadget is deflecting the beam of this emitter and has been active for
   at least 9 frames. */
s32 laser_gadget_is_deflecting_us(s32 emitter) {
    if (emitter != laser_gadget_deflect_emitter_us[0]) {
        return 0;
    }
    if (laser_gadget_deflect_active_us[0] != 1) {
        return 0;
    }
    if (laser_gadget_deflect_frames_us < 9) {
        return 0;
    }
    return 1;
}
/* localdecomp:end func_L04_00376310 */
