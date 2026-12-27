#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/shared_gameplay_records.h"
#include "structs/network_types.h"
#include "structs/globals_network.h"
#include "structs/globals_enemies.h"

/* localdecomp:start func_L39_006D5208 */
typedef struct {
    s8 addPending;
    u8 pad1[7];
    s8 removePending;
    u8 pad9[7];
    s8 polling;
    u8 pad11[3];
    s32 interval;
    s32 current;
    s8 listPending;
    u8 pad1D[3];
    s32 startedAt;
    s32 revision;
} ResetGameListState;
/*
 * Cancel list and filter waits, disable auto refresh and reset timestamps and the ten-second
 * interval.
 */
void mp_game_list_reset(s32 gameList) {
    ResetGameListState *list = (ResetGameListState *)gameList;
    list->addPending = 0;
    list->removePending = 0;
    list->polling = 0;
    list->interval = 10000;
    list->current = -1;
    list->listPending = 0;
    list->revision = list->startedAt = -1;
}
/* localdecomp:end func_L39_006D5208 */

/* localdecomp:start func_L39_006D5238 */
extern s32 block_pool_bytes_needed(s32, s32, s32, s32);
/* Return the next aligned address, keeping an aligned one unchanged. */
static __inline__ u32 align_006D5238(u32 address, u32 alignment) {
    u32 result = address % alignment;
    if (result != 0) {
        address += alignment - result;
    }
    return address;
}
/* Return the size of the header, aligned pool and both pages of record pointers. */
s32 mp_game_list_bytes(s32 base, s32 capacity) {
    u32 cursor = align_006D5238(base + 0x4C, 4);
    cursor += block_pool_bytes_needed(cursor, capacity * 2, 0x190, 4);
    cursor = align_006D5238(cursor, 4);
    cursor += capacity * 8;
    return cursor - base;
}
/* localdecomp:end func_L39_006D5238 */

/* localdecomp:start func_L39_006D52D0 */
typedef struct {
    u8 addPending;
    u8 pad1[3];
    s32 addStatus;
} AddFilterState;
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
    u8 pad1D[0x50 - 0x1D];
    s32 connection;
} AddFilterLobby;
typedef struct {
    /* 0x00 */ u16 messageId;
    /* 0x02 */ u8 unk_02[0x13];
    /* 0x15 */ u8 unk_15[0x13];
    /* 0x28 */ s32 field;
    /* 0x2C */ s32 comparison;
    /* 0x30 */ s32 value;
} AddFilterRequest;
__asm__(".extern D_L39_0024D760, 16");
extern struct MpLobbyContext *mp_lobby_context;
extern u16 mp_browser_message_id[];
extern u8 net_forward_game_list_filter_add_callback[];
extern struct MpNetworkState mp_network_state[];
s32 mp_strcpy(void *, s32);
s32 timer_ticks(void);
long divide_u64(s32, long);
s32 medius_send_game_list_filter_add(void *, void *, s32);
void net_set_request_status(s32);
s32 net_get_request_status(void);
void mp_net_pump(void);
s32 net_request_check_timeout(struct NetRequestCheckRecord *);

/*
 * Send a field comparison and wait for the filter reply. Return 1 on success, 0 on error or
 * timeout.
 */
s32 mp_game_list_add_filter(AddFilterState *list, s32 field, s32 comparison, s32 value) {
    AddFilterRequest request;
    AddFilterLobby *lobby;
    struct MpNetworkState *network;
    s32 success;

    lobby = mp_lobby_context;
    request.messageId = mp_browser_message_id[0];
    mp_strcpy(request.unk_15, lobby->connection);
    request.field = field;
    request.comparison = comparison;
    request.value = value;
    list->addPending = 1;
    lobby->pending = 1;
    success = 1;
    lobby->startedAt = divide_u64(timer_ticks(), 0x24000);
    net_set_request_status(medius_send_game_list_filter_add(&request, net_forward_game_list_filter_add_callback, 0));
    network = mp_network_state;
    while (list->addPending != 0) {
        if (net_get_request_status() != 0 || network->error != 0) {
            lobby->error = 0x36;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x36;
            }
            success = 0;
            break;
        }
        lobby->pumping = 1;
        mp_net_pump();
        lobby->pumping = 0;
        if (net_request_check_timeout(lobby) == 0) {
            success = 0;
            break;
        }
    }
    lobby->pending = 0;
    list->addPending = 0;
    if (success != 0) {
        if (list->addStatus != 0) {
            lobby->error = 0x46;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x46;
            }
            success = 0;
        }
    }
    return success;
}
/* localdecomp:end func_L39_006D52D0 */

/* localdecomp:start func_L39_006D5440 */
typedef struct {
    s8 addPending;
    u8 pad1[3];
    s32 addStatus;
} AddFilterReplyState;
typedef struct {
    u8 pad0[0x18];
    s32 status;
} AddFilterReply;
__asm__(".extern D_L39_0024D760, 16");

/* from rac4-decomp's func_L00_00766C00 */
/* Record the server status and release the add-filter wait. */
void mp_game_list_add_filter_reply(AddFilterReply *reply) {
    AddFilterReplyState *list = mp_lobby_context->browser;
    list->addPending = 0;
    list->addStatus = reply->status;
}
/* localdecomp:end func_L39_006D5440 */

/* localdecomp:start func_L39_006D5460 */
typedef struct {
    u8 pad0[8];
    u8 removePending;
    u8 pad9[3];
    s32 removeStatus;
} RemoveFilterState;
typedef struct {
    /* 0x00 */ u16 messageId;
    /* 0x02 */ u8 unk_02[0x13];
    /* 0x15 */ u8 unk_15[0x13];
    /* 0x28 */ s32 field;
} RemoveFilterRequest;
__asm__(".extern D_L39_0024D760, 16");
extern u8 net_forward_game_list_filter_remove_callback[];
s32 mp_strcpy(void *, s32);
s32 timer_ticks(void);
long divide_u64(s32, long);
s32 medius_send_game_list_filter_remove(void *, void *, s32);
void net_set_request_status(s32);
s32 net_get_request_status(void);
void mp_net_pump(void);
s32 net_request_check_timeout(struct NetRequestCheckRecord *);

/* Remove the filter for one field. Return 1 on success, 0 on error or timeout. */
s32 mp_game_list_remove_filter(RemoveFilterState *list, s32 field) {
    RemoveFilterRequest request;
    AddFilterLobby *lobby;
    struct MpNetworkState *network;
    s32 success;

    lobby = mp_lobby_context;
    request.messageId = mp_browser_message_id[0];
    mp_strcpy(request.unk_15, lobby->connection);
    request.field = field;
    list->removePending = 1;
    lobby->pending = 1;
    success = 1;
    lobby->startedAt = divide_u64(timer_ticks(), 0x24000);
    net_set_request_status(medius_send_game_list_filter_remove(&request, net_forward_game_list_filter_remove_callback, 0));
    network = mp_network_state;
    while (list->removePending != 0) {
        if (net_get_request_status() != 0 || network->error != 0) {
            lobby->error = 0x37;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x37;
            }
            success = 0;
            break;
        }
        lobby->pumping = 1;
        mp_net_pump();
        lobby->pumping = 0;
        if (net_request_check_timeout(lobby) == 0) {
            success = 0;
            break;
        }
    }
    lobby->pending = 0;
    list->removePending = 0;
    if (success != 0) {
        if (list->removeStatus != -0x3D4 && list->removeStatus != 0) {
            lobby->error = 0x47;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x47;
            }
            success = 0;
        }
    }
    return success;
}
/* localdecomp:end func_L39_006D5460 */

/* localdecomp:start func_L39_006D55C0 */
typedef struct {
    u8 pad0[8];
    s8 removePending;
    u8 pad1[0xc - 8 - 1];
    s32 removeStatus;
} RemoveFilterReplyState;
__asm__(".extern D_L39_0024D760, 16");

/* from rac4-decomp's func_L00_00766C00 */
/* Record the status and end the remove-filter wait. */
void mp_game_list_remove_filter_reply(AddFilterReply *reply) {
    RemoveFilterReplyState *list = mp_lobby_context->browser;
    list->removePending = 0;
    list->removeStatus = reply->status;
}
/* localdecomp:end func_L39_006D55C0 */

/* localdecomp:start func_L39_006D55E0 */
__asm__(".extern D_L39_0024D760, 16");
typedef struct ReceiveReply {
    u8 pad0[0x18];
    s32 status;
    u8 pad1C[0x20 - 0x1C];
    u16 playerCount;
    u8 pad22[0x4C - 0x22];
    char name[0x18C - 0x4C];
    u8 endOfList;
    u8 pad18D[0x190 - 0x18D];
} ReceiveReply;

typedef struct ReceivePage {
    s32 (*compare)(ReceiveReply *, ReceiveReply *);
    s32 count;
    ReceiveReply **entries;
} ReceivePage;

typedef struct ReceivePool {
    u8 pad0[0xC];
    s32 linkOffset;
    u8 pad10[0x18 - 0x10];
    s32 freeCount;
    ReceiveReply *head;
} ReceivePool;

typedef struct ReceiveGameList {
    u8 pad0[0x18];
    s32 current;
    u8 listPending;
    u8 pad1D[0x20 - 0x1D];
    s32 startedAt;
    s32 revision;
    s32 max;
    ReceivePage pages[2];
    ReceivePool *pool;
} ReceiveGameList;

extern char mp_game_list_excluded_name[];
s32 mp_strcmp(s32, s32);

/*
 * Collect usable game records in the spare page and publish it at end of list. Recycle records
 * from the previous page.
 */
void mp_game_list_receive(ReceiveReply *reply)
{
    ReceiveGameList *list;
    ReceivePage *incoming;
    ReceivePage *previous;
    ReceivePool *pool;
    ReceiveReply *node;
    ReceiveReply *value;
    ReceiveReply *swap;
    ReceiveReply *node2;
    ReceivePool *pool2;
    s32 pageIndex;
    s32 i;
    s32 parent;
    s32 k;
    s32 j;
    s32 child;
    s32 right;

    list = mp_lobby_context->browser;
    if (list == 0 || mp_lobby_context->unk_1D[0]) {
        return;
    }
    pageIndex = list->current == 0;
    incoming = &list->pages[pageIndex];
    if (reply->status == 0 && mp_strcmp((s32)mp_game_list_excluded_name, (s32)reply->name) != 0
        && reply->playerCount != 0 && incoming->count < list->max) {
        pool = list->pool;
        node = ({ ReceiveReply *entry = pool->head; if (entry) { ReceiveReply *next = *(ReceiveReply **)((u8 *)entry + pool->linkOffset); pool->freeCount--; pool->head = next; } entry; });
        if (node != 0) {
            *node = *reply;
            i = incoming->count++;
            incoming->entries[i] = node;
            if (incoming->compare != 0) {
                parent = i / 2;
                while (i > 0 && (u8)incoming->compare(incoming->entries[parent], incoming->entries[i])) {
                    swap = incoming->entries[parent];
                    incoming->entries[parent] = incoming->entries[i];
                    incoming->entries[i] = swap;
                    i = parent;
                }
            }
        }
    }
    /* Only the last reply can replace the page seen by the browser. */
    if (reply->endOfList == 0) {
        return;
    }
    if (incoming->compare != 0 && incoming->count >= 2) {
        for (k = incoming->count - 1; k > 0; k--) {
            swap = incoming->entries[k];
            incoming->entries[k] = incoming->entries[0];
            incoming->entries[0] = swap;
            if (incoming->compare != 0) {
                j = k;
                value = incoming->entries[k];
                child = j * 2 + 1;
                while (child < 0) {
                    right = child + 1;
                    if (right < 0) {
                        if ((u8)incoming->compare(incoming->entries[child], incoming->entries[right])) {
                            child = right;
                        }
                        if (incoming->compare(value, incoming->entries[child])) {
                            incoming->entries[j] = incoming->entries[child];
                            j = child;
                            child = j * 2 + 1;
                        } else {
                            break;
                        }
                    }
                }
                incoming->entries[j] = value;
            }
        }
    }
    previous = 0;
    if (list->current >= 0) {
        previous = &list->pages[list->current];
    }
    if (previous != 0) {
        for (i = 0; i < previous->count; i++) {
            node2 = previous->entries[i];
            pool2 = list->pool;
            *(ReceiveReply **)((u8 *)node2 + pool2->linkOffset) = pool2->head;
            pool2->head = node2;
            pool2->freeCount++;
        }
        previous->count = 0;
    }
    list->current = pageIndex;
    list->revision = list->startedAt;
    list->listPending = 0;
}
/* localdecomp:end func_L39_006D55E0 */

/* localdecomp:start func_L39_006D59D8 */
s32 timer_ticks(void);
long divide_u64(s32, long);
s32 mp_game_list_refresh(struct MpGameListRecord *);

/*
 * Refresh on the configured interval and retry after a 15 second timeout. Return 0 on timeout or
 * send failure, otherwise 1.
 */
