#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_network.h"

/* localdecomp:start func_L39_006D4888 */
extern long timer_ticks_us(void);
extern long divide_u64_us(long, long);
extern s32 mp_strcpy_us(void *, void *);
extern void *medius_send_city_list_us(void *, void *, s32);
extern void net_set_request_status_us(void *);
extern s32 net_get_request_status_us(void);
extern u16 D_L39_00249F40_006D4888[];
extern u8 mp_channel_list_reply_forwarder[];

typedef struct {
    u16 unk_00;
    u8 pad02[0x13];
    u8 name[0x1B];
} Request;

typedef struct {
    u8 pad0[0xC];
    s32 link_offset;
    u8 pad10[8];
    s32 free_count;
    s32 head;
} RequestPool;

typedef struct {
    s32 unk_00;
    s32 cnt;
    s32 *list;
} RequestPage;

typedef struct {
    u8 pending;
    u8 pad1[3];
    s32 started_at;
    u8 pad8[5];
    u8 available;
    u8 padE[6];
    RequestPage q;
    s32 unk_20;
} RequestCityList;


extern struct MpLobbyContext *mp_lobby_context_us;
__asm__(".extern D_L39_0024D860, 16");

static __inline__ RequestPage *GetQ_006D4888(RequestCityList *o) {
    return &o->q;
}

/* Starts a network request: builds a request from the global's name field, links each entry of the
 * object's list into a free list, sends it, and returns 1 or, on a send error, sets error 0x3A and
 * returns 0. */
s32 mp_cities_request_us(RequestCityList *a0) {
    Request loc;
    struct MpLobbyContext *d = mp_lobby_context_us;
    s32 ret;
    s32 i;

    {
        u8 *nm = (u8 *)d->connection;

        loc.unk_00 = D_L39_00249F40_006D4888[0];
        mp_strcpy_us(loc.name, nm);
    }
    a0->pending = 1;
    a0->started_at = divide_u64_us(timer_ticks_us(), 0x24000);
    a0->available = 0;
    for (i = 0; i < GetQ_006D4888(a0)->cnt; i++) {
        RequestPool *f = (RequestPool *)a0->unk_20;
        s32 e = GetQ_006D4888(a0)->list[i];

        *(s32 *)(e + f->link_offset) = f->head;
        f->head = e;
        f->free_count = f->free_count + 1;
    }
    a0->q.cnt = 0;
    ret = 1;
    net_set_request_status_us(medius_send_city_list_us(&loc, mp_channel_list_reply_forwarder, 0));
    if (net_get_request_status_us() != 0) {
        d->error = 0x3A;
        if (d->first_error == 0) {
            d->first_error = 0x3A;
        }
        ret = 0;
    }
    return ret;
}
/* localdecomp:end func_L39_006D4888 */
