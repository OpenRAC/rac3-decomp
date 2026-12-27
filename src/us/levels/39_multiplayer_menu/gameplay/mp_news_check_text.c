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
extern struct MpNetworkState mp_network_state_us[];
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

/* localdecomp:start func_L39_006DAAA8 */
typedef struct {
    /* 0x00 */ u16 unk_00;
    /* 0x02 */ u8 unk_02[0x13];
    /* 0x15 */ u8 unk_15[0x13];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ u8 unk_2C[0x70 - 0x2C];
} CheckTextRequest;
typedef struct {
    u8 pending;
    char _p1[0x5C - 0x1];
    s32 status;
} CheckTextState;
__asm__(".extern D_L39_0024D860, 16");
extern u16 mp_news_message_id_us[];
s32 mp_strcpy_us(void *, s32);
s32 mp_strlen_us(void *);
s32 timer_ticks_us(void);
long divide_u64_us(s32, long);
s32 medius_send_chat_text_check_us(void *, void *, s32);
void net_set_request_status_us(s32);
s32 net_get_request_status_us();
void mp_net_pump_us(void);
void net_forward_chat_text_check_us(void);
void text_to_utf8_n(void *, void *, s32);
s32 net_request_check_timeout_us(u8 *);

/* Starts a request with a copied string and value, then loops polling it (`mp_net_pump_us`,
 * `net_request_check_timeout_us`) until it completes; sets error codes 0x52 or 3 in the global block on failure
 * and returns 0, else returns 1. */
s32 mp_news_check_text_us(s32 news, void *name, s32 arg2) {
    CheckTextRequest loc;
    CheckTextState *s = (CheckTextState *)news;
    LoginLobby *g;
    u8 *dst;

    loc.unk_00 = mp_news_message_id_us[0];
    g = mp_lobby_context_us;
    mp_strcpy_us(loc.unk_15, g->connection);
    dst = loc.unk_2C;
    loc.unk_28 = arg2;
    text_to_utf8_n(dst, name, mp_strlen_us(name));
    s->pending = 1;
    g->pending = 1;
    g->started_at = divide_u64_us(timer_ticks_us(), 0x24000);
    net_set_request_status_us(medius_send_chat_text_check_us(&loc, net_forward_chat_text_check_us, 0));
    while (s->pending != 0) {
        if (net_get_request_status_us() != 0 || mp_network_state_us->error != 0) {
            g->error = 0x52;
            if (g->first_error == 0) {
                g->first_error = 0x52;
            }
            return 0;
        }
        g->pumping = 1;
        mp_net_pump_us();
        g->pumping = 0;
        if (net_request_check_timeout_us((u8 *)g) == 0) {
            return 0;
        }
    }
    g->pending = 0;
    if (s->status == -0x3C6) {
        g->error = 3;
        if (g->first_error == 0) {
            g->first_error = 3;
        }
        return 0;
    }
    if (s->status == -0x3C7) {
        g->error = 0x52;
        if (g->first_error == 0) {
            g->first_error = 0x52;
        }
        return 0;
    }
    return 1;
}
/* localdecomp:end func_L39_006DAAA8 */