s32 mp_game_list_poll(struct MpGameListRecord *list) {
    s32 result = 1;

    if (list->unk_1C == 0) {
        if (list->unk_10 != 0) {
            s32 now = divide_u64(timer_ticks(), 0x24000);
            s32 startedAt = list->started_at;
            s32 due = 1;
            if (startedAt >= 0 && now - startedAt < list->unk_14) {
                due = 0;
            }
            if (due) {
                result = mp_game_list_refresh(list);
            }
        }
    } else {
        s32 now = divide_u64(timer_ticks(), 0x24000);
        if (now - list->started_at >= 15001) {
            list->unk_1C = 0;
            result = 0;
            mp_game_list_refresh(list);
        }
    }
    return result;
}
/* localdecomp:end func_L39_006D59D8 */

/* localdecomp:start func_L39_006D5AB8 */
typedef struct {
    u16 messageId;
    u8 pad2[0x16 - 2];
    u16 first;
    u16 limit;
} RefreshRequest;
extern u8 net_forward_game_list_callback[];
s32 timer_ticks(void);
long divide_u64(s32, long);
s32 medius_send_game_list(void *, void *, s32);
void net_set_request_status(s32);
s32 net_get_request_status(void);

/*
 * Request up to capacity games starting at row one. Set the list timer and return 1 if queued,
 * otherwise 0.
 */
s32 mp_game_list_refresh(struct MpGameListRecord *list) {
    RefreshRequest request;
    s32 status;

    request.messageId = mp_browser_message_id[0];
    request.limit = list->limit;
    request.first = 1;
    list->unk_1C = 1;
    list->started_at = divide_u64(timer_ticks(), 0x24000);
    status = medius_send_game_list(&request, net_forward_game_list_callback, 0);
    net_set_request_status(status);
    return net_get_request_status() == 0;
}
/* localdecomp:end func_L39_006D5AB8 */

/* localdecomp:start func_L39_006D5B40 */
typedef struct {
    s8 active;
    u8 pad1[3];
    s32 current;
    s8 pending;
    u8 pad9[3];
    s32 startedAt;
    s32 revision;
    s8 addPending;
    u8 pad15[7];
    s8 removePending;
} InitializeIgnoreList;

/* Clear list and mutation flags and invalidate the visible page and timestamps. Return the list. */
InitializeIgnoreList *mp_ignore_initialize(InitializeIgnoreList *list) {
    list->active = 0;
    list->current = -1;
    list->pending = 0;
    list->startedAt = -1;
    list->revision = -1;
    list->addPending = 0;
    list->removePending = 0;
    return list;
}
/* localdecomp:end func_L39_006D5B40 */

/* localdecomp:start func_L39_006D5B68 */
typedef struct {
    /* 0x00 */ u8 pad0[4];
    /* 0x04 */ s32 current;
    /* 0x08 */ s8 pending;
    /* 0x09 */ u8 pad9[3];
    /* 0x0C */ s32 startedAt;
    /* 0x10 */ s32 revision;
    /* 0x14 */ s8 addPending;
    /* 0x15 */ u8 pad15[7];
    /* 0x1C */ s8 removePending;
} ResetIgnoreList;

/* Forget the current page and clear outstanding add, remove and fetch operations. */
void mp_ignore_reset(s32 service) {
    ResetIgnoreList *list = (ResetIgnoreList *)service;

    list->current = -1;
    list->pending = 0;
    list->startedAt = -1;
    list->addPending = 0;
    list->revision = -1;
    list->removePending = 0;
}
/* localdecomp:end func_L39_006D5B68 */

/* localdecomp:start func_L39_006D5B88 */
/* Return the aligned storage required for two pages of ignored accounts and their pointers. */
s32 mp_ignore_bytes(u32 base, s32 capacity) {
    extern s32 block_pool_bytes_needed(s32, s32, s32, s32);
    u32 cursor = base;
    u32 alignment;
    u32 remainder;
    u32 aligned;
    cursor += block_pool_bytes_needed(cursor, capacity * 2, 0x48, 4);
    alignment = 4;
    remainder = cursor % alignment;
    aligned = cursor;
    if (remainder != 0) {
        aligned = cursor + (alignment - remainder);
    }
    cursor = aligned;
    cursor += capacity * 8;
    return cursor - base;
}
/* localdecomp:end func_L39_006D5B88 */

/* localdecomp:start func_L39_006D5BF0 */
s32 block_pool_bytes_needed(s32, s32, s32, s32);
s32 block_pool_create(s32, s32, s32, s32);
void mp_memset(s32 *, s32, s32);

typedef struct {
    s32 compare;
    s32 count;
    s32 entries;
} SetupPage;

/* Allocate a shared pool and two pointer arrays for 72-byte ignore records on first use. */
void mp_ignore_setup(s32 service, s32 base, s32 size, s32 capacity) {
    struct MpIgnoreSetupList *list = (struct MpIgnoreSetupList *)service;
    u32 cursor;
    u32 alignment;
    u32 remainder;
    u32 aligned;
    s32 poolBytes;
    SetupPage *firstPage;
    SetupPage *secondPage;

    if (list->unk_00 == 0) {
        cursor = base;
        list->unk_08 = 0;
        list->capacity = capacity;
        list->unk_00 = 1;
        poolBytes = block_pool_bytes_needed(cursor, capacity * 2, 0x48, 4);
        list->unk_40 = block_pool_create(cursor, poolBytes, 0x48, 4);
        cursor += poolBytes;
        alignment = 4;
        remainder = cursor % alignment;
        aligned = cursor;
        if (remainder != 0) {
            aligned = cursor + (alignment - remainder);
        }
        cursor = aligned;
        list->cursor = cursor;
        mp_memset((s32 *)cursor, 0, list->capacity * 8);
        firstPage = (SetupPage *)list->first_page;
        firstPage->compare = 0;
        firstPage->entries = list->cursor;
        firstPage->count = 0;
        secondPage = (SetupPage *)&list->first_page[12];
        secondPage->compare = 0;
        secondPage->entries = list->capacity * 4 + list->cursor;
        secondPage->count = 0;
    }
}
/* localdecomp:end func_L39_006D5BF0 */

/* localdecomp:start func_L39_006D5CE0 */
s32 timer_ticks(void);
long divide_u64(s32, long);
s32 mp_ignore_request(struct MpIgnoreRetryList *);

/* Restart a list request pending longer than 15 seconds. Return 0 for a retry, 1 otherwise. */
s32 mp_ignore_retry(struct MpIgnoreRetryList *list) {
    s32 result = 1;

    if (list->unk_00 != 0) {
        if (list->unk_08 != 0) {
            s32 now = divide_u64(timer_ticks(), 0x24000);

            if (now - list->unk_0C >= 0x3A99) {
                list->unk_08 = 0;
                mp_ignore_request(list);
                result = 0;
            }
        }
    }
    return result;
}
/* localdecomp:end func_L39_006D5CE0 */

/* localdecomp:start func_L39_006D5D68 */
extern u16 mp_ignore_message_id[];
extern u8 net_forward_ignore_list_callback[];
s32 timer_ticks(void);
long divide_u64(s32, long);
s32 medius_send_ignore_list(void *, void *, s32);
void net_set_request_status(s32);
s32 net_get_request_status(void);

/* Start an ignore list refresh when enabled. Return 0 on send failure, otherwise 1. */
s32 mp_ignore_request(struct MpIgnoreRetryList *list) {
    u16 request[24];
    s32 result = 1;
    s32 ticks;

    if (*(u8 *)list != 0) {
        request[0] = mp_ignore_message_id[0];
        list->unk_08 = result;
        ticks = timer_ticks();
        list->unk_0C = divide_u64(ticks, 0x24000);
        net_set_request_status(medius_send_ignore_list(request, net_forward_ignore_list_callback, 0));
        if (net_get_request_status() != 0) {
            result = 0;
        }
    }
    return result;
}
/* localdecomp:end func_L39_006D5D68 */

/* localdecomp:start func_L39_006D5DF8 */
typedef struct {
    /* 0x00 */ s32 words[18];
} ReceiveBlock;
typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ s32 linkOffset;
    /* 0x10 */ u8 pad10[8];
    /* 0x18 */ s32 freeCount;
    /* 0x1C */ u8 *head;
} ReceivePool24;
typedef struct {
    /* 0x00 */ s32 (*compare)(void *, void *);
    /* 0x04 */ s32 count;
    /* 0x08 */ u8 **entries;
} ReceivePage25;
typedef struct {
    /* 0x00 */ u8 active;
    /* 0x01 */ u8 pad1[3];
    /* 0x04 */ s32 current;
    /* 0x08 */ u8 pending;
    /* 0x09 */ u8 pad9[3];
    /* 0x0C */ s32 startedAt;
    /* 0x10 */ s32 revision;
    /* 0x14 */ u8 pad14[0x10];
    /* 0x24 */ s32 capacity;
    /* 0x28 */ ReceivePage25 pages[2];
    /* 0x40 */ ReceivePool24 *pool;
} ReceiveIgnoreList;
typedef struct {
    /* 0x00 */ u8 pad0[0x1D];
    /* 0x1D */ u8 ignoreReplies;
    /* 0x1E */ u8 pad1E[0x22];
    /* 0x40 */ ReceiveIgnoreList *ignored;
} ReceiveLobby27;
void mp_memset(s32 *, s32, s32);
__asm__(".extern D_L39_0024D760, 16");

/*
 * Append an ignored account to the spare list. Publish it and recycle the old entries after the
 * final record.
 */
void mp_ignore_receive(struct MpIgnoreReceiveReply *reply) {
    ReceiveLobby27 *lobby = mp_lobby_context;
    ReceiveIgnoreList *list = lobby->ignored;
    ReceivePage25 *incoming;
    ReceivePage25 *previous;
    s32 pageIndex;
    s32 status;

    if (!list->active || lobby->ignoreReplies) {
        return;
    }
    pageIndex = 0; if (!list->current) pageIndex = 1;
    incoming = &list->pages[pageIndex];
    status = reply->status_18;
    if (status == 0) {
        if (incoming->count < list->capacity) {
            ReceivePool24 *pool = list->pool;
            u8 *node = ({ u8 *freeEntry = pool->head; if (freeEntry) { u8 *next = *(u8 **)(freeEntry + pool->linkOffset); pool->freeCount--; pool->head = next; } freeEntry; });
            if (node) {
                s32 i, parent;
                *(ReceiveBlock *)node = *(ReceiveBlock *)reply;
                i = incoming->count;
                incoming->count = i + 1;
                incoming->entries[i] = node;
                if (incoming->compare) {
                    parent = i / 2;
                    while (i > 0 && (u8)incoming->compare(incoming->entries[parent], incoming->entries[i])) {
                        u8 *swap = incoming->entries[parent];
                        incoming->entries[parent] = incoming->entries[i];
                        incoming->entries[i] = swap;
                        i = parent;
                    }
                }
            }
        }
    } else if (status != 1) {
        if (reply->status_44) {
            mp_memset((s32 *)reply, 0, 0x48);
            reply->status_44 = 1;
        } else {
            mp_memset((s32 *)reply, 0, 0x48);
        }
    } else {
        reply->status_44 = status;
    }
    if (reply->status_44) {
        if (incoming->compare && incoming->count >= 2) {
            s32 i;
            for (i = incoming->count - 1; i > 0; i--) {
                u8 *swap = incoming->entries[i];
                incoming->entries[i] = incoming->entries[0];
                incoming->entries[0] = swap;
                if (incoming->compare) {
                    s32 j = i;
                    s32 child = j * 2 + 1;
                    s32 freeEntry;
                    u8 *value = incoming->entries[j];
                    while (child < 0) {
                        freeEntry = child + 1;
                        if (freeEntry < 0) {
                            if ((u8)incoming->compare(incoming->entries[child], incoming->entries[freeEntry])) {
                                child = freeEntry;
                            }
                            if (incoming->compare(value, incoming->entries[child])) {
                                incoming->entries[j] = incoming->entries[child];
                                j = child;
                                child = j * 2 + 1;
                            } else {
                                break;
                            }
                        }
                    }
                    incoming->entries[j] = value;
                }
            }
        }
        previous = 0;
        if (list->active && list->current >= 0) {
            previous = &list->pages[list->current];
        }
        if (previous) {
            s32 i;
            for (i = 0; i < previous->count; i++) {
                ReceivePool24 *pool = list->pool;
                u8 *node = previous->entries[i];
                *(u8 **)(node + pool->linkOffset) = pool->head;
                pool->head = node;
                pool->freeCount++;
            }
            previous->count = 0;
        }
        list->current = pageIndex;
        list->revision = list->startedAt;
        list->pending = 0;
    }
}
/* localdecomp:end func_L39_006D5DF8 */

/* localdecomp:start func_L39_006D6210 */
typedef struct {
    /* 0x00 */ u16 messageId;
    /* 0x02 */ u8 unk_02[0x13];
    /* 0x15 */ u8 unk_15[0x13];
    /* 0x28 */ s32 accountId;
} AddRequest;
__asm__(".extern D_L39_0024D760, 16");
extern u8 net_forward_ignore_add_callback[];
s32 mp_strcpy(void *, s32);
s32 timer_ticks(void);
long divide_u64(s32, long);
s32 medius_send_ignore_add(void *, void *, s32);
void net_set_request_status(s32);
s32 net_get_request_status(void);
void mp_net_pump(void);
s32 net_request_check_timeout(struct NetRequestCheckRecord *);

