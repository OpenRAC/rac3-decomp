#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_network.h"

extern struct MpLobbyContext *mp_lobby_context_us;
s32 mp_strcpy_us(void *, s32);
extern long timer_ticks_us(void);
extern long divide_u64_us(long, long);
void net_set_request_status_us(void *);
s32 net_get_request_status_us(void);
void mp_net_pump_us(void);
extern s32 net_request_check_timeout_us(void *);
s32 mp_strcpy_us(void *, s32);
void net_set_request_status_us(void *);
s32 net_get_request_status_us(void);
void mp_net_pump_us(void);
s32 mp_strcpy_us(void *, s32);
void net_set_request_status_us(void *);
s32 net_get_request_status_us(void);
void mp_net_pump_us(void);
s32 mp_strcpy_us(void *, s32);
void net_set_request_status_us(void *);
s32 net_get_request_status_us(void);
extern u16 mp_channel_message_id_us[];
extern void net_set_request_status_us(void *);
extern s32 net_get_request_status_us(void);
extern void mp_net_pump_us(void);

/* localdecomp:start func_L39_006D8BF8 */
typedef struct {
    /* 0x00 */ u16 unk_00;
    /* 0x02 */ u8 unk_02[0x13];
    /* 0x15 */ u8 unk_15[0x13];
    /* 0x28 */ s32 world_id;
    /* 0x2C */ u8 pad2C[4];
} GetInfoRequest;
typedef struct {
    u8 pad00[0xF4];
    u8 info_pending;
    u8 padF5[3];
    u8 info_reply[0x18];
    s32 info_status;
} GetInfoState;

extern s32 mp_strcpy_us(void *, s32);
extern void *medius_send_channel_info_us(void *, void *, s32);
extern u8 mp_channel_info_reply_forwarder_us[];
extern struct MpNetworkState mp_network_state_us;
extern struct MpLobbyContext *mp_lobby_context_us __attribute__((section(".data")));

/*
 * Starts an operation with a request block and waits for it in a polling loop (error code 0x4A on
 * error or timeout); returns the result pointer, or 0 when it failed or +0x110 is set.
 */
void *mp_channel_get_info_us(GetInfoState *channels, s32 world_id) {
    GetInfoRequest loc;
    struct MpLobbyContext *p = (struct MpLobbyContext *)mp_lobby_context_us;
    s32 ok;
    s32 x;
    void *r;

    x = *(s32 *)&p->connection;
    loc.unk_00 = mp_channel_message_id_us[0];
    mp_strcpy_us(loc.unk_15, x);
    loc.world_id = world_id;
    channels->info_pending = 1;
    p->pending = 1;
    ok = 1;
    p->started_at = divide_u64_us(timer_ticks_us(), 0x24000);
    net_set_request_status_us(medius_send_channel_info_us(&loc, mp_channel_info_reply_forwarder_us, 0));
    while (channels->info_pending != 0) {
        if (net_get_request_status_us() != 0 || mp_network_state_us.error != 0) {
            p->error = 0x4A;
            if (p->first_error == 0) {
                p->first_error = 0x4A;
            }
            ok = 0;
            break;
        }
        p->pumping = 1;
        mp_net_pump_us();
        p->pumping = 0;
        if (net_request_check_timeout_us(p) == 0) {
            ok = 0;
            break;
        }
    }
    p->pending = 0;
    channels->info_pending = 0;
    r = 0;
    if (ok != 0) {
        r = channels->info_status != 0 ? 0 : channels->info_reply;
    }
    return r;
}
/* localdecomp:end func_L39_006D8BF8 */
