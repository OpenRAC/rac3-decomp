#include "common.h"
#include "structs/mp_net_ladder.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 net_upload_career_stats(u8 *, s32);
/* --- end of declarations from other files --- */

extern LadderStatsSession mp_network_state;

typedef struct {
    u16 messageId;
    u8 pad02[0x18 - 2];
    s32 account;
    LadderStats stats;
} LadderRequest;

extern u16 net_stats_message_id[];
extern void net_stats_reply(void *, void *);
extern s32 medius_send_ladder_stats_write(u8 *, void (*)(void *, void *), void *);
extern void net_set_request_status(s32);
extern s32 net_get_request_status(void);
extern long timer_ticks(void);
extern long func_00130760(long, long);
extern void net_begin_wait(void);
extern void mp_net_pump(void);

/* localdecomp:start net_write_ladder_stats */
/* net_write_ladder_stats: Submit 100 ladder values in stats for account. Pump the lobby for up to
 * five seconds. Return 1 for a successful reply or 0 on failure or timeout. */
s32 net_write_ladder_stats(s32 account, LadderStats *stats)
{
    LadderRequest request;
    s32 startTime;
    s32 success;

    request.messageId = net_stats_message_id[0];
    request.account = account;
    request.stats = *stats;
    mp_network_state.pending = 1;
    /* Convert the hardware tick count to milliseconds for the timeout. */
    startTime = (s32)func_00130760(timer_ticks(), 0x24000);
    net_set_request_status(medius_send_ladder_stats_write((u8 *)&request, net_stats_reply, 0));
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
/* localdecomp:end net_write_ladder_stats */

extern LadderStatsSession mp_network_state;

/* localdecomp:start net_stats_reply */
/* net_stats_reply: Complete the pending ladder write and save the status from response. context
 * is unused. */
void net_stats_reply(void *response, void *context)
{
    StatsResponse *reply = response;

    mp_network_state.pending = 0;
    mp_network_state.status = reply->status;
}
/* localdecomp:end net_stats_reply */

typedef union {
    u32 word[2];
    u8 byte[8];
} StatsBuffer;

typedef struct {
    u8 bytes[0x34];
} CareerStats;

typedef struct {
    u16 messageId;
    u8 pad02[0x15 - 2];
    char key[17];
    CareerStats stats;
    u8 tail[0x100 - sizeof(CareerStats)];
} CareerRequest;

typedef struct {
    u8 pad0[0x20];
    char key[17];
    u8 pad31[0x628 - 0x31];
    u8 pending;
    u8 pad629[3];
    s32 status;
} CareerSession;

extern CareerSession mp_network_state_00196700;
extern u8 career_first_stat_slot;
extern u8 career_second_stat_slot;
extern u8 career_flag_slot;
extern u8 career_stat_storage;
extern u32 mp_frame_number;
extern u16 net_stats_message_id[];
extern void *func_0011D534(void *, s32, s32);
extern char *func_001206F4(char *, const char *);
extern s32 medius_send_career_stats_upload(u8 *, void (*)(void *, void *), void *);
extern void net_career_reply(void *, void *);
extern void net_set_request_status(s32);
extern s32 net_get_request_status(void);
extern long timer_ticks(void);
extern long func_00130760(long, long);
extern void net_begin_wait(void);
extern void mp_net_pump(void);

/* readFlag: Use scratch to gather the eight bytes for slot in steps of three. Return the saved
 * flag or 0 for an empty slot. */
static __inline__ u8 readFlag(u8 *slot, StatsBuffer *scratch)
{
    u8 *slotAddress = slot;
    u32 combined;
    u32 highHalf;
    s32 start;
    s32 offset;
    s32 step;
    u8 *cursor;

    if (!*slot) {
        return 0;
    }
    start = ((u32)slotAddress - *slotAddress) & 7;
    offset = *slotAddress + 1;
    cursor = scratch->byte;
    for (step = 0; step < 24; step += 3) {
        s32 byteOffset = ((start + step) & 7) * 4;

        *cursor++ = (&career_stat_storage)[offset + byteOffset];
    }
    scratch->word[0] ^= (u32)slotAddress;
    combined = scratch->word[1] ^ scratch->word[0];
    highHalf = combined >> 16;
    scratch->word[1] = highHalf / (((combined ^ highHalf) << 16) + 1);
    return scratch->byte[4];
}

/* readStat: Use scratch to gather the eight bytes for slot in steps of five. Return the saved
 * statistic or 0 for an empty slot. */
static __inline__ u32 readStat(u8 *slot, StatsBuffer *scratch)
{
    u8 *slotAddress = slot;
    u32 combined;
    u32 highHalf;
    s32 start;
    s32 offset;
    s32 step;
    u8 *cursor;

    if (!*slot) {
        return 0;
    }
    start = ((u32)slotAddress - *slotAddress) & 7;
    offset = *slotAddress + 1;
    cursor = scratch->byte;
    for (step = 0; step < 40; step += 5) {
        s32 byteOffset = ((start + step) & 7) * 4;

        *cursor++ = (&career_stat_storage)[offset + byteOffset];
    }
    scratch->word[0] ^= (u32)slotAddress;
    combined = scratch->word[1] ^ scratch->word[0];
    highHalf = combined >> 16;
    scratch->word[1] = ~(highHalf | (combined ^ highHalf));
    return scratch->word[1];
}

/* writeFlag: Store value in slot using scratch. Assign a new index on first use or exchange the
 * old one with the spare index. */
static __inline__ void writeFlag(u8 *slot, StatsBuffer *scratch, u8 value)
{
    u8 *slotAddress = slot;
    u32 key;
    u32 raw;
    s32 start;
    s32 offset;
    s32 step;
    u8 *cursor;

    if (*slot == 0) {
        *slot = career_stat_storage = career_stat_storage + 1;
    } else {
        s32 oldIndex = *slot;
        *slot = (&career_stat_storage)[1];
        (&career_stat_storage)[1] = oldIndex;
    }
    key = ((u32 *)&career_stat_storage)[((u32)slot * mp_frame_number) % 8];
    start = ((u32)slotAddress - *slotAddress) & 7;
    scratch->byte[4] = value;
    raw = scratch->word[1];
    scratch->word[0] = (u32)slotAddress ^ key;
    scratch->word[1] = ((raw & 0xFFFF) | (raw << 16)) ^ key;
    offset = *slotAddress + 1;
    cursor = scratch->byte;
    for (step = 0; step < 24; step += 3) {
        s32 byteOffset = ((start + step) & 7) * 4;

        (&career_stat_storage)[offset + byteOffset] = *cursor++;
    }
}

/* localdecomp:start net_upload_career_stats */
/* net_upload_career_stats: Update the check fields in stats and submit the career record. With
 * wait set, pump for up to five seconds and return whether the reply succeeded. Otherwise return
 * 1 immediately. */
s32 net_upload_career_stats(u8 *stats, s32 wait)
{
    CareerRequest request;
    StatsBuffer scratch;
    u8 *cursor;
    s32 bitIndex;
    s32 crc;
    u32 polynomial = 0xF12477CD;
    s32 startTime;
    s32 success;
    u32 flag;

    flag = readFlag(&career_flag_slot, &scratch);
    writeFlag(&career_flag_slot, &scratch, flag);
    func_0011D534(&request, 0, sizeof(request));
    request.messageId = net_stats_message_id[0];
    func_001206F4(request.key, mp_network_state_00196700.key);
    mp_network_state_00196700.pending = 1;

    crc = -1;
    polynomial = ~polynomial << 4;
    /* Only the first 40 bytes contribute to the check value. */
    for (cursor = stats; cursor < stats + 0x28; cursor++) {
        crc ^= *cursor;
        for (bitIndex = 7; bitIndex >= 0; bitIndex--) {
            if (crc & 1) {
                crc = (crc >> 1) ^ polynomial;
            } else {
                crc >>= 1;
            }
        }
    }
    crc ^= 0x1725DFAD;
    *(u32 *)(stats + 0x28) = readStat(&career_first_stat_slot, &scratch) ^ (crc & 0xFFFF);
    *(u32 *)(stats + 0x2C) = readStat(&career_second_stat_slot, &scratch) ^ ((crc >> 16) & 0xFFFF);
    {
        u8 invertedFlag = !readFlag(&career_flag_slot, &scratch);
        stats[0x30] = crc ^ invertedFlag;
    }
    /* The 52-byte record includes the updated fields. */
    request.stats = *(CareerStats *)stats;

    startTime = (s32)func_00130760(timer_ticks(), 0x24000);
    net_set_request_status(medius_send_career_stats_upload((u8 *)&request, net_career_reply, 0));
    if (wait) {
        net_begin_wait();
        success = 1;
        while (mp_network_state_00196700.pending) {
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
        mp_network_state_00196700.pending = 0;
        if (success && mp_network_state_00196700.status) {
            success = 0;
        }
        return success;
    }
    return 1;
}
/* localdecomp:end net_upload_career_stats */

typedef struct {
    u8 pad0[0x628];
    u8 pending;
    u8 pad629[3];
    s32 status;
} LadderReadSession;

extern LadderReadSession mp_network_state_00196CF0;

/* localdecomp:start net_career_reply */
/* net_career_reply: Clear the pending career upload and store the server status from response.
 * context is unused. */
void net_career_reply(void *response, void *context)
{
    StatsResponse *reply = response;

    mp_network_state_00196CF0.pending = 0;
    mp_network_state_00196CF0.status = reply->status;
}
/* localdecomp:end net_career_reply */

typedef struct {
    u8 pad0[0x614];
    u8 pending;
    u8 pad615[3];
    LadderStats *destination;
    s32 status;
} LadderSession;

typedef struct {
    u8 pad0[0x18];
    s32 status;
    s32 replyMetadata;
    LadderStats stats;
} LadderReply;

extern LadderSession mp_network_state_00196D08;

typedef struct {
    u16 messageId;
    u8 pad02[0x18 - 2];
    s32 account;
    s32 type;
} LadderReadRequest;

extern u16 net_stats_message_id[];
extern void net_ladder_reply(void *, void *);
extern s32 medius_send_ladder_stats_read(u8 *, void (*)(void *, void *), void *);
extern void net_set_request_status(s32);
extern s32 net_get_request_status(void);
extern long timer_ticks(void);
extern long func_00130760(long, long);
extern void net_begin_wait(void);
extern void mp_net_pump(void);

/* localdecomp:start net_read_ladder_stats */
/* net_read_ladder_stats: Request ladder type for account and save destination for the reply
 * handler. Return 1 on success or 0 on failure or a five-second timeout. */
s32 net_read_ladder_stats(s32 account, s32 type, LadderStats *destination)
{
    LadderReadRequest request;
    s32 startTime;
    s32 success;

    request.messageId = net_stats_message_id[0];
    request.account = account;
    request.type = type;
    mp_network_state_00196D08.pending = 1;
    success = 1;
    startTime = (s32)func_00130760(timer_ticks(), 0x24000);
    mp_network_state_00196D08.destination = destination;
    net_set_request_status(medius_send_ladder_stats_read((u8 *)&request, net_ladder_reply, 0));
    net_begin_wait();
    while (mp_network_state_00196D08.pending) {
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
    mp_network_state_00196D08.pending = 0;
    if (success && mp_network_state_00196D08.status) {
        success = 0;
    }
    return success;
}
/* localdecomp:end net_read_ladder_stats */