/*
 * Ask the server to ignore an account. Return 0 for a failed wait or status -989, otherwise 1.
 * Status -988 sets the lobby error.
 */
s32 mp_ignore_add(AddState *list, s32 accountId) {
    AddRequest request;
    AddFilterLobby *lobby;
    struct MpNetworkState *network;
    s32 success;
    s32 sessionKey;

    lobby = mp_lobby_context;
    sessionKey = lobby->connection;
    request.messageId = mp_ignore_message_id[0];
    mp_strcpy(request.unk_15, sessionKey);
    request.accountId = accountId;
    list->addPending = 1;
    lobby->pending = 1;
    success = 1;
    lobby->startedAt = divide_u64(timer_ticks(), 0x24000);
    net_set_request_status(medius_send_ignore_add(&request, net_forward_ignore_add_callback, 0));
    network = mp_network_state;
    while (list->addPending != 0) {
        if (net_get_request_status() != 0 || network->error != 0) {
            lobby->error = 0x38;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x38;
            }
            success = 0;
            break;
        }
        lobby->pumping = 1;
        mp_net_pump();
        lobby->pumping = 0;
        if (net_request_check_timeout(lobby) == 0) {
            success = 0;
            break;
        }
    }
    lobby->pending = 0;
    list->addPending = 0;
    if (success != 0) {
        if (list->addStatus == -0x3DD) {
            success = 0;
        } else if (list->addStatus == -0x3DC) {
            lobby->error = 0x38;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x38;
            }
        }
    }
    return success;
}
/* localdecomp:end func_L39_006D6210 */

/* localdecomp:start func_L39_006D6378 */
__asm__(".extern D_L39_0024D760, 16");

/* from rac4-decomp's func_L00_00766C00 */
/* Record the add status and release the waiting caller. */
void mp_ignore_add_reply(struct MpLadderReceiveReply *reply) {
    struct MpIgnoreAddReplyList *list;
    list = (mp_lobby_context->ignore_list);
    (list->unk_14) = 0;
    (list->unk_18) = (s32) (reply->status_18);
}
/* localdecomp:end func_L39_006D6378 */

/* localdecomp:start func_L39_006D6398 */
__asm__(".extern D_L39_0024D760, 16");
extern u8 net_forward_ignore_remove_callback[];
s32 mp_strcpy(void *, s32);
s32 timer_ticks(void);
long divide_u64(s32, long);
s32 medius_send_ignore_remove(void *, void *, s32);
void net_set_request_status(s32);
s32 net_get_request_status(void);
void mp_net_pump(void);
s32 net_request_check_timeout(struct NetRequestCheckRecord *);

/*
 * Remove an account from the ignore list. Return 0 for a failed wait or status -989, otherwise 1.
 * Status -988 sets the lobby error.
 */
s32 mp_ignore_remove(RemoveState *list, s32 accountId) {
    AddRequest request;
    AddFilterLobby *lobby;
    struct MpNetworkState *network;
    s32 success;
    s32 sessionKey;

    lobby = mp_lobby_context;
    sessionKey = lobby->connection;
    request.messageId = mp_ignore_message_id[0];
    mp_strcpy(request.unk_15, sessionKey);
    request.accountId = accountId;
    list->removePending = 1;
    lobby->pending = 1;
    success = 1;
    lobby->startedAt = divide_u64(timer_ticks(), 0x24000);
    net_set_request_status(medius_send_ignore_remove(&request, net_forward_ignore_remove_callback, 0));
    network = mp_network_state;
    while (list->removePending != 0) {
        if (net_get_request_status() != 0 || network->error != 0) {
            lobby->error = 0x13;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x13;
            }
            success = 0;
            break;
        }
        lobby->pumping = 1;
        mp_net_pump();
        lobby->pumping = 0;
        if (net_request_check_timeout(lobby) == 0) {
            success = 0;
            break;
        }
    }
    lobby->pending = 0;
    list->removePending = 0;
    if (success != 0) {
        if (list->removeStatus == -0x3DD) {
            success = 0;
        } else if (list->removeStatus == -0x3DC) {
            lobby->error = 0x13;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x13;
            }
        }
    }
    return success;
}
/* localdecomp:end func_L39_006D6398 */

/* localdecomp:start func_L39_006D6500 */
__asm__(".extern D_L39_0024D760, 16");
typedef struct {
    /* 0x00 */ char pad[0x1c];
    /* 0x1C */ char pending;
    /* 0x1D */ char pad2[3];
    /* 0x20 */ int status;
} RemoveReplyState;
/* from rac4-decomp's func_L00_00766DB0 */
/* Record the removal status and release the waiting caller. */
void mp_ignore_remove_reply(struct MpLadderReceiveReply *reply) {
    RemoveReplyState *list = mp_lobby_context->ignore_list;
    list->pending = 0;
    list->status = reply->status_18;
}
/* localdecomp:end func_L39_006D6500 */

/* localdecomp:start func_L39_006D6520 */
typedef struct {
    s8 active;
    u8 pad1[3];
    s32 current;
    s8 pending;
    u8 pad9[3];
    s32 startedAt;
    s32 revision;
    s8 positionPending;
    s8 secondaryPending;
} InitializeLadder;

/* Invalidate the active page and timers and clear the pending flags. Return the ladder service. */
InitializeLadder *mp_ladder_initialize(InitializeLadder *ladder) {
    ladder->active = 0;
    ladder->current = -1;
    ladder->pending = 0;
    ladder->startedAt = -1;
    ladder->revision = -1;
    ladder->positionPending = 0;
    ladder->secondaryPending = 0;
    return ladder;
}
/* localdecomp:end func_L39_006D6520 */

/* localdecomp:start func_L39_006D6548 */
typedef struct ResetLadder {
    /* 0x00 */ s32 pad0;
    /* 0x04 */ s32 current;
    /* 0x08 */ s8 pending;
    /* 0x09 */ s8 unk_09[3];
    /* 0x0C */ s32 startedAt;
    /* 0x10 */ s32 revision;
    /* 0x14 */ s8 positionPending;
} ResetLadder;

/* struct CheckpointLiveRecord the current rank page, timestamps and outstanding queries. */
void mp_ladder_reset(s32 service) {
    ResetLadder *ladder = (ResetLadder *)service;

    ladder->current = -1;
    ladder->positionPending = 0;
    ladder->startedAt = -1;
    ladder->revision = -1;
    ladder->pending = 0;
}
/* localdecomp:end func_L39_006D6548 */

/* localdecomp:start func_L39_006D6568 */
/* Return the aligned pool and pointer storage needed for two player ranking pages. */
s32 mp_ladder_bytes(u32 base, s32 capacity) {
    extern s32 block_pool_bytes_needed(s32, s32, s32, s32);
    u32 cursor = base;
    u32 alignment;
    u32 remainder;
    u32 aligned;
    cursor += block_pool_bytes_needed(cursor, capacity * 2, 0x1D8, 4);
    alignment = 4;
    remainder = cursor % alignment;
    aligned = cursor;
    if (remainder != 0) {
        aligned = cursor + (alignment - remainder);
    }
    cursor = aligned;
    cursor += capacity * 8;
    return cursor - base;
}
/* localdecomp:end func_L39_006D6568 */

/* localdecomp:start func_L39_006D65D0 */
s32 block_pool_bytes_needed(s32, s32, s32, s32);
s32 block_pool_create(s32, s32, s32, s32);
void mp_memset(s32 *, s32, s32);


/* Prepare two pages of player rank entries backed by a single pool of 0x1D8-byte records. */
void mp_ladder_setup(s32 service, s32 base, s32 size, s32 capacity) {
    struct MpLadderSetupList *list = (struct MpLadderSetupList *)service;
    u32 cursor;
    u32 alignment;
    u32 remainder;
    u32 aligned;
    s32 poolBytes;
    SetupPage *firstPage;
    SetupPage *secondPage;

    if (list->unk_00 == 0) {
        cursor = base;
        list->unk_08 = 0;
        list->capacity = capacity;
        list->unk_00 = 1;
        poolBytes = block_pool_bytes_needed(cursor, capacity * 2, 0x1D8, 4);
        list->unk_80 = block_pool_create(cursor, poolBytes, 0x1D8, 4);
        cursor += poolBytes;
        alignment = 4;
        remainder = cursor % alignment;
        aligned = cursor;
        if (remainder != 0) {
            aligned = cursor + (alignment - remainder);
        }
        cursor = aligned;
        list->cursor = cursor;
        mp_memset((s32 *)cursor, 0, list->capacity * 8);
        firstPage = (SetupPage *)list->first_page;
        firstPage->compare = 0;
        firstPage->entries = list->cursor;
        firstPage->count = 0;
        secondPage = (SetupPage *)&list->first_page[12];
        secondPage->compare = 0;
        secondPage->entries = list->capacity * 4 + list->cursor;
        secondPage->count = 0;
    }
}
/* localdecomp:end func_L39_006D65D0 */

/* localdecomp:start func_L39_006D66B8 */
s32 timer_ticks(void);
long divide_u64(s32, long);
s32 mp_ladder_request_page(struct MpStatsRefreshPlayersStats *, s32, s32, s32);

/*
 * Retry an expired page request from rank one with the saved stat and type. Return 0 on retry, 1
 * otherwise.
 */
s32 mp_ladder_retry(struct MpStatsRefreshPlayersStats *ladder) {
    s32 onTime;
    s32 now;

    onTime = 1;
    if (*(u8 *)ladder != 0) {
        if (ladder->unk_08 != 0) {
            s32 ticks;

            ticks = timer_ticks();
            now = divide_u64(ticks, 0x24000);
            if ((now - ladder->unk_0C) >= 0x3A99) {
                ladder->unk_08 = 0;
                onTime = 0;
                mp_ladder_request_page(ladder, ladder->stat_id, ladder->ladder_type, 1);
            }
        }
    }
    return onTime;
}
/* localdecomp:end func_L39_006D66B8 */

/* localdecomp:start func_L39_006D6750 */
extern u16 mp_ladder_message_id[];
extern u8 net_forward_ladder_page_callback[];
s32 timer_ticks(void);
long divide_u64(s32, long);
void dme_get_time(void *);
s32 medius_send_ladder_page(void *, void *, s32);
void net_set_request_status(s32);
s32 net_get_request_status(void);

typedef struct {
    u16 messageId;
    u8 pad2[0x16];
    s32 statId;
    s32 ladderType;
    s32 firstRank;
    s32 limit;
} RequestPageRequest;

/*
 * Request rankings from the supplied rank and save the sort parameters. Return 0 on send failure,
 * otherwise 1.
 */
s32 mp_ladder_request_page(struct MpStatsRefreshPlayersStats *ladder, s32 statId, s32 ladderType, s32 firstRank) {
    RequestPageRequest request;
    u8 scratch[0x10];
    s32 success;

    success = 1;
    if (*(u8 *)ladder != 0) {
        ladder->ladder_type = ladderType;
        ladder->stat_id = statId;
        /* Ladder requests share the same message id prefix. */
        request.messageId = mp_ladder_message_id[0];
        request.statId = statId;
        request.ladderType = ladderType;
        request.limit = ladder->limit;
        ladder->unk_08 = 1;
        request.firstRank = firstRank;
        ladder->unk_0C = divide_u64(timer_ticks(), 0x24000);
        dme_get_time(scratch);
        net_set_request_status(medius_send_ladder_page(&request, net_forward_ladder_page_callback, 0));
        if (net_get_request_status() != 0) {
            success = 0;
        }
    }
    return success;
}
/* localdecomp:end func_L39_006D6750 */

/* localdecomp:start func_L39_006D6808 */
typedef struct {
    /* 0x00 */ int words[9];
} PositionReplyBlock;
typedef struct {
    /* 0x00 */ char pad[0x14];
    /* 0x14 */ char positionPending;
    /* 0x15 */ char pad2[0x23];
    /* 0x38 */ PositionReplyBlock position;
} PositionReplyState;
__asm__(".extern D_L39_0024D760, 16");

/* Store the individual position reply and clear its wait flag. */
void mp_ladder_position_reply(PositionReplyBlock *reply) {
    PositionReplyState *ladder = mp_lobby_context->ladder;
    ladder->positionPending = 0;
    ladder->position = *reply;
}
/* localdecomp:end func_L39_006D6808 */

/* localdecomp:start func_L39_006D6868 */
__asm__(".extern D_L39_0024D760, 16");
typedef struct { unsigned long words[4]; } __attribute__((packed)) ReceiveSlot81Block;
typedef struct {
    /* 0x00 */ char pad[0x15];
    /* 0x15 */ char pending;
    /* 0x16 */ char pad2[2];
    /* 0x18 */ ReceiveSlot81Block reply;
} ReceiveSlot81State;

/* from rac4-decomp's func_L00_00771D80 */
/* Save the secondary ladder reply from callback 81 and clear its pending flag. */
void mp_ladder_receive_slot_81(ReceiveSlot81Block *reply) {
    ReceiveSlot81State *ladder = mp_lobby_context->ladder;
    ladder->pending = 0;
    ladder->reply = *reply;
}
/* localdecomp:end func_L39_006D6868 */

