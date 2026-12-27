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
extern s32 mp_clan_request_challenges_us(void *, s32, s32);

/* localdecomp:start func_L39_006CD548 */
__asm__(".extern D_L39_0024D860, 16");
typedef struct {
    u16 unk_00;
    u8 pad2[0x13];
    u8 unk_15[0x13];
    s32 unk_28;
} RevokeChallengeRequest;
typedef struct {
    u8 pad0[0xA4];
    u8 revoke_pending;
    u8 padA5[3];
    s32 revoke_status;
    u8 padAC[0x4D4 - 0xAC];
    u8 challenge_filter;
    u8 pad4D5[3];
    s32 status_filter;
    u8 challenges_active;
    u8 pad4DD[7];
    u8 challenges_pending;
} RevokeChallengeState;
extern u8 net_forward_game_list_callback[];
extern s32 medius_send_clan_challenge_revoke_us(void *, u8 *, s32);

/* Starts a network request from the menu object: builds a request record, starts it, then loops
 * (`mp_net_pump_us`) until the object's busy byte clears or an error occurs, setting error codes 0x22
 * or 0x23 in the global; returns 1 on success, else 0. */
s32 mp_clan_revoke_challenge_us(RevokeChallengeState *p, s32 a) {
    LogoutLobby *g;
    RevokeChallengeRequest x;
    void *n;
    struct MpNetworkState *d;
    s32 r;

    g = mp_lobby_context_us;
    n = g->connection;
    x.unk_00 = mp_clan_message_id_us[0];
    mp_strcpy_us(x.unk_15, n);
    x.unk_28 = a;
    p->revoke_pending = 1;
    g->pending = 1;
    r = 1;
    g->started_at = divide_u64_us(timer_ticks_us(), 0x24000);
    net_set_request_status_us(medius_send_clan_challenge_revoke_us(&x, net_forward_game_list_callback, 0));
    d = (struct MpNetworkState *)mp_network_state_us;
    while (p->revoke_pending) {
        if (net_get_request_status_us() != 0 || d->error != 0) {
            g->error = 0x22;
            if (g->first_error == 0) {
                g->first_error = 0x22;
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
    p->revoke_pending = 0;
    if (r) {
        if (p->revoke_status == -0x3DE) {
            g->error = 0x23;
            if (g->first_error == 0) {
                g->first_error = 0x23;
            }
            r = 0;
        } else if (p->revoke_status != 0) {
            g->error = 0x22;
            if (g->first_error == 0) {
                g->first_error = 0x22;
            }
            r = 0;
        }
        if (r && p->challenges_active && !p->challenges_pending) {
            r = mp_clan_request_challenges_us(p, p->challenge_filter, p->status_filter);
        }
    }
    return r;
}
/* localdecomp:end func_L39_006CD548 */
