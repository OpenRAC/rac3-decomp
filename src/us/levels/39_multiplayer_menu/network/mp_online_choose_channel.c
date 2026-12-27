#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_network.h"

/* localdecomp:start func_L39_006AF948 */

__asm__(".extern D_L39_0024D860, 16");
extern struct MpLobbyContext *mp_lobby_context_us;
extern long timer_ticks_us(void);
extern long divide_u64_us(long, long);
void mp_net_pump_us(void);
void mp_channel_filter_city(s32, s32);
s32 mp_channel_request_list_us(struct MpLobbyContextChannels *);
s32 mp_channel_auto_pick_us(struct MpLobbyContextChannels *, s32, s32, s32, s32);
void gui_set_screen_size_forward_marcadia(struct MpLobbyContextChannels *);

/* Waits (up to a timeout) for a device to be idle, then runs a sequence of calls on it twice, with
 * its own helper functions, retrying up to twice. Returns 1 when everything succeeds, else 0. */
s32 mp_online_choose_channel_us(s32 screen, s32 arg1, s32 create_channel, s32 arg3) {
    s32 ok = 1;
    struct MpLobbyContextChannels *p = mp_lobby_context_us->channels;
    s32 i;

    {
        s32 start = divide_u64_us(timer_ticks_us(), 0x24000);
        while (p->pending != 0) {
            mp_net_pump_us();
            if ((s32)divide_u64_us(timer_ticks_us(), 0x24000) - start > 15000) {
                ok = 0;
                break;
            }
        }
    }
    if (ok) {
        ok = ((s32 (*)(struct MpLobbyContextChannels *, s32))mp_channel_filter_city)(p, arg3);
    }
    for (i = 2; i != 0; i--) {
        if (ok) {
            ok = mp_channel_request_list_us(p);
            if (ok) {
                s32 start = divide_u64_us(timer_ticks_us(), 0x24000);
                while (p->pending != 0) {
                    mp_net_pump_us();
                    if ((s32)divide_u64_us(timer_ticks_us(), 0x24000) - start > 15000) {
                        ok = 0;
                        break;
                    }
                }
                if (ok) {
                    ok = mp_channel_auto_pick_us(p, arg3, create_channel, -1, 0);
                    if (ok) {
                        break;
                    }
                }
            }
        }
    }
    gui_set_screen_size_forward_marcadia(p);
    return ok;
}
/* localdecomp:end func_L39_006AF948 */