/* localdecomp:start func_L39_006D68C0 */
typedef struct {
    /* 0x000 */ s32 words[118];
} ReceiveRankBlock;
typedef struct {
    /* 0x00 */ u8 active;
    /* 0x01 */ u8 pad1[3];
    /* 0x04 */ s32 current;
    /* 0x08 */ u8 pending;
    /* 0x09 */ u8 pad9[3];
    /* 0x0C */ s32 startedAt;
    /* 0x10 */ s32 revision;
    /* 0x14 */ u8 pad14[0x50];
    /* 0x64 */ s32 capacity;
    /* 0x68 */ ReceivePage25 pages[2];
    /* 0x80 */ ReceivePool24 *pool;
} ReceiveRankLadder;
typedef struct {
    /* 0x00 */ u8 pad0[0x1D];
    /* 0x1D */ u8 ignoreReplies;
    /* 0x1E */ u8 pad1E[0x26];
    /* 0x44 */ ReceiveRankLadder *stats;
} ReceiveRankLobby;
void mp_memset(s32 *, s32, s32);
__asm__(".extern D_L39_0024D760, 16");

/*
 * Buffer each player rank and publish the completed page with its request timestamp. Same template
 * as `mp_ignore_receive` (see its log), offsets for the 0x1D8-byte event.
 */
void mp_ladder_receive_rank(struct MpLadderReceiveReply *reply) {
    ReceiveRankLobby *lobby = mp_lobby_context;
    ReceiveRankLadder *list = lobby->stats;
    ReceivePage25 *incoming;
    ReceivePage25 *previous;
    s32 pageIndex;
    s32 status;

    if (!list->active || lobby->ignoreReplies) {
        return;
    }
    pageIndex = 0; if (!list->current) pageIndex = 1;
    incoming = &list->pages[pageIndex];
    status = reply->status_18;
    if (status == 0) {
        if (incoming->count < list->capacity) {
            ReceivePool24 *pool = list->pool;
            u8 *node = ({ u8 *freeEntry = pool->head; if (freeEntry) { u8 *next = *(u8 **)(freeEntry + pool->linkOffset); pool->freeCount--; pool->head = next; } freeEntry; });
            if (node) {
                s32 i, parent;
                *(ReceiveRankBlock *)node = *(ReceiveRankBlock *)reply;
                i = incoming->count;
                incoming->count = i + 1;
                incoming->entries[i] = node;
                if (incoming->compare) {
                    parent = i / 2;
                    while (i > 0 && (u8)incoming->compare(incoming->entries[parent], incoming->entries[i])) {
                        u8 *swap = incoming->entries[parent];
                        incoming->entries[parent] = incoming->entries[i];
                        incoming->entries[i] = swap;
                        i = parent;
                    }
                }
            }
        }
    } else if (status != 1) {
        if (reply->status_1D4) {
            mp_memset((s32 *)reply, 0, 0x1D8);
            reply->status_1D4 = 1;
        } else {
            mp_memset((s32 *)reply, 0, 0x1D8);
        }
    } else {
        reply->status_1D4 = status;
    }
    if (reply->status_1D4) {
        if (incoming->compare && incoming->count >= 2) {
            s32 i;
            for (i = incoming->count - 1; i > 0; i--) {
                u8 *swap = incoming->entries[i];
                incoming->entries[i] = incoming->entries[0];
                incoming->entries[0] = swap;
                if (incoming->compare) {
                    s32 j = i;
                    s32 child = j * 2 + 1;
                    s32 freeEntry;
                    u8 *value = incoming->entries[j];
                    while (child < 0) {
                        freeEntry = child + 1;
                        if (freeEntry < 0) {
                            if ((u8)incoming->compare(incoming->entries[child], incoming->entries[freeEntry])) {
                                child = freeEntry;
                            }
                            if (incoming->compare(value, incoming->entries[child])) {
                                incoming->entries[j] = incoming->entries[child];
                                j = child;
                                child = j * 2 + 1;
                            } else {
                                break;
                            }
                        }
                    }
                    incoming->entries[j] = value;
                }
            }
        }
        previous = 0;
        if (list->active && list->current >= 0) {
            previous = &list->pages[list->current];
        }
        if (previous) {
            s32 i;
            for (i = 0; i < previous->count; i++) {
                ReceivePool24 *pool = list->pool;
                u8 *node = previous->entries[i];
                *(u8 **)(node + pool->linkOffset) = pool->head;
                pool->head = node;
                pool->freeCount++;
            }
            previous->count = 0;
        }
        list->current = pageIndex;
        list->revision = list->startedAt;
        list->pending = 0;
    }
}
/* localdecomp:end func_L39_006D68C0 */

/* localdecomp:start func_L39_006D6CF8 */
typedef struct {
    u16 messageId;
    u8 pad2[0x18 - 2];
    s32 accountId;
    s32 statId;
    s32 ladderType;
    u8 pad24[0x30 - 0x24];
} GetPositionRequest;
typedef struct {
    u8 pad0[1];
    u8 pending;
    u8 pad2[6];
    s32 startedAt;
    u8 padC[4];
    s32 error;
    s32 firstError;
    u8 pad18[4];
    u8 pumping;
} GetPositionLobby;
typedef struct {
    u8 pad0[0x14];
    u8 positionPending;
    u8 pad15[0x38 - 0x15];
    u8 position[0x18];
    s32 status;
} GetPositionState;
__asm__(".extern D_L39_0024D760, 16");
extern u8 net_forward_ladder_position_callback[];
s32 timer_ticks(void);
long divide_u64(s32, long);
s32 medius_send_ladder_position(void *, void *, s32);
void net_set_request_status(s32);
s32 net_get_request_status(void);
void mp_net_pump(void);
s32 net_request_check_timeout(struct NetRequestCheckRecord *);

/* Wait for one account's rank in this stat. Return the position record or null on failure. */
void *mp_ladder_get_position(GetPositionState *ladder, s32 accountId, s32 statId, s32 ladderType) {
    GetPositionRequest request;
    GetPositionLobby *lobby;
    struct MpNetworkState *network;
    s32 success;

    request.messageId = mp_ladder_message_id[0];
    request.accountId = accountId;
    request.statId = statId;
    request.ladderType = ladderType;
    lobby = mp_lobby_context;
    ladder->positionPending = 1;
    lobby->pending = 1;
    success = 1;
    lobby->startedAt = divide_u64(timer_ticks(), 0x24000);
    net_set_request_status(medius_send_ladder_position(&request, net_forward_ladder_position_callback, 0));
    network = (struct MpNetworkState *)mp_network_state;
    while (ladder->positionPending != 0) {
        if (net_get_request_status() != 0 || network->error != 0) {
            lobby->error = 0x5D;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x5D;
            }
            success = 0;
            break;
        }
        lobby->pumping = 1;
        mp_net_pump();
        lobby->pumping = 0;
        if (net_request_check_timeout(lobby) == 0) {
            success = 0;
            break;
        }
    }
    ladder->positionPending = 0;
    lobby->pending = 0;
    if (success != 0) {
        if (ladder->status != 0) {
            success = 0;
        }
    }
    return success != 0 ? ladder->position : 0;
}
/* localdecomp:end func_L39_006D6CF8 */

/* localdecomp:start func_L39_006D6E30 */
void net_write_ladder_stats(s32, s32);

/* Forward a local stats update to the network service. The ladder object is unused. */
void mp_ladder_write_stats(s32 ladder, s32 type, s32 stats) {
    net_write_ladder_stats(type, stats);
}
/* localdecomp:end func_L39_006D6E30 */

/* localdecomp:start func_L39_006D6E50 */
void net_read_ladder_stats(s32, s32, s32);

/*
 * Fetch an account's stat block into the output. Callers test the network result even though this
 * wrapper is declared void.
 */
void mp_ladder_read_stats(s32 ladder, s32 accountId, s32 type, s32 statsOut) {
    net_read_ladder_stats(accountId, type, statsOut);
}
/* localdecomp:end func_L39_006D6E50 */

/* localdecomp:start func_L39_006D6E78 */
typedef struct {
    s8 pending;
    u8 pad1[3];
    s32 startedAt;
    s32 revision;
    s8 secondaryPending;
    s8 available;
    u8 padE[2];
    s32 capacity;
    SetupPage page;
    s32 pool;
    s32 pointers;
} InitializeCityList;
s32 block_pool_bytes_needed(s32, s32, s32, s32);
s32 block_pool_create(s32, s32, s32, s32);
void mp_memset(s32 *, s32, s32);

/*
 * Set up a single pool of 100-byte location records and a pointer array. Return the service
 * address.
 */
s32 mp_cities_initialize(s32 storage, s32 size, s32 capacity) {
    InitializeCityList *list = (InitializeCityList *)storage;
    u32 cursor;
    u32 alignment;
    u32 remainder;
    u32 aligned;
    u32 base;
    s32 poolBytes;
    SetupPage *page;

    list->pending = 0;
    list->startedAt = -1;
    list->revision = -1;
    list->secondaryPending = 0;
    list->available = 0;
    list->capacity = capacity;
    base = storage + 0x28;
    alignment = 4;
    remainder = base % alignment;
    if (remainder != 0) {
        base += alignment - remainder;
    }
    cursor = base;
    poolBytes = block_pool_bytes_needed(cursor, capacity, 100, 4);
    list->pool = block_pool_create(cursor, poolBytes, 100, 4);
    cursor += poolBytes;
    remainder = cursor % alignment;
    aligned = cursor;
    if (remainder != 0) {
        aligned = cursor + (alignment - remainder);
    }
    cursor = aligned;
    list->pointers = cursor;
    mp_memset((s32 *)cursor, 0, list->capacity * 4);
    page = &list->page;
    page->compare = 0;
    page->entries = list->pointers;
    page->count = 0;
    return storage;
}
/* localdecomp:end func_L39_006D6E78 */

/* localdecomp:start func_L39_006D6F60 */
typedef struct {
    s8 pending;
    u8 pad1[3];
    s32 startedAt;
    s32 revision;
    s8 secondaryPending;
    s8 available;
} ResetCityList;

/* Invalidate the city list and clear the outstanding request flags. */
void mp_cities_reset(s32 service) {
    ResetCityList *list = (ResetCityList *)service;
    list->pending = 0;
    list->startedAt = -1;
    list->revision = -1;
    list->secondaryPending = 0;
    list->available = 0;
}
/* localdecomp:end func_L39_006D6F60 */

/* localdecomp:start func_L39_006D6F80 */
/* Return the next aligned address, keeping an aligned one unchanged. */
static __inline__ u32 align_006D6F80(u32 address, u32 alignment) {
    u32 result = address % alignment;
    if (result != 0) {
        address += alignment - result;
    }
    return address;
}
/* Return the header, pool and pointer storage required for the given city capacity. */
s32 mp_cities_bytes(s32 base, s32 capacity) {
    u32 cursor = align_006D6F80(base + 0x28, 4);
    cursor += block_pool_bytes_needed(cursor, capacity, 0x64, 4);
    cursor = align_006D6F80(cursor, 4);
    cursor += capacity * 4;
    return cursor - base;
}
/* localdecomp:end func_L39_006D6F80 */

/* localdecomp:start func_L39_006D7018 */
typedef struct {
    u16 messageId;
    u8 pad2[0x15 - 2];
    char sessionKey[0x1B];
} Request;
typedef struct {
    u8 pad0[0xC];
    s32 linkOffset;
    u8 pad10[8];
    s32 freeCount;
    s32 head;
} RequestPool;
typedef struct {
    s32 compare;
    s32 count;
    s32 *entries;
} RequestPage;
typedef struct {
    s8 pending;
    u8 pad1[3];
    s32 startedAt;
    s32 revision;
    s8 secondaryPending;
    s8 available;
    u8 padE[2];
    s32 capacity;
    RequestPage page;
    RequestPool *pool;
    s32 pointers;
} RequestCityList;
typedef struct {
    u8 pad0[0x10];
    s32 error;
    s32 firstError;
    u8 pad18[0x38];
    s32 connection;
} RequestLobby;
__asm__(".extern D_L39_0024D760, 16");
extern u16 mp_city_message_id[];
extern u8 net_forward_city_list_callback[];
s32 mp_strcpy(void *, s32);
s32 timer_ticks(void);
long divide_u64(s32, long);
s32 medius_send_city_list(void *, void *, s32);
void net_set_request_status(s32);
s32 net_get_request_status(void);

/*
 * Return cached locations to the pool before requesting the new list. Return 1 on dispatch or 0 on
 * failure.
 */
s32 mp_cities_request(void *service) {
    Request request;
    RequestCityList *list = service;
    RequestLobby *lobby = mp_lobby_context;
    RequestPage *page;
    RequestPool *pool;
    s32 i;
    s32 item;
    s32 result;
    RequestPage *oldPage;
    s32 sessionKey;

    sessionKey = lobby->connection;
    request.messageId = mp_city_message_id[0];
    mp_strcpy(request.sessionKey, sessionKey);
    list->pending = 1;
    list->startedAt = divide_u64(timer_ticks(), 0x24000);
    list->available = 0;
    page = &list->page;
    i = 0;
    if (page->count > 0) {
        do {
            oldPage = &list->page;
            item = oldPage->entries[i];
            pool = list->pool;
            *(s32 *)(item + pool->linkOffset) = pool->head;
            pool->head = item;
            pool->freeCount++;
            i++;
        } while (i < oldPage->count);
    }
    list->page.count = 0;
    result = 1;
    net_set_request_status(medius_send_city_list(&request, net_forward_city_list_callback, 0));
    if (net_get_request_status() != 0) {
        lobby->error = 0x3A;
        if (lobby->firstError == 0) {
            lobby->firstError = 0x3A;
        }
        result = 0;
    }
    return result;
}
/* localdecomp:end func_L39_006D7018 */

