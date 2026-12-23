#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

typedef struct BuddyListFetch {
    u8 f0;
    u8 pad1[7];
    u8 f8;
    u8 pad9[3];
    s32 fC;
} BuddyListFetch;

/* declared by functions of L39_006CCE90.c, which this file was cut from */
extern void *mp_lobby_context;
extern u8 mp_network_state[];
extern long timer_ticks(void);
extern long func_00130760(long, long);
extern void net_set_request_status(s32);
extern s32 net_get_request_status(void);
void mp_strncpy(s32, s32, s32);
void *mp_strcpy(void *, void *);
long timer_ticks(void);
long func_00130760(long, long);
void net_set_request_status(s32);
s32 net_get_request_status(void);
void mp_net_pump(void);
s32 net_request_check_timeout(u8 *);
void mp_clan_set_opponent(void *, s32, s32);
extern u16 mp_clan_message_id[];
extern void *mp_strcpy(void *, void *);

/* localdecomp:start func_L39_006D08E8 */
typedef struct RequestMembersRequest {
    u16 messageId;
    u8 pad2[0x16];
    s32 clanId;
    s32 first;
    s32 limit;
    u8 pad24[0xC];
    u8 timestamp[16];
} RequestMembersRequest;
extern u16 mp_clan_message_id[];
extern u8 net_clan_member_list_callback[];
void dme_get_time(void *);
s32 medius_send_clan_member_list(void *, void *, s32);
void net_set_request_status(s32);
s32 net_get_request_status(void);

/* mp_clan_request_members: (clan) Request the current clan's membership when enabled. Return 0
 * for a send failure, 1 otherwise. */
s32 mp_clan_request_members(u8 *clan) {
    RequestMembersRequest request;
    s32 result = 1;

    if (clan[0x3B4] != 0) {
        request.messageId = mp_clan_message_id[0];
        request.clanId = *(s32 *)clan;
        clan[0x3BC] = 1;
        request.first = 0;
        request.limit = 0;
        *(s32 *)(clan + 0x3C0) = (s32) func_00130760(timer_ticks(), 0x24000);
        dme_get_time(request.timestamp);
        net_set_request_status(medius_send_clan_member_list(&request, net_clan_member_list_callback, 0));
        if (net_get_request_status() != 0) {
            result = 0;
        }
    }
    return result;
}
/* localdecomp:end func_L39_006D08E8 */

/* localdecomp:start func_L39_006D0990 */
/* log: adapted from the matched twin `mp_clan_receive_history` (same file), offsets for this one. */
__asm__(".extern D_L39_0024D760, 16");
typedef s32 (*Cmp_006D0990)(void *, void *);
typedef struct ReceiveMemberPage {
    Cmp_006D0990 compare;
    s32 count;
    void **entries;
} ReceiveMemberPage;
typedef struct ReceiveMemberPool {
    u8 pad0[0xC];
    s32 linkOffset;
    u8 pad10[8];
    s32 freeCount;
    u8 *head;
} ReceiveMemberPool;
typedef struct ReceiveMemberState {
    u8 pad0[0x3B4];
    u8 membersActive;
    u8 pad3B5[3];
    s32 membersCurrent;
    u8 membersPending;
    u8 pad3BD[3];
    s32 membersStartedAt;
    s32 membersRevision;
    s32 membersCapacity;
    ReceiveMemberPage membersPages[2];
    ReceiveMemberPool *membersPool;
} ReceiveMemberState;
typedef struct ReceiveMemberBlock {
    u8 bytes[0x1D8];
} __attribute__((packed)) ReceiveMemberBlock;
typedef struct ReceiveMemberRecord {
    ReceiveMemberBlock header;
    s32 payload;
} ReceiveMemberRecord;
typedef struct ReceiveMemberReply {
    u8 pad0[0x18];
    s32 status;
    u8 pad1C[0x1D8 - 0x1C];
    u8 endOfList;
} ReceiveMemberReply;
extern void mp_memset(void *, s32, s32);

/* mp_clan_receive_member: (reply) Collect member records in the inactive page and publish it at
 * the end of the list. Return old entries to the pool. */
void mp_clan_receive_member(ReceiveMemberReply *reply) {
    u8 *lobby = mp_lobby_context;
    ReceiveMemberState *lists = *(ReceiveMemberState **)(lobby + 0x38);
    ReceiveMemberPage *incoming;
    ReceiveMemberPage *previous;
    s32 pageIndex;
    s32 one;
    s32 zero;

    if (!lists->membersActive) {
        return;
    }
    if (lobby[0x1D] != 0) {
        return;
    }
    one = 1;
    zero = 0;
    pageIndex = lists->membersCurrent == 0 ? one : zero;
    incoming = &lists->membersPages[pageIndex];
    if (reply->status == 0) {
        if (incoming->count < lists->membersCapacity) {
            ReceiveMemberPool *pool = lists->membersPool;
            u8 *previous = pool->head;
            u8 *entry;
            if (previous != 0) {
                pool->head = *(u8 **)(previous + pool->linkOffset);
                pool->freeCount--;
            }
            entry = previous;
            if (entry != 0) {
                s32 i;
                *(ReceiveMemberRecord *)entry = *(ReceiveMemberRecord *)reply;
                i = incoming->count++;
                incoming->entries[i] = entry;
                if (incoming->compare != 0) {
                    s32 parent = i / 2;
                    while (i > 0 && (u8)incoming->compare(incoming->entries[parent], incoming->entries[i])) {
                        void *swap = incoming->entries[parent];
                        incoming->entries[parent] = incoming->entries[i];
                        incoming->entries[i] = swap;
                        i = parent;
                    }
                }
            }
        }
    } else if (reply->status != 1) {
        if (reply->endOfList != 0) {
            mp_memset(reply, 0, 0x1DC);
            reply->endOfList = 1;
        } else {
            mp_memset(reply, 0, 0x1DC);
        }
    } else {
        reply->endOfList = 1;
    }
    if (reply->endOfList == 0) {
        return;
    }
    if (incoming->compare != 0 && incoming->count >= 2) {
        s32 k;
        for (k = incoming->count - 1; k > 0; k--) {
            void *swap = incoming->entries[k];
            incoming->entries[k] = incoming->entries[0];
            incoming->entries[0] = swap;
            if (incoming->compare != 0) {
                s32 position = k;
                void *value = incoming->entries[k];
                s32 child = position * 2 + 1;
                if (child < 0) {
                    do {
                        s32 right = child + 1;
                        if (right < 0) {
                            if ((u8)incoming->compare(incoming->entries[child], incoming->entries[right])) {
                                child = right;
                            }
                            if (incoming->compare(value, incoming->entries[child]) == 0) {
                                break;
                            }
                            incoming->entries[position] = incoming->entries[child];
                            position = child;
                            child = position * 2 + 1;
                        }
                    } while (child < 0);
                }
                incoming->entries[position] = value;
            }
        }
    }
    previous = 0;
    if (lists->membersActive && lists->membersCurrent >= 0) {
        previous = &lists->membersPages[lists->membersCurrent];
    }
    if (previous != 0) {
        s32 i;
        for (i = 0; i < previous->count; i++) {
            ReceiveMemberPool *pool = lists->membersPool;
            u8 *entry = previous->entries[i];
            *(u8 **)(entry + pool->linkOffset) = pool->head;
            pool->head = entry;
            pool->freeCount++;
        }
        previous->count = 0;
    }
    lists->membersCurrent = pageIndex;
    lists->membersRevision = lists->membersStartedAt;
    lists->membersPending = 0;
}
/* localdecomp:end func_L39_006D0990 */

/* localdecomp:start func_L39_006D0DD0 */
typedef struct {
    u16 messageId;
    u8 pad2[0x13];
    u8 sessionKey[0x13];
    s32 first;
    s32 limit;
} RequestMessagesRequest;
typedef struct {
    u16 messageId;
    u8 pad2[0x13];
    u8 sessionKey[0x13];
    s32 clanId;
    s32 first;
    s32 limit;
} RequestMessagesRequest10;
typedef struct {
    s32 clanId;
    u8 pad4[0x30];
    u8 isLeader;
    u8 pad35[0x3B7];
    u8 messagesActive;
    u8 pad3ED[7];
    u8 messagesPending;
    u8 pad3F5[3];
    s32 messagesStartedAt;
    u8 pad3FC[4];
    s32 messagesCapacity;
} RequestMessagesState;
__asm__(".extern D_L39_0024D760, 16");
extern u16 mp_clan_message_id[];
extern u8 net_clan_all_messages_callback[];
extern u8 net_clan_message_list_callback[];
extern s32 medius_send_clan_all_messages(void *, u8 *, s32);
extern s32 medius_send_clan_message_list(void *, u8 *, s32);

/* mp_clan_request_messages: (clan) Request all messages for a leader or this clan's messages
 * for a member. Return 0 on dispatch failure, otherwise 1. */
s32 mp_clan_request_messages(u8 *clan) {
    RequestMessagesState *state = (RequestMessagesState *)clan;
    s32 result = 1;
    RequestMessagesRequest allRequest;
    RequestMessagesRequest10 clanRequest;
    u8 scratch[0x10];

    if (state->messagesActive != 0) {
        void *sessionKey = *(void **)((u8 *)mp_lobby_context + 0x50);
        state->messagesPending = 1;
        ((s32 (*)(void *))dme_get_time)(scratch);
        if (state->isLeader != 0) {
            allRequest.messageId = mp_clan_message_id[0];
            mp_strcpy(allRequest.sessionKey, sessionKey);
            allRequest.first = 1;
            allRequest.limit = state->messagesCapacity;
            state->messagesStartedAt = (s32) func_00130760(timer_ticks(), 0x24000);
            net_set_request_status(medius_send_clan_all_messages(&allRequest, net_clan_all_messages_callback, 0));
            if (net_get_request_status() != 0) {
                result = 0;
            }
        } else {
            clanRequest.messageId = mp_clan_message_id[0];
            mp_strcpy(clanRequest.sessionKey, sessionKey);
            clanRequest.first = 1;
            clanRequest.clanId = state->clanId;
            clanRequest.limit = state->messagesCapacity;
            state->messagesStartedAt = (s32) func_00130760(timer_ticks(), 0x24000);
            net_set_request_status(medius_send_clan_message_list(&clanRequest, net_clan_message_list_callback, 0));
            if (net_get_request_status() != 0) {
                result = 0;
            }
        }
    }
    return result;
}
/* localdecomp:end func_L39_006D0DD0 */

