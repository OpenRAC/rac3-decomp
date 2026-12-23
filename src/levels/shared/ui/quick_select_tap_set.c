#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_00422430 */
extern u8 quick_select_tap_flag;

/* Records a quick-select button tap (`quick_select_tap_flag`). */
void quick_select_tap_set(void) {
    quick_select_tap_flag = 1;
}
/* localdecomp:end func_L01_00422430 */

/* localdecomp:start func_L01_00422440 */
extern u8 quick_select_tap_flag;

/* Returns the quick-select tap flag. */
u8 quick_select_tap_get(void) {
    return quick_select_tap_flag;
}
/* localdecomp:end func_L01_00422440 */

/* localdecomp:start func_L01_00422448 */
extern u8 quick_select_tap_flag;

/* Clears the quick-select tap flag. */
void quick_select_tap_clear(void) { quick_select_tap_flag = 0; }
/* localdecomp:end func_L01_00422448 */

/* localdecomp:start func_L01_00422450 */
extern s32 quick_select_hold_state;

/* Sets the quick-select hold state back to idle (0). */
void quick_select_hold_reset(void) { quick_select_hold_state = 0; }
/* localdecomp:end func_L01_00422450 */