/* localdecomp:start func_L39_006D7138 */
void *memcpy(void *, const void *, unsigned int);
__asm__(".extern D_L39_0024D760, 16");
typedef struct {
    u8 pad0[0x18];
    s32 id;
    char name[0x5C - 0x1C];
    s32 status;
    u8 endOfList;
    u8 pad61[3];
} ReceiveReply62;
typedef struct {
    u8 pad0[0xC];
    s32 linkOffset;
    u8 pad10[8];
    s32 freeCount;
    ReceiveReply62 *head;
} ReceivePool63;
typedef struct {
    s32 (*compare)(ReceiveReply62 *, ReceiveReply62 *);
    s32 count;
    ReceiveReply62 **entries;
} ReceivePage64;
typedef struct {
    u8 pending;
    u8 pad1[3];
    s32 startedAt;
    s32 revision;
    u8 padC;
    u8 available;
    u8 padE[2];
    s32 capacity;
    ReceivePage64 page;
    ReceivePool63 *pool;
} ReceiveCityList;
typedef struct {
    u8 pad0[0x1D];
    u8 ignoreReplies;
    u8 pad1E[0x78 - 0x1E];
    ReceiveCityList *locations;
} ReceiveLobby66;
extern char mp_fallback_city_75[7] __attribute__((aligned(4), section(".data")));
extern char mp_fallback_city_76[16] __attribute__((aligned(4), section(".data")));
extern char mp_fallback_city_77[11] __attribute__((aligned(4), section(".data")));
extern char mp_fallback_city_78[7] __attribute__((aligned(4), section(".data")));
extern char mp_fallback_city_79[6] __attribute__((aligned(4), section(".data")));

/*
 * Accept successful location ids 40 through 99. On the last reply supply fallback cities 75
 * through 79 if the list is empty, then publish it. Structure is right: pool alloc + binary-heap
 * push (cmp(arr[p],arr[i]) swaps, p never recomputed), 5 fixed entries 0x4B..0x4F with
 * 7/16/11/7/6-byte name copies (memcpy from aligned D_ arrays: copies match).
 */
void mp_cities_receive(ReceiveReply62 *reply) {
    ReceiveLobby66 *lobby = mp_lobby_context;
    ReceiveCityList *list = lobby->locations;
    ReceiveReply62 *item;
    ReceivePage64 *page;

    if (lobby->ignoreReplies != 0) {
        return;
    }
    if (reply->status == 0 && (u32)(reply->id - 0x28) < 0x3C) {
        ReceivePage64 *incoming = &list->page;
        if (incoming->count < list->capacity) {
            {
                ReceivePool63 *pool = list->pool;
                ReceiveReply62 *head = pool->head;
                ReceiveReply62 *entry;
                if (head != 0) {
                    ReceiveReply62 *next = *(ReceiveReply62 **)((u8 *)head + pool->linkOffset);
                    pool->freeCount--;
                    pool->head = next;
                }
                entry = head;
                if (entry != 0) {
                    *entry = *reply;
                    {
                        ReceivePage64 *target = &list->page;
                        s32 i = target->count++;
                        s32 parent;
                        target->entries[i] = entry;
                        if (target->compare != 0) {
                            parent = i / 2;
                            while (i > 0 && (u8)target->compare(target->entries[parent], target->entries[i])) {
                                ReceiveReply62 *swap = target->entries[parent];
                                target->entries[parent] = target->entries[i];
                                target->entries[i] = swap;
                                i = parent;
                            }
                        }
                    }
                }
            }
        }
    }
    if (reply->endOfList != 0) {
        page = &list->page;
        if (page->count == 0 && list->capacity > 0) {
            {
                ReceivePool63 *pool = list->pool;
                ReceiveReply62 *head = pool->head;
                if (head != 0) {
                    ReceiveReply62 *next = *(ReceiveReply62 **)((u8 *)head + pool->linkOffset);
                    pool->freeCount--;
                    pool->head = next;
                }
                item = head;
                if (item != 0) {
                    /* An empty response falls back to the built-in city names. */
                    item->id = 0x4B;
                    memcpy(item->name, mp_fallback_city_75, 7);
                    {
                        ReceivePage64 *target = &list->page;
                        s32 i = target->count++;
                        s32 parent;
                        target->entries[i] = item;
                        if (target->compare != 0) {
                            parent = i / 2;
                            while (i > 0 && (u8)target->compare(target->entries[parent], target->entries[i])) {
                                ReceiveReply62 *swap = target->entries[parent];
                                target->entries[parent] = target->entries[i];
                                target->entries[i] = swap;
                                i = parent;
                            }
                        }
                    }
                }
            }
            {
                ReceivePool63 *pool = list->pool;
                ReceiveReply62 *head = pool->head;
                if (head != 0) {
                    ReceiveReply62 *next = *(ReceiveReply62 **)((u8 *)head + pool->linkOffset);
                    pool->freeCount--;
                    pool->head = next;
                }
                item = head;
                if (item != 0) {
                    item->id = 0x4C;
                    memcpy(item->name, mp_fallback_city_76, 16);
                    {
                        ReceivePage64 *target = &list->page;
                        s32 i = target->count++;
                        s32 parent;
                        target->entries[i] = item;
                        if (target->compare != 0) {
                            parent = i / 2;
                            while (i > 0 && (u8)target->compare(target->entries[parent], target->entries[i])) {
                                ReceiveReply62 *swap = target->entries[parent];
                                target->entries[parent] = target->entries[i];
                                target->entries[i] = swap;
                                i = parent;
                            }
                        }
                    }
                }
            }
            {
                ReceivePool63 *pool = list->pool;
                ReceiveReply62 *head = pool->head;
                if (head != 0) {
                    ReceiveReply62 *next = *(ReceiveReply62 **)((u8 *)head + pool->linkOffset);
                    pool->freeCount--;
                    pool->head = next;
                }
                item = head;
                if (item != 0) {
                    item->id = 0x4D;
                    memcpy(item->name, mp_fallback_city_77, 11);
                    {
                        ReceivePage64 *target = &list->page;
                        s32 i = target->count++;
                        s32 parent;
                        target->entries[i] = item;
                        if (target->compare != 0) {
                            parent = i / 2;
                            while (i > 0 && (u8)target->compare(target->entries[parent], target->entries[i])) {
                                ReceiveReply62 *swap = target->entries[parent];
                                target->entries[parent] = target->entries[i];
                                target->entries[i] = swap;
                                i = parent;
                            }
                        }
                    }
                }
            }
            {
                ReceivePool63 *pool = list->pool;
                ReceiveReply62 *head = pool->head;
                if (head != 0) {
                    ReceiveReply62 *next = *(ReceiveReply62 **)((u8 *)head + pool->linkOffset);
                    pool->freeCount--;
                    pool->head = next;
                }
                item = head;
                if (item != 0) {
                    item->id = 0x4E;
                    memcpy(item->name, mp_fallback_city_78, 7);
                    {
                        ReceivePage64 *target = &list->page;
                        s32 i = target->count++;
                        s32 parent;
                        target->entries[i] = item;
                        if (target->compare != 0) {
                            parent = i / 2;
                            while (i > 0 && (u8)target->compare(target->entries[parent], target->entries[i])) {
                                ReceiveReply62 *swap = target->entries[parent];
                                target->entries[parent] = target->entries[i];
                                target->entries[i] = swap;
                                i = parent;
                            }
                        }
                    }
                }
            }
            {
                ReceivePool63 *pool = list->pool;
                ReceiveReply62 *head = pool->head;
                if (head != 0) {
                    ReceiveReply62 *next = *(ReceiveReply62 **)((u8 *)head + pool->linkOffset);
                    pool->freeCount--;
                    pool->head = next;
                }
                item = head;
                if (item != 0) {
                    item->id = 0x4F;
                    memcpy(item->name, mp_fallback_city_79, 6);
                    {
                        ReceivePage64 *target = &list->page;
                        s32 i = target->count++;
                        s32 parent;
                        target->entries[i] = item;
                        if (target->compare != 0) {
                            parent = i / 2;
                            while (i > 0 && (u8)target->compare(target->entries[parent], target->entries[i])) {
                                ReceiveReply62 *swap = target->entries[parent];
                                target->entries[parent] = target->entries[i];
                                target->entries[i] = swap;
                                i = parent;
                            }
                        }
                    }
                }
            }
        }
        list->available = 1;
        list->revision = list->startedAt;
        list->pending = 0;
    }
}
/* localdecomp:end func_L39_006D7138 */

LINKER_REMNANT("asm/levels", func_L39_006D7810);

/* localdecomp:start func_L39_006D7818 */
__asm__(".extern D_L39_0024D760, 16");

typedef struct {
    u8 pad0[0xC];
    s8 secondaryPending;
} FinishSecondaryState;

/* Clear the city's secondary wait flag unless callbacks are suppressed. */
void mp_cities_finish_secondary(void) {
    struct MpLobbyContext *lobby = (struct MpLobbyContext *)mp_lobby_context;
    FinishSecondaryState *cities = lobby->cities;
    if (lobby->unk_1D[0] == 0) {
        cities->secondaryPending = 0;
    }
}
/* localdecomp:end func_L39_006D7818 */

/* localdecomp:start func_L39_006D7838 */
s32 timer_ticks(void);
long divide_u64(s32, long);
s32 mp_cities_request(void *);

/* Retry a city query older than 15 seconds. Return 0 for a retry, otherwise 1. */
s32 mp_cities_retry(struct MpCitiesRetryCities *cities) {
    s32 result = 1;

    if (cities->unk_00 != 0) {
        s32 now = divide_u64(timer_ticks(), 0x24000);

        if (now - cities->unk_04 >= 0x3A99) {
            cities->unk_00 = 0;
            mp_cities_request(cities);
            result = 0;
        }
    }
    return result;
}
/* localdecomp:end func_L39_006D7838 */

/* localdecomp:start func_L39_006D78B8 */
__asm__(".extern D_L39_0024D760, 16");
s32 placement_new(s32, s32);
s32 mp_lobby_initialize(s32, s32);

/* Construct the lobby in caller storage and install its global pointer. */
void mp_lobby_attach(s32 storage, s32 size) {
    s32 header;
    header = placement_new(0x88, storage);
    mp_lobby_context = (void *)mp_lobby_initialize(header, size);
}
/* localdecomp:end func_L39_006D78B8 */

/* localdecomp:start func_L39_006D78F8 */
__asm__(".extern D_L39_0024D760, 16");
extern void mp_lobby_dispose(void *, s32);

/* from rac4-decomp's func_L00_007731F8 */
/* Clear the active lobby pointer and return its former value. */
s32 mp_lobby_detach(void) {
    struct MpLobbyContext *previous;
    mp_lobby_dispose(mp_lobby_context, 2);
    previous = mp_lobby_context;
    mp_lobby_context = 0;
    return (s32)previous;
}
/* localdecomp:end func_L39_006D78F8 */

