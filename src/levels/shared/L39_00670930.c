#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_00670930 */
extern u8 *mp_match_settings_ptr[];

/* Has no visible effect: runs an empty eight-step loop when match settings exist. */
void func_L39_00670930(void) {
    s32 i;
    if (mp_match_settings_ptr[0] != 0) {
        for (i = 7; i >= 0; i--) {
        }
    }
}
/* localdecomp:end func_L39_00670930 */
