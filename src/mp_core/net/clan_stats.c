#include "common.h"
#include "structs/mp_net_clan_stats.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern ClanStatsSession mp_network_state;

typedef struct {
    u8 bytes[256];
} ClanStats;

typedef struct {
    u16 messageId;
    u8 pad02[0x15 - 2];
    char key[17];
    s32 clan;
    ClanStats stats;
} ClanRequest;

extern u16 net_stats_message_id[];
extern s32 medius_get_session_key(char *);
extern void net_clan_stats_reply(void *, void *);
extern s32 medius_send_clan_stats_upload(u8 *, void (*)(void *, void *), void *);
extern void net_set_request_status(s32);
extern s32 net_get_request_status(void);
extern long timer_ticks(void);
extern long func_00130760(long, long);
extern void net_begin_wait(void);
extern void mp_net_pump(void);

/* localdecomp:start net_upload_clan_stats */
/* net_upload_clan_stats: Send the session key and 256 bytes of stats for clan. Return 1 for a
 * successful reply or 0 after an error or five-second timeout. */
s32 net_upload_clan_stats(s32 clan, ClanStats *stats)
{
    ClanRequest request;
    s32 startTime;
    s32 success;

    request.messageId = net_stats_message_id[0];
    medius_get_session_key(request.key);
    request.clan = clan;
    request.stats = *stats;
    mp_network_state.pending = 1;
    startTime = (s32)func_00130760(timer_ticks(), 0x24000);
    net_set_request_status(medius_send_clan_stats_upload((u8 *)&request, net_clan_stats_reply, 0));
    net_begin_wait();
    success = 1;
    while (mp_network_state.pending) {
        if (net_get_request_status()) {
            success = 0;
            break;
        }
        mp_net_pump();
        if ((s32)func_00130760(timer_ticks(), 0x24000) - startTime > 5000) {
            success = 0;
            break;
        }
    }
    mp_network_state.pending = 0;
    if (success && mp_network_state.status) {
        success = 0;
    }
    return success;
}
/* localdecomp:end net_upload_clan_stats */

typedef struct {
    u8 pad0[0x18];
    s32 status;
} StatsResponse;

extern ClanStatsSession mp_network_state;

/* localdecomp:start net_clan_stats_reply */
/* net_clan_stats_reply: End the clan statistics wait and record the status from response. context
 * is unused. */
void net_clan_stats_reply(void *response, void *context)
{
    StatsResponse *reply = response;

    mp_network_state.pending = 0;
    mp_network_state.status = reply->status;
}
/* localdecomp:end net_clan_stats_reply */
