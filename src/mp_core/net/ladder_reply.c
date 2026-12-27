#include "common.h"
#include "structs/globals_network.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void net_ladder_reply(void *, void *);
/* --- end of declarations from other files --- */

typedef struct {
    s32 values[100];
} LadderStats;


typedef struct {
    u8 pad0[0x18];
    s32 status;
    s32 replyMetadata;
    LadderStats stats;
} LadderReply;

extern struct MpNetworkState mp_network_state;

/* localdecomp:start net_ladder_reply */
/*
 * Complete the read by copying all 100 values from response to the saved destination and recording
 * the reply status. context is unused.
 */
void net_ladder_reply(void *response, void *context)
{
    LadderReply *reply = response;

    mp_network_state.unk_614 = 0;
    *(LadderStats *)mp_network_state.destination = reply->stats;
    mp_network_state.unk_61C = reply->status;
}
/* localdecomp:end net_ladder_reply */