/* localdecomp:start func_L39_006D0F08 */
/* operator new (size, place): declared under g++'s own name for it, so gcc 2.95 knows the result aliases nothing */
extern void *__nw(s32, void *) __asm__("func_L01_00521C90");
__asm__(".extern D_L39_0024D760, 16");
typedef s32 (*Cmp_006D0F08)(void *, void *);
typedef struct ReceiveLeaderMessagePage {
    Cmp_006D0F08 compare;
    s32 count;
    void **entries;
} ReceiveLeaderMessagePage;
typedef struct ReceiveLeaderMessagePool {
    u8 pad0[0xC];
    s32 linkOffset;
    u8 pad10[8];
    s32 freeCount;
    u8 *head;
} ReceiveLeaderMessagePool;
typedef struct ReceiveLeaderMessageState {
    u8 pad0[0x3EC];
    u8 messagesActive;
    u8 pad3ED[3];
    s32 messagesCurrent;
    u8 messagesPending;
    u8 pad3F5[3];
    s32 messagesStartedAt;
    s32 messagesRevision;
    s32 messagesCapacity;
    ReceiveLeaderMessagePage messagesPages[1];
    u8 pad410[0x41C - 0x410];
    ReceiveLeaderMessagePool *messagesPool;
} ReceiveLeaderMessageState;
typedef struct ReceiveLeaderMessageReply {
    u8 pad0[0x18];
    s32 status;
    s32 messageId;
    u8 text[0xC8];
    s32 metadata;
    u8 endOfList;
} ReceiveLeaderMessageReply;
typedef struct ReceiveLeaderMessageRequest {
    u8 pad0[0xC8];
    u8 editable;
    u8 padC9[3];
    s32 messageId;
    s32 metadata;
} ReceiveLeaderMessageRequest;
extern void text_from_utf8_n(s32, s32, s32);
extern void mp_memset(void *, s32, s32);

/* mp_clan_receive_leader_message: (reply) Decode a message and retain its management fields for
 * the leader. Publish the completed page on the last reply. */
void mp_clan_receive_leader_message(ReceiveLeaderMessageReply *reply) {
    u8 *lobby = mp_lobby_context;
    ReceiveLeaderMessageState *lists = *(ReceiveLeaderMessageState **)(lobby + 0x38);
    ReceiveLeaderMessagePage *incoming;
    ReceiveLeaderMessagePage *previous;
    s32 pageIndex;
    s32 one;
    s32 zero;

    if (!lists->messagesActive) {
        return;
    }
    if (lobby[0x1D] != 0) {
        return;
    }
    one = 1;
    zero = 0;
    pageIndex = lists->messagesCurrent == 0 ? one : zero;
    incoming = &lists->messagesPages[pageIndex];
    if (reply->status == 0) {
        if (incoming->count < lists->messagesCapacity) {
            ReceiveLeaderMessagePool *pool = lists->messagesPool;
            u8 *previous = pool->head;
            u8 *entry;
            if (previous != 0) {
                pool->head = *(u8 **)(previous + pool->linkOffset);
                pool->freeCount--;
            }
            entry = previous;
            if (entry != 0) {
                ReceiveLeaderMessageRequest *message = __nw(0xD4, entry);
                s32 i;
                message->editable = 1;
                text_from_utf8_n((s32)message, (s32)reply->text, 0xC8);
                { s32 messageId = reply->messageId; s32 metadata = reply->metadata; message->messageId = messageId; message->metadata = metadata; }
                i = incoming->count++;
                incoming->entries[i] = message;
                if (incoming->compare != 0) {
                    s32 parent = i / 2;
                    while (i > 0 && (u8)incoming->compare(incoming->entries[parent], incoming->entries[i])) {
                        void *swap = incoming->entries[parent];
                        incoming->entries[parent] = incoming->entries[i];
                        incoming->entries[i] = swap;
                        i = parent;
                    }
                }
            }
        }
    } else if (reply->status == -0x3DE) {
        u8 *errors = lobby;
        *(s32 *)(errors + 0x10) = 0x23;
        if (*(s32 *)(errors + 0x14) == 0) {
            *(s32 *)(errors + 0x14) = 0x23;
        }
    } else if (reply->status != 1) {
        if (reply->endOfList != 0) {
            mp_memset(reply, 0, 0xF0);
            reply->endOfList = 1;
        } else {
            mp_memset(reply, 0, 0xF0);
        }
    } else {
        reply->endOfList = 1;
    }
    if (reply->endOfList == 0) {
        return;
    }
    if (incoming->compare != 0 && incoming->count >= 2) {
        s32 k;
        for (k = incoming->count - 1; k > 0; k--) {
            void *swap = incoming->entries[k];
            incoming->entries[k] = incoming->entries[0];
            incoming->entries[0] = swap;
            if (incoming->compare != 0) {
                s32 position = k;
                void *value = incoming->entries[k];
                s32 child = position * 2 + 1;
                if (child < 0) {
                    do {
                        s32 right = child + 1;
                        if (right < 0) {
                            if ((u8)incoming->compare(incoming->entries[child], incoming->entries[right])) {
                                child = right;
                            }
                            if (incoming->compare(value, incoming->entries[child]) == 0) {
                                break;
                            }
                            incoming->entries[position] = incoming->entries[child];
                            position = child;
                            child = position * 2 + 1;
                        }
                    } while (child < 0);
                }
                incoming->entries[position] = value;
            }
        }
    }
    previous = 0;
    if (lists->messagesActive && lists->messagesCurrent >= 0) {
        previous = &lists->messagesPages[lists->messagesCurrent];
    }
    if (previous != 0) {
        s32 i;
        for (i = 0; i < previous->count; i++) {
            ReceiveLeaderMessagePool *pool = lists->messagesPool;
            u8 *entry = previous->entries[i];
            *(u8 **)(entry + pool->linkOffset) = pool->head;
            pool->head = entry;
            pool->freeCount++;
        }
        previous->count = 0;
    }
    lists->messagesCurrent = pageIndex;
    lists->messagesRevision = lists->messagesStartedAt;
    lists->messagesPending = 0;
}
/* localdecomp:end func_L39_006D0F08 */

/* localdecomp:start func_L39_006D12C8 */
__asm__(".extern D_L39_0024D760, 16");
typedef s32 (*Cmp_006D12C8)(void *, void *);
typedef struct ReceiveMessagePage {
    Cmp_006D12C8 compare;
    s32 count;
    void **entries;
} ReceiveMessagePage;
typedef struct ReceiveMessagePool {
    u8 pad0[0xC];
    s32 linkOffset;
    u8 pad10[8];
    s32 freeCount;
    u8 *head;
} ReceiveMessagePool;
typedef struct ReceiveMessageState {
    u8 pad0[0x3EC];
    u8 messagesActive;
    u8 pad3ED[3];
    s32 messagesCurrent;
    u8 messagesPending;
    u8 pad3F5[3];
    s32 messagesStartedAt;
    s32 messagesRevision;
    s32 messagesCapacity;
    ReceiveMessagePage messagesPages[1];
    u8 pad410[0x41C - 0x410];
    ReceiveMessagePool *messagesPool;
} ReceiveMessageState;
typedef struct ReceiveMessageReply {
    u8 pad0[0x18];
    s32 status;
    s32 messageId;
    u8 text[0xC8];
    u8 endOfList;
} ReceiveMessageReply;
typedef struct ReceiveMessageRecord {
    u8 pad0[0xC8];
    u8 editable;
} ReceiveMessageRecord;

/* mp_clan_receive_message: (reply) Decode a member's message without edit controls and swap
 * list pages after the final reply. */
void mp_clan_receive_message(ReceiveMessageReply *reply) {
    u8 *lobby = mp_lobby_context;
    ReceiveMessageState *lists = *(ReceiveMessageState **)(lobby + 0x38);
    ReceiveMessagePage *incoming;
    ReceiveMessagePage *previous;
    s32 pageIndex;
    s32 one;
    s32 zero;

    if (!lists->messagesActive) {
        return;
    }
    if (lobby[0x1D] != 0) {
        return;
    }
    one = 1;
    zero = 0;
    pageIndex = lists->messagesCurrent == 0 ? one : zero;
    incoming = &lists->messagesPages[pageIndex];
    if (reply->status == 0) {
        if (incoming->count < lists->messagesCapacity) {
            ReceiveMessagePool *pool = lists->messagesPool;
            u8 *previous = pool->head;
            u8 *entry;
            if (previous != 0) {
                pool->head = *(u8 **)(previous + pool->linkOffset);
                pool->freeCount--;
            }
            entry = previous;
            if (entry != 0) {
                ReceiveMessageRecord *message = __nw(0xD4, entry);
                s32 i;
                message->editable = 0;
                text_from_utf8_n((s32)message, (s32)reply->text, 0xC8);
                i = incoming->count++;
                incoming->entries[i] = message;
                if (incoming->compare != 0) {
                    s32 parent = i / 2;
                    while (i > 0 && (u8)incoming->compare(incoming->entries[parent], incoming->entries[i])) {
                        void *swap = incoming->entries[parent];
                        incoming->entries[parent] = incoming->entries[i];
                        incoming->entries[i] = swap;
                        i = parent;
                    }
                }
            }
        }
    } else if (reply->status != 1) {
        if (reply->endOfList != 0) {
            mp_memset(reply, 0, 0xEC);
            reply->endOfList = 1;
        } else {
            mp_memset(reply, 0, 0xEC);
        }
    } else {
        reply->endOfList = 1;
    }
    if (reply->endOfList == 0) {
        return;
    }
    if (incoming->compare != 0 && incoming->count >= 2) {
        s32 k;
        for (k = incoming->count - 1; k > 0; k--) {
            void *swap = incoming->entries[k];
            incoming->entries[k] = incoming->entries[0];
            incoming->entries[0] = swap;
            if (incoming->compare != 0) {
                s32 position = k;
                void *value = incoming->entries[k];
                s32 child = position * 2 + 1;
                if (child < 0) {
                    do {
                        s32 right = child + 1;
                        if (right < 0) {
                            if ((u8)incoming->compare(incoming->entries[child], incoming->entries[right])) {
                                child = right;
                            }
                            if (incoming->compare(value, incoming->entries[child]) == 0) {
                                break;
                            }
                            incoming->entries[position] = incoming->entries[child];
                            position = child;
                            child = position * 2 + 1;
                        }
                    } while (child < 0);
                }
                incoming->entries[position] = value;
            }
        }
    }
    previous = 0;
    if (lists->messagesActive && lists->messagesCurrent >= 0) {
        previous = &lists->messagesPages[lists->messagesCurrent];
    }
    if (previous != 0) {
        s32 i;
        for (i = 0; i < previous->count; i++) {
            ReceiveMessagePool *pool = lists->messagesPool;
            u8 *entry = previous->entries[i];
            *(u8 **)(entry + pool->linkOffset) = pool->head;
            pool->head = entry;
            pool->freeCount++;
        }
        previous->count = 0;
    }
    lists->messagesCurrent = pageIndex;
    lists->messagesRevision = lists->messagesStartedAt;
    lists->messagesPending = 0;
}
/* localdecomp:end func_L39_006D12C8 */

