#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/gameplay_types.h"
#include "structs/globals_network.h"

s32 timer_ticks_us(void);
long divide_u64_us(s32, long);
void net_set_request_status_us(s32);
s32 net_get_request_status_us();
void mp_net_pump_us(void);
s32 net_request_check_timeout_us(u8 *);
extern struct MpNetworkState mp_network_state_us[];
void net_set_request_status_us(s32);
extern void *mp_lobby_context_us;

/* localdecomp:start func_L39_006DA258 */
typedef struct {
    u8 b[0x40];
} ConnectServerBlock;
typedef struct {
    char _p0[0x38];
    ConnectServerBlock unk_38;
    char _p78[0xF0 - 0x78];
    s32 unk_F0;
    void *unk_F4;
    s32 unk_F8;
    s32 unk_FC;
} ConnectServerRecord;
typedef struct {
    /* 0x00 */ u8 unk_00[0x11];
    /* 0x11 */ u8 unk_11[0x83];
    /* 0x94 */ s32 port;
    /* 0x98 */ u8 use_key;
    /* 0x99 */ char _p99[0x9B - 0x99];
    /* 0x9B */ u8 connecting;
    /* 0x9C */ char _p9C[0x9D - 0x9C];
    /* 0x9D */ u8 connected;
} ConnectServerRecord24;
void medius_init_connect_config_us(void *, s32, void *, s32, s32);
void func_00183C2C(void *);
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
__asm__(".extern D_L39_0024D860, 16");

/* Runs a network request retry loop (up to four tries): builds the request, sends it and waits
 * until a done flag clears, recording error code 0x4E on abort or failure; returns 1 on success,
 * else 0. */
s32 mp_session_connect_server_us(ConnectServerRecord24 *arg0) {
    ConnectServerRecord loc;
    ConnectServerBlock tmp;
    s32 res;
    SetFilterState *g;
    s32 r;
    s32 i;

    g = mp_lobby_context_us;
    medius_init_connect_config_us(&loc, 0, arg0->unk_11, arg0->port, 1);
    loc.unk_F0 = 0xFF;
    loc.unk_F4 = mp_session_connected_us;
    loc.unk_F8 = 0;
    loc.unk_FC = 0;
    if (arg0->use_key != 0) {
        func_00183C2C(&tmp);
    } else {
        mp_memset_us(&tmp, 0, 0x40);
    }
    loc.unk_38 = tmp;
    r = 1;
    i = 1;
    while (arg0->connected == 0 && r != 0) {
        g->pumping = 1;
        mp_net_pump_us();
        g->pumping = 0;
        arg0->connecting = 1;
        net_set_request_status_us(medius_connect_us(&loc, &res, 0));
        g->pending = 1;
        g->started_at = divide_u64_us(timer_ticks_us(), 0x24000);
        while (arg0->connecting != 0) {
            if (net_get_request_status_us() != 0 || mp_network_state_us->error != 0) {
                g->error = 0x4E;
                if (g->first_error == 0) {
                    g->first_error = 0x4E;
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
        arg0->connecting = 0;
        if (i++ >= 4) {
            break;
        }
    }
    if (r != 0) {
        if (arg0->connected == 0) {
            g->error = 0x4E;
            if (g->first_error == 0) {
                g->first_error = 0x4E;
            }
            r = 0;
        } else {
            g->error = 0;
            g->first_error = 0;
            r = 1;
            func_L39_006D6328(g);
        }
    }
    return r;
}
/* localdecomp:end func_L39_006DA258 */
