#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_0067A350 */
extern void net_set_wait_begin_us(void *);
extern void net_set_wait_update_us(void *);
extern u8 D_L39_0067A008[];

/* Calls `net_set_wait_begin_us` and then `net_set_wait_update_us` on D_L39_0067A008. */
void mp_menu_frame_install_us(void) {
    net_set_wait_begin_us(D_L39_0067A008);
    net_set_wait_update_us(D_L39_0067A008);
}
/* localdecomp:end func_L39_0067A350 */
