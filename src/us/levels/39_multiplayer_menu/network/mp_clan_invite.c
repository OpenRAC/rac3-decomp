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

/* localdecomp:start func_L39_006CD720 */
typedef struct {
    u16 unk_00;
    u8 pad2[0x13];
    u8 unk_15[0x13];
    s32 account_id;
    u8 unk_2C[0xD0];
} InviteRequest;
typedef struct {
    u8 pad0[0xB4];
    u8 invite_pending;
    u8 padB5[3];
    s32 invite_status;
    u8 padBC[0x368];
    u8 sent_active;
    u8 pad425[7];
    u8 sent_pending;
} InviteState;
extern u8 D_00197AB0[];
__asm__(".extern D_L39_0024D860, 16");
extern s32 medius_send_clan_invite_us(void *, u8 *, s32);

/* Starts a request from a local record (a name plus two arguments), pumps the system until it
 * completes or fails, and returns 1 on success or 0 on failure, setting error code 0x19 (or 0xF for
 * result -0x3E6) in the global state. */
s32 mp_clan_invite_us(InviteState *clan, s32 account_id, s32 settings) {
    LogoutLobby *g = mp_lobby_context_us;
    s32 r;
    InviteRequest l;

    void *n = g->connection;

    l.unk_00 = mp_clan_message_id_us[0];
    mp_strcpy_us(l.unk_15, n);
    l.account_id = account_id;
    text_to_utf8_n((s32)l.unk_2C, settings, 200);
    g->pending = clan->invite_pending = 1;
    g->started_at = divide_u64_us(timer_ticks_us(), 0x24000);
    net_set_request_status_us(medius_send_clan_invite_us(&l, D_00197AB0, 0));
    r = 1;
    while (clan->invite_pending != 0) {
        if (net_get_request_status_us() != 0 || mp_network_state_us->error != 0) {
            g->error = 0x19;
            if (g->first_error == 0) {
                g->first_error = 0x19;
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
    clan->invite_pending = 0;
    if (r != 0) {
        if (clan->invite_status == -0x3DE) {
            r = 0;
        } else if (clan->invite_status == -0x3E6) {
            g->error = 0xF;
            if (g->first_error == 0) {
                g->first_error = 0xF;
            }
            r = 0;
        } else if (clan->invite_status != 0) {
            g->error = 0x19;
            if (g->first_error == 0) {
                g->first_error = 0x19;
            }
            r = 0;
        }
    }
    if (r != 0 && clan->sent_active != 0 && clan->sent_pending == 0) {
        r = mp_clan_request_sent_invites_us(clan);
    }
    return r;
}
/* localdecomp:end func_L39_006CD720 */