/* localdecomp:start func_L39_006D7930 */
typedef struct {
    s8 active;
    s8 pending;
    s32 requestId;
    s32 startedAt;
    s32 timeout;
    s32 error;
    s32 firstError;
    s32 lastUpdate;
    s8 pumping;
    s8 ignoreReplies;
    s32 chatCallback;
    s32 errorCallback;
    s32 remaining;
    s32 cursor;
    void *account;
    void *buddies;
    void *clans;
    void *game;
    void *ignored;
    void *stats;
    void *players;
    void *channels;
    void *connection;
    void *news;
    s8 allocated[13];
    s32 bufferSize;
    s32 buffer;
    s32 gameList;
    s8 hasGameList;
    s32 locations;
    s8 hasLocations;
    s32 disconnectFrames;
    s32 gameDisconnectFrames;
} InitializeLobby;
extern s32 net_menu_callbacks[];
void net_set_reservation_callback(s32);
void mp_lobby_reset(struct MpLobbyResetLobby *);
void *mp_lobby_make_account(u32);
s32 mp_lobby_account_bytes(u32);
void *mp_lobby_make_buddy(u32);
u32 mp_lobby_buddy_bytes(u32);
void *mp_lobby_make_clan(u32);
u32 mp_lobby_clan_bytes(u32);
void *mp_lobby_make_game(u32);
u32 mp_lobby_game_bytes(u32);
void *mp_lobby_make_ladder(u32);
u32 mp_lobby_ladder_bytes(u32);
void *mp_lobby_make_ignore(u32);
u32 mp_lobby_ignore_bytes(u32);
void *mp_lobby_make_player_lookup(u32);
u32 mp_lobby_player_lookup_bytes(u32);
void *mp_lobby_make_channel(u32);
u32 mp_lobby_channel_bytes(u32);
void *mp_lobby_make_connection(u32);
u32 mp_lobby_connection_bytes(u32);
s32 mp_lobby_make_news(s32);
u32 mp_lobby_news_bytes(u32);
void mp_game_list_add_filter_reply();
void mp_game_list_remove_filter_reply();
void mp_ignore_add_reply();
void mp_ignore_remove_reply();
void mp_ladder_position_reply();
void mp_ladder_receive_slot_81();
void mp_account_receive_slot_5();
void mp_account_receive_slot_6();
void mp_account_receive_slot_4();
void mp_account_login_reply();
void mp_account_logout_reply();
void mp_buddies_receive();
void mp_buddies_add_reply();
void mp_buddies_remove_reply();
void mp_clan_refresh_reply();
void mp_clan_create_reply();
void mp_clan_disband_reply();
void mp_clan_transfer_leadership_reply();
void mp_clan_post_message_reply();
void mp_clan_edit_message_reply();
void mp_clan_delete_message_reply();
void mp_clan_challenge_reply();
void mp_clan_answer_challenge_reply();
void mp_clan_revoke_challenge_reply();
void mp_clan_receive_slot_37();
void mp_clan_invite_reply();
void mp_clan_revoke_invite_reply();
void mp_clan_remove_member_reply();
void mp_clan_answer_invite_reply();
void mp_clan_receive_member();
void mp_clan_receive_leader_message();
void mp_clan_receive_message();
void mp_clan_receive_sent_invite();
void mp_clan_receive_invitation();
void mp_clan_receive_rank();
void mp_clan_receive_challenge();
void mp_clan_receive_history();
void mp_clan_name_reply();
void mp_clan_id_reply();
void mp_clan_receive_slot_31();
void mp_game_join_reply();
void mp_game_finish_create();
void mp_game_receive_info();
void mp_game_info_reply();
void mp_game_receive_player();
void mp_game_player_reply();
void mp_game_list_receive();
void mp_ignore_receive();
void mp_ladder_receive_rank();
void mp_cities_receive();
void mp_cities_finish_secondary();
void func_L39_006D8E88();
void mp_lobby_notify_chat();
void mp_lobby_notify_server_error();
void mp_player_lookup_account_reply();
void mp_player_lookup_find_reply();
void mp_player_lookup_name_reply();
void mp_channel_create_reply();
void mp_channel_join_reply();
void mp_channel_receive_player();
void mp_channel_receive_channel();
void mp_channel_filter_reply();
void mp_channel_clear_filter_reply();
void mp_channel_info_reply();
void mp_session_close_reply();
void mp_session_open_reply();
void mp_session_connected();
void mp_session_callback_1();
void mp_session_callback_2();
void mp_session_locale_reply();
void mp_news_text_reply();
void mp_news_receive();
void mp_news_licence_part();
void mp_news_receive_slot_72();
void mp_news_chat_reply();
void mp_news_security_reply();
void mp_lobby_relationship();
void mp_news_receive_slot_73();
void mp_news_receive_slot_74();
void mp_news_receive_slot_75();
void mp_news_receive_slot_79();
void mp_news_receive_slot_80();
void mp_news_receive_transfer();

/*
 * Place the fixed services after the 0x88-byte header. Save the rest for lists, register reply
 * callbacks and reset the session. Return the lobby address.
 */
s32 mp_lobby_initialize(s32 storage, s32 size) {
    InitializeLobby *lobby = (InitializeLobby *)storage;

    lobby->active = 0;
    lobby->pending = 0;
    lobby->requestId = -1;
    lobby->startedAt = 0;
    lobby->timeout = 15000;
    lobby->error = 0;
    lobby->firstError = 0;
    lobby->lastUpdate = 0;
    lobby->pumping = 0;
    lobby->ignoreReplies = 0;
    lobby->chatCallback = 0;
    lobby->errorCallback = 0;
    lobby->remaining = size - 0x88;
    lobby->cursor = storage + 0x88;
    lobby->allocated[0] = 0;
    lobby->allocated[1] = 0;
    lobby->allocated[2] = 0;
    lobby->allocated[3] = 0;
    lobby->allocated[4] = 0;
    lobby->allocated[5] = 0;
    lobby->allocated[6] = 0;
    lobby->allocated[7] = 0;
    lobby->allocated[8] = 0;
    lobby->allocated[9] = 0;
    lobby->allocated[10] = 0;
    lobby->allocated[11] = 0;
    lobby->allocated[12] = 0;
    lobby->gameList = 0;
    lobby->hasGameList = 0;
    lobby->locations = 0;
    lobby->hasLocations = 0;
    lobby->disconnectFrames = 0;
    lobby->gameDisconnectFrames = 0;
    lobby->account = mp_lobby_make_account(lobby->cursor);
    lobby->remaining -= mp_lobby_account_bytes(lobby->cursor);
    lobby->cursor += mp_lobby_account_bytes(lobby->cursor);
    lobby->buddies = mp_lobby_make_buddy(lobby->cursor);
    lobby->remaining -= mp_lobby_buddy_bytes(lobby->cursor);
    lobby->cursor += mp_lobby_buddy_bytes(lobby->cursor);
    lobby->clans = mp_lobby_make_clan(lobby->cursor);
    lobby->remaining -= mp_lobby_clan_bytes(lobby->cursor);
    lobby->cursor += mp_lobby_clan_bytes(lobby->cursor);
    lobby->game = mp_lobby_make_game(lobby->cursor);
    lobby->remaining -= mp_lobby_game_bytes(lobby->cursor);
    lobby->cursor += mp_lobby_game_bytes(lobby->cursor);
    lobby->stats = mp_lobby_make_ladder(lobby->cursor);
    lobby->remaining -= mp_lobby_ladder_bytes(lobby->cursor);
    lobby->cursor += mp_lobby_ladder_bytes(lobby->cursor);
    lobby->ignored = mp_lobby_make_ignore(lobby->cursor);
    lobby->remaining -= mp_lobby_ignore_bytes(lobby->cursor);
    lobby->cursor += mp_lobby_ignore_bytes(lobby->cursor);
    lobby->players = mp_lobby_make_player_lookup(lobby->cursor);
    lobby->remaining -= mp_lobby_player_lookup_bytes(lobby->cursor);
    lobby->cursor += mp_lobby_player_lookup_bytes(lobby->cursor);
    lobby->channels = mp_lobby_make_channel(lobby->cursor);
    lobby->remaining -= mp_lobby_channel_bytes(lobby->cursor);
    lobby->cursor += mp_lobby_channel_bytes(lobby->cursor);
    lobby->connection = mp_lobby_make_connection(lobby->cursor);
    lobby->remaining -= mp_lobby_connection_bytes(lobby->cursor);
    lobby->cursor += mp_lobby_connection_bytes(lobby->cursor);
    lobby->news = (void *)mp_lobby_make_news(lobby->cursor);
    lobby->remaining -= mp_lobby_news_bytes(lobby->cursor);
    lobby->cursor += mp_lobby_news_bytes(lobby->cursor);
    lobby->bufferSize = lobby->remaining;
    lobby->buffer = lobby->cursor;
    /* Each index selects a lobby reply or notification handler. */
    net_menu_callbacks[4] = (s32)mp_account_receive_slot_4;
    net_menu_callbacks[5] = (s32)mp_account_receive_slot_5;
    net_menu_callbacks[6] = (s32)mp_account_receive_slot_6;
    net_menu_callbacks[7] = (s32)mp_player_lookup_name_reply;
    net_menu_callbacks[8] = (s32)mp_account_login_reply;
    net_menu_callbacks[9] = (s32)mp_account_logout_reply;
    net_menu_callbacks[10] = (s32)mp_buddies_add_reply;
    net_menu_callbacks[11] = (s32)mp_buddies_receive;
    net_menu_callbacks[12] = (s32)mp_buddies_remove_reply;
    net_menu_callbacks[13] = (s32)mp_lobby_notify_chat;
    net_menu_callbacks[14] = (s32)mp_clan_name_reply;
    net_menu_callbacks[15] = (s32)mp_clan_id_reply;
    net_menu_callbacks[16] = (s32)mp_clan_create_reply;
    net_menu_callbacks[17] = (s32)mp_clan_disband_reply;
    net_menu_callbacks[18] = (s32)mp_clan_transfer_leadership_reply;
    net_menu_callbacks[19] = (s32)mp_clan_receive_leader_message;
    net_menu_callbacks[22] = (s32)mp_clan_refresh_reply;
    net_menu_callbacks[23] = (s32)mp_clan_receive_invitation;
    net_menu_callbacks[24] = (s32)mp_clan_receive_member;
    net_menu_callbacks[25] = (s32)mp_clan_receive_message;
    net_menu_callbacks[26] = (s32)mp_clan_receive_sent_invite;
    net_menu_callbacks[27] = (s32)mp_clan_receive_rank;
    net_menu_callbacks[20] = (s32)mp_clan_receive_challenge;
    net_menu_callbacks[21] = (s32)mp_clan_receive_history;
    net_menu_callbacks[28] = (s32)mp_clan_invite_reply;
    net_menu_callbacks[29] = (s32)mp_clan_answer_invite_reply;
    net_menu_callbacks[30] = (s32)mp_clan_revoke_invite_reply;
    net_menu_callbacks[32] = (s32)mp_clan_remove_member_reply;
    net_menu_callbacks[31] = (s32)mp_clan_receive_slot_31;
    net_menu_callbacks[33] = (s32)mp_clan_post_message_reply;
    net_menu_callbacks[34] = (s32)mp_clan_challenge_reply;
    net_menu_callbacks[35] = (s32)mp_clan_revoke_challenge_reply;
    net_menu_callbacks[36] = (s32)mp_clan_answer_challenge_reply;
    net_menu_callbacks[37] = (s32)mp_clan_receive_slot_37;
    net_menu_callbacks[38] = (s32)mp_clan_edit_message_reply;
    net_menu_callbacks[39] = (s32)mp_clan_delete_message_reply;
    net_menu_callbacks[40] = (s32)mp_lobby_notify_server_error;
    net_menu_callbacks[41] = (s32)mp_game_info_reply;
    net_menu_callbacks[42] = (s32)mp_game_player_reply;
    net_menu_callbacks[0] = (s32)mp_game_finish_create;
    net_menu_callbacks[43] = (s32)mp_game_join_reply;
    net_menu_callbacks[44] = (s32)mp_game_list_remove_filter_reply;
    net_menu_callbacks[45] = (s32)mp_game_list_receive;
    net_menu_callbacks[46] = (s32)mp_game_list_add_filter_reply;
    net_menu_callbacks[47] = (s32)mp_game_receive_info;
    net_menu_callbacks[48] = (s32)mp_game_receive_player;
    net_menu_callbacks[49] = (s32)mp_ignore_add_reply;
    net_menu_callbacks[50] = (s32)mp_ignore_receive;
    net_menu_callbacks[51] = (s32)mp_ignore_remove_reply;
    net_menu_callbacks[52] = (s32)mp_ladder_receive_rank;
    net_menu_callbacks[53] = (s32)mp_cities_receive;
    net_menu_callbacks[54] = (s32)mp_cities_finish_secondary;
    net_menu_callbacks[55] = (s32)func_L39_006D8E88;
    net_menu_callbacks[56] = (s32)mp_player_lookup_account_reply;
    net_menu_callbacks[57] = (s32)mp_player_lookup_find_reply;
    net_menu_callbacks[58] = (s32)mp_channel_clear_filter_reply;
    net_menu_callbacks[59] = (s32)mp_channel_create_reply;
    net_menu_callbacks[60] = (s32)mp_channel_info_reply;
    net_menu_callbacks[61] = (s32)mp_channel_join_reply;
    net_menu_callbacks[62] = (s32)mp_channel_receive_player;
    net_menu_callbacks[63] = (s32)mp_channel_receive_channel;
    net_menu_callbacks[64] = (s32)mp_channel_filter_reply;
    net_menu_callbacks[65] = (s32)mp_session_open_reply;
    net_menu_callbacks[66] = (s32)mp_session_close_reply;
    net_menu_callbacks[3] = (s32)mp_session_connected;
    net_menu_callbacks[1] = (s32)mp_session_callback_1;
    net_menu_callbacks[2] = (s32)mp_session_callback_2;
    net_menu_callbacks[77] = (s32)mp_session_locale_reply;
    net_menu_callbacks[67] = (s32)mp_news_chat_reply;
    net_menu_callbacks[68] = (s32)mp_news_security_reply;
    net_menu_callbacks[69] = (s32)mp_news_text_reply;
    net_menu_callbacks[70] = (s32)mp_news_receive;
    net_menu_callbacks[71] = (s32)mp_news_licence_part;
    net_menu_callbacks[72] = (s32)mp_news_receive_slot_72;
    net_menu_callbacks[73] = (s32)mp_news_receive_slot_73;
    net_menu_callbacks[74] = (s32)mp_news_receive_slot_74;
    net_menu_callbacks[75] = (s32)mp_news_receive_slot_75;
    net_menu_callbacks[76] = (s32)mp_news_receive_transfer;
    net_menu_callbacks[78] = (s32)mp_ladder_position_reply;
    net_menu_callbacks[79] = (s32)mp_news_receive_slot_79;
    net_menu_callbacks[80] = (s32)mp_news_receive_slot_80;
    net_menu_callbacks[81] = (s32)mp_ladder_receive_slot_81;
    net_set_reservation_callback((s32)mp_lobby_relationship);
    mp_lobby_reset(lobby);
    return (s32)lobby;
}
/* localdecomp:end func_L39_006D7930 */

