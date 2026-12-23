#include "common.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L04_00377698 (src/levels/shared/L04_00377698.c): threshold 9 instead of 7, data at NTSC-U addresses */
/* localdecomp:start func_L04_00376310 */
extern s32 laser_gadget_deflect_emitter_us[];
extern s32 laser_gadget_deflect_active_us[];
extern s32 laser_gadget_deflect_frames_us;

s32 laser_gadget_is_deflecting(s32 arg0) {
    if (arg0 != laser_gadget_deflect_emitter_us[0]) {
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