/* localdecomp:start func_L39_006D1658 */
__asm__(".extern D_L39_0024D760, 16");
typedef struct {
    u16 messageId;
    u8 pad2[0x13];
    u8 sessionKey[0x13];
    s32 first;
    s32 limit;
    u8 timestamp[0x10];
} RequestSentInvitesRequest;
typedef struct {
    u8 pad0[0x424];
    u8 sentActive;
    u8 pad425[7];
    u8 sentPending;
    u8 pad42D[3];
    s32 sentStartedAt;
    u8 pad434[4];
    s32 sentCapacity;
} RequestSentInvitesState;
extern u16 mp_clan_message_id[];
extern u8 net_clan_invitations_sent_callback[];
extern void *mp_strcpy(void *, void *);
extern void dme_get_time(void *);
extern s32 medius_send_clan_invitations_sent(void *, u8 *, s32);

/* mp_clan_request_sent_invites: (clan) Request outstanding invitations from the first page up
 * to capacity. Return 0 on send failure, otherwise 1. */
s32 mp_clan_request_sent_invites(u8 *clan) {
    RequestSentInvitesState *state = (RequestSentInvitesState *)clan;
    s32 result = 1;
    RequestSentInvitesRequest request;

    if (state->sentActive != 0) {
        void *sessionKey = *(void **)((u8 *)mp_lobby_context + 0x50);
        request.messageId = mp_clan_message_id[0];
        mp_strcpy(request.sessionKey, sessionKey);
        state->sentPending = 1;
        request.first = 1;
        request.limit = state->sentCapacity;
        state->sentStartedAt = (s32) func_00130760(timer_ticks(), 0x24000);
        dme_get_time(request.timestamp);
        net_set_request_status(medius_send_clan_invitations_sent(&request, net_clan_invitations_sent_callback, 0));
        if (net_get_request_status() != 0) {
            result = 0;
        }
    }
    return result;
}
/* localdecomp:end func_L39_006D1658 */

/* localdecomp:start func_L39_006D1710 */
typedef struct ReceiveSentInviteReply {
    s32 pad0[6];
    s32 status;
    u8 pad1C[0x110 - 0x1C];
    u8 endOfList;
    u8 pad111[3];
} ReceiveSentInviteReply;

typedef s32 (*Cmp_006D1710)(ReceiveSentInviteReply *, ReceiveSentInviteReply *);

typedef struct ReceiveSentInvitePage {
    Cmp_006D1710 compare;
    s32 count;
    ReceiveSentInviteReply **entries;
} ReceiveSentInvitePage;

typedef struct ReceiveSentInvitePool {
    u8 pad0[0xC];
    s32 linkOffset;
    u8 pad10[8];
    s32 freeCount;
    u8 *head;
} ReceiveSentInvitePool;

typedef struct ReceiveSentInviteState {
    u8 pad0[0x424];
    u8 sentActive;
    u8 pad1[3];
    s32 sentCurrent;
    u8 sentPending;
    u8 pad9[3];
    s32 sentStartedAt;
    s32 sentRevision;
    s32 sentCapacity;
    ReceiveSentInvitePage sentPages[2];
    ReceiveSentInvitePool *sentPool;
} ReceiveSentInviteState;

typedef struct ReceiveSentInviteLobby {
    u8 pad0[0x1D];
    u8 ignoreReplies;
    u8 pad1E[0x1A];
    ReceiveSentInviteState *clans;
} ReceiveSentInviteLobby;

__asm__(".extern D_L39_0024D760, 16");
extern void *mp_lobby_context;
void mp_memset(void *, s32, s32);

/* mp_clan_receive_sent_invite: (reply) Append an outgoing invite to the spare page. At end of
 * list release the old entries and publish the new revision. */
void mp_clan_receive_sent_invite(ReceiveSentInviteReply *reply) {
    ReceiveSentInviteLobby *lobby = (ReceiveSentInviteLobby *)mp_lobby_context;
    ReceiveSentInviteState *lists = lobby->clans;
    ReceiveSentInvitePage *incoming;
    ReceiveSentInvitePage *previous;
    ReceiveSentInvitePool *pool;
    ReceiveSentInviteReply *node;
    ReceiveSentInviteReply *freeEntry;
    ReceiveSentInvitePool *oldPool;
    ReceiveSentInviteReply *oldEntry;
    ReceiveSentInviteReply *value;
    ReceiveSentInviteReply *swap;
    s32 pageIndex;
    s32 i;
    s32 k;
    s32 j;
    s32 child;

    if (lists->sentActive == 0 || lobby->ignoreReplies != 0) {
        return;
    }
    if (lists->sentCurrent == 0) {
        pageIndex = 1;
    } else {
        pageIndex = 0;
    }
    incoming = &lists->sentPages[pageIndex];
    if (reply->status == 0) {
        if (incoming->count < lists->sentCapacity) {
            pool = lists->sentPool;
            freeEntry = (ReceiveSentInviteReply *)pool->head;
            if (freeEntry != 0) {
                pool->head = *(u8 **)((u8 *)freeEntry + pool->linkOffset);
                pool->freeCount--;
            }
            node = freeEntry;
            if (node != 0) {
                *node = *reply;
                j = incoming->count++;
                incoming->entries[j] = node;
                if (incoming->compare != 0) {
                    i = j / 2;
                    while (j > 0 && (u8)incoming->compare(incoming->entries[i], incoming->entries[j])) {
                        swap = incoming->entries[i];
                        incoming->entries[i] = incoming->entries[j];
                        incoming->entries[j] = swap;
                        j = i;
                    }
                }
            }
        }
    } else if (reply->status != 1) {
        if (reply->endOfList != 0) {
            mp_memset(reply, 0, 0x114);
            reply->endOfList = 1;
        } else {
            mp_memset(reply, 0, 0x114);
        }
    } else {
        reply->endOfList = 1;
    }
    if (reply->endOfList == 0) {
        return;
    }
    if (incoming->compare != 0 && incoming->count >= 2) {
        for (k = incoming->count - 1; k > 0; k--) {
            swap = incoming->entries[k];
            incoming->entries[k] = incoming->entries[0];
            incoming->entries[0] = swap;
            if (incoming->compare != 0) {
                i = k;
                value = incoming->entries[i];
                child = i * 2 + 1;
                while (child < 0) {
                    s32 right = child + 1;
                    if (right < 0) {
                        if ((u8)incoming->compare(incoming->entries[child], incoming->entries[right])) {
                            child = right;
                        }
                        if (incoming->compare(value, incoming->entries[child])) {
                            incoming->entries[i] = incoming->entries[child];
                            i = child;
                            child = i * 2 + 1;
                        } else {
                            break;
                        }
                    }
                }
                incoming->entries[i] = value;
            }
        }
    }
    previous = 0;
    if (lists->sentActive != 0 && lists->sentCurrent >= 0) {
        previous = &lists->sentPages[lists->sentCurrent];
    }
    if (previous != 0) {
        for (k = 0; k < previous->count; k++) {
            oldPool = lists->sentPool;
            oldEntry = previous->entries[k];
            *(u8 **)((u8 *)oldEntry + oldPool->linkOffset) = oldPool->head;
            oldPool->head = (u8 *)oldEntry;
            oldPool->freeCount++;
        }
        previous->count = 0;
    }
    lists->sentCurrent = pageIndex;
    lists->sentRevision = lists->sentStartedAt;
    lists->sentPending = 0;
}
/* localdecomp:end func_L39_006D1710 */

/* localdecomp:start func_L39_006D1B40 */
__asm__(".extern D_L39_0024D760, 16");
typedef struct {
    u16 messageId;
    u8 pad2[0x13];
    u8 sessionKey[0x13];
    s32 first;
    s32 limit;
    u8 timestamp[0x10];
} RequestInvitationsRequest;
typedef struct {
    u8 pad0[0x45C];
    u8 invitesActive;
    u8 pad45D[7];
    u8 invitesPending;
    u8 pad465[3];
    s32 invitesStartedAt;
    u8 pad46C[4];
    s32 invitesCapacity;
} RequestInvitationsState;
extern u16 mp_clan_message_id[];
extern u8 net_clan_invitation_list_callback[];
extern void *mp_strcpy(void *, void *);
extern void dme_get_time(void *);
extern s32 medius_send_clan_invitation_list(void *, u8 *, s32);

/* mp_clan_request_invitations: (clan) Request invitations addressed to the current player.
 * Return 0 on send failure, otherwise 1. */
s32 mp_clan_request_invitations(u8 *clan) {
    RequestInvitationsState *state = (RequestInvitationsState *)clan;
    s32 result = 1;
    RequestInvitationsRequest request;

    if (state->invitesActive != 0) {
        void *sessionKey = *(void **)((u8 *)mp_lobby_context + 0x50);
        request.messageId = mp_clan_message_id[0];
        mp_strcpy(request.sessionKey, sessionKey);
        state->invitesPending = 1;
        request.first = 1;
        request.limit = state->invitesCapacity;
        state->invitesStartedAt = (s32) func_00130760(timer_ticks(), 0x24000);
        dme_get_time(request.timestamp);
        net_set_request_status(medius_send_clan_invitation_list(&request, net_clan_invitation_list_callback, 0));
        if (net_get_request_status() != 0) {
            result = 0;
        }
    }
    return result;
}
/* localdecomp:end func_L39_006D1B40 */

