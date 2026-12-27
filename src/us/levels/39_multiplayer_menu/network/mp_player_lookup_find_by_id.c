#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_network.h"
#include "structs/network_types.h"

extern struct MpLobbyContext *mp_lobby_context_us;

/* localdecomp:start func_L39_006D6D70 */
typedef struct {
    u8 pad00[0x14C];
    u8 search_pending;
    u8 pad14D[3];
    u8 search_reply[0x18];
    s32 status;
} FindByIdState;

s32 mp_strcpy_us(void *, s32);
extern long timer_ticks_us(void);
extern long divide_u64_us(long, long);
void *medius_send_player_find_us(void *, void *, s32);
void net_set_request_status_us(void *);
s32 net_get_request_status_us(void);
void mp_net_pump_us(void);
extern s32 net_request_check_timeout_us(void *);
extern u8 mp_network_state_us[];
__asm__(".extern D_L39_0024D860, 16");
extern u16 mp_lookup_message_id_us[];
extern u8 net_session_open_callback[];

/*
 * Sends a network request carrying arg1 and waits for it, setting error code 0x3D or 0x3E in the
 * global on failure; returns a pointer to the reply data on success, else null.
 */
void *mp_player_lookup_find_by_id_us(FindByIdState *accounts, s32 account_id) {
    FindByIdRequest loc;
    struct MpLobbyContext *g;
    struct MpNetworkState *p;
    s32 r;
    s32 x;
    void *ret;

    g = (struct MpLobbyContext *)mp_lobby_context_us;
    x = *(s32 *)&g->connection;
    loc.unk_00 = mp_lookup_message_id_us[0];
    mp_strcpy_us(loc.unk_15, x);
    loc.account_id = account_id;
    loc.unk_28 = 0;
    accounts->search_pending = 1;
    g->pending = 1;
    r = 1;
    g->started_at = divide_u64_us(timer_ticks_us(), 0x24000);
    net_set_request_status_us(medius_send_player_find_us(&loc, net_session_open_callback, 0));
    p = (struct MpNetworkState *)mp_network_state_us;
    while (accounts->search_pending != 0) {
        if (net_get_request_status_us() != 0 || p->error != 0) {
            g->error = 0x3E;
            if (g->first_error == 0) {
                g->first_error = 0x3E;
            }
            r = 0;
            break;
        }
        g->pumping = 1;
        mp_net_pump_us();
        g->pumping = 0;
        if (net_request_check_timeout_us(g) == 0) {
            r = 0;
            break;
        }
    }
    g->pending = 0;
    accounts->search_pending = 0;
    ret = 0;
    if (r != 0) {
        if (accounts->status == -0x3DD) {
            g->error = 0x3D;
            if (g->first_error == 0) {
                g->first_error = 0x3D;
            }
            r = 0;
        } else if (accounts->status != 0) {
            g->error = 0x3E;
            if (g->first_error == 0) {
                g->first_error = 0x3E;
            }
            r = 0;
        }
        ret = r ? accounts->search_reply : 0;
    }
    return ret;
}
/* localdecomp:end func_L39_006D6D70 */
