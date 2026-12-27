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
extern s32 mp_clan_refresh_us(RefreshMembership *, s32);

/* localdecomp:start func_L39_006CCAB0 */
typedef struct {
    u8 pad0[0x74];
    u8 transfer_pending;
    u8 pad75[3];
    s32 transfer_status;
} TransferLeadershipState;
typedef struct {
    u16 unk_00;
    u8 pad2[0x13];
    u8 unk_15[0x13];
    s32 unk_28;
    u8 unk_2C[0x24];
} TransferLeadershipRequest;
__asm__(".extern D_L39_0024D860, 16");
extern u8 net_clan_invitations_sent_callback[];
extern s32 medius_send_clan_leader_transfer_us(void *, u8 *, s32);

/* Builds a request buffer from the given value and name, starts it with `medius_send_clan_leader_transfer_us`, then loops
 * pumping `mp_net_pump_us` until the request finishes or an error stops it; returns 1 on success, 0 on
 * failure. */
s32 mp_clan_transfer_leadership_us(TransferLeadershipState *a0, s32 a1, void *a2) {
    s32 r;
    LogoutLobby *g;
    TransferLeadershipRequest buf;
    struct MpNetworkState *p;

    void *n;

    g = mp_lobby_context_us;
    n = g->connection;
    buf.unk_00 = mp_clan_message_id_us[0];
    mp_strcpy_us(buf.unk_15, n);
    buf.unk_28 = a1;
    text_to_utf8_n((s32)buf.unk_2C, (s32)a2, 0x20);
    a0->transfer_pending = 1;
    g->pending = 1;
    g->started_at = divide_u64_us(timer_ticks_us(), 0x24000);
    net_set_request_status_us(medius_send_clan_leader_transfer_us(&buf, net_clan_invitations_sent_callback, 0));
    p = (struct MpNetworkState *)mp_network_state_us;
    r = 1;
    while (a0->transfer_pending) {
        if (net_get_request_status_us() != 0 || p->error != 0) {
            g->error = 0x16;
            if (g->first_error == 0) {
                g->first_error = 0x16;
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
    a0->transfer_pending = 0;
    if (r) {
        if (a0->transfer_status == -0x3DE) {
            g->error = 0x23;
            if (g->first_error == 0) {
                g->first_error = 0x23;
            }
            r = 0;
        } else if (a0->transfer_status != 0) {
            g->error = 0x17;
            if (g->first_error == 0) {
                g->first_error = 0x17;
            }
            r = 0;
        }
        if (r) {
            r = mp_clan_refresh_us((RefreshMembership *)a0, 0);
        }
    }
    return r;
}
/* localdecomp:end func_L39_006CCAB0 */
