#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/network_types.h"
#include "structs/globals_network.h"

void *mp_strcpy_us(void *, void *);
extern void text_to_utf8_n(s32, s32, s32);
long timer_ticks_us(void);
long divide_u64_us(long, long);
void net_set_request_status_us(s32);
s32 net_get_request_status_us(void);
void mp_net_pump_us(void);
s32 net_request_check_timeout_us(u8 *);
extern u8 mp_network_state_us[];
extern void *mp_lobby_context_us;
extern long timer_ticks_us(void);
extern long divide_u64_us(long, long);
extern void *mp_strcpy_us(void *, void *);
extern void net_set_request_status_us(s32);
extern s32 net_get_request_status_us(void);
extern void mp_net_pump_us(void);
extern s32 net_request_check_timeout_us(u8 *);
void *mp_strcpy_us(void *, void *);
long timer_ticks_us(void);
long divide_u64_us(long, long);
void net_set_request_status_us(s32);
s32 net_get_request_status_us(void);
void mp_net_pump_us(void);
s32 net_request_check_timeout_us(u8 *);
extern u16 mp_clan_message_id_us[];

/* localdecomp:start func_L39_006CC758 */
__asm__(".extern D_L39_0024D860, 16");
typedef struct {
    u16 unk_00;
    u8 pad2[0x13];
    u8 unk_15[0x13];
    s32 unk_28;
    u8 unk_2C[0x20];
} CreateRequest;
typedef struct {
    u8 pad0[0x64];
    u8 create_pending;
    u8 pad65[3];
    s32 create_status;
} CreateState;
extern u8 net_clan_member_list_callback[];
extern s32 medius_send_clan_create_us(void *, u8 *, s32);
extern s32 medius_get_application_id_us(void);

/* Runs a blocking request loop: builds a request block with `medius_send_clan_create_us` and `mp_strcpy_us`, then
 * polls with `net_get_request_status_us` and `mp_net_pump_us` until it finishes or fails. Returns 1 on success, else
 * 0; probably network code. */
s32 mp_clan_create_us(CreateState *p, void *a) {
    LogoutLobby *g;
    CreateRequest x;
    void *n;
    struct MpNetworkState *d;
    s32 r;

    g = mp_lobby_context_us;
    n = g->connection;
    x.unk_00 = mp_clan_message_id_us[0];
    mp_strcpy_us(x.unk_15, n);
    x.unk_28 = medius_get_application_id_us();
    ((void (*)(void *, void *, s32))text_to_utf8_n)(x.unk_2C, a, 0x20);
    p->create_pending = 1;
    g->pending = 1;
    r = 1;
    g->started_at = divide_u64_us(timer_ticks_us(), 0x24000);
    net_set_request_status_us(medius_send_clan_create_us(&x, net_clan_member_list_callback, 0));
    d = (struct MpNetworkState *)mp_network_state_us;
    while (p->create_pending) {
        if (net_get_request_status_us() != 0 || d->error != 0) {
            g->error = 0x15;
            if (g->first_error == 0) {
                g->first_error = 0x15;
            }
            r = 0;
            break;
        }
        g->pumping = 1;
        mp_net_pump_us();
        g->pumping = 0;
        if (!net_request_check_timeout_us((u8 *)g)) {
            r = 0;
            break;
        }
    }
    g->pending = 0;
    p->create_pending = 0;
    if (r) {
        if (p->create_status == -0x3CA) {
            g->error = 0x18;
            if (g->first_error == 0) {
                g->first_error = 0x18;
            }
            r = 0;
        } else if (p->create_status == -0x3E0) {
            g->error = 0x24;
            if (g->first_error == 0) {
                g->first_error = 0x24;
            }
            r = 0;
        } else if (p->create_status != 0) {
            g->error = 0x15;
            if (g->first_error == 0) {
                g->first_error = 0x15;
            }
            r = 0;
        }
        if (r) {
            r = mp_clan_refresh_us(p, 0);
        }
    }
    return r;
}
/* localdecomp:end func_L39_006CC758 */
