#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/gameplay_types.h"
#include "structs/globals_network.h"

/* localdecomp:start func_L39_006D9F70 */
typedef struct {
    /* 0x00 */ u16 unk_00;
    /* 0x02 */ u8 unk_02[0x13];
    /* 0x15 */ u8 unk_15[0x1B];
} CloseSessionRequest;
typedef struct {
    char _p0[0x9A];
    u8 close_pending;
    char _p9B[0x9D - 0x9B];
    u8 connected;
    char _p9E[0xE8 - 0x9E];
    s32 close_status;
} CloseSessionState;

s32 net_can_report_players_us(void);
s32 net_mark_session_closed_us(s32);
s32 mp_strcpy_us(void *, s32);
s32 timer_ticks_us(void);
long divide_u64_us(s32, long);
s32 medius_send_session_close_us(void *, void *, s32);
void net_set_request_status_us(s32);
s32 net_get_request_status_us();
void mp_net_pump_us(void);
void net_forward_session_close_us(void);
s32 net_request_check_timeout_us(u8 *);
void mp_lobby_reset(void *);
s32 mp_session_disconnect_us(void *);
extern void *D_001E1FD0_sda;
extern u16 mp_session_message_id_us[];
extern u8 mp_network_state_us[];

/* Sends a network request (`medius_send_session_close_us`) and polls until it finishes or fails, setting error 7 or
 * 0x4C on failure; may run `mp_session_disconnect_us` and, when arg1 is nonzero, `mp_lobby_reset`
 * afterwards; returns 1 on success. */
s32 mp_session_close_session_us(CloseSessionState *connection, s32 arg1) {
    CloseSessionRequest loc;
    LoginLobby *g;
    struct MpNetworkState *p;
    s32 r;

    g = D_001E1FD0_sda;
    if (net_can_report_players_us() != 0 && net_mark_session_closed_us(1) != 0) {
        g->error = 7;
        if (g->first_error == 0) {
            g->first_error = 7;
        }
        return 0;
    }
    loc.unk_00 = mp_session_message_id_us[0];
    mp_strcpy_us(loc.unk_15, g->connection);
    connection->close_pending = 1;
    g->pending = 1;
    r = 1;
    g->started_at = divide_u64_us(timer_ticks_us(), 0x24000);
    net_set_request_status_us(medius_send_session_close_us(&loc, net_forward_session_close_us, 0));
    p = (struct MpNetworkState *)mp_network_state_us;
    while (connection->close_pending != 0) {
        if (net_get_request_status_us() != 0 || p->error != 0) {
            g->error = 0x4C;
            if (g->first_error == 0) {
                g->first_error = 0x4C;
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
    connection->close_pending = 0;
    if (r != 0) {
        if (connection->close_status < 0) {
            g->error = 0x4C;
            if (g->first_error == 0) {
                g->first_error = 0x4C;
            }
            r = 0;
        }
    }
    if (connection->connected != 0) {
        if (mp_session_disconnect_us(connection) == 0) {
            r = 0;
        }
    }
    if (arg1 != 0) {
        mp_lobby_reset(g);
    }
    return r;
}
/* localdecomp:end func_L39_006D9F70 */
