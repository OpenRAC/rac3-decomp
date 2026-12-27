#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_network.h"
#include "structs/hero.h"

extern u8 mp_network_state_us[];
extern long timer_ticks_us(void);
extern long divide_u64_us(long, long);
extern s32 net_get_request_status_us(void);
long timer_ticks_us(void);
long divide_u64_us(long, long);
s32 net_get_request_status_us(void);
void mp_net_pump_us(void);
s32 net_get_request_status_us(void);
extern void mp_net_pump_us(void);
extern struct MpLobbyContext *D_001E1FD0_sda;

/* localdecomp:start func_L39_006D25C0 */
typedef struct {
    u8 pad0[3];
    u8 info_pending;
    u8 pad4[8];
    s32 info_time;
    u8 pad10[2];
    u8 players_pending;
    u8 pad13[5];
    s32 player_time;
} DrainQueriesState;

/* Waits in two loops (one per pending flag) for `net_get_request_status_us` to report done, giving up with error
 * code 0x2E on error or after 0x3A99 ticks; returns 1 only when both waits finished cleanly. */
s32 mp_game_drain_queries_us(DrainQueriesState *a0) {
    s32 r1 = 1;
    s32 r2;
    struct MpLobbyContext *g = D_001E1FD0_sda;

    if (a0->info_pending) {
        struct MpNetworkState *p = (struct MpNetworkState *)mp_network_state_us;

        do {
        if (net_get_request_status_us() != 0 || p->error != 0) {
            g->error = 0x2E;
            if (g->first_error == 0) {
                g->first_error = 0x2E;
            }
            r1 = 0;
        }
        g->pumping = 1;
        mp_net_pump_us();
        g->pumping = 0;
        if ((s32) divide_u64_us(timer_ticks_us(), 0x24000) - a0->info_time >= 0x3A99) {
            r1 = 0;
            break;
        }
        } while (a0->info_pending);
    }
    a0->info_pending = 0;
    r2 = 1;
    if (a0->players_pending) {
        struct MpNetworkState *p = (struct MpNetworkState *)mp_network_state_us;

        do {
        if (net_get_request_status_us() != 0 || p->error != 0) {
            g->error = 0x2E;
            if (g->first_error == 0) {
                g->first_error = 0x2E;
            }
            r2 = 0;
        }
        g->pumping = 1;
        mp_net_pump_us();
        g->pumping = 0;
        if ((s32) divide_u64_us(timer_ticks_us(), 0x24000) - a0->player_time >= 0x3A99) {
            r2 = 0;
            break;
        }
        } while (a0->players_pending);
    }
    a0->players_pending = 0;
    return r1 || r2;
}
/* localdecomp:end func_L39_006D25C0 */
