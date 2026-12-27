#include "common.h"
#include "names/us/mp_core.h"

/* NTSC-U version of func_00295F58 (src/mp_core/transition/queue_transition_movie.c): 250 -> 300; 12 -> 15 */

/* localdecomp:start func_U_00295F48 */
extern s16 mp_transition_frame_us[];
extern s32 func_U_002800C8(s32 *);
void func_U_00295BF8(s16, s32, s32, s32);
extern u8 D_U_00244810_00295F58;

/* Tick the countdown and apply 15-frame fades at each end of the 300-frame scene. Return whether
   the timer has expired. */
s32 mp_update_timed_transition_us(void) {
    s32 temp_s0;

    temp_s0 = func_U_002800C8((s32 *)&D_U_00244810_00295F58) != 0;
    func_U_00295BF8(mp_transition_frame_us[0], 0x12C, 0xF, 0xF);
    return temp_s0;
}
/* localdecomp:end func_U_00295F48 */
