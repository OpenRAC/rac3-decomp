#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/gameplay_types.h"
#include "structs/globals_network.h"

s32 mp_strcpy_us(void *, s32);
s32 timer_ticks_us(void);
long divide_u64_us(s32, long);
void net_set_request_status_us(s32);
s32 net_get_request_status_us();
void mp_net_pump_us(void);
s32 net_request_check_timeout_us(u8 *);
extern u8 mp_network_state_us[];
void net_set_request_status_us(s32);
extern void *mp_lobby_context_us;
void mp_memset_us(void *, s32, s32);
s32 medius_connect_us(void *, void *, s32);
void net_set_request_status_us(s32);
s32 timer_ticks_us(void);
long divide_u64_us(s32, long);
s32 net_get_request_status_us();
void mp_net_pump_us(void);
s32 net_request_check_timeout_us(u8 *);
void func_L39_006D6328(void *);
void mp_session_connected_us(s32 arg0);

/* localdecomp:start func_L39_006DA500 */
typedef struct {
    ConnectWorldBlock data;
    char _p9C[0xF0 - 0x9C];
    s32 unk_F0;
    void (*unk_F4)(s32);
    void (*unk_F8)(void);
    void (*unk_FC)(void);
} ConnectWorldOptions;
typedef struct {
    char _p0[0x14];
    s32 unk_14;
    char _p18[0x20 - 0x18];
} ConnectWorldRecord;
typedef struct {
    char _p0[0x9B];
    u8 connecting;
    char _p9C[0x9D - 0x9C];
    u8 connected;
} ConnectWorldRecord31;
__asm__(".extern D_L39_0024D860, 16");
void mp_memset_us(void *, s32, s32);
s32 medius_connect_us(void *, void *, s32);
s32 medius_send_presence_update_us(void *);
void func_L39_006D6328(void *);
void mp_session_connected_us(s32);
void mp_session_callback_1(void);
void mp_session_callback_2(void);

/* Runs a blocking request loop: clears a 0x100-byte local block, copies arg1 into it, installs
 * three callbacks, and retries while arg0->f9D is 0; probably network code. */
s32 mp_session_connect_world_us(ConnectWorldRecord31 *connection, ConnectWorldBlock *connect_info) {
    SetFilterState *g = mp_lobby_context_us;
    ConnectWorldOptions loc;
    char locA[0x10];
    ConnectWorldRecord locB;
    struct MpNetworkState *p;
    s32 r;
    s32 tries;

    g->pumping = 1;
    mp_net_pump_us();
    g->pumping = 0;
    mp_memset_us(&loc, 0, 0x100);
    loc.data = *connect_info;
    loc.unk_F0 = 0xFF;
    loc.unk_F4 = mp_session_connected_us;
    loc.unk_F8 = mp_session_callback_1;
    loc.unk_FC = mp_session_callback_2;
    r = 1;
    tries = 1;
    while (connection->connected == 0) {
        connection->connecting = 1;
        p = (struct MpNetworkState *)mp_network_state_us;
        g->pending = 1;
        g->started_at = divide_u64_us(timer_ticks_us(), 0x24000);
        net_set_request_status_us(medius_connect_us(&loc, locA, 0));
        while (connection->connecting != 0) {
            if (net_get_request_status_us() != 0 || p->error != 0) {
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
        connection->connecting = 0;
        if (tries++ >= 4) {
            break;
        }
    }
    if (r != 0) {
        if (connection->connected == 0) {
            g->error = 0x4F;
            if (g->first_error == 0) {
                g->first_error = 0x4F;
            }
            r = 0;
        } else {
            g->error = 0;
            g->first_error = 0;
            func_L39_006D6328(g);
        }
        if (r != 0) {
            mp_strcpy_us(&locB, (s32)connection);
            locB.unk_14 = 1;
            net_set_request_status_us(medius_send_presence_update_us(&locB));
            if (net_get_request_status_us() != 0) {
                g->error = 4;
                if (g->first_error == 0) {
                    g->first_error = 4;
                }
                r = 0;
            }
        }
    }
    return r;
}
/* localdecomp:end func_L39_006DA500 */
