#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_network.h"

extern struct MpLobbyContext *mp_lobby_context_us;
extern long timer_ticks_us(void);
extern long divide_u64_us(long, long);
extern void net_set_request_status_us(s32);
extern s32 net_get_request_status_us(void);
void *mp_strcpy_us(void *, void *);
long timer_ticks_us(void);
long divide_u64_us(long, long);
void net_set_request_status_us(s32);
s32 net_get_request_status_us(void);
extern u16 mp_clan_message_id_us[];
extern void *mp_strcpy_us(void *, void *);
void dme_get_time_us(void *);
void net_set_request_status_us(s32);
s32 net_get_request_status_us(void);
extern void dme_get_time_us(void *);

/* localdecomp:start func_L39_006D0268 */
typedef struct RequestHistoryState {
    s32 unk_00;
    u8 pad4[0x510];
    u8 unk_514;
    u8 unk_515;
    u8 pad516[6];
    u8 unk_51C;
    u8 pad51D[3];
    s32 unk_520;
    u8 pad524[4];
    s32 unk_528;
} RequestHistoryState;
extern u8 net_clan_challenge_history_callback_us[];
__asm__(".extern D_L39_0024D860, 16");
extern s32 medius_send_clan_challenge_history_us(void *, u8 *, s32);

/* If the object's flag byte is set, stores arg1, fills a request record (name, ids, a value from
 * `divide_u64_us`) and starts it with `medius_send_clan_challenge_history_us`; returns 0 if `net_get_request_status_us` reports an error,
 * else 1. */
s32 mp_clan_request_history_us(RequestHistoryState *clan, s32 history_filter) {
    s32 r = 1;
    struct { u16 x[1]; u8 pad2[0x13]; u8 buf[0x13]; s32 a; s32 b; s32 c; s32 d; u8 pad3[8]; u8 e[0x10]; } l;

    if (clan->unk_515 != 0) {
        void *name = mp_lobby_context_us->connection;
        clan->unk_514 = history_filter;
        l.x[0] = mp_clan_message_id_us[0];
        mp_strcpy_us(l.buf, name);
        clan->unk_51C = 1;
        l.a = clan->unk_00;
        l.b = clan->unk_514;
        l.c = 1;
        l.d = clan->unk_528;
        clan->unk_520 = divide_u64_us(timer_ticks_us(), 0x24000);
        dme_get_time_us(l.e);
        net_set_request_status_us(medius_send_clan_challenge_history_us(&l, net_clan_challenge_history_callback_us, 0));
        if (net_get_request_status_us() != 0) {
            r = 0;
        }
    }
    return r;
}
/* localdecomp:end func_L39_006D0268 */
