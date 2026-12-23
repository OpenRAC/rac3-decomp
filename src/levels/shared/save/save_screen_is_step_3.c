#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_00432F68 */
extern s32 save_card_step_veldin[];

/* Returns whether `save_card_step_veldin` is 3. */
s32 save_screen_is_step_3(void) {
    return save_card_step_veldin[0] == 3;
}
/* localdecomp:end func_L01_00432F68 */