/* localdecomp:start func_L39_006D8060 */
void mp_memset(s32 *, s32, s32);
void net_set_reservation_callback(s32);
void mp_lobby_release_lists(void *);
void vendor_upgrade_step_empty(void *);

/* Unregister callbacks and release list storage. Bit zero of flags also frees the lobby object. */
void mp_lobby_dispose(void *lobby, s32 flags) {
    mp_memset(net_menu_callbacks, 0, 0x148);
    net_set_reservation_callback(0);
    mp_lobby_release_lists(lobby);
    if (flags & 1) {
        vendor_upgrade_step_empty(lobby);
    }
}
/* localdecomp:end func_L39_006D8060 */

/* localdecomp:start func_L39_006D80C8 */
void net_set_request_status(s32);

typedef struct {
    /* 0x00 */ u8 pad00[0x10];
    /* 0x10 */ s32 error;
    /* 0x14 */ s32 firstError;
    /* 0x18 */ s32 lastError;
} ClearErrorsLobby;

/* mp_lobby_clear_errors: (lobby) Clear the current and first lobby errors and reset the network
 * result. */
void mp_lobby_clear_errors(lobby)
ClearErrorsLobby *lobby;
{
    lobby->error = 0;
    lobby->firstError = 0;
    lobby->lastError = 0;
    net_set_request_status(0);
}
/* localdecomp:end func_L39_006D80C8 */

/* localdecomp:start func_L39_006D80F8 */
void mp_account_reset(s32);
void mp_buddies_reset(s32);
void mp_clan_reset(s32);
void mp_game_reset(s32);
void mp_game_list_reset(s32);
void mp_ignore_reset(s32);
void mp_ladder_reset(s32);
void mp_cities_reset(s32);
void mp_lobby_clear_errors();
void mp_player_lookup_reset(s32);
void mp_channel_reset(s32);
void mp_session_reset(s32);
void mp_news_reset(s32);

/* Reset session state in every service, including the optional game and city lists. */
void mp_lobby_reset(struct MpLobbyResetLobby *lobby) {
    s32 gameList;
    s32 cities;

    mp_lobby_clear_errors();
    mp_account_reset((lobby->account));
    mp_buddies_reset((lobby->buddies));
    mp_clan_reset((lobby->clan));
    gameList = lobby->game_list;
    if (gameList != 0) {
        mp_game_list_reset(gameList);
    }
    mp_game_reset((lobby->game));
    mp_ignore_reset((lobby->unk_40));
    mp_ladder_reset((lobby->unk_44));
    cities = lobby->cities;
    if (cities != 0) {
        mp_cities_reset(cities);
    }
    mp_player_lookup_reset((lobby->unk_48));
    mp_channel_reset((lobby->channels));
    mp_session_reset((lobby->connection));
    mp_news_reset((lobby->unk_54));
}
/* localdecomp:end func_L39_006D80F8 */

/* localdecomp:start func_L39_006D8198 */
s32 placement_new(s32, s32);
s32 mp_cities_initialize(s32, s32, s32);
s32 mp_cities_bytes(s32, s32);

/* Reserve city list storage once. Return the initialized or existing city list address. */
s32 mp_lobby_reserve_cities(struct MpLobbyReserveRecord *lobby, s32 capacity) {
    s32 bytes;

    if ((lobby->unk_7C) == 0) {
        bytes = mp_cities_bytes((lobby->memory), capacity);
        lobby->unk_78 = mp_cities_initialize(placement_new(0x28, (lobby->memory)), bytes, capacity);
        lobby->unk_28 = (s32) ((lobby->unk_28) - bytes);
        lobby->memory = (s32) ((lobby->memory) + bytes);
        lobby->unk_7C = 1U;
    }
    return (lobby->unk_78);
}
/* localdecomp:end func_L39_006D8198 */

/* localdecomp:start func_L39_006D8228 */
s32 placement_new(s32, s32);
s32 mp_game_list_initialize(s32, s32, s32);
s32 mp_game_list_bytes(s32, s32);

/*
 * Reserve game list and filter storage once. Return the initialized or existing game list address.
 */
s32 mp_lobby_reserve_games(struct MpLobbyReserveRecord *lobby, s32 capacity) {
    s32 bytes;

    if ((lobby->unk_74) == 0) {
        bytes = mp_game_list_bytes((lobby->memory), capacity);
        lobby->unk_70 = mp_game_list_initialize(placement_new(0x4C, (lobby->memory)), bytes, capacity);
        lobby->unk_28 = (s32) ((lobby->unk_28) - bytes);
        lobby->memory = (s32) ((lobby->memory) + bytes);
        lobby->unk_74 = 1U;
    }
    return (lobby->unk_70);
}
/* localdecomp:end func_L39_006D8228 */

/* localdecomp:start func_L39_006D82B8 */
s32 mp_news_bytes(s32);
void mp_news_setup(s32, s32, s32, s32);

/* Reserve space once for news and advance the lobby buffer by the aligned allocation size. */
void mp_lobby_reserve_news(struct MpLobbyReserveRecord *lobby, s32 capacity) {
    s32 bytes;

    if ((lobby->unk_58) == 0) {
        bytes = mp_news_bytes((lobby->memory));
        mp_news_setup((lobby->service_54), (lobby->memory), bytes, capacity);
        lobby->unk_58 = 1U;
        lobby->unk_28 = (s32) ((lobby->unk_28) - bytes);
        lobby->memory = (s32) ((lobby->memory) + bytes);
    }
}
/* localdecomp:end func_L39_006D82B8 */

/* localdecomp:start func_L39_006D8338 */
s32 mp_buddies_storage_bytes(s32);
void mp_buddies_setup(s32, s32, s32, s32);

/* Reserve space once for buddies and advance the lobby buffer by the aligned allocation size. */
void mp_lobby_reserve_buddies(struct MpLobbyReserveRecord *lobby, s32 capacity) {
    s32 bytes;

    if ((lobby->unk_59) == 0) {
        bytes = mp_buddies_storage_bytes((lobby->memory));
        mp_buddies_setup((lobby->service_34), (lobby->memory), bytes, capacity);
        lobby->unk_59 = 1U;
        lobby->unk_28 = (s32) ((lobby->unk_28) - bytes);
        lobby->memory = (s32) ((lobby->memory) + bytes);
    }
}
/* localdecomp:end func_L39_006D8338 */

/* localdecomp:start func_L39_006D83B8 */
s32 mp_ignore_bytes(u32, s32);
void mp_ignore_setup(s32, s32, s32, s32);

/* Reserve space once for ignore and advance the lobby buffer by the aligned allocation size. */
void mp_lobby_reserve_ignore(struct MpLobbyReserveRecord *lobby, s32 capacity) {
    s32 bytes;

    if ((lobby->unk_61) == 0) {
        bytes = ((s32 (*)(s32))mp_ignore_bytes)((lobby->memory));
        mp_ignore_setup((lobby->service_40), (lobby->memory), bytes, capacity);
        lobby->unk_61 = 1U;
        lobby->unk_28 = (s32) ((lobby->unk_28) - bytes);
        lobby->memory = (s32) ((lobby->memory) + bytes);
    }
}
/* localdecomp:end func_L39_006D83B8 */

/* localdecomp:start func_L39_006D8438 */
s32 mp_ladder_bytes(u32, s32);
void mp_ladder_setup(s32, s32, s32, s32);

/* Reserve space once for ranks and advance the lobby buffer by the aligned allocation size. */
void mp_lobby_reserve_ranks(struct MpLobbyReserveRecord *lobby, s32 capacity) {
    s32 bytes;

    if ((lobby->unk_62) == 0) {
        bytes = ((s32 (*)(s32))mp_ladder_bytes)((lobby->memory));
        mp_ladder_setup((lobby->service_44), (lobby->memory), bytes, capacity);
        lobby->unk_62 = 1U;
        lobby->unk_28 = (s32) ((lobby->unk_28) - bytes);
        lobby->memory = (s32) ((lobby->memory) + bytes);
    }
}
/* localdecomp:end func_L39_006D8438 */

/* localdecomp:start func_L39_006D84B8 */
s32 mp_clan_member_bytes(s32);
void mp_clan_member_setup(s32, s32, s32, s32);

/*
 * Reserve space once for clan members and advance the lobby buffer by the aligned allocation size.
 */
void mp_lobby_reserve_clan_members(struct MpLobbyReserveRecord *lobby, s32 capacity) {
    s32 bytes;

    if ((lobby->unk_5A) == 0) {
        bytes = mp_clan_member_bytes((lobby->memory));
        mp_clan_member_setup((lobby->service_38), (lobby->memory), bytes, capacity);
        lobby->unk_5A = 1U;
        lobby->unk_28 = (s32) ((lobby->unk_28) - bytes);
        lobby->memory = (s32) ((lobby->memory) + bytes);
    }
}
/* localdecomp:end func_L39_006D84B8 */

/* localdecomp:start func_L39_006D8538 */
s32 mp_clan_message_bytes(s32);
void mp_clan_message_setup(s32, s32, s32, s32);

/*
 * Reserve space once for clan messages and advance the lobby buffer by the aligned allocation
 * size.
 */
void mp_lobby_reserve_clan_messages(struct MpLobbyReserveRecord *lobby, s32 capacity) {
    s32 bytes;

    if ((lobby->unk_5B) == 0) {
        bytes = mp_clan_message_bytes((lobby->memory));
        mp_clan_message_setup((lobby->service_38), (lobby->memory), bytes, capacity);
        lobby->unk_5B = 1U;
        lobby->unk_28 = (s32) ((lobby->unk_28) - bytes);
        lobby->memory = (s32) ((lobby->memory) + bytes);
    }
}
/* localdecomp:end func_L39_006D8538 */

/* localdecomp:start func_L39_006D85B8 */
s32 mp_clan_sent_invite_bytes(s32);
void mp_clan_sent_invite_setup(s32, s32, s32, s32);

/*
 * Reserve space once for outgoing invitations and advance the lobby buffer by the aligned
 * allocation size.
 */
void mp_lobby_reserve_outgoing_invitations(struct MpLobbyReserveRecord *lobby, s32 capacity) {
    s32 bytes;

    if ((lobby->unk_5C) == 0) {
        bytes = mp_clan_sent_invite_bytes((lobby->memory));
        mp_clan_sent_invite_setup((lobby->service_38), (lobby->memory), bytes, capacity);
        lobby->unk_5C = 1U;
        lobby->unk_28 = (s32) ((lobby->unk_28) - bytes);
        lobby->memory = (s32) ((lobby->memory) + bytes);
    }
}
/* localdecomp:end func_L39_006D85B8 */

/* localdecomp:start func_L39_006D8638 */
s32 mp_clan_incoming_invite_bytes(s32);
void mp_clan_incoming_invite_setup(s32, s32, s32, s32);

/*
 * Reserve space once for incoming invitations and advance the lobby buffer by the aligned
 * allocation size.
 */
void mp_lobby_reserve_incoming_invitations(struct MpLobbyReserveRecord *lobby, s32 capacity) {
    s32 bytes;

    if ((lobby->unk_5D) == 0) {
        bytes = mp_clan_incoming_invite_bytes((lobby->memory));
        mp_clan_incoming_invite_setup((lobby->service_38), (lobby->memory), bytes, capacity);
        lobby->unk_5D = 1U;
        lobby->unk_28 = (s32) ((lobby->unk_28) - bytes);
        lobby->memory = (s32) ((lobby->memory) + bytes);
    }
}
/* localdecomp:end func_L39_006D8638 */

/* localdecomp:start func_L39_006D86B8 */
s32 mp_clan_ladder_bytes(s32);
void mp_clan_ladder_setup(s32, s32, s32, s32);

/* Reserve space once for clan ranks and advance the lobby buffer by the aligned allocation size. */
void mp_lobby_reserve_clan_ranks(struct MpLobbyReserveRecord *lobby, s32 capacity) {
    s32 bytes;

    if ((lobby->unk_5E) == 0) {
        bytes = mp_clan_ladder_bytes((lobby->memory));
        mp_clan_ladder_setup((lobby->service_38), (lobby->memory), bytes, capacity);
        lobby->unk_5E = 1U;
        lobby->unk_28 = (s32) ((lobby->unk_28) - bytes);
        lobby->memory = (s32) ((lobby->memory) + bytes);
    }
}
/* localdecomp:end func_L39_006D86B8 */

/* localdecomp:start func_L39_006D8738 */
s32 mp_clan_challenge_bytes(s32);
void mp_clan_challenge_setup(s32, s32, s32, s32);

/* Reserve space once for challenges and advance the lobby buffer by the aligned allocation size. */
void mp_lobby_reserve_challenges(struct MpLobbyReserveRecord *lobby, s32 capacity) {
    s32 bytes;

    if ((lobby->unk_5F) == 0) {
        bytes = mp_clan_challenge_bytes((lobby->memory));
        mp_clan_challenge_setup((lobby->service_38), (lobby->memory), bytes, capacity);
        lobby->unk_5F = 1U;
        lobby->unk_28 = (s32) ((lobby->unk_28) - bytes);
        lobby->memory = (s32) ((lobby->memory) + bytes);
    }
}
/* localdecomp:end func_L39_006D8738 */

