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

/* localdecomp:start func_L39_006CFD78 */
typedef struct {
    u8 pad0[0x4D4];
    u8 unk_4D4;
    u8 pad1[3];
    s32 unk_4D8;
    u8 unk_4DC;
    u8 pad2[7];
    u8 unk_4E4;
    u8 pad3[3];
    s32 unk_4E8;
    s32 f4EC_unused;
    s32 unk_4F0;
} RequestChallengesState;
typedef struct {
    u16 unk_00;
    u8 pad02[0x13];
    u8 name[0x10];
    s32 unk_28;
    s32 unk_2C;
    s32 unk_30;
    s32 unk_34;
    s32 challenge_filter;
} RequestChallengesRequest46;
extern void *medius_send_clan_challenge_list_us(void *, void *, s32);
extern u8 net_clan_challenge_list_callback_us[];
__asm__(".extern D_L39_0024D860, 16");

/* Starts a blocking request for the record at arg0 with arg1 and arg2, fills a request block from
 * it and polls until it ends; returns 1 on success. */
s32 mp_clan_request_challenges_us(RequestChallengesState *clan, s32 challenge_filter, s32 status_filter) {
    s32 r = 1;
    RequestChallengesRequest46 loc;
    u8 buf[0x10];
    s32 x;

    if (clan->unk_4DC != 0) {
        x = mp_lobby_context_us->connection;
        clan->unk_4D8 = status_filter;
        clan->unk_4D4 = challenge_filter;
        loc.unk_00 = mp_clan_message_id_us[0];
        mp_strcpy_us((u8 *)&loc + 0x15, (void *)x);
        loc.unk_28 = *(s32 *)clan;
        loc.unk_30 = clan->unk_4F0;
        loc.unk_34 = clan->unk_4D8;
        clan->unk_4E4 = 1;
        loc.unk_2C = 1;
        loc.challenge_filter = challenge_filter;
        clan->unk_4E8 = divide_u64_us(timer_ticks_us(), 0x24000);
        dme_get_time_us(buf);
        net_set_request_status_us((s32)medius_send_clan_challenge_list_us(&loc, net_clan_challenge_list_callback_us, 0));
        if (net_get_request_status_us() != 0) {
            r = 0;
        }
    }
    return r;
}
/* localdecomp:end func_L39_006CFD78 */