/* localdecomp:start func_L39_006D1BF8 */
__asm__(".extern D_L39_0024D760, 16");
typedef s32 (*Cmp_006D1BF8)(void *, void *);
typedef struct ReceiveInvitationPage {
    Cmp_006D1BF8 compare;
    s32 count;
    void **entries;
} ReceiveInvitationPage;
typedef struct ReceiveInvitationPool {
    u8 pad0[0xC];
    s32 linkOffset;
    u8 pad10[8];
    s32 freeCount;
    u8 *head;
} ReceiveInvitationPool;
typedef struct ReceiveInvitationState {
    u8 pad0[0x45C];
    u8 invitesActive;
    u8 pad45D[3];
    s32 invitesCurrent;
    u8 invitesPending;
    u8 pad465[3];
    s32 invitesStartedAt;
    s32 invitesRevision;
    s32 invitesCapacity;
    ReceiveInvitationPage invitesPages[2];
    ReceiveInvitationPool *invitesPool;
} ReceiveInvitationState;
typedef struct ReceiveInvitationBlock {
    u8 bytes[0x118];
} __attribute__((packed)) ReceiveInvitationBlock;
typedef struct ReceiveInvitationReply {
    u8 pad0[0x18];
    s32 status;
    u8 pad1C[0x114 - 0x1C];
    u8 endOfList;
} ReceiveInvitationReply;
extern void mp_memset(void *, s32, s32);

/* mp_clan_receive_invitation: (reply) Buffer an incoming invitation and swap pages on the final
 * response so the picker sees a complete list. */
void mp_clan_receive_invitation(ReceiveInvitationReply *reply) {
    u8 *lobby = mp_lobby_context;
    ReceiveInvitationState *lists = *(ReceiveInvitationState **)(lobby + 0x38);
    ReceiveInvitationPage *incoming;
    ReceiveInvitationPage *previous;
    s32 pageIndex;
    s32 one;
    s32 zero;

    if (!lists->invitesActive) {
        return;
    }
    if (lobby[0x1D] != 0) {
        return;
    }
    one = 1;
    zero = 0;
    pageIndex = lists->invitesCurrent == 0 ? one : zero;
    incoming = &lists->invitesPages[pageIndex];
    if (reply->status == 0) {
        if (incoming->count < lists->invitesCapacity) {
            ReceiveInvitationPool *pool = lists->invitesPool;
            u8 *previous = pool->head;
            u8 *entry;
            if (previous != 0) {
                pool->head = *(u8 **)(previous + pool->linkOffset);
                pool->freeCount--;
            }
            entry = previous;
            if (entry != 0) {
                s32 i;
                *(ReceiveInvitationBlock *)entry = *(ReceiveInvitationBlock *)reply;
                i = incoming->count++;
                incoming->entries[i] = entry;
                if (incoming->compare != 0) {
                    s32 parent = i / 2;
                    while (i > 0 && (u8)incoming->compare(incoming->entries[parent], incoming->entries[i])) {
                        void *swap = incoming->entries[parent];
                        incoming->entries[parent] = incoming->entries[i];
                        incoming->entries[i] = swap;
                        i = parent;
                    }
                }
            }
        }
    } else if (reply->status != 1) {
        if (reply->endOfList != 0) {
            mp_memset(reply, 0, 0x118);
            reply->endOfList = 1;
        } else {
            mp_memset(reply, 0, 0x118);
        }
    } else {
        reply->endOfList = 1;
    }
    if (reply->endOfList == 0) {
        return;
    }
    if (incoming->compare != 0 && incoming->count >= 2) {
        s32 k;
        for (k = incoming->count - 1; k > 0; k--) {
            void *swap = incoming->entries[k];
            incoming->entries[k] = incoming->entries[0];
            incoming->entries[0] = swap;
            if (incoming->compare != 0) {
                s32 position = k;
                void *value = incoming->entries[k];
                s32 child = position * 2 + 1;
                if (child < 0) {
                    do {
                        s32 right = child + 1;
                        if (right < 0) {
                            if ((u8)incoming->compare(incoming->entries[child], incoming->entries[right])) {
                                child = right;
                            }
                            if (incoming->compare(value, incoming->entries[child]) == 0) {
                                break;
                            }
                            incoming->entries[position] = incoming->entries[child];
                            position = child;
                            child = position * 2 + 1;
                        }
                    } while (child < 0);
                }
                incoming->entries[position] = value;
            }
        }
    }
    previous = 0;
    if (lists->invitesActive && lists->invitesCurrent >= 0) {
        previous = &lists->invitesPages[lists->invitesCurrent];
    }
    if (previous != 0) {
        s32 i;
        for (i = 0; i < previous->count; i++) {
            ReceiveInvitationPool *pool = lists->invitesPool;
            u8 *entry = previous->entries[i];
            *(u8 **)(entry + pool->linkOffset) = pool->head;
            pool->head = entry;
            pool->freeCount++;
        }
        previous->count = 0;
    }
    lists->invitesCurrent = pageIndex;
    lists->invitesRevision = lists->invitesStartedAt;
    lists->invitesPending = 0;
}
/* localdecomp:end func_L39_006D1BF8 */

/* localdecomp:start func_L39_006D2030 */
typedef struct {
    u16 messageId;
    u8 pad02[0x16];
    s32 statId;
    s32 ladderType;
    s32 firstRank;
    s32 limit;
} RequestRanksRequest;
typedef struct {
    u8 pad0[0x494];
    s32 statId;
    s32 ladderType;
    u8 ladderActive;
    u8 pad49D[7];
    u8 ladderPending;
    u8 pad4A5[3];
    s32 ladderStartedAt;
    u8 pad4AC[4];
    s32 ladderCapacity;
} RequestRanksState;
extern u16 mp_clan_message_id[];
extern u8 net_clan_ladder_callback[];
extern long timer_ticks(void);
extern long func_00130760(long, long);
extern void dme_get_time(void *);
extern s32 medius_send_clan_ladder(void *, u8 *, s32);
extern void net_set_request_status(s32);
extern s32 net_get_request_status(void);

/* mp_clan_request_ranks: (clan, statId, ladderType, firstRank) Request a page of clan standings
 * and retain the sort parameters for retries. Return 0 on dispatch failure, 1 otherwise. */
s32 mp_clan_request_ranks(RequestRanksState *clan, s32 statId, s32 ladderType, s32 firstRank) {
    s32 result = 1;
    RequestRanksRequest request;
    u8 scratch[0x10];

    if (clan->ladderActive != 0) {
        clan->ladderType = ladderType;
        clan->statId = statId;
        request.messageId = mp_clan_message_id[0];
        request.statId = statId;
        request.ladderType = ladderType;
        request.firstRank = firstRank;
        request.limit = clan->ladderCapacity;
        clan->ladderPending = 1;
        clan->ladderStartedAt = (s32) func_00130760(timer_ticks(), 0x24000);
        dme_get_time(scratch);
        net_set_request_status(medius_send_clan_ladder(&request, net_clan_ladder_callback, 0));
        if (net_get_request_status() != 0) {
            result = 0;
        }
    }
    return result;
}
/* localdecomp:end func_L39_006D2030 */

/* localdecomp:start func_L39_006D20E8 */
/* from `mp_clan_receive_challenge` / `mp_clan_receive_history` (same file), offsets changed. */
__asm__(".extern D_L39_0024D760, 16");
typedef struct ReceiveRankPage {
    s32 (*compare)(void *, void *);
    s32 count;
    void **entries;
} ReceiveRankPage;
typedef struct ReceiveRankPool {
    u8 pad0[0xC];
    s32 linkOffset;
    u8 pad10[8];
    s32 freeCount;
    u8 *head;
} ReceiveRankPool;
typedef struct ReceiveRankState {
    u8 pad0[0x49C];
    u8 ladderActive;
    u8 pad49D[3];
    s32 ladderCurrent;
    u8 ladderPending;
    u8 pad4A5[3];
    s32 ladderStartedAt;
    s32 ladderRevision;
    s32 ladderCapacity;
    ReceiveRankPage ladderPages[1];
    u8 pad4C0[0x4CC - 0x4C0];
    ReceiveRankPool *ladderPool;
} ReceiveRankState;
typedef struct ReceiveRankBlock {
    s32 bytes[0x12];
} ReceiveRankBlock;
typedef struct ReceiveRankEntry {
    u8 pad0[0x40];
    s32 status;
    u8 endOfList;
} ReceiveRankEntry;
extern void mp_memset(void *, s32, s32);

/* mp_clan_receive_rank: (reply) Collect clan ladder records up to capacity, then publish the
 * completed page for the stats screen. */
