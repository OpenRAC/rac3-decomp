#include "common.h"
#include "names/levels/level_27.h"

/* localdecomp:start func_L27_00431478 */
extern s32 D_L27_001D7D38;

/* Returns whether the countdown D_L27_001D7D38 is still above zero. */
s32 aquatos_base_countdown_active(void) {
    return D_L27_001D7D38 > 0;
}
/* localdecomp:end func_L27_00431478 */
