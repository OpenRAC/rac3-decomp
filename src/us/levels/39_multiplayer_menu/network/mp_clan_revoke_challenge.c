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
    u8 unk_A4;
    u8 padA5[3];
    s32 unk_A8;
    u8 padAC[0x4D4 - 0xAC];
    u8 unk_4D4;
    u8 pad4D5[3];
    s32 unk_4D8;
    u8 unk_4DC;
    u8 pad4DD[7];
    u8 unk_4E4;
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
    n = g->unk_50;
    x.unk_00 = mp_clan_message_id_us[0];
    mp_strcpy_us(x.unk_15, n);
    x.unk_28 = a;
    p->unk_A4 = 1;
    g->unk_01 = 1;
    r = 1;
    g->unk_08 = divide_u64_us(timer_ticks_us(), 0x24000);
    net_set_request_status_us(medius_send_clan_challenge_revoke_us(&x, net_forward_game_list_callback, 0));
    d = (struct MpNetworkState *)mp_network_state_us;
    while (p->unk_A4) {
        if (net_get_request_status_us() != 0 || d->error != 0) {
            g->unk_10 = 0x22;
            if (g->unk_14 == 0) {
                g->unk_14 = 0x22;
            }
            r = 0;
            break;
        }
        g->unk_1C = 1;
        mp_net_pump_us();
        g->unk_1C = 0;
        if (!net_request_check_timeout_us((u8 *)g)) {
            r = 0;
            break;
        }
    }
    g->unk_01 = 0;
    p->unk_A4 = 0;
    if (r) {
        if (p->unk_A8 == -0x3DE) {
            g->unk_10 = 0x23;
            if (g->unk_14 == 0) {
                g->unk_14 = 0x23;
            }
            r = 0;
        } else if (p->unk_A8 != 0) {
            g->unk_10 = 0x22;
            if (g->unk_14 == 0) {
                g->unk_14 = 0x22;
            }
            r = 0;
        }
        if (r && p->unk_4DC && !p->unk_4E4) {
            r = mp_clan_request_challenges_us(p, p->unk_4D4, p->unk_4D8);
        }
    }
    return r;
}
/* localdecomp:end func_L39_006CD548 */
