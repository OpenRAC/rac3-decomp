#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/shared_gameplay_records.h"
#include "structs/network_types.h"
#include "structs/globals_network.h"

extern void *mp_lobby_context_us;
extern u16 mp_browser_message_id_us[];
extern u8 mp_network_state_us[];
s32 mp_strcpy_us(void *, s32);
s32 timer_ticks_us(void);
long divide_u64_us(s32, long);
void net_set_request_status_us(s32);
s32 net_get_request_status_us(void);
void mp_net_pump_us(void);
s32 net_request_check_timeout_us(u8 *);

/* localdecomp:start func_L39_006D2CD0 */
typedef struct {
    u8 pad0[8];
    u8 remove_pending;
    u8 pad9[3];
    s32 remove_status;
} RemoveFilterState;
typedef struct {
    /* 0x00 */ u16 unk_00;
    /* 0x02 */ u8 unk_02[0x13];
    /* 0x15 */ u8 unk_15[0x13];
    /* 0x28 */ s32 state;
} RemoveFilterRequest;
__asm__(".extern D_L39_0024D860, 16");
extern u8 net_forward_game_list_filter_remove_callback_us[];
s32 mp_strcpy_us(void *, s32);
s32 timer_ticks_us(void);
long divide_u64_us(s32, long);
s32 medius_send_game_list_filter_remove_us(void *, void *, s32);
void net_set_request_status_us(s32);
s32 net_get_request_status_us(void);
void mp_net_pump_us(void);
s32 net_request_check_timeout_us(u8 *);

/* Sends a network request built from arg1, waits until its done flag clears, records error code
 * 0x37 on abort or 0x47 on a reply error (other than -0x3D4), and returns 1 on success or 0. */
s32 mp_game_list_remove_filter_us(RemoveFilterState *filters, s32 state) {
    RemoveFilterRequest loc;
    RemoveFilterLobby *g;
    struct MpNetworkState *p;
    s32 r;

    g = mp_lobby_context_us;
    loc.unk_00 = mp_browser_message_id_us[0];
    mp_strcpy_us(loc.unk_15, g->connection);
    loc.state = state;
    filters->remove_pending = 1;
    g->pending = 1;
    r = 1;
    g->started_at = divide_u64_us(timer_ticks_us(), 0x24000);
    net_set_request_status_us(medius_send_game_list_filter_remove_us(&loc, net_forward_game_list_filter_remove_callback_us, 0));
    p = mp_network_state_us;
    while (filters->remove_pending != 0) {
        if (net_get_request_status_us() != 0 || p->error != 0) {
            g->error = 0x37;
            if (g->first_error == 0) {
                g->first_error = 0x37;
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
    filters->remove_pending = 0;
    if (r != 0) {
        if (filters->remove_status != -0x3D4 && filters->remove_status != 0) {
            g->error = 0x47;
            if (g->first_error == 0) {
                g->first_error = 0x47;
            }
            r = 0;
        }
    }
    return r;
}
/* localdecomp:end func_L39_006D2CD0 */
