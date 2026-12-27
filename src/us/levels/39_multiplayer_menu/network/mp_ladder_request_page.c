#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_006D3FC0 */
typedef struct {
    u16 unk_00;
    u8 pad02[0x16];
    s32 unk_18;
    s32 unk_1C;
    s32 unk_20;
    s32 unk_24;
} RequestPageRequest;
typedef struct {
    u8 ladder;
    u8 pad01[7];
    u8 unk_08;
    u8 pad09[3];
    s32 unk_0C;
    u8 pad10[0x4C];
    s32 stat_id;
    s32 ladder_type;
    s32 unk_64;
} S_006D3FC0;
extern u16 D_L39_00249EE8_006D3FC0[];
extern u8 mp_channel_player_list_reply_forwarder[];
extern long timer_ticks_us(void);
extern long divide_u64_us(long, long);
extern void dme_get_time_us(void *);
extern s32 medius_send_ladder_page_us(void *, u8 *, s32);
extern void net_set_request_status_us(s32);
extern s32 net_get_request_status_us(void);

/*
 * When the object is active, stores two values, builds a request block (including the object's
 * field), records the current time, and starts it with `medius_send_ladder_page_us`; returns 0 if
 * `net_get_request_status_us` then reports an error, else 1.
 */
s32 mp_ladder_request_page_us(S_006D3FC0 *p, s32 a, s32 b, s32 c) {
    s32 r = 1;
    RequestPageRequest loc;
    u8 buf[0x10];

    if (p->ladder != 0) {
        p->ladder_type = b;
        p->stat_id = a;
        loc.unk_00 = D_L39_00249EE8_006D3FC0[0];
        loc.unk_18 = a;
        loc.unk_1C = b;
        loc.unk_20 = c;
        loc.unk_24 = p->unk_64;
        p->unk_08 = 1;
        p->unk_0C = divide_u64_us(timer_ticks_us(), 0x24000);
        dme_get_time_us(buf);
        net_set_request_status_us(medius_send_ladder_page_us(&loc, mp_channel_player_list_reply_forwarder, 0));
        if (net_get_request_status_us() != 0) {
            r = 0;
        }
    }
    return r;
}
/* localdecomp:end func_L39_006D3FC0 */
