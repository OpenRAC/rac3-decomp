#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/mp_match.h"

/* localdecomp:start func_L39_00670930 */
extern struct MpMatchSettings *mp_match_settings_ptr[];

/* Has no visible effect: runs an empty eight-step loop when match settings exist. */
void mp_match_settings_loop_empty(void) {
    s32 i;
    if (mp_match_settings_ptr[0] != 0) {
        for (i = 7; i >= 0; i--) {
        }
    }
}
/* localdecomp:end func_L39_00670930 */
