#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/shared_gameplay_records.h"
#include "structs/network_types.h"
#include "structs/globals_network.h"

/* localdecomp:start func_L39_006D2B40 */
typedef struct {
    u8 add_pending;
    u8 pad1[3];
    s32 add_status;
} AddFilterState;
typedef struct {
    /* 0x00 */ u16 unk_00;
    /* 0x02 */ u8 unk_02[0x13];
    /* 0x15 */ u8 unk_15[0x13];
    /* 0x28 */ s32 state;
    /* 0x2C */ s32 comparison;
    /* 0x30 */ s32 packed;
} AddFilterRequest;
__asm__(".extern D_L39_0024D860, 16");
extern void *mp_lobby_context_us;
extern u16 mp_browser_message_id_us[];
extern u8 net_forward_game_list_filter_add_callback_us[];
extern u8 mp_network_state_us[];
s32 mp_strcpy_us(void *, s32);
s32 timer_ticks_us(void);
long divide_u64_us(s32, long);
s32 medius_send_game_list_filter_add_us(void *, void *, s32);
void net_set_request_status_us(s32);
s32 net_get_request_status_us(void);
void mp_net_pump_us(void);
s32 net_request_check_timeout_us(u8 *);

/* Sends a request message with three values over the network (`medius_send_game_list_filter_add_us`) and polls until it
 * completes or fails, setting error code 0x36 or 0x46 on failure; returns 1 on success. */
s32 mp_game_list_add_filter_us(AddFilterState *filters, s32 state, s32 comparison, s32 packed) {
    AddFilterRequest loc;
    RemoveFilterLobby *g;
    struct MpNetworkState *p;
    s32 r;

    g = mp_lobby_context_us;
    loc.unk_00 = mp_browser_message_id_us[0];
    mp_strcpy_us(loc.unk_15, g->connection);
    loc.state = state;
    loc.comparison = comparison;
    loc.packed = packed;
    filters->add_pending = 1;
    g->pending = 1;
    r = 1;
    g->started_at = divide_u64_us(timer_ticks_us(), 0x24000);
    net_set_request_status_us(medius_send_game_list_filter_add_us(&loc, net_forward_game_list_filter_add_callback_us, 0));
    p = mp_network_state_us;
    while (filters->add_pending != 0) {
        if (net_get_request_status_us() != 0 || p->error != 0) {
            g->error = 0x36;
            if (g->first_error == 0) {
                g->first_error = 0x36;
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
    filters->add_pending = 0;
    if (r != 0) {
        if (filters->add_status != 0) {
            g->error = 0x46;
            if (g->first_error == 0) {
                g->first_error = 0x46;
            }
            r = 0;
        }
    }
    return r;
}
/* localdecomp:end func_L39_006D2B40 */
