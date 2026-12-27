#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

extern long timer_ticks_us(void);
extern long divide_u64_us(long, long);
extern void net_set_request_status_us(s32);
extern s32 net_get_request_status_us(void);
long timer_ticks_us(void);
long divide_u64_us(long, long);
void net_set_request_status_us(s32);
s32 net_get_request_status_us(void);
extern u16 mp_clan_message_id_us[];
void dme_get_time_us(void *);
void net_set_request_status_us(s32);
s32 net_get_request_status_us(void);
extern void dme_get_time_us(void *);

/* localdecomp:start func_L39_006CF8A8 */
typedef struct {
    u16 unk_00;
    u8 pad02[0x16];
    s32 unk_18;
    s32 unk_1C;
    s32 unk_20;
    s32 unk_24;
} RequestRanksRequest;
typedef struct {
    u8 pad0[0x494];
    s32 stat_id;
    s32 ladder_type;
    u8 ladder_active;
    u8 pad49D[7];
    u8 ladder_pending;
    u8 pad4A5[3];
    s32 ladder_started_at;
    u8 pad4AC[4];
    s32 ladder_capacity;
} RequestRanksState;
extern u8 net_clan_ladder_callback_us[];
extern s32 medius_send_clan_ladder_us(void *, u8 *, s32);

/*
 * Starts a network request with the three arguments when the object's byte is set: stores a and b,
 * builds a request record, starts it and returns 0 if the start check `net_get_request_status_us`
 * reports an error, else 1.
 */
s32 mp_clan_request_ranks_us(RequestRanksState *p, s32 a, s32 b, s32 c) {
    s32 r = 1;
    RequestRanksRequest loc;
    u8 buf[0x10];

    if (p->ladder_active != 0) {
        p->ladder_type = b;
        p->stat_id = a;
        loc.unk_00 = mp_clan_message_id_us[0];
        loc.unk_18 = a;
        loc.unk_1C = b;
        loc.unk_20 = c;
        loc.unk_24 = p->ladder_capacity;
        p->ladder_pending = 1;
        p->ladder_started_at = divide_u64_us(timer_ticks_us(), 0x24000);
        dme_get_time_us(buf);
        net_set_request_status_us(medius_send_clan_ladder_us(&loc, net_clan_ladder_callback_us, 0));
        if (net_get_request_status_us() != 0) {
            r = 0;
        }
    }
    return r;
}
/* localdecomp:end func_L39_006CF8A8 */
