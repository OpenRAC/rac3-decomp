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
extern struct MpNetworkState mp_network_state_us[];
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

/* localdecomp:start func_L39_006CD368 */
typedef struct {
    u16 unk_00;
    u8 pad2[0x13];
    u8 unk_15[0x13];
    s32 challenge_id;
    s32 unk_2C;
    u8 unk_30[0xCC];
} AnswerChallengeRequest;
typedef struct {
    u8 pad0[0x9C];
    u8 reply_pending;
    u8 pad9D[3];
    s32 reply_status;
    u8 padA4[0x430];
    u8 challenge_filter;
    u8 pad4D5[3];
    s32 status_filter;
    u8 challenges_active;
    u8 pad4DD[7];
    u8 challenges_pending;
} AnswerChallengeState;
extern u8 net_forward_game_list_filter_add_callback[];
__asm__(".extern D_L39_0024D860, 16");
extern s32 medius_send_clan_challenge_reply_us(void *, u8 *, s32);
/* defined in L39_006D08E8.c (S_006D2500 *); declared here as `mp_clan_revoke_challenge` and L39_006D05A0.c do, with the return value */

/* Sends a network request built from arg1, arg2 and a 200-byte block arg3, then waits in a loop for
 * the reply, recording error 0x21 in the global state on failure; returns 1 on success, else 0. */
s32 mp_clan_answer_challenge_us(AnswerChallengeState *clan, s32 challenge_id, s32 arg2, s32 arg3) {
    LogoutLobby *g = mp_lobby_context_us;
    s32 r;
    AnswerChallengeRequest l;

    void *n = g->connection;

    l.unk_00 = mp_clan_message_id_us[0];
    mp_strcpy_us(l.unk_15, n);
    l.challenge_id = challenge_id;
    l.unk_2C = arg2;
    text_to_utf8_n((s32)l.unk_30, arg3, 200);
    g->pending = clan->reply_pending = 1;
    g->started_at = divide_u64_us(timer_ticks_us(), 0x24000);
    net_set_request_status_us(medius_send_clan_challenge_reply_us(&l, net_forward_game_list_filter_add_callback, 0));
    r = 1;
    while (clan->reply_pending != 0) {
        if (net_get_request_status_us() != 0 || mp_network_state_us->error != 0) {
            g->error = 0x21;
            if (g->first_error == 0) {
                g->first_error = 0x21;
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
    clan->reply_pending = 0;
    if (r != 0) {
        if (clan->reply_status == -0x3DE) {
            r = 0;
        } else if (clan->reply_status != 0) {
            g->error = 0x19;
            if (g->first_error == 0) {
                g->first_error = 0x19;
            }
            r = 0;
        }
    }
    if (r != 0 && clan->challenges_active != 0 && clan->challenges_pending == 0) {
        r = mp_clan_request_challenges_us(clan, clan->challenge_filter, clan->status_filter);
    }
    return r;
}
/* localdecomp:end func_L39_006CD368 */
