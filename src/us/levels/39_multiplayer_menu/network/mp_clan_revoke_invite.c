#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/network_types.h"
#include "structs/globals_network.h"

void *mp_strcpy_us(void *, void *);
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

/* localdecomp:start func_L39_006CD8F0 */
typedef struct {
    u8 pad0[0xC4];
    u8 cancel_pending;
    u8 padC5[3];
    s32 cancel_status;
    u8 padCC[0x358];
    u8 sent_active;
    u8 pad425[7];
    u8 sent_pending;
} RevokeInviteState;
typedef struct {
    u16 unk_00;
    u8 pad2[0x13];
    u8 unk_15[0x13];
    s32 unk_28;
    u8 pad2C[4];
} RevokeInviteRequest;
__asm__(".extern D_L39_0024D860, 16");
extern u8 mp_game_get_info_callback[];
extern s32 medius_send_clan_invitation_revoke_us(void *, u8 *, s32);
extern s32 mp_clan_request_sent_invites_us(u8 *);


/* Sends a network request built from a1, then waits in a loop until its done flag clears, recording
 * error code 0x1A or 0x23 on abort or failure; on success may run a follow-up `mp_clan_request_sent_invites_us`,
 * and returns 1 or 0. */
s32 mp_clan_revoke_invite_us(RevokeInviteState *a0, s32 a1) {
    s32 r;
    LogoutLobby *g;
    RevokeInviteRequest buf;
    struct MpNetworkState *p;
    void *n;

    g = mp_lobby_context_us;
    n = g->connection;
    buf.unk_00 = mp_clan_message_id_us[0];
    mp_strcpy_us(buf.unk_15, n);
    buf.unk_28 = a1;
    a0->cancel_pending = 1;
    g->pending = 1;
    g->started_at = divide_u64_us(timer_ticks_us(), 0x24000);
    net_set_request_status_us(medius_send_clan_invitation_revoke_us(&buf, mp_game_get_info_callback, 0));
    p = (struct MpNetworkState *)mp_network_state_us;
    r = 1;
    while (a0->cancel_pending) {
        if (net_get_request_status_us() != 0 || p->error != 0) {
            g->error = 0x1A;
            if (g->first_error == 0) {
                g->first_error = 0x1A;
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
    a0->cancel_pending = 0;
    if (r) {
        if (a0->cancel_status == -0x3DE) {
            g->error = 0x23;
            if (g->first_error == 0) {
                g->first_error = 0x23;
            }
            r = 0;
        } else if (a0->cancel_status != 0) {
            g->error = 0x1A;
            if (g->first_error == 0) {
                g->first_error = 0x1A;
            }
            r = 0;
        }
        if (r && a0->sent_active != 0 && a0->sent_pending == 0) {
            r = mp_clan_request_sent_invites_us((u8 *)a0);
        }
    }
    return r;
}
/* localdecomp:end func_L39_006CD8F0 */
