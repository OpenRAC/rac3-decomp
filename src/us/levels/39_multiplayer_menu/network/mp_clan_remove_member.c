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

/* localdecomp:start func_L39_006CDAA0 */
typedef struct {
    s32 clan_id;
    u8 pad4[0xC8];
    u8 remove_pending;
    u8 padCD[3];
    s32 remove_status;
} S_006D0228;
extern u8 mp_game_get_players_callback[];
__asm__(".extern D_L39_0024D860, 16");
extern s32 medius_send_clan_member_remove_us(void *, u8 *, s32);

/* Starts an asynchronous file operation (request built from the file name, arg1 and arg0's first
 * field) and waits for it, recording error code 0x1C or 0x23 in the global state on failure.
 * Returns 1 on success, else 0. */
s32 mp_clan_remove_member_us(S_006D0228 *clan, s32 member_id) {
    struct MpLobbyContext *g = mp_lobby_context_us;
    s32 r;
    struct { u16 x[1]; u8 pad2[0x13]; u8 buf[0x13]; s32 a; s32 b; } l;

    void *name = g->connection;
    l.x[0] = mp_clan_message_id_us[0];
    mp_strcpy_us(l.buf, name);
    l.a = member_id;
    l.b = clan->clan_id;
    g->pending = clan->remove_pending = 1;
    g->started_at = divide_u64_us(timer_ticks_us(), 0x24000);
    net_set_request_status_us(medius_send_clan_member_remove_us(&l, mp_game_get_players_callback, 0));
    r = 1;
    while (clan->remove_pending != 0) {
        if (net_get_request_status_us() != 0 || mp_network_state_us->error != 0) {
            g->error = 0x1C;
            if (g->first_error == 0) {
                g->first_error = 0x1C;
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
    clan->remove_pending = 0;
    if (r != 0) {
        s32 e = clan->remove_status;
        s32 c;

        if (e == -0x3DE) {
            c = 0x23;
        } else if (e != 0) {
            c = 0x1C;
        } else {
            return r;
        }
        g->error = c;
        if (g->first_error == 0) {
            g->first_error = c;
        }
        r = 0;
    }
    return r;
}
/* localdecomp:end func_L39_006CDAA0 */
