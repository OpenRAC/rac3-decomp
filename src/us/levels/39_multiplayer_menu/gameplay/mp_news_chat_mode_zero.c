#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/gameplay_types.h"
#include "structs/globals_network.h"

s32 mp_strcpy_us(void *, s32);
s32 timer_ticks_us(void);
long divide_u64_us(s32, long);
void net_set_request_status_us(s32);
s32 net_get_request_status_us();
void mp_net_pump_us(void);
s32 net_request_check_timeout_us(u8 *);
extern u8 mp_network_state_us[];
void net_set_request_status_us(s32);
extern void *mp_lobby_context_us;
void net_set_request_status_us(s32);
s32 timer_ticks_us(void);
long divide_u64_us(s32, long);
s32 net_get_request_status_us();
void mp_net_pump_us(void);
s32 net_request_check_timeout_us(u8 *);
s32 net_get_request_status_us();
void net_set_request_status_us(s32);
extern u16 mp_news_message_id_us[];
s32 mp_strcpy_us(void *, s32);
s32 timer_ticks_us(void);
long divide_u64_us(s32, long);
void net_set_request_status_us(s32);
s32 net_get_request_status_us();
void mp_net_pump_us(void);
s32 net_request_check_timeout_us(u8 *);
s32 mp_strcpy_us(void *, s32);
s32 timer_ticks_us(void);
long divide_u64_us(s32, long);
void net_set_request_status_us(s32);
s32 net_get_request_status_us();
void mp_net_pump_us(void);
s32 net_request_check_timeout_us(u8 *);

/* localdecomp:start func_L39_006DB4D0 */
typedef struct {
    /* 0x00 */ u16 unk_00;
    /* 0x02 */ u8 unk_02[0x13];
    /* 0x15 */ u8 unk_15[0x13];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ char _p2C[0x30 - 0x2C];
} ChatModeZeroRequest;
typedef struct {
    char _p0[0x2F54];
    u8 chat_pending;
    char _p2F55[0x2F58 - 0x2F55];
    u32 chat_status;
} ChatModeZeroState;

s32 medius_send_chat_toggle_us(void *, void *, s32);
void net_forward_chat_toggle_us(void);
__asm__(".extern D_L39_0024D860, 16");

/* Sends a network request (`medius_send_chat_toggle_us`) and polls until it finishes or fails, setting error 0x57
 * on failure or when the reply count is 2 or more; returns 1 on success. */
s32 mp_news_chat_mode_zero_us(ChatModeZeroState *service) {
    ChatModeZeroRequest loc;
    LoginLobby *g;
    struct MpNetworkState *p;
    s32 r;
    s32 t;

    g = mp_lobby_context_us;
    t = g->connection;
    loc.unk_00 = mp_news_message_id_us[0];
    mp_strcpy_us(loc.unk_15, t);
    loc.unk_28 = 0;
    service->chat_pending = 1;
    g->pending = 1;
    r = 1;
    g->started_at = divide_u64_us(timer_ticks_us(), 0x24000);
    net_set_request_status_us(medius_send_chat_toggle_us(&loc, net_forward_chat_toggle_us, 0));
    p = (struct MpNetworkState *)mp_network_state_us;
    while (service->chat_pending != 0) {
        if (net_get_request_status_us() != 0 || p->error != 0) {
            g->error = 0x57;
            if (g->first_error == 0) {
                g->first_error = 0x57;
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
    service->chat_pending = 0;
    if (r != 0) {
        if (service->chat_status >= 2) {
            g->error = 0x57;
            if (g->first_error == 0) {
                g->first_error = 0x57;
            }
            r = 0;
        }
    }
    return r;
}
/* localdecomp:end func_L39_006DB4D0 */