void mp_clan_receive_rank(ReceiveRankEntry *reply) {
    u8 *lobby = mp_lobby_context;
    ReceiveRankState *lists = *(ReceiveRankState **)(lobby + 0x38);
    ReceiveRankPage *incoming;
    ReceiveRankPage *previous;
    s32 pageIndex;
    s32 one;
    s32 zero;

    if (!lists->ladderActive) {
        return;
    }
    if (lobby[0x1D] != 0) {
        return;
    }
    one = 1;
    zero = 0;
    pageIndex = lists->ladderCurrent == 0 ? one : zero;
    incoming = &lists->ladderPages[pageIndex];
    if (reply->status == 0) {
        if (incoming->count < lists->ladderCapacity) {
            ReceiveRankPool *pool = lists->ladderPool;
            u8 *previous = pool->head;
            u8 *entry;
            if (previous != 0) {
                pool->head = *(u8 **)(previous + pool->linkOffset);
                pool->freeCount--;
            }
            entry = previous;
            if (entry != 0) {
                s32 i;
                *(ReceiveRankBlock *)entry = *(ReceiveRankBlock *)reply;
                i = incoming->count++;
                incoming->entries[i] = entry;
                if (incoming->compare != 0) {
                    s32 parent = i / 2;
                    while (i > 0 && (u8)incoming->compare(incoming->entries[parent], incoming->entries[i])) {
                        void *swap = incoming->entries[parent];
                        incoming->entries[parent] = incoming->entries[i];
                        incoming->entries[i] = swap;
                        i = parent;
                    }
                }
            }
        }
    } else if (reply->status != 1) {
        if (reply->endOfList != 0) {
            mp_memset(reply, 0, 0x48);
            reply->endOfList = 1;
        } else {
            mp_memset(reply, 0, 0x48);
        }
    } else {
        reply->endOfList = 1;
    }
    if (reply->endOfList == 0) {
        return;
    }
    if (incoming->compare != 0 && incoming->count >= 2) {
        s32 k;
        for (k = incoming->count - 1; k > 0; k--) {
            void *swap = incoming->entries[k];
            incoming->entries[k] = incoming->entries[0];
            incoming->entries[0] = swap;
            if (incoming->compare != 0) {
                s32 position = k;
                void *value = incoming->entries[k];
                s32 child = position * 2 + 1;
                if (child < 0) {
                    do {
                        s32 right = child + 1;
                        if (right < 0) {
                            if ((u8)incoming->compare(incoming->entries[child], incoming->entries[right])) {
                                child = right;
                            }
                            if (incoming->compare(value, incoming->entries[child]) == 0) {
                                break;
                            }
                            incoming->entries[position] = incoming->entries[child];
                            position = child;
                            child = position * 2 + 1;
                        }
                    } while (child < 0);
                }
                incoming->entries[position] = value;
            }
        }
    }
    previous = 0;
    if (lists->ladderActive && lists->ladderCurrent >= 0) {
        previous = &lists->ladderPages[lists->ladderCurrent];
    }
    if (previous != 0) {
        s32 i;
        for (i = 0; i < previous->count; i++) {
            ReceiveRankPool *pool = lists->ladderPool;
            u8 *entry = previous->entries[i];
            *(u8 **)(entry + pool->linkOffset) = pool->head;
            pool->head = entry;
            pool->freeCount++;
        }
        previous->count = 0;
    }
    lists->ladderCurrent = pageIndex;
    lists->ladderRevision = lists->ladderStartedAt;
    lists->ladderPending = 0;
}
/* localdecomp:end func_L39_006D20E8 */

/* localdecomp:start func_L39_006D2500 */
typedef struct {
    u8 pad0[0x4D4];
    u8 challengeFilter;
    u8 pad1[3];
    s32 challengeStatus;
    u8 challengesActive;
    u8 pad2[7];
    u8 challengesPending;
    u8 pad3[3];
    s32 challengesStartedAt;
    s32 challengesRevision;
    s32 challengesCapacity;
} RequestChallengesState;
typedef struct {
    u8 pad0[0x50];
    s32 connection;
} RequestChallengesLobby;
typedef struct {
    s32 messageId;
    u8 pad[0x24];
} RequestChallengesRequest;
typedef struct {
    u16 messageId;
    u8 pad02[0x13];
    u8 sessionKey[0x10];
    s32 clanId;
    s32 first;
    s32 limit;
    s32 status;
    s32 filter;
} RequestChallengesRequest46;
extern long timer_ticks(void);
extern long func_00130760(long, long);
extern void dme_get_time(void *);
extern void *medius_send_clan_challenge_list(void *, void *, s32);
extern s32 net_get_request_status(void);
extern u16 mp_clan_message_id[];
extern u8 net_clan_challenge_list_callback[];
__asm__(".extern D_L39_0024D760, 16");

/* mp_clan_request_challenges: (clan, filter, status) Save both search criteria for retries and
 * request this clan's challenges. Return 0 on send failure, 1 otherwise. */
s32 mp_clan_request_challenges(RequestChallengesState *clan, s32 filter, s32 status) {
    s32 result = 1;
    RequestChallengesRequest46 request;
    u8 scratch[0x10];
    s32 sessionKey;

    if (clan->challengesActive != 0) {
        sessionKey = ((RequestChallengesLobby *)mp_lobby_context)->connection;
        clan->challengeStatus = status;
        clan->challengeFilter = filter;
        request.messageId = mp_clan_message_id[0];
        mp_strcpy((u8 *)&request + 0x15, (void *)sessionKey);
        request.clanId = *(s32 *)clan;
        request.limit = clan->challengesCapacity;
        request.status = clan->challengeStatus;
        clan->challengesPending = 1;
        request.first = 1;
        request.filter = filter;
        clan->challengesStartedAt = (s32) func_00130760(timer_ticks(), 0x24000);
        dme_get_time(scratch);
        net_set_request_status((s32)medius_send_clan_challenge_list(&request, net_clan_challenge_list_callback, 0));
        if (net_get_request_status() != 0) {
            result = 0;
        }
    }
    return result;
}
/* localdecomp:end func_L39_006D2500 */

/* localdecomp:start func_L39_006D25E0 */
__asm__(".extern D_L39_0024D760, 16");
typedef struct ReceiveChallengePage {
    s32 (*compare)(void *, void *);
    s32 count;
    void **entries;
} ReceiveChallengePage;
typedef struct ReceiveChallengePool {
    u8 pad0[0xC];
    s32 linkOffset;
    u8 pad10[8];
    s32 freeCount;
    u8 *head;
} ReceiveChallengePool;
typedef struct ReceiveChallengeState {
    u8 pad0[0x4DC];
    u8 challengesActive;
    u8 pad4DD[3];
    s32 challengesCurrent;
    u8 challengesPending;
    u8 pad4E5[3];
    s32 challengesStartedAt;
    s32 challengesRevision;
    s32 challengesCapacity;
    ReceiveChallengePage challengesPages[1];
    u8 pad500[0x50C - 0x500];
    ReceiveChallengePool *challengesPool;
} ReceiveChallengeState;
typedef struct ReceiveChallengeBlock {
    s32 bytes[0x71];
} ReceiveChallengeBlock;
typedef struct ReceiveChallengeReply {
    u8 pad0[0x18];
    s32 status;
    u8 pad1C[0x1BC - 0x1C];
    u8 endOfList;
} ReceiveChallengeReply;
extern void mp_memset(void *, s32, s32);

/* mp_clan_receive_challenge: (reply) Accumulate challenges, then release the previous page and
 * clear the pending flag at end of list. */
void mp_clan_receive_challenge(ReceiveChallengeReply *reply) {
    u8 *lobby = mp_lobby_context;
    ReceiveChallengeState *lists = *(ReceiveChallengeState **)(lobby + 0x38);
    ReceiveChallengePage *incoming;
    ReceiveChallengePage *previous;
    s32 pageIndex;
    s32 one;
    s32 zero;

    if (!lists->challengesActive) {
        return;
    }
    if (lobby[0x1D] != 0) {
        return;
    }
    one = 1;
    zero = 0;
    pageIndex = lists->challengesCurrent == 0 ? one : zero;
    incoming = &lists->challengesPages[pageIndex];
    if (reply->status == 0) {
        if (incoming->count < lists->challengesCapacity) {
            ReceiveChallengePool *pool = lists->challengesPool;
            u8 *previous = pool->head;
            u8 *entry;
            if (previous != 0) {
                pool->head = *(u8 **)(previous + pool->linkOffset);
                pool->freeCount--;
            }
            entry = previous;
            if (entry != 0) {
                s32 i;
                *(ReceiveChallengeBlock *)entry = *(ReceiveChallengeBlock *)reply;
                i = incoming->count++;
                incoming->entries[i] = entry;
                if (incoming->compare != 0) {
                    s32 parent = i / 2;
                    while (i > 0 && (u8)incoming->compare(incoming->entries[parent], incoming->entries[i])) {
                        void *swap = incoming->entries[parent];
                        incoming->entries[parent] = incoming->entries[i];
                        incoming->entries[i] = swap;
                        i = parent;
                    }
                }
            }
        }
    } else if (reply->status != 1) {
        if (reply->endOfList != 0) {
            mp_memset(reply, 0, 0x1C4);
            reply->endOfList = 1;
        } else {
            mp_memset(reply, 0, 0x1C4);
        }
    } else {
        reply->endOfList = 1;
    }
    if (reply->endOfList == 0) {
        return;
    }
    if (incoming->compare != 0 && incoming->count >= 2) {
        s32 k;
        for (k = incoming->count - 1; k > 0; k--) {
            void *swap = incoming->entries[k];
            incoming->entries[k] = incoming->entries[0];
            incoming->entries[0] = swap;
            if (incoming->compare != 0) {
                s32 position = k;
                void *value = incoming->entries[k];
                s32 child = position * 2 + 1;
                if (child < 0) {
                    do {
                        s32 right = child + 1;
                        if (right < 0) {
                            if ((u8)incoming->compare(incoming->entries[child], incoming->entries[right])) {
                                child = right;
                            }
                            if (incoming->compare(value, incoming->entries[child]) == 0) {
                                break;
                            }
                            incoming->entries[position] = incoming->entries[child];
                            position = child;
                            child = position * 2 + 1;
                        }
                    } while (child < 0);
                }
                incoming->entries[position] = value;
            }
        }
    }
    previous = 0;
    if (lists->challengesActive && lists->challengesCurrent >= 0) {
        previous = &lists->challengesPages[lists->challengesCurrent];
    }
    if (previous != 0) {
        s32 i;
        for (i = 0; i < previous->count; i++) {
            ReceiveChallengePool *pool = lists->challengesPool;
            u8 *entry = previous->entries[i];
            *(u8 **)(entry + pool->linkOffset) = pool->head;
            pool->head = entry;
            pool->freeCount++;
        }
        previous->count = 0;
    }
    lists->challengesCurrent = pageIndex;
    lists->challengesRevision = lists->challengesStartedAt;
    lists->challengesPending = 0;
}
/* localdecomp:end func_L39_006D25E0 */

/* localdecomp:start func_L39_006D29F0 */
typedef struct RequestHistoryState {
    s32 clanId;
    u8 pad4[0x510];
    u8 historyFilter;
    u8 historyActive;
    u8 pad516[6];
    u8 historyPending;
    u8 pad51D[3];
    s32 historyStartedAt;
    u8 pad524[4];
    s32 historyCapacity;
} RequestHistoryState;
typedef struct RequestHistoryLobby {
    u8 pad0[0x50];
    void *connection;
} RequestHistoryLobby;
extern u16 mp_clan_message_id[];
extern u8 net_clan_challenge_history_callback[];
__asm__(".extern D_L39_0024D760, 16");
extern void *mp_lobby_context;
extern long timer_ticks(void);
extern long func_00130760(long, long);
extern void *mp_strcpy(void *, void *);
extern void dme_get_time(void *);
extern s32 medius_send_clan_challenge_history(void *, u8 *, s32);
extern void net_set_request_status(s32);
extern s32 net_get_request_status(void);

