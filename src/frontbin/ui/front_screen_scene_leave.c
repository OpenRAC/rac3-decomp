#include "common.h"
#include "names/frontbin.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3BEE98.c's earlier functions */
extern void screen_mobys_remove();
extern void func_003BDF40();

/* localdecomp:start func_003BF030 */
extern void func_003BDF40();
extern void screen_mobys_remove();
 
/* Leaves a front-end screen: resets the state cleared by func_003BDF40 and removes the scene's
   mobys. */
void front_screen_scene_leave(void) {
    func_003BDF40();
    screen_mobys_remove();
}
/* localdecomp:end func_003BF030 */
