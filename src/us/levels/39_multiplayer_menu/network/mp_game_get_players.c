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
extern void *mp_strcpy_us(void *, void *);
void net_set_request_status_us(s32);
s32 net_get_request_status_us(void);
extern void mp_net_pump_us(void);
extern s32 net_request_check_timeout_us(u8 *);
extern u16 mp_game_message_id_us[];
extern s32 medius_send_game_player_list_us(u16 *, u8 *, s32);

/* localdecomp:start func_L39_006D2140 */
__asm__(".extern D_L39_0024D860, 16");
typedef struct {
    u16 unk_00;
    u8 pad2[0x13];
    u8 unk_15[0x13];
    s32 unk_28;
} GetPlayersRequest;
typedef struct {
    u8 pad0[0x20];
    u8 roster_pending;
    u8 pad21[3];
    s32 code;
    u8 pad28[0x1644 - 0x28];
    s32 roster_count;
    u8 roster[1];
} GetPlayersState;
extern u8 mp_game_get_players_callback_us[];

/* Runs a blocking request: fills a request record (name, argument a), starts it with `medius_send_game_player_list_us`
 * and loops with `mp_net_pump_us` until done or an error code is set, mapping the failure to codes
 * 0x2F or 0x35. Returns a result buffer and size, or 0 on failure. */
u8 *mp_game_get_players_us(GetPlayersState *p, s32 a, s32 *out) {
    LogoutLobby *g;
    GetPlayersRequest x;
    struct MpNetworkState *d;
    s32 r;
    s32 code;
    u8 *ret;

    g = mp_lobby_context_us;
    p->roster_count = 0;
    x.unk_00 = mp_game_message_id_us[0];
    mp_strcpy_us(x.unk_15, g->connection);
    x.unk_28 = a;
    p->roster_pending = 1;
    g->pending = 1;
    r = 1;
    g->started_at = divide_u64_us(timer_ticks_us(), 0x24000);
    net_set_request_status_us(medius_send_game_player_list_us((u16 *)&x, mp_game_get_players_callback_us, 0));
    d = (struct MpNetworkState *)mp_network_state_us;
    while (p->roster_pending) {
        if (net_get_request_status_us() != 0 || d->error != 0) {
            g->error = 0x2F;
            if (g->first_error == 0) {
                g->first_error = 0x2F;
            }
            r = 0;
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
    p->roster_pending = 0;
    code = p->code;
    if (code == 1) {
        p->roster_count = 0;
    } else if (code == -0x3DF || code == -0x3D1) {
        g->error = 0x35;
        if (g->first_error == 0) {
            g->first_error = 0x35;
        }
        r = 0;
    } else if (code < 0) {
        g->error = 0x2F;
        if (g->first_error == 0) {
            g->first_error = 0x2F;
        }
        r = 0;
    }
    ret = 0;
    *out = 0;
    if (r) {
        *out = p->roster_count;
        ret = p->roster;
    }
    return ret;
}
/* localdecomp:end func_L39_006D2140 */