/* mp_clan_request_history: (clan, filter) Request challenge history with the saved capacity.
 * Return 0 on send failure, otherwise 1. */
s32 mp_clan_request_history(RequestHistoryState *clan, s32 filter) {
    s32 result = 1;
    struct { u16 messageId[1]; u8 pad2[0x13]; u8 sessionKey[0x13]; s32 clanId; s32 filter; s32 first; s32 limit; u8 pad3[8]; u8 timestamp[0x10]; } request;

    if (clan->historyActive != 0) {
        void *sessionKey = ((RequestHistoryLobby *)mp_lobby_context)->connection;
        clan->historyFilter = filter;
        request.messageId[0] = mp_clan_message_id[0];
        mp_strcpy(request.sessionKey, sessionKey);
        clan->historyPending = 1;
        request.clanId = clan->clanId;
        request.filter = clan->historyFilter;
        request.first = 1;
        request.limit = clan->historyCapacity;
        clan->historyStartedAt = (s32) func_00130760(timer_ticks(), 0x24000);
        dme_get_time(request.timestamp);
        net_set_request_status(medius_send_clan_challenge_history(&request, net_clan_challenge_history_callback, 0));
        if (net_get_request_status() != 0) {
            result = 0;
        }
    }
    return result;
}
/* localdecomp:end func_L39_006D29F0 */

/* localdecomp:start func_L39_006D2AC0 */
__asm__(".extern D_L39_0024D760, 16");
typedef s32 (*Cmp_006D2AC0)(void *, void *);
typedef struct ReceiveHistoryPage {
    Cmp_006D2AC0 compare;
    s32 count;
    void **entries;
} ReceiveHistoryPage;
typedef struct ReceiveHistoryPool {
    u8 pad0[0xC];
    s32 linkOffset;
    u8 pad10[8];
    s32 freeCount;
    u8 *head;
} ReceiveHistoryPool;
typedef struct ReceiveHistoryState {
    u8 pad0[0x515];
    u8 historyActive;
    u8 pad516[2];
    s32 historyCurrent;
    u8 historyPending;
    u8 pad51D[3];
    s32 historyStartedAt;
    s32 historyRevision;
    s32 historyCapacity;
    ReceiveHistoryPage historyPages[1];
    u8 pad538[0x544 - 0x538];
    ReceiveHistoryPool *historyPool;
} ReceiveHistoryState;
typedef struct ReceiveHistoryBlock {
    u8 bytes[0x28];
} __attribute__((packed)) ReceiveHistoryBlock;
typedef struct ReceiveHistoryReply {
    u8 pad0[0x18];
    s32 status;
    u8 pad1C[0x24 - 0x1C];
    u8 endOfList;
} ReceiveHistoryReply;
extern void mp_memset(void *, s32, s32);

/* mp_clan_receive_history: (reply) Buffer challenge history records and replace the visible
 * page when the final response arrives. */
void mp_clan_receive_history(ReceiveHistoryReply *reply) {
    u8 *lobby = mp_lobby_context;
    ReceiveHistoryState *lists = *(ReceiveHistoryState **)(lobby + 0x38);
    ReceiveHistoryPage *incoming;
    ReceiveHistoryPage *previous;
    s32 pageIndex;
    s32 one;
    s32 zero;

    if (!lists->historyActive) {
        return;
    }
    if (lobby[0x1D] != 0) {
        return;
    }
    one = 1;
    zero = 0;
    pageIndex = lists->historyCurrent == 0 ? one : zero;
    incoming = &lists->historyPages[pageIndex];
    if (reply->status == 0) {
        if (incoming->count < lists->historyCapacity) {
            ReceiveHistoryPool *pool = lists->historyPool;
            u8 *previous = pool->head;
            u8 *entry;
            if (previous != 0) {
                pool->head = *(u8 **)(previous + pool->linkOffset);
                pool->freeCount--;
            }
            entry = previous;
            if (entry != 0) {
                s32 i;
                *(ReceiveHistoryBlock *)entry = *(ReceiveHistoryBlock *)reply;
                i = incoming->count++;
                incoming->entries[i] = entry;
                if (incoming->compare != 0) {
                    s32 parent = i / 2;
                    while (i > 0 && (u8)incoming->compare(incoming->entries[parent], incoming->entries[i])) {
                        void *swap = incoming->entries[parent];
                        incoming->entries[parent] = incoming->entries[i];
                        incoming->entries[i] = swap;
                        i = parent;
                    }
                }
            }
        }
    } else if (reply->status != 1) {
        if (reply->endOfList != 0) {
            mp_memset(reply, 0, 0x28);
            reply->endOfList = 1;
        } else {
            mp_memset(reply, 0, 0x28);
        }
    } else {
        reply->endOfList = 1;
    }
    if (reply->endOfList == 0) {
        return;
    }
    if (incoming->compare != 0 && incoming->count >= 2) {
        s32 k;
        for (k = incoming->count - 1; k > 0; k--) {
            void *swap = incoming->entries[k];
            incoming->entries[k] = incoming->entries[0];
            incoming->entries[0] = swap;
            if (incoming->compare != 0) {
                s32 position = k;
                void *value = incoming->entries[k];
                s32 child = position * 2 + 1;
                if (child < 0) {
                    do {
                        s32 right = child + 1;
                        if (right < 0) {
                            if ((u8)incoming->compare(incoming->entries[child], incoming->entries[right])) {
                                child = right;
                            }
                            if (incoming->compare(value, incoming->entries[child]) == 0) {
                                break;
                            }
                            incoming->entries[position] = incoming->entries[child];
                            position = child;
                            child = position * 2 + 1;
                        }
                    } while (child < 0);
                }
                incoming->entries[position] = value;
            }
        }
    }
    previous = 0;
    if (lists->historyActive && lists->historyCurrent >= 0) {
        previous = &lists->historyPages[lists->historyCurrent];
    }
    if (previous != 0) {
        s32 i;
        for (i = 0; i < previous->count; i++) {
            ReceiveHistoryPool *pool = lists->historyPool;
            u8 *entry = previous->entries[i];
            *(u8 **)(entry + pool->linkOffset) = pool->head;
            pool->head = entry;
            pool->freeCount++;
        }
        previous->count = 0;
    }
    lists->historyCurrent = pageIndex;
    lists->historyRevision = lists->historyStartedAt;
    lists->historyPending = 0;
}
/* localdecomp:end func_L39_006D2AC0 */

/* localdecomp:start func_L39_006D2E80 */
extern void net_upload_clan_stats(s32, u8 *);

/* mp_clan_publish_metadata: (clan, words) Format the three clan words and submit the resulting
 * text for the current clan. */
void mp_clan_publish_metadata(s32 clan, s32 words) {
    u8 text[0x100];

    mp_clan_format_metadata(text, (s32 *)words);
    net_upload_clan_stats(*(s32 *)clan, text);
}
/* localdecomp:end func_L39_006D2E80 */

/* localdecomp:start func_L39_006D2EB8 */
void mp_strncpy(s32, s32, s32);
void mp_clan_publish_metadata(s32, s32);

/* mp_clan_set_tag: (clan, tag) Replace the four-byte clan tag and publish all three metadata
 * fields. */
void mp_clan_set_tag(s32 clan, s32 tag) {
    mp_strncpy(clan + 0x30, tag, 4);
    mp_clan_publish_metadata(clan, clan + 0x28);
}
/* localdecomp:end func_L39_006D2EB8 */

/* localdecomp:start func_L39_006D2EF0 */
void mp_clan_publish_metadata(s32, s32);
/* mp_clan_set_opponent: (clan, opponentId, leaderId) Publish the challenge opponent and leader
 * account with the existing clan tag. */
void mp_clan_set_opponent(void *clan, s32 opponentId, s32 leaderId) {
    *(s32 *)((u8 *)clan + 0x28) = opponentId;
    *(s32 *)((u8 *)clan + 0x2C) = leaderId;
    mp_clan_publish_metadata((s32) clan, (s32) (clan + 0x28));
}
/* localdecomp:end func_L39_006D2EF0 */

/* localdecomp:start func_L39_006D2F18 */
typedef struct { u8 pad[0x40]; s32 online; } GetOpponentPresence;
typedef struct { u8 pad[0x48]; void *players; } GetOpponentLobby;
GetOpponentPresence *mp_player_lookup_account_info(void *, s32);
typedef struct { u8 pad[0x28]; s32 opponentId; s32 leaderId; u8 pad30[5]; u8 leaderOnline; } GetOpponentRecord;
__asm__(".extern D_L39_0024D760, 16");

/* sets *ready when the entry is active and this object's flag 0x35 is set */
/* setReady_006D2F18: (active, self, ready) Set the output flag when both the entry and the
 * object are ready. */
static __inline__ void setReady_006D2F18(u8 active, GetOpponentRecord *self, s32 *ready) {
    if (active && self->leaderOnline) {
        *ready = 1;
    }
}

/* mp_clan_get_opponent: (clan, opponentOut, leaderOut) Return the two stored ids through the
 * outputs. Return 1 when the opponent's leader is online and this clan is ready, otherwise 0. */
s32 mp_clan_get_opponent(void *clan, void *opponentOut, void *leaderOut) {
    GetOpponentRecord *state = clan;
    s32 *opponent = opponentOut;
    s32 *leader = leaderOut;
    s32 result = 0;

    *opponent = state->opponentId;
    *leader = state->leaderId;
    if (*opponent >= 0) {
        GetOpponentPresence *player = mp_player_lookup_account_info(((GetOpponentLobby *)mp_lobby_context)->players, *leader);
        setReady_006D2F18(player != 0 && player->online != 0, state, &result);
    }
    return result;
}
/* localdecomp:end func_L39_006D2F18 */

