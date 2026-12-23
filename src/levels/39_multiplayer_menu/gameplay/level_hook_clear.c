#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00518830 */
void split_screen_setup_view0(s32, s32, s32);
s32 net_rpc_send_rslv(s32);

/* level_hook_clear: Calls `net_rpc_send_rslv`(0) and `split_screen_setup_view0`(0, 0, 0) and returns 0; a small hook used by the level code to clear a pair of state values. */
s32 level_hook_clear(void) {
    net_rpc_send_rslv(0);
    split_screen_setup_view0(0, 0, 0);
    return 0;
}
/* localdecomp:end func_L39_00518830 */
