#include "common.h"
#include "names/frontbin.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3BEE98.c's earlier functions */
extern void screen_mobys_remove();
extern void level_load_words_reset();

/* localdecomp:start func_003BF030 */
 
/* Leaves a front-end screen: resets the state cleared by `level_load_words_reset` and removes the scene's
   mobys. */
void front_screen_scene_leave(void) {
    level_load_words_reset();
    screen_mobys_remove();
}
/* localdecomp:end func_003BF030 */
