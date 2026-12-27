#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_network.h"

extern struct MpLobbyContext *mp_lobby_context_us;
extern long timer_ticks_us(void);
extern long divide_u64_us(long, long);
void net_set_request_status_us(void *);
s32 net_get_request_status_us(void);
void mp_net_pump_us(void);
extern s32 net_request_check_timeout_us(void *);
void net_set_request_status_us(void *);
s32 net_get_request_status_us(void);
void mp_net_pump_us(void);
void net_set_request_status_us(void *);
s32 net_get_request_status_us(void);
void mp_net_pump_us(void);
void net_set_request_status_us(void *);
s32 net_get_request_status_us(void);
extern u16 mp_channel_message_id_us[];
extern void net_set_request_status_us(void *);
extern s32 net_get_request_status_us(void);

/* localdecomp:start func_L39_006D8A78 */
typedef struct {
    u16 unk_00;
    u8 pad02[0x16];
    u32 unk_18;
    u32 unk_1C;
    u32 unk_20;
    u32 unk_24;
    s32 unk_28;
    s32 unk_2C;
} ClearFilterRequest;
typedef struct {
    u8 pad00[0xEC];
    u8 clear_pending;
    u8 padED[3];
    s32 clear_status;
} ClearFilterState;
typedef struct {
    u8 pad[0x2DC];
    s32 unk_2DC;
} ClearFilterNetwork;

extern void *medius_send_channel_filter_us(void *, void *, s32);
extern void mp_net_pump_us(void);
extern u8 mp_channel_clear_filter_reply_forwarder_us[];
extern ClearFilterNetwork D_001A5E50_006D8A78;
extern struct MpLobbyContext *mp_lobby_context_us __attribute__((section(".data")));

/* Starts an asynchronous request with an all-ones location record and waits for it in a loop,
 * recording error code 0x47 in the global state on failure or non-zero result. Returns 1 on
 * success, else 0. */
s32 mp_channel_clear_filter_us(ClearFilterState *o) {
    ClearFilterRequest loc;
    struct MpLobbyContext *p = (struct MpLobbyContext *)mp_lobby_context_us;
    s32 ok;

    loc.unk_00 = mp_channel_message_id_us[0];
    loc.unk_18 = 0xFFFFFFFF;
    loc.unk_1C = 0xFFFFFFFF;
    loc.unk_20 = 0xFFFFFFFF;
    loc.unk_24 = 0xFFFFFFFF;
    loc.unk_28 = 0;
    loc.unk_2C = 0x20;
    o->clear_pending = 1;
    p->pending = 1;
    p->started_at = divide_u64_us(timer_ticks_us(), 0x24000);
    net_set_request_status_us(medius_send_channel_filter_us(&loc, mp_channel_clear_filter_reply_forwarder_us, 0));
    ok = 1;
    while (o->clear_pending != 0) {
        if (net_get_request_status_us() != 0 || D_001A5E50_006D8A78.unk_2DC != 0) {
            p->error = 0x47;
            if (p->first_error == 0) {
                p->first_error = 0x47;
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
    o->clear_pending = 0;
    if (ok != 0 && o->clear_status != 0) {
        p->error = 0x47;
        if (p->first_error == 0) {
            p->first_error = 0x47;
        }
        ok = 0;
    }
    return ok;
}
/* localdecomp:end func_L39_006D8A78 */
