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
void net_set_request_status_us(s32);
s32 timer_ticks_us(void);
long divide_u64_us(s32, long);
s32 net_get_request_status_us();
void mp_net_pump_us(void);
s32 net_request_check_timeout_us(u8 *);
s32 net_get_request_status_us();
void net_set_request_status_us(s32);
extern u16 mp_news_message_id_us[];
s32 mp_strcpy_us(void *, s32);
s32 timer_ticks_us(void);
long divide_u64_us(s32, long);
void net_set_request_status_us(s32);
s32 net_get_request_status_us();
void mp_net_pump_us(void);
s32 net_request_check_timeout_us(u8 *);
s32 mp_strcpy_us(void *, s32);
s32 timer_ticks_us(void);
long divide_u64_us(s32, long);
void net_set_request_status_us(s32);
s32 net_get_request_status_us();
void mp_net_pump_us(void);
s32 net_request_check_timeout_us(u8 *);

/* localdecomp:start func_L39_006DB820 */
typedef struct {
    /* 0x00 */ u16 unk_00;
    /* 0x02 */ u8 unk_02[0x13];
    /* 0x15 */ u8 unk_15[0x13];
    /* 0x28 */ s32 world_id;
    /* 0x2C */ s32 unk_2C;
} WorldSecurityRequest;
typedef struct {
    char _p0[0x2F5C];
    u8 security_pending;
    char _p2F5D[0x2F60 - 0x2F5D];
    u8 reply[0x18];
    s32 status;
} WorldSecurityState;

__asm__(".extern D_L39_0024D860, 16");
s32 mp_strcpy_us(void *, s32);
s32 timer_ticks_us(void);
long divide_u64_us(s32, long);
s32 medius_send_world_security_us(void *, void *, s32);
void net_set_request_status_us(s32);
s32 net_get_request_status_us();
void mp_net_pump_us(void);
void net_forward_world_security_us(void);
s32 net_request_check_timeout_us(u8 *);

/* Starts an asynchronous file operation with the file name, arg1 and arg2 and waits for it,
 * recording error code 0x59 in the global state on failure. Returns a success flag (1 or 0). */
void *mp_news_world_security_us(WorldSecurityState *news, s32 arg1, s32 world_id) {
    WorldSecurityRequest loc;
    LoginLobby *g;
    struct MpNetworkState *p;
    s32 r;
    s32 x;

    g = mp_lobby_context_us;
    x = g->connection;
    loc.unk_00 = mp_news_message_id_us[0];
    mp_strcpy_us(loc.unk_15, x);
    loc.world_id = world_id;
    loc.unk_2C = arg1;
    news->security_pending = 1;
    g->pending = 1;
    r = 1;
    g->started_at = divide_u64_us(timer_ticks_us(), 0x24000);
    net_set_request_status_us(medius_send_world_security_us(&loc, net_forward_world_security_us, 0));
    p = (struct MpNetworkState *)mp_network_state_us;
    while (news->security_pending != 0) {
        if (net_get_request_status_us() != 0 || p->error != 0) {
            g->error = 0x59;
            if (g->first_error == 0) {
                g->first_error = 0x59;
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
    news->security_pending = 0;
    if (r != 0) {
        if (news->status != 0) {
            g->error = 0x59;
            if (g->first_error == 0) {
                g->first_error = 0x59;
            }
            r = 0;
        }
    }
    return r != 0 ? news->reply : 0;
}
/* localdecomp:end func_L39_006DB820 */
