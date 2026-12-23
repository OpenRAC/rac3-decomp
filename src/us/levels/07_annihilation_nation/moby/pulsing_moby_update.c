#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L07_003D2B30 (src/levels/07_annihilation_nation/L07_003D2AB8.c): 0.0942478 -> 0.0785398 */
/* localdecomp:start func_L07_003D1040 */
void moby_init_disabled(void *arg0);
extern void moby_colour_pulse(void *, void *, s32, s32, f32);

/* Calls `moby_init_disabled` while the moby is in state 0, then runs `moby_colour_pulse` on the moby's
 * sub-struct with two fixed constants and a step of 0.0785 (4.5 degrees). */
void pulsing_moby_update_us(u8 *arg0) {
    u8 *p = *(u8 **)(arg0 + 0x68);

    if (*(u8 *)(arg0 + 0x20) == 0) {
        moby_init_disabled(arg0);
    }
    moby_colour_pulse(arg0, p + 8, 0x7FC81414, 0x7FC81460, 0.0785398185f);
}
/* localdecomp:end func_L07_003D1040 */
