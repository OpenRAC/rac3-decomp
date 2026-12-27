#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/multiplayer_menu_records.h"

extern void *mp_lobby_context_us;
s32 mp_strcpy_us(void *, s32);
s32 timer_ticks_us(void);
long divide_u64_us(s32, long);
void net_set_request_status_us(s32);
s32 net_get_request_status_us();
s32 medius_get_application_id_us(void);
s32 mp_strcpy_us(void *, s32);
s32 timer_ticks_us(void);
long divide_u64_us(s32, long);
void net_set_request_status_us(s32);
s32 net_get_request_status_us();
void net_set_request_status_us(s32);
void net_set_request_status_us(s32);
s32 timer_ticks_us(void);
long divide_u64_us(s32, long);
s32 net_get_request_status_us();
s32 net_get_request_status_us();
void net_set_request_status_us(s32);
extern u16 mp_news_message_id_us[];
s32 mp_strcpy_us(void *, s32);
s32 timer_ticks_us(void);
long divide_u64_us(s32, long);
void net_set_request_status_us(s32);
s32 net_get_request_status_us();

/* localdecomp:start func_L39_006DAD00 */
typedef struct {
    /* 0x00 */ u16 unk_00;
    /* 0x02 */ u8 unk_02[0x13];
    /* 0x15 */ u8 unk_15[0x13];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ u8 unk_2C[0x4];
    /* 0x30 */ u8 unk_30[0x4];
    /* 0x34 */ u8 unk_34[0xC];
} Request;
typedef struct {
    char _p0[0x10];
    s32 error;
    s32 first_error;
    char _p18[0x50 - 0x18];
    s32 connection;
} RequestLobby;
typedef struct {
    char _p0[0x2F89];
    u8 pending;
    u8 all_news;
    char _p2F8B;
    s32 started_at;
} RequestRecord;

__asm__(".extern D_L39_0024D860, 16");
s32 timer_ticks_us(void);
long divide_u64_us(s32, long);
void net_set_request_status_us(s32);
void dme_get_time_us(void *);
s32 medius_send_all_news_us(void *, void *, s32);
s32 medius_send_news_us(void *, void *, s32);
void net_forward_news_us(void);

/* Builds and sends a network request in one of two forms by arg1, stores a time value and flags in
 * the object, and returns 0 with error code 0x53 recorded if the send reports a failure, else 1. */
s32 mp_news_request_us(struct MpNewsService *service, s32 arg1) {
    RequestRecord *a = service;
    Request loc;
    RequestLobby *g;
    s32 r;
    s32 t;

    g = mp_lobby_context_us;
    t = g->connection;
    a->pending = 1;
    a->all_news = arg1;
    r = 1;
    if (arg1 != 0) {
        loc.unk_00 = mp_news_message_id_us[0];
        mp_strcpy_us(loc.unk_15, t);
        loc.unk_28 = medius_get_application_id_us();
        a->started_at = divide_u64_us(timer_ticks_us(), 0x24000);
        dme_get_time_us(loc.unk_30);
        net_set_request_status_us(medius_send_all_news_us(&loc, net_forward_news_us, 0));
    } else {
        loc.unk_00 = mp_news_message_id_us[0];
        mp_strcpy_us(loc.unk_15, t);
        loc.unk_28 = medius_get_application_id_us();
        a->started_at = divide_u64_us(timer_ticks_us(), 0x24000);
        dme_get_time_us(loc.unk_34);
        net_set_request_status_us(medius_send_news_us(&loc, net_forward_news_us, 0));
    }
    if (net_get_request_status_us() != 0) {
        g->error = 0x53;
        if (g->first_error == 0) {
            g->first_error = 0x53;
        }
        r = 0;
    }
    return r;
}
/* localdecomp:end func_L39_006DAD00 */
