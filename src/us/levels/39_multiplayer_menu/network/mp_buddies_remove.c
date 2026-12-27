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
extern u16 mp_buddy_message_id_us[];

/* localdecomp:start func_L39_006CB628 */
typedef struct {
    u8 pad0[0x1C];
    u8 remove_pending;
    u8 pad1D[3];
    s32 remove_status;
} S_006CDDB0;
extern u8 net_clan_challenge_list_callback[];
__asm__(".extern D_L39_0024D860, 16");
extern s32 medius_send_buddy_remove_us(void *, u8 *, s32);

/* Runs a blocking request with a name and arg1: sets it up, loops polling until the request
 * completes or fails, records an error code on failure, and returns 1 on success else 0. */
s32 mp_buddies_remove_us(S_006CDDB0 *buddies, s32 account_id) {
    struct MpLobbyContext *g = mp_lobby_context_us;
    s32 r;
    struct { u16 x[1]; u8 pad2[0x13]; u8 buf[0x13]; s32 a; u8 pad3[0x4]; } l;

    void *name = g->connection;
    l.x[0] = mp_buddy_message_id_us[0];
    mp_strcpy_us(l.buf, name);
    l.a = account_id;
    g->pending = buddies->remove_pending = 1;
    g->started_at = divide_u64_us(timer_ticks_us(), 0x24000);
    net_set_request_status_us(medius_send_buddy_remove_us(&l, net_clan_challenge_list_callback, 0));
    r = 1;
    while (buddies->remove_pending != 0) {
        if (net_get_request_status_us() != 0 || mp_network_state_us->error != 0) {
            g->error = 0x13;
            if (g->first_error == 0) {
                g->first_error = 0x13;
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
    buddies->remove_pending = 0;
    if (r != 0) {
        if (buddies->remove_status == -0x3DD) {
            r = 0;
        } else if (buddies->remove_status == -0x3DC) {
            g->error = 0x13;
            if (g->first_error == 0) {
                g->first_error = 0x13;
            }
        }
    }
    return r;
}
/* localdecomp:end func_L39_006CB628 */
