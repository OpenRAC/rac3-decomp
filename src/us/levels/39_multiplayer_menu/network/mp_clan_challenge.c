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

/* localdecomp:start func_L39_006CD198 */
typedef struct {
    u16 unk_00;
    u8 pad2[0x13];
    u8 unk_15[0x13];
    s32 clan_id;
    u8 unk_2C[0xD0];
} ChallengeRequest;
typedef struct {
    u8 pad0[0x94];
    u8 challenge_pending;
    u8 pad95[3];
    s32 challenge_status;
    u8 pad9C[0x438];
    u8 challenge_filter;
    u8 pad4D5[3];
    s32 status_filter;
    u8 challenges_active;
    u8 pad4DD[7];
    u8 challenges_pending;
} ChallengeState;
extern u8 net_forward_game_list_filter_remove_callback[];
__asm__(".extern D_L39_0024D860, 16");
extern s32 medius_send_clan_challenge_us(void *, u8 *, s32);
extern s32 mp_clan_request_challenges_us(void *, s32, s32);

/* Sends a network request built from arg1 and arg2, then loops waiting until its done flag clears,
 * recording an error code (0x20 or 0x23) on abort or failure; returns 1 on success, and finishes
 * with a follow-up call when the reply asks for it. */
s32 mp_clan_challenge_us(ChallengeState *clan, s32 clan_id, s32 arg2) {
    LogoutLobby *g = mp_lobby_context_us;
    s32 r;
    ChallengeRequest l;

    void *n = g->connection;

    l.unk_00 = mp_clan_message_id_us[0];
    mp_strcpy_us(l.unk_15, n);
    l.clan_id = clan_id;
    text_to_utf8_n((s32)l.unk_2C, arg2, 200);
    g->pending = clan->challenge_pending = 1;
    g->started_at = divide_u64_us(timer_ticks_us(), 0x24000);
    net_set_request_status_us(medius_send_clan_challenge_us(&l, net_forward_game_list_filter_remove_callback, 0));
    r = 1;
    while (clan->challenge_pending != 0) {
        if (net_get_request_status_us() != 0 || mp_network_state_us->error != 0) {
            g->error = 0x20;
            if (g->first_error == 0) {
                g->first_error = 0x20;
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
    clan->challenge_pending = 0;
    if (r != 0) {
        if (clan->challenge_status == -0x3DE) {
            g->error = 0x23;
            if (g->first_error == 0) {
                g->first_error = 0x23;
            }
            r = 0;
        } else if (clan->challenge_status != 0) {
            g->error = 0x20;
            if (g->first_error == 0) {
                g->first_error = 0x20;
            }
            r = 0;
        }
    }
    if (r != 0 && clan->challenges_active != 0 && clan->challenges_pending == 0) {
        r = mp_clan_request_challenges_us(clan, clan->challenge_filter, clan->status_filter);
    }
    return r;
}
/* localdecomp:end func_L39_006CD198 */
