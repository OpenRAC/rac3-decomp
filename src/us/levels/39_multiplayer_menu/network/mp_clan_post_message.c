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

/* localdecomp:start func_L39_006CCC60 */
__asm__(".extern D_L39_0024D860, 16");
typedef struct {
    u16 unk_00;
    u8 pad2[0x13];
    u8 unk_15[0x11];
    u8 unk_26[0xC8];
} PostMessageRequest;
typedef struct {
    u8 pad0[0x7C];
    u8 post_pending;
    u8 pad7D[3];
    s32 post_status;
    u8 pad84[0x3EC - 0x84];
    u8 messages_active;
    u8 pad3ED[7];
    u8 messages_pending;
} PostMessageState;
extern u8 net_game_join_callback[];
extern s32 medius_send_clan_message_post_us(void *, u8 *, s32);
s32 mp_clan_request_messages_us(u8 *);

/* Menu save routine: starts a request with `medius_send_clan_message_post_us`, waits for it while polling for errors,
 * then sets status 0x1D, 0x23 or success from the result code; if it succeeded, may run
 * `mp_clan_request_messages_us`; returns 1 on success, else 0. */
s32 mp_clan_post_message_us(PostMessageState *p, void *a) {
    LogoutLobby *g;
    PostMessageRequest x;
    void *n;
    struct MpNetworkState *d;
    s32 r;

    g = mp_lobby_context_us;
    n = g->connection;
    x.unk_00 = mp_clan_message_id_us[0];
    mp_strcpy_us(x.unk_15, n);
    ((void (*)(void *, void *, s32))text_to_utf8_n)(x.unk_26, a, 0xC8);
    p->post_pending = 1;
    g->pending = 1;
    r = 1;
    g->started_at = divide_u64_us(timer_ticks_us(), 0x24000);
    net_set_request_status_us(medius_send_clan_message_post_us(&x, net_game_join_callback, 0));
    d = (struct MpNetworkState *)mp_network_state_us;
    while (p->post_pending) {
        if (net_get_request_status_us() != 0 || d->error != 0) {
            g->error = 0x1D;
            if (g->first_error == 0) {
                g->first_error = 0x1D;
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
    p->post_pending = 0;
    if (r) {
        if (p->post_status == -0x3DE) {
            g->error = 0x23;
            if (g->first_error == 0) {
                g->first_error = 0x23;
            }
            r = 0;
        } else if (p->post_status != 0) {
            g->error = 0x1D;
            if (g->first_error == 0) {
                g->first_error = 0x1D;
            }
            r = 0;
        }
        if (r && p->messages_active && !p->messages_pending) {
            r = mp_clan_request_messages_us((u8 *)p);
        }
    }
    return r;
}
/* localdecomp:end func_L39_006CCC60 */
