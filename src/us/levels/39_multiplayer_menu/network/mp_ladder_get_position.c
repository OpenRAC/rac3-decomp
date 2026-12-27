#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_network.h"

extern void *mp_lobby_context_us;
extern u8 mp_network_state_us[];
s32 timer_ticks_us(void);
long divide_u64_us(s32, long);
void net_set_request_status_us(s32);
s32 net_get_request_status_us(void);
void mp_net_pump_us(void);
s32 net_request_check_timeout_us(u8 *);
s32 timer_ticks_us(void);
long divide_u64_us(s32, long);
void net_set_request_status_us(s32);
s32 net_get_request_status_us(void);
void mp_net_pump_us(void);
s32 net_request_check_timeout_us(u8 *);
s32 timer_ticks_us(void);
long divide_u64_us(s32, long);
s32 timer_ticks_us(void);
long divide_u64_us(s32, long);
void net_set_request_status_us(s32);
s32 net_get_request_status_us(void);
s32 timer_ticks_us(void);
long divide_u64_us(s32, long);
s32 timer_ticks_us(void);
long divide_u64_us(s32, long);
void net_set_request_status_us(s32);
s32 net_get_request_status_us(void);
s32 timer_ticks_us(void);
long divide_u64_us(s32, long);
void net_set_request_status_us(s32);
s32 net_get_request_status_us(void);
void mp_net_pump_us(void);
s32 net_request_check_timeout_us(u8 *);
s32 timer_ticks_us(void);
long divide_u64_us(s32, long);
void net_set_request_status_us(s32);
s32 net_get_request_status_us(void);
void mp_net_pump_us(void);
s32 net_request_check_timeout_us(u8 *);
s32 timer_ticks_us(void);
long divide_u64_us(s32, long);

/* localdecomp:start func_L39_006D4568 */
typedef struct {
    u16 unk_00;
    u8 pad2[0x18 - 2];
    s32 account_id;
    s32 stat_id;
    s32 unk_20;
    u8 pad24[0x30 - 0x24];
} GetPositionRequest;
typedef struct {
    u8 pad0[1];
    u8 pending;
    u8 pad2[6];
    s32 started_at;
    u8 padC[4];
    s32 error;
    s32 first_error;
    u8 pad18[4];
    u8 pumping;
} GetPositionLobby;
typedef struct {
    u8 pad0[0x14];
    u8 position_pending;
    u8 pad15[0x38 - 0x15];
    u8 position[0x18];
    s32 status;
} GetPositionState;
__asm__(".extern D_L39_0024D860, 16");
extern u16 D_L39_00249EE8_006D4568[];
extern u8 net_forward_ladder_position_callback_us[];
s32 timer_ticks_us(void);
long divide_u64_us(s32, long);
s32 medius_send_ladder_position_us(void *, void *, s32);
void net_set_request_status_us(s32);
s32 net_get_request_status_us(void);
void mp_net_pump_us(void);
s32 net_request_check_timeout_us(u8 *);

/*
 * Starts a storage-device operation with three parameters, then loops until it finishes, setting
 * error code 0x5D on failure. Returns the result pointer, or 0 on failure.
 */
void *mp_ladder_get_position_us(GetPositionState *ladder, s32 account_id, s32 stat_id, s32 arg3) {
    GetPositionRequest loc;
    GetPositionLobby *g;
    struct MpNetworkState *p;
    s32 r;

    loc.unk_00 = D_L39_00249EE8_006D4568[0];
    loc.account_id = account_id;
    loc.stat_id = stat_id;
    loc.unk_20 = arg3;
    g = mp_lobby_context_us;
    ladder->position_pending = 1;
    g->pending = 1;
    r = 1;
    g->started_at = divide_u64_us(timer_ticks_us(), 0x24000);
    net_set_request_status_us(medius_send_ladder_position_us(&loc, net_forward_ladder_position_callback_us, 0));
    p = (struct MpNetworkState *)mp_network_state_us;
    while (ladder->position_pending != 0) {
        if (net_get_request_status_us() != 0 || p->error != 0) {
            g->error = 0x5D;
            if (g->first_error == 0) {
                g->first_error = 0x5D;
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
    ladder->position_pending = 0;
    g->pending = 0;
    if (r != 0) {
        if (ladder->status != 0) {
            r = 0;
        }
    }
    return r != 0 ? ladder->position : 0;
}
/* localdecomp:end func_L39_006D4568 */
