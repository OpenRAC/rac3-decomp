#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/shared_gameplay_records.h"
#include "structs/network_types.h"
#include "structs/globals_network.h"

extern void *mp_lobby_context_us;
extern u8 mp_network_state_us[];
s32 mp_strcpy_us(void *, s32);
s32 timer_ticks_us(void);
long divide_u64_us(s32, long);
void net_set_request_status_us(s32);
s32 net_get_request_status_us(void);
void mp_net_pump_us(void);
s32 net_request_check_timeout_us(u8 *);
s32 mp_strcpy_us(void *, s32);
s32 timer_ticks_us(void);
long divide_u64_us(s32, long);
void net_set_request_status_us(s32);
s32 net_get_request_status_us(void);
void mp_net_pump_us(void);
s32 net_request_check_timeout_us(u8 *);
s32 timer_ticks_us(void);
long divide_u64_us(s32, long);
s32 timer_ticks_us(void);
long divide_u64_us(s32, long);
void net_set_request_status_us(s32);
s32 net_get_request_status_us(void);
s32 timer_ticks_us(void);
long divide_u64_us(s32, long);
extern u16 mp_ignore_message_id_us[];
s32 timer_ticks_us(void);
long divide_u64_us(s32, long);
void net_set_request_status_us(s32);
s32 net_get_request_status_us(void);

/* localdecomp:start func_L39_006D3A80 */
typedef struct {
    u8 pad0[0x14];
    u8 unk_14;
    u8 pad15[3];
    s32 unk_18;
} MpIgnoreAddAddState;
typedef struct {
    /* 0x00 */ u16 unk_00;
    /* 0x02 */ u8 unk_02[0x13];
    /* 0x15 */ u8 unk_15[0x13];
    /* 0x28 */ s32 account_id;
} AddRequest;
__asm__(".extern D_L39_0024D860, 16");
extern u8 net_forward_ignore_add_callback_us[];
s32 mp_strcpy_us(void *, s32);
s32 timer_ticks_us(void);
long divide_u64_us(s32, long);
s32 medius_send_ignore_add_us(void *, void *, s32);
void net_set_request_status_us(s32);
s32 net_get_request_status_us(void);
void mp_net_pump_us(void);
s32 net_request_check_timeout_us(u8 *);

/* Sends a network request built from arg1, waits until its done flag clears, records error code
 * 0x38 on abort, and returns 0 for reply -0x3DD or after reply -0x3DC records the error; else 1. */
s32 mp_ignore_add_us(MpIgnoreAddAddState *ignored, s32 account_id) {
    AddRequest loc;
    RemoveFilterLobby *g;
    struct MpNetworkState *p;
    s32 r;
    s32 n;

    g = mp_lobby_context_us;
    n = g->unk_50;
    loc.unk_00 = mp_ignore_message_id_us[0];
    mp_strcpy_us(loc.unk_15, n);
    loc.account_id = account_id;
    ignored->unk_14 = 1;
    g->unk_01 = 1;
    r = 1;
    g->unk_08 = divide_u64_us(timer_ticks_us(), 0x24000);
    net_set_request_status_us(medius_send_ignore_add_us(&loc, net_forward_ignore_add_callback_us, 0));
    p = mp_network_state_us;
    while (ignored->unk_14 != 0) {
        if (net_get_request_status_us() != 0 || p->error != 0) {
            g->unk_10 = 0x38;
            if (g->unk_14 == 0) {
                g->unk_14 = 0x38;
            }
            r = 0;
            break;
        }
        g->unk_1C = 1;
        mp_net_pump_us();
        g->unk_1C = 0;
        if (net_request_check_timeout_us((u8 *)g) == 0) {
            r = 0;
            break;
        }
    }
    g->unk_01 = 0;
    ignored->unk_14 = 0;
    if (r != 0) {
        if (ignored->unk_18 == -0x3DD) {
            r = 0;
        } else if (ignored->unk_18 == -0x3DC) {
            g->unk_10 = 0x38;
            if (g->unk_14 == 0) {
                g->unk_14 = 0x38;
            }
        }
    }
    return r;
}
/* localdecomp:end func_L39_006D3A80 */
