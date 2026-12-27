#include "common.h"
#include "names/us/mp_core.h"

/* NTSC-U version of func_00295F20 (src/mp_core/transition/queue_transition_movie.c): 5 -> 6; 250 -> 300 */

/* localdecomp:start func_U_00295F10 */
extern void mp_load_transition_scene_us(s32, s32);
extern void func_U_0027EC58(s32);
extern s32 D_U_00244810;
/* Load the scene and start a 300-frame countdown after fading out. Return 1. */
s32 mp_start_timed_transition_us(void) {
    mp_load_transition_scene_us(0, 0);
    func_U_0027EC58(6);
    D_U_00244810 = 300;
    return 1;
}
/* localdecomp:end func_U_00295F10 */