/* localdecomp:start func_L39_006D87B8 */
s32 mp_clan_history_bytes(s32);
void mp_clan_history_setup(s32, s32, s32, s32);

/*
 * Reserve space once for challenge history and advance the lobby buffer by the aligned allocation
 * size.
 */
void mp_lobby_reserve_challenge_history(struct MpLobbyReserveRecord *lobby, s32 capacity) {
    s32 bytes;

    if ((lobby->unk_60) == 0) {
        bytes = mp_clan_history_bytes((lobby->memory));
        mp_clan_history_setup((lobby->service_38), (lobby->memory), bytes, capacity);
        lobby->unk_60 = 1U;
        lobby->unk_28 = (s32) ((lobby->unk_28) - bytes);
        lobby->memory = (s32) ((lobby->memory) + bytes);
    }
}
/* localdecomp:end func_L39_006D87B8 */

/* localdecomp:start func_L39_006D8838 */
s32 mp_channel_player_bytes(s32);
void mp_channel_setup_players(s32, s32, s32, s32);

/*
 * Reserve space once for channel players and advance the lobby buffer by the aligned allocation
 * size.
 */
void mp_lobby_reserve_channel_players(struct MpLobbyReserveRecord *lobby, s32 capacity) {
    s32 bytes;

    if ((lobby->unk_63) == 0) {
        bytes = mp_channel_player_bytes((lobby->memory));
        mp_channel_setup_players((lobby->channels), (lobby->memory), bytes, capacity);
        lobby->unk_63 = 1U;
        lobby->unk_28 = (s32) ((lobby->unk_28) - bytes);
        lobby->memory = (s32) ((lobby->memory) + bytes);
    }
}
/* localdecomp:end func_L39_006D8838 */

/* localdecomp:start func_L39_006D88B8 */
s32 mp_channel_list_bytes(s32);
void mp_channel_setup_list(s32, s32, s32, s32);

/* Reserve space once for channels and advance the lobby buffer by the aligned allocation size. */
void mp_lobby_reserve_channels(struct MpLobbyReserveRecord *lobby, s32 capacity) {
    s32 bytes;

    if ((lobby->unk_64) == 0) {
        bytes = mp_channel_list_bytes((lobby->memory));
        mp_channel_setup_list((lobby->channels), (lobby->memory), bytes, capacity);
        lobby->unk_64 = 1U;
        lobby->unk_28 = (s32) ((lobby->unk_28) - bytes);
        lobby->memory = (s32) ((lobby->memory) + bytes);
    }
}
/* localdecomp:end func_L39_006D88B8 */

/* localdecomp:start func_L39_006D8938 */
typedef struct {
    char _p0[0x28];
    s32 remaining;
    s32 cursor;
    char _p30[0x4];
    u8 *buddies;
    u8 *clans;
    char _p3C[0x4];
    u8 *ignored;
    u8 *stats;
    char _p48[0x4];
    u8 *channels;
    char _p50[0x4];
    u8 *news;
    u8 hasNews;
    u8 hasBuddies;
    u8 hasMembers;
    u8 hasMessages;
    u8 hasOutgoing;
    u8 hasInvites;
    u8 hasRanks;
    u8 hasChallenges;
    u8 hasHistory;
    u8 hasIgnored;
    u8 hasStats;
    u8 hasPlayers;
    u8 hasChannels;
    char _p65[0x3];
    s32 bufferSize;
    s32 buffer;
    void *gameList;
    u8 hasGameList;
    char _p75[0x3];
    void *locations;
    u8 hasLocations;
} ReleaseListsLobby;

void vendor_upgrade_step_empty(void *);

/*
 * Disable each allocated list, release standalone game and city lists and rewind the buffer to the
 * end of the fixed services.
 */
void mp_lobby_release_lists(void *context) {
    ReleaseListsLobby *lobby = (ReleaseListsLobby *)context;

    if (lobby->hasNews) {
        lobby->news[0x2F88] = 0;
        lobby->hasNews = 0;
    }
    if (lobby->hasBuddies) {
        lobby->buddies[0x0] = 0;
        lobby->hasBuddies = 0;
    }
    if (lobby->hasMembers) {
        lobby->clans[0x3B4] = 0;
        lobby->hasMembers = 0;
    }
    if (lobby->hasMessages) {
        lobby->clans[0x3EC] = 0;
        lobby->hasMessages = 0;
    }
    if (lobby->hasOutgoing) {
        lobby->clans[0x424] = 0;
        lobby->hasOutgoing = 0;
    }
    if (lobby->hasInvites) {
        lobby->clans[0x45C] = 0;
        lobby->hasInvites = 0;
    }
    if (lobby->hasRanks) {
        lobby->clans[0x49C] = 0;
        lobby->hasRanks = 0;
    }
    if (lobby->hasChallenges) {
        lobby->clans[0x4DC] = 0;
        lobby->hasChallenges = 0;
    }
    if (lobby->hasHistory) {
        lobby->clans[0x515] = 0;
        lobby->hasHistory = 0;
    }
    if (lobby->hasIgnored) {
        lobby->ignored[0x0] = 0;
        lobby->hasIgnored = 0;
    }
    if (lobby->hasPlayers) {
        lobby->channels[0x15C] = 0;
        lobby->hasPlayers = 0;
    }
    if (lobby->hasChannels) {
        lobby->channels[0x198] = 0;
        lobby->hasChannels = 0;
    }
    if (lobby->hasStats) {
        lobby->stats[0x0] = 0;
        lobby->hasStats = 0;
    }
    if (lobby->hasGameList) {
        vendor_upgrade_step_empty(lobby->gameList);
        lobby->gameList = 0;
        lobby->hasGameList = 0;
    }
    if (lobby->hasLocations) {
        vendor_upgrade_step_empty(lobby->locations);
        lobby->locations = 0;
        lobby->hasLocations = 0;
    }
    lobby->cursor = lobby->buffer;
    lobby->remaining = lobby->bufferSize;
}
/* localdecomp:end func_L39_006D8938 */

/* localdecomp:start func_L39_006D8AD8 */
extern s32 net_get_request_status(void);
extern s32 timer_ticks(void);
extern long divide_u64(s32, long);

/*
 * Return 0 for a network error or expired request, recording the first error as well as the
 * current one. Return 1 otherwise.
 */
s32 net_request_check_timeout(struct NetRequestCheckRecord *request) {
    s32 result = 1;
    s32 error;
    s32 elapsed;

    if (net_get_request_status() != 0) {
        error = 8;
    } else {
        if (request->unk_01 == 0) {
            goto done;
        }
        if (request->unk_08 == 0) {
            goto done;
        }
        if (request->unk_0C <= 0) {
            goto done;
        }
        elapsed = (s32)divide_u64(timer_ticks(), 0x24000) - request->unk_08;
        if (request->unk_0C < elapsed) {
            /* Error 2 is a timeout. Error 8 indicates transport failure. */
            error = 2;
        } else {
            goto done;
        }
    }
    request->error_10 = error;
    if (request->error_14 == 0) {
        request->error_14 = error;
    }
    result = 0;
done:
    return result;
}
/* localdecomp:end func_L39_006D8AD8 */

/* localdecomp:start func_L39_006D8B88 */
s32 net_get_request_status(void);
s32 net_session_is_open(void);
s32 net_get_world_id(void);
s32 mp_news_retry(void *);
s32 mp_buddies_retry(void *);
s32 mp_clan_retry_lists(void *);
s32 mp_ignore_retry(struct MpIgnoreRetryList *);
s32 mp_ladder_retry(struct MpStatsRefreshPlayersStats *);
s32 mp_cities_retry(struct MpCitiesRetryCities *);
s32 mp_game_list_poll(struct MpGameListRecord *);
s32 mp_game_poll(void *);
s32 mp_channel_poll(void *);

typedef struct UpdateLobby {
    u8 pad0[0x10];
    s32 error;
    s32 firstError;
    u8 pad18[0x34 - 0x18];
    void *buddies;
    void *clans;
    void *game;
    void *ignored;
    void *stats;
    u8 pad48[0x4C - 0x48];
    void *channels;
    u8 pad50[0x54 - 0x50];
    void *news;
    u8 pad58[0x70 - 0x58];
    void *gameList;
    u8 hasGameList;
    u8 pad75[0x78 - 0x75];
    void *locations;
    u8 pad7C[0x80 - 0x7C];
    s32 disconnectFrames;
    s32 gameDisconnectFrames;
} UpdateLobby;

/*
 * Check for sustained disconnects and poll the active lists, game and channel services. Return 0
 * when offline or a checked update fails, otherwise 1.
 */
s32 mp_lobby_update(UpdateLobby *lobby)
{
    s32 success;
    success = 1;
    if (mp_network_state->active == 0) {
        return 0;
    }
    if (net_get_request_status() != 0) {
        lobby->error = 8;
        if (lobby->firstError == 0) {
            lobby->firstError = 8;
        }
        success = 0;
    }
    if (mp_network_state->error != 0) {
        lobby->disconnectFrames++;
    } else {
        lobby->disconnectFrames = 0;
    }
    /* Allow 60 updates before reporting a persistent disconnect. */
    if (lobby->disconnectFrames > 0x3C) {
        lobby->error = 8;
        if (lobby->firstError == 0) {
            lobby->firstError = 8;
        }
        success = 0;
    }
    if (net_session_is_open() != 0) {
        if (mp_network_state->update_status != 0) {
            lobby->gameDisconnectFrames++;
        } else {
            lobby->gameDisconnectFrames = 0;
        }
        if (lobby->gameDisconnectFrames > 0x3C) {
            lobby->error = 8;
            if (lobby->firstError == 0) {
                lobby->firstError = 8;
            }
            success = 0;
        }
    }
    if (lobby->news != 0) {
        mp_news_retry(lobby->news);
    }
    if (lobby->buddies != 0) {
        mp_buddies_retry(lobby->buddies);
    }
    if (lobby->clans != 0) {
        mp_clan_retry_lists(lobby->clans);
    }
    if (lobby->ignored != 0) {
        mp_ignore_retry(lobby->ignored);
    }
    if (lobby->stats != 0) {
        mp_ladder_retry(lobby->stats);
    }
    if (lobby->locations != 0) {
        mp_cities_retry(lobby->locations);
    }
    if (success != 0) {
        if (lobby->hasGameList) {
            success = mp_game_list_poll(lobby->gameList);
        }
        if (success != 0) {
            if (lobby->game != 0 && ~net_get_world_id() != 0) {
                success = mp_game_poll(lobby->game);
            }
            if (success != 0 && lobby->channels != 0) {
                success = mp_channel_poll(lobby->channels);
            }
        }
    }
    return success;
}
/* localdecomp:end func_L39_006D8B88 */

/* localdecomp:start func_L39_006D8D80 */
extern u8 net_forward_chat_line_callback[];
extern u8 net_forward_server_error_callback[];
extern u8 net_world_id_changed_callback[];

s32 medius_initialize(void *, void *);
void net_set_request_status(s32);
s32 net_get_request_status(void);
void net_setup_world(s32);
void net_set_world_id(s32);

/*
 * Initialize the lobby transport, mark the network active and clear the world id. Return 1 on
 * success, 0 on transport failure.
 */
s32 mp_lobby_start(struct MpLobbyStartLobby *lobby) {
    s32 callbacks[16];
    struct MpNetworkState *network;
    s32 firstError;

    callbacks[0] = (s32)net_forward_chat_line_callback;
    callbacks[4] = 0;
    callbacks[6] = (s32)net_forward_server_error_callback;
    callbacks[8] = (s32)net_world_id_changed_callback;
    net_set_request_status(medius_initialize(callbacks, &callbacks[12]));
    if (net_get_request_status() != 0) {
        firstError = lobby->first_error;
        lobby->unk_10 = 5;
        if (firstError == 0) {
            lobby->first_error = 5;
        }
        return 0;
    }
    network = mp_network_state;
    network->update_lobby = 0;
    network->real_time = 0;
    network->active = 1;
    net_setup_world(1);
    net_set_world_id(-1);
    return 1;
}
/* localdecomp:end func_L39_006D8D80 */

/* localdecomp:start func_L39_006D8E30 */
typedef struct {
    u8 pad0[0x9D];
    u8 connected;
} StopRecord;
typedef struct {
    u8 pad0[0x50];
    StopRecord *connection;
} StopLobby;
extern u8 mp_lobby_online[];
s32 net_world_shutdown_stub(void);
void medius_shutdown(void);
void mp_session_disconnect(void *);

/* Clear the online flag, close any active session and shut down the transport. Return 1. */
s32 mp_lobby_stop(StopLobby *lobby) {
    mp_lobby_online[0] = 0;
    net_world_shutdown_stub();
    if (lobby->connection->connected) {
        mp_session_disconnect(lobby->connection);
    }
    medius_shutdown();
    return 1;
}
/* localdecomp:end func_L39_006D8E30 */
