#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_00597450 */
extern s32 func_0039BEA8(s32);
extern void func_00193F40(s32);
extern void func_0039CC78(void);
extern void func_00193680(void);
extern void pad_history_clear(s32);
extern s32 mp_dialog_overlay_state_us[];

/* If func_0039BEA8(3) is zero, calls func_00193F40(0x4D), func_0039CC78 and func_00193680; then
 * calls `pad_history_clear`(0) and clears `mp_dialog_overlay_state_us`[0]. */
void overlay_close_mp(void) {
    if (func_0039BEA8(3) == 0) {
        func_00193F40(0x4D);
        func_0039CC78();
        func_00193680();
    }
    pad_history_clear(0);
    mp_dialog_overlay_state_us[0] = 0;
}
/* localdecomp:end func_L39_00597450 */
