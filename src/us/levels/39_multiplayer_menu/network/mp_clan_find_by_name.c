#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_network.h"

extern void *mp_lobby_context_us;
extern u8 mp_network_state_us[];
extern long timer_ticks_us(void);
extern long divide_u64_us(long, long);
extern void net_set_request_status_us(s32);
extern s32 net_get_request_status_us(void);
void *mp_strcpy_us(void *, void *);
long timer_ticks_us(void);
long divide_u64_us(long, long);
void net_set_request_status_us(s32);
s32 net_get_request_status_us(void);
void mp_net_pump_us(void);
s32 net_request_check_timeout_us(u8 *);
extern u16 mp_clan_message_id_us[];
extern void *mp_strcpy_us(void *, void *);
void net_set_request_status_us(s32);
s32 net_get_request_status_us(void);

/* localdecomp:start func_L39_006D0818 */
typedef struct {
    u16 unk_00;
    char _p02[0x15 - 0x02];
    u8 unk_15[0x28 - 0x15];
    s32 unk_28;
    u8 unk_2C[0x20];
    char _p4C[0x50 - 0x4C];
} FindByNameRequest;
typedef struct {
    char _p0[0xD4];
    u8 name_pending;
    char _pD5[0xD8 - 0xD5];
    u8 name_reply[0xF0 - 0xD8];
    s32 name_status;
} FindByNameState;

__asm__(".extern D_L39_0024D860, 16");
extern s32 medius_get_application_id_us(void);
extern void text_to_utf8_n(s32, s32, s32);
extern s32 medius_send_clan_by_name_us(void *, void *, s32);
extern void net_forward_clan_by_name_us(void);
extern void mp_net_pump_us(void);

/* Builds a request record (name, size, data from arg1), starts it with `medius_send_clan_by_name_us`, then loops
 * running `mp_net_pump_us` and `net_request_check_timeout_us` until the busy flag clears or an error is set (0x26);
 * returns the object's data buffer on success, else 0. */
void *mp_clan_find_by_name_us(FindByNameState *clan, void *name) {
    FindByNameRequest loc;
    struct MpLobbyContext *g;
    struct MpNetworkState *p;
    s32 r;
    void *t;

    g = mp_lobby_context_us;
    t = g->connection;
    loc.unk_00 = mp_clan_message_id_us[0];
    mp_strcpy_us(loc.unk_15, t);
    loc.unk_28 = medius_get_application_id_us();
    text_to_utf8_n((s32)loc.unk_2C, (s32)name, 0x20);
    clan->name_pending = 1;
    g->pending = 1;
    r = 1;
    g->started_at = divide_u64_us(timer_ticks_us(), 0x24000);
    net_set_request_status_us(medius_send_clan_by_name_us(&loc, net_forward_clan_by_name_us, 0));
    p = (struct MpNetworkState *)mp_network_state_us;
    while (clan->name_pending != 0) {
        if (net_get_request_status_us() != 0 || p->error != 0) {
            g->error = 0x26;
            if (g->first_error == 0) {
                g->first_error = 0x26;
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
    clan->name_pending = 0;
    if (r != 0) {
        if (clan->name_status != 0) {
            r = 0;
        }
    }
    return r ? clan->name_reply : 0;
}
/* localdecomp:end func_L39_006D0818 */
