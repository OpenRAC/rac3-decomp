#include "common.h"
#include "names/levels/data_41.h"
#include "names/levels/level_41.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* types of `unit_send_timer_message`, from upstream's L41_0041B308.c */
typedef struct {
    u8 pad0[4];
    s32 w4;
    u8 pad8[0x120];
    s32 w128;
    u8 pad12C[0x44];
    s32 w170;
    u8 pad174[0x660];
    u8 b7D4;
} UnitTimerNetState;
typedef struct { s32 f0; f32 f4; s32 f8; s32 fC; } LinkedUnitVars;
typedef struct { u8 p0[0x68]; LinkedUnitVars *vars; u8 p6C[0x100 - 0x6C]; } LinkedUnitMoby;

/* declarations `unit_send_timer_message`'s C had before it in L41_0041B308.c */
extern void unit_send_timer_message(void *, s32);
/* localdecomp:start func_L41_0041C170 */
/* PAL port of the NTSC-U match src/us/levels/func_L41_0041B870.c */


extern UnitTimerNetState mp_network_state;
extern LinkedUnitMoby *moby_array;
__asm__(".extern D_L41_0024865C, 16");
extern s32 mp_app_channel_unit_timer_l41;
__asm__(".extern D_L41_002405D4, 16");
extern void dme_send_app(s32, s32, s32, s32, s32, void *);

/* unit_send_timer_message: Stores a time (the network frame plus a delay) in the unit's pVar and, unless the console is a client of another (w170 is 0), sends it to every console as a DME application message with the unit's moby index.
 * @param a0_ the unit moby.
 * @param a1 the delay in frames.
 */
void unit_send_timer_message(void * moby_, s32 a1) {
    u8 * moby = moby_;

    s32 msg[2];
    s32 *pvar;

    pvar = *(s32 **)(moby + 0x68);
    *pvar = mp_network_state.w128 + a1;
    msg[0] = ((LinkedUnitMoby *)moby - moby_array) & 0xFF;
    msg[1] = *pvar;
    if (mp_network_state.w170 == 0) {
        dme_send_app(mp_network_state.b7D4 | 0x40, mp_network_state.w4, -1, mp_app_channel_unit_timer_l41, 8, msg);
    }
}
/* localdecomp:end func_L41_0041C170 */
