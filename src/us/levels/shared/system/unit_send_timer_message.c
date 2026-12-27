#include "common.h"
#include "names/us/levels/level_41.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/globals_network.h"

/* localdecomp:start func_L41_0041B870 */

extern struct MpNetworkState mp_network_state_us;
extern u8 *moby_array_base_l41_us;
__asm__(".extern D_L41_002487DC, 16");
extern s32 D_L41_00240754;
__asm__(".extern D_L41_00240754, 16");
extern void dme_send_app_us(s32, s32, s32, s32, s32, void *);

/* Stores the level value plus a1 into the moby's vars and, when no flag is set, sends a message
 * carrying the moby's index and that value through `dme_send_app_us`. */
void unit_send_timer_message_us(struct Moby *a0, s32 a1) {
    s32 buf[2];
    s32 *p;

    p = a0->pvar;
    *p = mp_network_state_us.time + a1;
    buf[0] = (((u8 *)a0 - moby_array_base_l41_us) >> 8) & 0xFF;
    buf[1] = *p;
    if (mp_network_state_us.offline == 0) {
        dme_send_app_us(mp_network_state_us.reliable | 0x40, mp_network_state_us.connection, -1, D_L41_00240754, 8, buf);
    }
}
/* localdecomp:end func_L41_0041B870 */
