#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/network_types.h"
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

/* localdecomp:start func_L39_006D0A30 */
__asm__(".extern D_L39_0024D860, 16");
typedef struct {
    u16 unk_00;
    u8 pad2[0x13];
    u8 unk_15[0x13];
    s32 opponent_leader_id;
    s32 clan_id;
} MpClanFindByIdFindByIdRequest;
typedef struct {
    u8 pad0[0x220];
    u8 id_pending;
    u8 pad221[3];
    u8 id_reply[0x18];
    s32 id_status;
} FindByIdState;
extern u8 net_clan_by_id_callback_us[];
extern s32 medius_send_clan_by_id_us(void *, u8 *, s32);
extern void mp_net_pump_us(void);
extern s32 net_request_check_timeout_us(u8 *);

/* follows `mp_session_close_session` */
/* Sends a network request built from arg1 and arg2, waits until its done flag clears, records error
 * code 0x27 on abort or failure, and returns a pointer to the reply buffer on success or 0. */
void *mp_clan_find_by_id_us(FindByIdState *clan, s32 opponent_leader_id, s32 clan_id) {
    struct MpLobbyContext *g = mp_lobby_context_us;
    struct MpNetworkState *p;
    s32 r;
    MpClanFindByIdFindByIdRequest loc;
    void *t;
    s32 one;

    t = g->connection;
    loc.unk_00 = mp_clan_message_id_us[0];
    mp_strcpy_us(loc.unk_15, t);
    loc.opponent_leader_id = opponent_leader_id;
    loc.clan_id = clan_id;
    clan->id_pending = 1;
    g->pending = 1;
    r = 1;
    g->started_at = divide_u64_us(timer_ticks_us(), 0x24000);
    net_set_request_status_us(medius_send_clan_by_id_us(&loc, net_clan_by_id_callback_us, 0));
    p = (struct MpNetworkState *)mp_network_state_us;
    while (clan->id_pending != 0) {
        if (net_get_request_status_us() != 0 || p->error != 0) {
            g->error = 0x27;
            if (g->first_error == 0) {
                g->first_error = 0x27;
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
    clan->id_pending = 0;
    if (r != 0) {
        if (clan->id_status != 0) {
            g->error = 0x27;
            if (g->first_error == 0) {
                g->first_error = 0x27;
            }
            r = 0;
        }
    }
    return r != 0 ? clan->id_reply : 0;
}
/* localdecomp:end func_L39_006D0A30 */
