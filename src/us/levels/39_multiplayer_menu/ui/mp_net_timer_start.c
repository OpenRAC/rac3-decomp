#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_0067C078 */
extern void ez_net_ctl_down_interface_us(void);
extern s32 mp_milliseconds(void);
extern s32 D_001A5F70[];
extern s32 D_001DB148_sda;

/* Stores the result of `mp_milliseconds` in a global, calls `ez_net_ctl_down_interface_us`, sets the first byte of
 * D_001A5F70 to 2, and returns 0. */
s32 mp_net_timer_start_us(void) {
    D_001DB148_sda = mp_milliseconds();
    ez_net_ctl_down_interface_us();
    D_001A5F70[0] = 2;
    return 0;
}
/* localdecomp:end func_L39_0067C078 */
