#include "common.h"

/* NTSC-U version of func_00295F20 (src/mp_core/transition/queue_transition_movie.c): 5 -> 6; 250 -> 300 */

/* localdecomp:start func_U_00295F10 */
extern void func_U_00294A48(s32, s32);
extern void func_U_0027EC58(s32);
extern s32 D_U_00244810;
s32 func_U_00295F10(void) {
    func_U_00294A48(0, 0);
    func_U_0027EC58(6);
    D_U_00244810 = 300;
    return 1;
}
/* localdecomp:end func_U_00295F10 */
