#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/network_types.h"
#include "structs/globals_network.h"
/* localdecomp:start func_U_L39_006D1BF8 */
typedef struct {
    u8 pad0[2];
    u8 info_valid;
    u8 pad3[0xD];
    u8 query_pending;
    u8 pad11[0x25F];
    u8 details[0x18];
    s32 status;
} S_006D4380;
extern u16 mp_game_message_id_us[];
extern u8 net_forward_ignore_add_callback[];
extern struct MpNetworkState mp_network_state_us[];
__asm__(".extern D_L39_0024D860, 16");
extern void *mp_lobby_context_us;
extern long timer_ticks_us(void);
extern long divide_u64_us(long, long);
extern void *mp_strcpy_us(void *, void *);
extern s32 medius_send_game_info_us(void *, u8 *, s32);
extern void net_set_request_status_us(s32);
extern s32 net_get_request_status_us(void);
extern void mp_net_pump_us(void);

/* Request details for the specified world and wait. Return the cached record or null on failure.
   */
u8 *mp_game_get_info_us(S_006D4380 *games, s32 world_id) {
    struct MpLobbyContext *g = mp_lobby_context_us;
    s32 r;
    struct { u16 x[1]; u8 pad2[0x13]; u8 buf[0x13]; s32 a; u8 pad3[0x4]; } l;

    games->info_valid = 0;
    l.x[0] = mp_game_message_id_us[0];
    mp_strcpy_us(l.buf, g->connection);
    l.a = world_id;
    g->pending = games->query_pending = 1;
    g->started_at = divide_u64_us(timer_ticks_us(), 0x24000);
    net_set_request_status_us(medius_send_game_info_us(&l, net_forward_ignore_add_callback, 0));
    r = 1;
    while (games->query_pending != 0) {
        if (net_get_request_status_us() != 0 || mp_network_state_us->error != 0) {
            g->error = 0x2E;
            if (g->first_error == 0) {
                g->first_error = 0x2E;
            }
            r = 0;
        }
        g->pumping = 1;
        mp_net_pump_us();
        g->pumping = 0;
        if (net_request_check_timeout_us(g) == 0) {
            r = 0;
            break;
        }
    }
    g->pending = 0;
    games->query_pending = 0;
    if (r != 0) {
        s32 e = games->status;
        s32 c;

        if (e == -0x3DF || e == -0x3D1) {
            c = 0x35;
            goto set;
        }
        if (e != 0) {
            c = 0x2E;
        set:
            g->error = c;
            if (g->first_error == 0) {
                g->first_error = c;
            }
            r = 0;
        }
    }
    return r ? games->details : 0;
}
/* localdecomp:end func_U_L39_006D1BF8 */
