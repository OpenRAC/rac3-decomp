#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/gameplay_types.h"
#include "structs/globals_network.h"

/* localdecomp:start func_L39_006D88F8 */
typedef struct {
    u16 unk_00;
    char _p02[0x18 - 0x02];
    s32 unk_18;
    s32 low_mask;
    s32 high_mask;
    s32 unk_24;
    s32 unk_28;
    s32 unk_2C;
} SetFilterRequest;
typedef struct {
    char _p0[0xE4];
    u8 filter_pending;
    char _pE5[0xE8 - 0xE5];
    s32 filter_status;
} SetFilterLobby;

extern SetFilterState *D_001E1FD0_sda;
__asm__(".extern D_001E1FD0_sda, 4");
extern u16 mp_channel_message_id_us[];
extern u8 mp_network_state_us[];
extern s32 timer_ticks_us(void);
extern long divide_u64_us(s32, long);
extern s32 medius_send_channel_filter_us(void *, void *, s32);
extern void net_forward_channel_filter_64_us(void);
extern void net_set_request_status_us(s32);
extern s32 net_get_request_status_us();
extern void mp_net_pump_us(void);
extern s32 net_request_check_timeout_us(u8 *);

/* Starts a request from a local record of four arguments and a flag, pumps the system until it
 * completes or fails, and returns 1 on success or 0 on failure with error code 0x46 in the global
 * state. */
s32 mp_channel_set_filter_us(SetFilterLobby *channels, s32 arg1, s32 arg2, s32 low_mask, s32 high_mask, s32 arg5) {
    SetFilterRequest loc;
    SetFilterState *g;
    struct MpNetworkState *p;
    s32 r;

    loc.unk_00 = mp_channel_message_id_us[0];
    loc.unk_18 = arg2;
    loc.low_mask = low_mask;
    loc.high_mask = high_mask;
    loc.unk_24 = arg5;
    g = D_001E1FD0_sda;
    if (arg1 != 0) {
        loc.unk_28 = 1;
    } else {
        loc.unk_28 = 0;
    }
    loc.unk_2C = 0x20;
    channels->filter_pending = 1;
    g->pending = 1;
    r = 1;
    g->started_at = divide_u64_us(timer_ticks_us(), 0x24000);
    net_set_request_status_us(medius_send_channel_filter_us(&loc, net_forward_channel_filter_64_us, 0));
    p = (struct MpNetworkState *)mp_network_state_us;
    while (channels->filter_pending != 0) {
        if (net_get_request_status_us() != 0 || p->error != 0) {
            g->error = 0x46;
            if (g->first_error == 0) {
                g->first_error = 0x46;
            }
            r = 0;
            break;
        }
        g->pumping = 1;
        mp_net_pump_us();
        g->pumping = 0;
        if (net_request_check_timeout_us((u8 *)g) == 0) {
            r = 0;
            break;
        }
    }
    g->pending = 0;
    channels->filter_pending = 0;
    if (r != 0) {
        if (channels->filter_status != 0) {
            g->error = 0x46;
            if (g->first_error == 0) {
                g->first_error = 0x46;
            }
            r = 0;
        }
    }
    return r;
}
/* localdecomp:end func_L39_006D88F8 */