/* localdecomp:start func_L39_006D2FA0 */
typedef struct {
    u16 messageId;
    char _p02[0x15 - 0x02];
    u8 sessionKey[0x28 - 0x15];
    s32 appId;
    u8 clanName[0x20];
    char _p4C[0x50 - 0x4C];
} FindByNameRequest;
typedef struct {
    char _p0[0x1];
    u8 pending;
    char _p2[0x8 - 0x2];
    s32 startedAt;
    char _pC[0x10 - 0xC];
    s32 error;
    s32 firstError;
    char _p18[0x1C - 0x18];
    u8 pumping;
    char _p1D[0x50 - 0x1D];
    void *connection;
} FindByNameLobby;
typedef struct {
    char _p0[0xD4];
    u8 namePending;
    char _pD5[0xD8 - 0xD5];
    u8 nameReply[0xF0 - 0xD8];
    s32 nameStatus;
} FindByNameState;
typedef struct {
    char _p0[0x2DC];
    s32 disconnected;
} FindByNameNetwork;

__asm__(".extern D_L39_0024D760, 16");
extern s32 medius_get_application_id(void);
extern void text_to_utf8_n(s32, s32, s32);
extern s32 medius_send_clan_by_name(void *, void *, s32);
extern void net_forward_clan_by_name(void);
extern void mp_net_pump(void);
extern u8 mp_network_state[];

/* mp_clan_find_by_name: (clan, name) Wait for a lookup by application and clan name. Return the
 * cached reply or null on failure. */
void *mp_clan_find_by_name(FindByNameState *clan, void *name) {
    FindByNameRequest request;
    FindByNameLobby *lobby;
    FindByNameNetwork *network;
    s32 success;
    void *sessionKey;

    lobby = mp_lobby_context;
    sessionKey = lobby->connection;
    request.messageId = mp_clan_message_id[0];
    mp_strcpy(request.sessionKey, sessionKey);
    request.appId = medius_get_application_id();
    text_to_utf8_n((s32)request.clanName, (s32)name, 0x20);
    clan->namePending = 1;
    lobby->pending = 1;
    success = 1;
    lobby->startedAt = func_00130760(timer_ticks(), 0x24000);
    net_set_request_status(medius_send_clan_by_name(&request, net_forward_clan_by_name, 0));
    network = (FindByNameNetwork *)mp_network_state;
    while (clan->namePending != 0) {
        if (net_get_request_status() != 0 || network->disconnected != 0) {
            lobby->error = 0x26;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x26;
            }
            success = 0;
            break;
        }
        lobby->pumping = 1;
        mp_net_pump();
        lobby->pumping = 0;
        if (net_request_check_timeout((u8 *)lobby) == 0) {
            success = 0;
            break;
        }
    }
    lobby->pending = 0;
    clan->namePending = 0;
    if (success != 0) {
        if (clan->nameStatus != 0) {
            success = 0;
        }
    }
    return success ? clan->nameReply : 0;
}
/* localdecomp:end func_L39_006D2FA0 */

/* localdecomp:start func_L39_006D30F8 */
__asm__(".extern D_L39_0024D760, 16");
typedef struct { u8 bytes[0x148]; } __attribute__((packed)) NameReplyBlock;
typedef struct { u8 pad[0xD4]; u8 namePending; u8 pad2[3]; NameReplyBlock nameReply; } NameReplyState;
typedef struct { u8 pad[0x38]; NameReplyState *clans; } NameReplyLobby;

/* mp_clan_name_reply: (reply) Save the result of the clan name lookup and clear its wait flag. */
void mp_clan_name_reply(NameReplyBlock *reply) {
    NameReplyState *clan = ((NameReplyLobby *)mp_lobby_context)->clans;
    clan->namePending = 0;
    clan->nameReply = *reply;
}
/* localdecomp:end func_L39_006D30F8 */

/* localdecomp:start func_L39_006D31B8 */
__asm__(".extern D_L39_0024D760, 16");
typedef struct {
    u16 messageId;
    u8 pad2[0x13];
    u8 sessionKey[0x13];
    s32 appId;
    s32 clanId;
} FindByIdRequest;
typedef struct {
    u8 pad0[0x220];
    u8 idPending;
    u8 pad221[3];
    u8 idReply[0x18];
    s32 idStatus;
} FindByIdState;
typedef struct {
    u8 active;
    u8 pending;
    u8 pad2[6];
    s32 startedAt;
    u8 padC[4];
    s32 error;
    s32 firstError;
    u8 pad18[4];
    u8 pumping;
    u8 pad1D[0x33];
    void *connection;
} FindByIdLobby;
typedef struct {
    u8 pad[0x2DC];
    s32 disconnected;
} FindByIdNetwork;
extern u8 net_clan_by_id_callback[];
extern u8 mp_network_state[];
extern s32 medius_send_clan_by_id(void *, u8 *, s32);
extern void mp_net_pump(void);
extern s32 net_request_check_timeout(u8 *);

/* follows `mp_session_close_session` */
/* mp_clan_find_by_id: (clan, appId, clanId) Wait for the specified clan in this application.
 * Return the reply pointer or null on failure. */
void *mp_clan_find_by_id(FindByIdState *clan, s32 appId, s32 clanId) {
    FindByIdLobby *lobby = mp_lobby_context;
    FindByIdNetwork *network;
    s32 success;
    FindByIdRequest request;
    void *sessionKey;
    s32 one;

    sessionKey = lobby->connection;
    request.messageId = mp_clan_message_id[0];
    mp_strcpy(request.sessionKey, sessionKey);
    request.appId = appId;
    request.clanId = clanId;
    clan->idPending = 1;
    lobby->pending = 1;
    success = 1;
    lobby->startedAt = (s32) func_00130760(timer_ticks(), 0x24000);
    net_set_request_status(medius_send_clan_by_id(&request, net_clan_by_id_callback, 0));
    network = (FindByIdNetwork *)mp_network_state;
    while (clan->idPending != 0) {
        if (net_get_request_status() != 0 || network->disconnected != 0) {
            lobby->error = 0x27;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x27;
            }
            success = 0;
            break;
        }
        lobby->pumping = 1;
        mp_net_pump();
        lobby->pumping = 0;
        if (net_request_check_timeout((u8 *)lobby) == 0) {
            success = 0;
            break;
        }
    }
    lobby->pending = 0;
    clan->idPending = 0;
    if (success != 0) {
        if (clan->idStatus != 0) {
            lobby->error = 0x27;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x27;
            }
            success = 0;
        }
    }
    return success != 0 ? clan->idReply : 0;
}
/* localdecomp:end func_L39_006D31B8 */

/* localdecomp:start func_L39_006D3318 */
typedef struct { u8 bytes[0x168]; } __attribute__((packed)) IdReplyBlock;
typedef struct { u8 pad[0x220]; u8 idPending; u8 pad221[3]; IdReplyBlock idReply; } IdReplyState;
typedef struct { u8 pad[0x38]; IdReplyState *clans; } IdReplyLobby;
__asm__(".extern D_L39_0024D760, 16");
extern void *mp_lobby_context;

/* mp_clan_id_reply: (reply) Copy the clan id lookup result and end the wait. */
void mp_clan_id_reply(IdReplyBlock *reply) {
    IdReplyState *clan = ((IdReplyLobby *)mp_lobby_context)->clans;
    clan->idPending = 0;
    clan->idReply = *reply;
}
/* localdecomp:end func_L39_006D3318 */

LINKER_REMNANT("asm/levels", func_L39_006D33D8);

/* localdecomp:start func_L39_006D33E0 */
__asm__(".extern D_L39_0024D760, 16");
typedef struct { s32 words[9]; } ReceiveSlot31Block;
typedef struct { u8 pad[0x38C]; u8 pending; u8 pad38D[3]; ReceiveSlot31Block reply; } ReceiveSlot31State;
typedef struct { u8 pad[0x38]; ReceiveSlot31State *clans; } ReceiveSlot31Lobby;

/* mp_clan_receive_slot_31: (reply) Store the block delivered to clan callback 31 and clear the
 * pending byte at 0x38C. */
void mp_clan_receive_slot_31(ReceiveSlot31Block *reply) {
    ReceiveSlot31State *clan = ((ReceiveSlot31Lobby *)mp_lobby_context)->clans;
    clan->pending = 0;
    clan->reply = *reply;
}
/* localdecomp:end func_L39_006D33E0 */

/* localdecomp:start func_L39_006D3440 */
/* mp_game_initialize: (game) Clear join, create, details and player list flags and counts.
 * Return the initialized game service. */
void *mp_game_initialize(void *game) {
    (*(s8 *)game) = 0;
    *(s8 *)((u8 *)game + 1) = 0;
    *(s8 *)((u8 *)game + 2) = 0;
    *(s8 *)((u8 *)game + 3) = 0;
    *(s8 *)((u8 *)game + 4) = 0;
    *(s32 *)((u8 *)game + 8) = 0;
    *(s32 *)((u8 *)game + 0xC) = 0;
    *(s8 *)((u8 *)game + 0x10) = 0;
    *(s8 *)((u8 *)game + 0x11) = 0;
    *(s8 *)((u8 *)game + 0x12) = 0;
    *(s8 *)((u8 *)game + 0x13) = 0;
    *(s32 *)((u8 *)game + 0x14) = 0;
    *(s32 *)((u8 *)game + 0x18) = 0;
    *(s8 *)((u8 *)game + 0x20) = 0;
    *(s32 *)((u8 *)game + 0x3FC) = 0;
    *(s32 *)((u8 *)game + 0xD20) = 0;
    *(s32 *)((u8 *)game + 0x1644) = 0;
    return game;
}
/* localdecomp:end func_L39_006D3440 */

/* localdecomp:start func_L39_006D3490 */
typedef struct ResetState {
    u8 joinPending, createPending, infoValid, infoPending, pollInfo;
    s32 infoInterval, infoTime;
    u8 queryPending, playersValid, playersPending, pollPlayers;
    s32 playerInterval, playerTime;
    u8 playersStartedAt[4];
    u8 rosterPending;
    u8 pad21[0x3DB];
    s32 playerCount;
    u8 pad400[0x920];
    s32 receivedCount;
    u8 padD24[0x920];
    s32 rosterCount;
} ResetState;

/* mp_game_reset: (game) Clear game queries, polling intervals, timestamps and cached player
 * counts on disconnect. */
