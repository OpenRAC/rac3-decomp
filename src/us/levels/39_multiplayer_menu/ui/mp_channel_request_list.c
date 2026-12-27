#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

extern long timer_ticks_us(void);
extern long divide_u64_us(long, long);
void net_set_request_status_us(void *);
s32 net_get_request_status_us(void);
void net_set_request_status_us(void *);
s32 net_get_request_status_us(void);
void net_set_request_status_us(void *);
s32 net_get_request_status_us(void);
void net_set_request_status_us(void *);
s32 net_get_request_status_us(void);
extern u16 mp_channel_message_id_us[];
s32 mp_channel_request_list_us();
extern void dme_get_time_us(void *);
extern void net_set_request_status_us(void *);
extern s32 net_get_request_status_us(void);

/* localdecomp:start func_L39_006D8470 */
typedef struct {
    u16 unk_00;
    u8 pad02[0x14];
    u16 unk_16;
    u16 unk_18;
    u8 pad1A[6];
    u8 unk_20[0x10];
} RequestListRequest;
typedef struct {
    u8 pad00[0x199];
    u8 list_pending;
    s32 list_started_at;
    u8 pad1A0[0x10];
    u16 capacity;
} RequestListState;
typedef struct {
    u8 pad00[0x10];
    s32 error;
    s32 first_error;
} RequestListLobby;

extern void *medius_send_channel_list_us(void *, void *, s32);
extern u8 mp_channel_list_reply_forwarder_us[];
extern RequestListLobby *D_001E1FD0_sda;

/* Once per object (guarded by a byte flag), builds a request record, starts it with `medius_send_channel_list_us`
 * and a timeout, and on an error sets the global error code to 0x48; returns 0 on error, else 1. */
s32 mp_channel_request_list_us(RequestListState *channels) {
    RequestListRequest loc;
    s32 ret = 1;
    RequestListLobby *d = D_001E1FD0_sda;

    if (channels->list_pending == 0) {
        loc.unk_00 = mp_channel_message_id_us[0];
        loc.unk_18 = channels->capacity;
        loc.unk_16 = 1;
        channels->list_pending = 1;
        channels->list_started_at = divide_u64_us(timer_ticks_us(), 0x24000);
        dme_get_time_us(loc.unk_20);
        net_set_request_status_us(medius_send_channel_list_us(&loc, mp_channel_list_reply_forwarder_us, 0));
        if (net_get_request_status_us() != 0) {
            d->error = 0x48;
            if (d->first_error == 0) {
                d->first_error = 0x48;
            }
            ret = 0;
        }
    }
    return ret;
}
/* localdecomp:end func_L39_006D8470 */
