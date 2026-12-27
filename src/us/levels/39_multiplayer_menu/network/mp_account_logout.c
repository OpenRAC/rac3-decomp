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
extern u16 mp_account_message_id_us[];
extern u8 mp_network_state_us[];

/* localdecomp:start func_L39_006CA8B0 */
typedef struct {
    u8 pad0[0x31];
    u8 logout_pending;
    u8 pad32[0xFE];
    s32 logout_status;
} LogoutState;
typedef struct {
    u16 unk_00;
    u8 pad2[0x13];
    u8 unk_15[0x1B];
} LogoutRequest;
__asm__(".extern D_L39_0024D860, 16");
extern void *mp_lobby_context_us;
extern u8 D_001977E0[];
extern long timer_ticks_us(void);
extern long divide_u64_us(long, long);
extern void *mp_strcpy_us(void *, void *);
extern s32 medius_send_logout_us(void *, u8 *, s32);
extern void net_set_request_status_us(s32);
extern s32 net_get_request_status_us(void);
extern void mp_net_pump_us(void);
extern s32 net_request_check_timeout_us(u8 *);

/* Runs a blocking loop that waits for a pending operation to finish, polling errors and calling
 * `mp_net_pump_us` each pass, then sets result and error fields in a global record and returns 1 on
 * success or 0 on failure. */
s32 mp_account_logout_us(LogoutState *a0, s32 a1) {
    s32 r;
    LogoutLobby *g;
    LogoutRequest buf;
    struct MpNetworkState *p;

    buf.unk_00 = mp_account_message_id_us[0];
    g = mp_lobby_context_us;
    mp_strcpy_us(buf.unk_15, g->connection);
    a0->logout_pending = 1;
    g->pending = 1;
    g->started_at = divide_u64_us(timer_ticks_us(), 0x24000);
    net_set_request_status_us(medius_send_logout_us(&buf, D_001977E0, 0));
    p = (struct MpNetworkState *)mp_network_state_us;
    r = 1;
    while (a0->logout_pending) {
        if (net_get_request_status_us() != 0 || p->error != 0) {
            g->error = 0xB;
            if (g->first_error == 0) {
                g->first_error = 0xB;
            }
            r = 0;
            break;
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
    a0->logout_pending = 0;
    if (r) {
        if (a0->logout_status != 0 && a1 == 0) {
            g->error = 0xB;
            if (g->first_error == 0) {
                g->first_error = 0xB;
            }
            r = 0;
        }
        if (a1) {
            net_set_request_status_us(0);
        }
        if (r) {
            g->error = 0;
            g->first_error = 0;
        }
    }
    return r;
}
/* localdecomp:end func_L39_006CA8B0 */
