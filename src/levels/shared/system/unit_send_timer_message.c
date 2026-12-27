#include "common.h"
#include "names/levels/data_41.h"
#include "names/levels/level_41.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "pvars/shared_system.h"
#include "structs/moby.h"
#include "structs/globals_network.h"

/* types of `unit_send_timer_message`, from upstream's L41_0041B308.c */

/* declarations `unit_send_timer_message`'s C had before it in L41_0041B308.c */
extern void unit_send_timer_message(void *, s32);
/* localdecomp:start func_L41_0041C170 */
extern struct MpNetworkState mp_network_state;
extern struct Moby *moby_array;
__asm__(".extern D_L41_0024865C, 16");
extern s32 mp_app_channel_unit_timer_l41;
__asm__(".extern D_L41_002405D4, 16");
extern void dme_send_app(s32, s32, s32, s32, s32, void *);

/*
 * Stores a time (the network frame plus a delay) in the unit's pVar and, unless the console is a
 * client of another (w170 is 0), sends it to every console as a DME application message with the
 * unit's moby index.
 * @param a0_ the unit moby.
 * @param a1 the delay in frames.
 */
void unit_send_timer_message(void * moby_, s32 a1) {
    struct Moby *moby = moby_;

    s32 msg[2];
    struct UnitSendTimerMessageVars *pvar;

    pvar = moby->pvar;
    *(s32 *)pvar = mp_network_state.time + a1;
    msg[0] = ((struct Moby *)moby - moby_array) & 0xFF;
    msg[1] = pvar->unk_00;
    if (mp_network_state.offline == 0) {
        dme_send_app(mp_network_state.reliable | 0x40, mp_network_state.connection, -1, mp_app_channel_unit_timer_l41, 8, msg);
    }
}
/* localdecomp:end func_L41_0041C170 */