void mp_game_reset(ResetState *game) {
    game->joinPending = 0;
    game->createPending = 0;
    game->infoValid = 0;
    game->infoPending = 0;
    game->pollInfo = 0;
    game->infoInterval = 0;
    game->infoTime = 0;
    game->queryPending = 0;
    game->playersValid = 0;
    game->playersPending = 0;
    game->pollPlayers = 0;
    game->playerInterval = 0;
    game->playerTime = 0;
    game->rosterPending = 0;
    game->playerCount = 0;
    game->receivedCount = 0;
    game->rosterCount = 0;
}
/* localdecomp:end func_L39_006D3490 */

/* localdecomp:start func_L39_006D34D8 */
__asm__(".extern D_L39_0024D760, 16");
__asm__(".extern D_L39_00240648, 16");
typedef struct {
    u8 pad0;
    u8 pending;
    u8 pad2[6];
    s32 startedAt;
    u8 padC[4];
    s32 error;
    s32 firstError;
    u8 pad18[4];
    u8 pumping;
    u8 pad1D[0x13];
    s32 *account;
    u8 pad34[0x1C];
    void *connection;
} JoinLobby;
typedef struct {
    u16 messageId;
    u8 pad2[0x13];
    u8 sessionKey[0x13];
    s32 worldId;
    u8 pad2C[4];
    u8 password[0x20];
    s32 hostType;
    u8 pad54[0x70];
} JoinRequest;
typedef struct { u8 bytes[0x20]; } JoinBlock;
typedef struct { u8 bytes[0x10]; } JoinBlock84;
typedef struct {
    s32 localPlayers;
    s32 accountId;
    JoinBlock84 statsA;
    JoinBlock84 statsB;
    u16 team0;
    u16 team1;
    u16 skin0;
    u16 skin1;
    u8 name[0x10];
    u8 guestName[0x10];
    u8 clanTag[8];
} JoinRoomRequest;
typedef struct {
    u8 pad0[4];
    s32 connection;
    u8 pad8[4];
    s32 localPlayers;
    u8 pad10[8];
    s32 team;
    s32 skin;
    u8 pad20[0x3E];
    u8 name[0x22];
    u8 tag[8];
    JoinBlock stats;
    u8 padA8[0x56];
    u8 password[0x10];
    u8 pad10E[0x1CE];
    s32 disconnected;
    u8 pad2E0[0x350];
    u8 awaitingHost;
    u8 pad631[3];
    s32 joinResult;
} JoinNetwork;
extern u8 mp_network_state[];
extern u16 mp_game_message_id[];
extern u8 mp_guest_name_format[];
extern u8 mp_guest_long_name_format[];
extern s32 mp_room_join_message;
extern u8 net_game_join_callback[];
extern s32 mp_game_drain_queries(void *);
extern void mp_memset(void *, s32, s32);
extern u32 mp_strlen(void *);
extern void text_to_utf8_n(s32, s32, s32);
extern s32 medius_send_game_join(void *, void *, s32);
extern void mp_net_pump(void);
extern s32 net_request_check_timeout(u8 *);
extern s32 net_connect_target(void *);
extern s32 net_join_session(void);
extern s32 net_world_reporting_enabled(void);
s32 mp_game_leave(void);
extern s32 mp_sprintf(u8 *, u8 *, ...);
extern s32 mp_game_request_players(u8 *);
extern void dme_send_app(s32, s32, s32, s32, s32, void *);
extern void net_set_world_id(s32);
extern void net_start_voice_timer(s32);
extern void voice_set_team_route(s32);

/* pump_006D34D8: (lobby) Mark the network update in progress and return the timeout check. */
static __inline__ s32 pump_006D34D8(JoinLobby *lobby) {
    lobby->pumping = 1;
    mp_net_pump();
    lobby->pumping = 0;
    return net_request_check_timeout((u8 *)lobby);
}

/* mp_game_join: (game, worldId, password, localPlayers, team, hostType) Join the lobby world
 * and DME session. A guest sends room message 16 and waits for host approval. Return 1 on
 * success, 0 on failure. */
s32 mp_game_join(u8 *game, s32 worldId, u8 *password, s32 localPlayers, s32 team, s32 hostType) {
    JoinLobby *lobby;
    JoinRequest request;
    JoinRoomRequest joinRequest;
    s32 success;
    u8 *playerName;

    success = mp_game_drain_queries(game);
    if (success == 0) {
        return 0;
    }
    game[2] = 0;
    game[0x11] = 0;
    lobby = (JoinLobby *)mp_lobby_context;
    mp_memset(&request, 0, sizeof(request));
    request.messageId = mp_game_message_id[0];
    mp_strcpy(request.sessionKey, lobby->connection);
    request.worldId = worldId;
    text_to_utf8_n((s32)request.password, (s32)password, mp_strlen(password));
    request.hostType = hostType;
    game[0] = 1;
    lobby->pending = 1;
    lobby->startedAt = (s32)func_00130760(timer_ticks(), 0x24000);
    net_set_request_status(medius_send_game_join(&request, net_game_join_callback, 0));
    while (game[0] != 0) {
        if (net_get_request_status() != 0 || ((JoinNetwork *)mp_network_state)->disconnected != 0) {
            lobby->error = 0x28;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x28;
            }
            success = 0;
            break;
        }
        if (pump_006D34D8(lobby) == 0) {
            success = 0;
            break;
        }
    }
    lobby->pending = 0;
    game[0] = 0;
    if (success != 0) {
        if (net_connect_target(game + 0x48) != 0) {
            success = 0;
        }
        if (success != 0) {
            ((JoinNetwork *)mp_network_state)->localPlayers = localPlayers;
            ((JoinNetwork *)mp_network_state)->team = team;
            if (net_join_session() != 0) {
                success = 0;
            }
        }
    }
    /* The host does not wait for a room admission reply from itself. */
    if (net_world_reporting_enabled() != 0) {
        if (success == 0) {
            ((s32 (*)(u8 *))mp_game_leave)(game);
        }
        return success;
    }
    ((JoinNetwork *)mp_network_state)->awaitingHost = 1;
    if (success != 0) {
        playerName = ((JoinNetwork *)mp_network_state)->name;
        joinRequest.accountId = *lobby->account;
        joinRequest.localPlayers = ((JoinNetwork *)mp_network_state)->localPlayers;
        joinRequest.team0 = ((JoinNetwork *)mp_network_state)->team;
        joinRequest.skin0 = ((JoinNetwork *)mp_network_state)->skin;
        joinRequest.team1 = ((JoinNetwork *)mp_network_state)->team;
        joinRequest.skin1 = ((JoinNetwork *)mp_network_state)->skin;
        mp_strcpy(joinRequest.name, playerName);
        mp_strcpy(joinRequest.clanTag, ((JoinNetwork *)mp_network_state)->tag);
        joinRequest.clanTag[4] = 0;
        if (mp_strlen(playerName) < 10) {
            mp_sprintf(joinRequest.guestName, mp_guest_name_format, playerName, 2);
        } else {
            mp_sprintf(joinRequest.guestName, mp_guest_long_name_format, playerName, 2);
        }
        joinRequest.statsA = *(JoinBlock84 *)(mp_network_state + 0x88);
        joinRequest.statsB = *(JoinBlock84 *)(mp_network_state + 0x98);
        dme_send_app(0x50, ((JoinNetwork *)mp_network_state)->connection, -1, mp_room_join_message, 0x58, &joinRequest);
        net_set_world_id(worldId);
        if (success != 0) {
            lobby->pending = 1;
            lobby->startedAt = (s32)func_00130760(timer_ticks(), 0x24000);
            /* After the lobby join, the host still has to accept the local slots. */
            while (((JoinNetwork *)mp_network_state)->awaitingHost != 0) {
                if (net_get_request_status() != 0 || ((JoinNetwork *)mp_network_state)->disconnected != 0) {
                    lobby->error = 0x28;
                    if (lobby->firstError == 0) {
                        lobby->firstError = 0x28;
                    }
                    success = 0;
                    break;
                }
                if (pump_006D34D8(lobby) == 0) {
                    success = 0;
                    break;
                }
            }
            lobby->pending = 0;
        }
    }
    ((JoinNetwork *)mp_network_state)->awaitingHost = 0;
    if (success != 0) {
        if (((JoinNetwork *)mp_network_state)->joinResult == 4) {
            lobby->error = 0x31;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x31;
            }
            ((s32 (*)(u8 *))mp_game_leave)(game);
            success = 0;
        } else if (((JoinNetwork *)mp_network_state)->joinResult == 1) {
            lobby->error = 0x32;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x32;
            }
            ((s32 (*)(u8 *))mp_game_leave)(game);
            success = 0;
        } else if (((JoinNetwork *)mp_network_state)->joinResult == 3) {
            lobby->error = 0x33;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x33;
            }
            ((s32 (*)(u8 *))mp_game_leave)(game);
            success = 0;
        } else if (((JoinNetwork *)mp_network_state)->joinResult == 5) {
            lobby->error = 0x34;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x34;
            }
            ((s32 (*)(u8 *))mp_game_leave)(game);
            success = 0;
        } else if (((JoinNetwork *)mp_network_state)->joinResult == 2) {
            success = 0;
        }
        if (success != 0 && game[0x12] == 0) {
            success = mp_game_request_players(game);
        }
    }
    mp_strcpy(((JoinNetwork *)mp_network_state)->password, password);
    if (success == 0) {
        ((s32 (*)(u8 *))mp_game_leave)(game);
    } else {
        net_start_voice_timer(6);
        voice_set_team_route(1);
    }
    return success;
}
/* localdecomp:end func_L39_006D34D8 */

/* localdecomp:start func_L39_006D3950 */
typedef struct { s32 words[0x2F]; } JoinReplyBlock;
typedef struct { u8 pending; u8 pad[0x27]; JoinReplyBlock reply; } JoinReplyState;
typedef struct { u8 pad[0x3C]; JoinReplyState *game; } JoinReplyLobby;
__asm__(".extern D_L39_0024D760, 16");

/* mp_game_join_reply: (reply) Save the lobby connection reply for the DME join and release the
 * waiting request. */
void mp_game_join_reply(JoinReplyBlock *reply) {
    JoinReplyState *game = ((JoinReplyLobby *)mp_lobby_context)->game;
    game->reply = *reply;
    game->pending = 0;
}
/* localdecomp:end func_L39_006D3950 */
