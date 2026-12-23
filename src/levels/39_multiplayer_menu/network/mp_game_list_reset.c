#include "common.h"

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
/* mp_game_list_reset: (gameList) Cancel list and filter waits, disable auto refresh and reset
 * timestamps and the ten-second interval. */
void func_L39_006D5208(s32 gameList) {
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
extern s32 func_L39_006E16A0(s32, s32, s32, s32);
/* align_006D5238: (address, alignment) Return the next aligned address, keeping an aligned one
 * unchanged. */
static __inline__ u32 align_006D5238(u32 address, u32 alignment) {
    u32 result = address % alignment;
    if (result != 0) {
        address += alignment - result;
    }
    return address;
}
/* mp_game_list_bytes: (base, capacity) Return the size of the header, aligned pool and both
 * pages of record pointers. */
s32 func_L39_006D5238(s32 base, s32 capacity) {
    u32 cursor = align_006D5238(base + 0x4C, 4);
    cursor += func_L39_006E16A0(cursor, capacity * 2, 0x190, 4);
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
    u16 messageId;
    u8 pad2[0x26];
    s32 field;
    s32 comparison;
    s32 value;
} AddFilterRequest;
__asm__(".extern D_L39_0024D760, 16");
extern void *D_L39_0024D760;
extern u16 D_L39_00249CE8[];
extern u8 D_00197BC8[];
extern u8 D_001A5CD0[];
s32 func_001206F4(void *, s32);
s32 func_0012DCB0(void);
long func_00130760(s32, long);
s32 func_0017F1D8(void *, void *, s32);
void func_001961E8(s32);
s32 func_001961F8(void);
void func_00195410(void);
s32 func_L39_006D8AD8(u8 *);

/* mp_game_list_add_filter: (list, field, comparison, value) Send a field comparison and wait
 * for the filter reply. Return 1 on success, 0 on error or timeout. */
s32 func_L39_006D52D0(AddFilterState *list, s32 field, s32 comparison, s32 value) {
    AddFilterRequest request;
    AddFilterLobby *lobby;
    u8 *network;
    s32 success;

    lobby = D_L39_0024D760;
    request.messageId = D_L39_00249CE8[0];
    func_001206F4((u8 *)&request + 0x15, lobby->connection);
    request.field = field;
    request.comparison = comparison;
    request.value = value;
    list->addPending = 1;
    lobby->pending = 1;
    success = 1;
    lobby->startedAt = func_00130760(func_0012DCB0(), 0x24000);
    func_001961E8(func_0017F1D8(&request, D_00197BC8, 0));
    network = D_001A5CD0;
    while (list->addPending != 0) {
        if (func_001961F8() != 0 || *(s32 *)(network + 0x2DC) != 0) {
            lobby->error = 0x36;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x36;
            }
            success = 0;
            break;
        }
        lobby->pumping = 1;
        func_00195410();
        lobby->pumping = 0;
        if (func_L39_006D8AD8((u8 *)lobby) == 0) {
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
typedef struct {
    u8 pad0[0x70];
    AddFilterReplyState *gameList;
} AddFilterReplyRecord;
__asm__(".extern D_L39_0024D760, 16");
extern void *D_L39_0024D760;

/* from rac4-decomp's func_L00_00766C00 */
/* mp_game_list_add_filter_reply: (reply) Record the server status and release the add-filter
 * wait. */
void func_L39_006D5440(AddFilterReply *reply) {
    AddFilterReplyState *list = ((AddFilterReplyRecord *)D_L39_0024D760)->gameList;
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
} RemoveFilterLobby;
typedef struct {
    u16 messageId;
    u8 pad2[0x26];
    s32 field;
} RemoveFilterRequest;
__asm__(".extern D_L39_0024D760, 16");
extern void *D_L39_0024D760;
extern u16 D_L39_00249CE8[];
extern u8 D_00197B78[];
extern u8 D_001A5CD0[];
s32 func_001206F4(void *, s32);
s32 func_0012DCB0(void);
long func_00130760(s32, long);
s32 func_0017F258(void *, void *, s32);
void func_001961E8(s32);
s32 func_001961F8(void);
void func_00195410(void);
s32 func_L39_006D8AD8(u8 *);

/* mp_game_list_remove_filter: (list, field) Remove the filter for one field. Return 1 on
 * success, 0 on error or timeout. */
s32 func_L39_006D5460(RemoveFilterState *list, s32 field) {
    RemoveFilterRequest request;
    RemoveFilterLobby *lobby;
    u8 *network;
    s32 success;

    lobby = D_L39_0024D760;
    request.messageId = D_L39_00249CE8[0];
    func_001206F4((u8 *)&request + 0x15, lobby->connection);
    request.field = field;
    list->removePending = 1;
    lobby->pending = 1;
    success = 1;
    lobby->startedAt = func_00130760(func_0012DCB0(), 0x24000);
    func_001961E8(func_0017F258(&request, D_00197B78, 0));
    network = D_001A5CD0;
    while (list->removePending != 0) {
        if (func_001961F8() != 0 || *(s32 *)(network + 0x2DC) != 0) {
            lobby->error = 0x37;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x37;
            }
            success = 0;
            break;
        }
        lobby->pumping = 1;
        func_00195410();
        lobby->pumping = 0;
        if (func_L39_006D8AD8((u8 *)lobby) == 0) {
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
typedef struct {
    u8 pad0[0x18];
    s32 status;
} RemoveFilterReply;
typedef struct {
    u8 pad0[0x70];
    RemoveFilterReplyState *gameList;
} RemoveFilterReplyRecord;
__asm__(".extern D_L39_0024D760, 16");

/* from rac4-decomp's func_L00_00766C00 */
/* mp_game_list_remove_filter_reply: (reply) Record the status and end the remove-filter wait. */
void func_L39_006D55C0(RemoveFilterReply *reply) {
    RemoveFilterReplyState *list = ((RemoveFilterReplyRecord *)D_L39_0024D760)->gameList;
    list->removePending = 0;
    list->removeStatus = reply->status;
}
/* localdecomp:end func_L39_006D55C0 */

/* localdecomp:start func_L39_006D55E0 */
__asm__(".extern D_L39_0024D760, 16");
extern void *D_L39_0024D760;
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

typedef struct ReceiveLobby {
    u8 pad0[0x1D];
    u8 ignoreReplies;
    u8 pad1E[0x70 - 0x1E];
    ReceiveGameList *gameList;
} ReceiveLobby;

extern char D_L39_00249CF0[];
s32 func_001205B0(s32, s32);

/* mp_game_list_receive: (reply) Collect usable game records in the spare page and publish it at
 * end of list. Recycle records from the previous page. */
void func_L39_006D55E0(ReceiveReply *reply)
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

    list = ((ReceiveLobby *)D_L39_0024D760)->gameList;
    if (list == 0 || ((ReceiveLobby *)D_L39_0024D760)->ignoreReplies) {
        return;
    }
    pageIndex = list->current == 0;
    incoming = &list->pages[pageIndex];
    if (reply->status == 0 && func_001205B0((s32)D_L39_00249CF0, (s32)reply->name) != 0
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
s32 func_0012DCB0(void);
long func_00130760(s32, long);
s32 func_L39_006D5AB8(u8 *);

/* mp_game_list_poll: (list) Refresh on the configured interval and retry after a 15 second
 * timeout. Return 0 on timeout or send failure, otherwise 1. */
s32 func_L39_006D59D8(void *list) {
    s32 result = 1;

    if (*(u8 *)((u8 *)list + 0x1C) == 0) {
        if (*(u8 *)((u8 *)list + 0x10) != 0) {
            s32 now = func_00130760(func_0012DCB0(), 0x24000);
            s32 startedAt = *(s32 *)((u8 *)list + 0x20);
            s32 due = 1;
            if (startedAt >= 0 && now - startedAt < *(s32 *)((u8 *)list + 0x14)) {
                due = 0;
            }
            if (due) {
                result = func_L39_006D5AB8((u8 *)list);
            }
        }
    } else {
        s32 now = func_00130760(func_0012DCB0(), 0x24000);
        if (now - *(s32 *)((u8 *)list + 0x20) >= 15001) {
            *(u8 *)((u8 *)list + 0x1C) = 0;
            result = 0;
            func_L39_006D5AB8((u8 *)list);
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
extern u16 D_L39_00249CE8[];
extern u8 D_00197BA0[];
s32 func_0012DCB0(void);
long func_00130760(s32, long);
s32 func_0017F8D0(void *, void *, s32);
void func_001961E8(s32);
s32 func_001961F8(void);

/* mp_game_list_refresh: (list) Request up to capacity games starting at row one. Set the list
 * timer and return 1 if queued, otherwise 0. */
s32 func_L39_006D5AB8(u8 *list) {
    RefreshRequest request;
    s32 status;

    request.messageId = D_L39_00249CE8[0];
    request.limit = *(u16 *)(list + 0x28);
    request.first = 1;
    list[0x1C] = 1;
    *(s32 *)(list + 0x20) = (s32) func_00130760(func_0012DCB0(), 0x24000);
    status = func_0017F8D0(&request, D_00197BA0, 0);
    func_001961E8(status);
    return func_001961F8() == 0;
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

/* mp_ignore_initialize: (list) Clear list and mutation flags and invalidate the visible page
 * and timestamps. Return the list. */
InitializeIgnoreList *func_L39_006D5B40(InitializeIgnoreList *list) {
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
typedef struct { u8 pad0[4]; s32 current; s8 pending; u8 pad9[3]; s32 startedAt; s32 revision; s8 addPending; u8 pad15[7]; s8 removePending; } ResetIgnoreList;

/* mp_ignore_reset: (service) Forget the current page and clear outstanding add, remove and
 * fetch operations. */
void func_L39_006D5B68(s32 service) {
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
/* mp_ignore_bytes: (base, capacity) Return the aligned storage required for two pages of
 * ignored accounts and their pointers. */
s32 func_L39_006D5B88(u32 base, s32 capacity) {
    extern s32 func_L39_006E16A0(s32, s32, s32, s32);
    u32 cursor = base;
    u32 alignment;
    u32 remainder;
    u32 aligned;
    cursor += func_L39_006E16A0(cursor, capacity * 2, 0x48, 4);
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
s32 func_L39_006E16A0(s32, s32, s32, s32);
s32 func_L39_006E1648(s32, s32, s32, s32);
void func_0011D534(s32 *, s32, s32);

typedef struct {
    s32 compare;
    s32 count;
    s32 entries;
} SetupPage;

/* mp_ignore_setup: (service, base, size, capacity) Allocate a shared pool and two pointer
 * arrays for 72-byte ignore records on first use. */
void func_L39_006D5BF0(s32 service, s32 base, s32 size, s32 capacity) {
    u8 *list = (u8 *)service;
    u32 cursor;
    u32 alignment;
    u32 remainder;
    u32 aligned;
    s32 poolBytes;
    SetupPage *firstPage;
    SetupPage *secondPage;

    if (*list == 0) {
        cursor = base;
        list[8] = 0;
        *(s32 *)(list + 0x24) = capacity;
        *list = 1;
        poolBytes = func_L39_006E16A0(cursor, capacity * 2, 0x48, 4);
        *(s32 *)(list + 0x40) = func_L39_006E1648(cursor, poolBytes, 0x48, 4);
        cursor += poolBytes;
        alignment = 4;
        remainder = cursor % alignment;
        aligned = cursor;
        if (remainder != 0) {
            aligned = cursor + (alignment - remainder);
        }
        cursor = aligned;
        *(s32 *)(list + 0x44) = cursor;
        func_0011D534((s32 *)cursor, 0, *(s32 *)(list + 0x24) * 8);
        firstPage = (SetupPage *)(list + 0x28);
        firstPage->compare = 0;
        firstPage->entries = *(s32 *)(list + 0x44);
        firstPage->count = 0;
        secondPage = (SetupPage *)(list + 0x34);
        secondPage->compare = 0;
        secondPage->entries = *(s32 *)(list + 0x24) * 4 + *(s32 *)(list + 0x44);
        secondPage->count = 0;
    }
}
/* localdecomp:end func_L39_006D5BF0 */

/* localdecomp:start func_L39_006D5CE0 */
s32 func_0012DCB0(void);
long func_00130760(s32, long);
s32 func_L39_006D5D68(void *);

/* mp_ignore_retry: (list) Restart a list request pending longer than 15 seconds. Return 0 for a
 * retry, 1 otherwise. */
s32 func_L39_006D5CE0(u8 *list) {
    s32 result = 1;

    if (list[0] != 0) {
        if (list[8] != 0) {
            s32 now = func_00130760(func_0012DCB0(), 0x24000);

            if (now - *(s32 *)(list + 0xC) >= 0x3A99) {
                list[8] = 0;
                func_L39_006D5D68(list);
                result = 0;
            }
        }
    }
    return result;
}
/* localdecomp:end func_L39_006D5CE0 */

/* localdecomp:start func_L39_006D5D68 */
extern u16 D_L39_00249D50[];
extern u8 D_00197C68[];
s32 func_0012DCB0(void);
long func_00130760(s32, long);
s32 func_0017EDB0(void *, void *, s32);
void func_001961E8(s32);
s32 func_001961F8(void);

/* mp_ignore_request: (list) Start an ignore list refresh when enabled. Return 0 on send
 * failure, otherwise 1. */
s32 func_L39_006D5D68(void *list) {
    u16 request[24];
    s32 result = 1;
    s32 ticks;

    if (*(u8 *)list != 0) {
        request[0] = D_L39_00249D50[0];
        *(u8 *)((u8 *)list + 8) = result;
        ticks = func_0012DCB0();
        *(s32 *)((u8 *)list + 0xC) = (s32) func_00130760(ticks, 0x24000);
        func_001961E8(func_0017EDB0(request, D_00197C68, 0));
        if (func_001961F8() != 0) {
            result = 0;
        }
    }
    return result;
}
/* localdecomp:end func_L39_006D5D68 */

/* localdecomp:start func_L39_006D5DF8 */
typedef struct { s32 words[18]; } ReceiveBlock;
typedef struct { u8 pad0[0xC]; s32 linkOffset; u8 pad10[8]; s32 freeCount; u8 *head; } ReceivePool24;
typedef struct { s32 (*compare)(void *, void *); s32 count; u8 **entries; } ReceivePage25;
typedef struct {
    u8 active; u8 pad1[3]; s32 current; u8 pending; u8 pad9[3]; s32 startedAt; s32 revision;
    u8 pad14[0x10]; s32 capacity; ReceivePage25 pages[2]; ReceivePool24 *pool;
} ReceiveIgnoreList;
typedef struct { u8 pad0[0x1D]; u8 ignoreReplies; u8 pad1E[0x22]; ReceiveIgnoreList *ignored; } ReceiveLobby27;
void func_0011D534(s32 *, s32, s32);
__asm__(".extern D_L39_0024D760, 16");
extern void *D_L39_0024D760;

/* mp_ignore_receive: (reply) Append an ignored account to the spare list. Publish it and
 * recycle the old entries after the final record. */
void func_L39_006D5DF8(u8 *reply) {
    ReceiveLobby27 *lobby = (ReceiveLobby27 *)D_L39_0024D760;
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
    status = *(s32 *)(reply + 0x18);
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
        if (reply[0x44]) {
            func_0011D534((s32 *)reply, 0, 0x48);
            reply[0x44] = 1;
        } else {
            func_0011D534((s32 *)reply, 0, 0x48);
        }
    } else {
        reply[0x44] = status;
    }
    if (reply[0x44]) {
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
    u8 pad0[0x14];
    u8 addPending;
    u8 pad15[3];
    s32 addStatus;
} AddState;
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
} AddLobby;
typedef struct {
    u16 messageId;
    u8 pad2[0x26];
    s32 accountId;
} AddRequest;
__asm__(".extern D_L39_0024D760, 16");
extern void *D_L39_0024D760;
extern u16 D_L39_00249D50[];
extern u8 D_00197C40[];
extern u8 D_001A5CD0[];
s32 func_001206F4(void *, s32);
s32 func_0012DCB0(void);
long func_00130760(s32, long);
s32 func_0017EE30(void *, void *, s32);
void func_001961E8(s32);
s32 func_001961F8(void);
void func_00195410(void);
s32 func_L39_006D8AD8(u8 *);

/* mp_ignore_add: (list, accountId) Ask the server to ignore an account. Return 0 for a failed
 * wait or status -989, otherwise 1. Status -988 sets the lobby error. */
s32 func_L39_006D6210(AddState *list, s32 accountId) {
    AddRequest request;
    AddLobby *lobby;
    u8 *network;
    s32 success;
    s32 sessionKey;

    lobby = D_L39_0024D760;
    sessionKey = lobby->connection;
    request.messageId = D_L39_00249D50[0];
    func_001206F4((u8 *)&request + 0x15, sessionKey);
    request.accountId = accountId;
    list->addPending = 1;
    lobby->pending = 1;
    success = 1;
    lobby->startedAt = func_00130760(func_0012DCB0(), 0x24000);
    func_001961E8(func_0017EE30(&request, D_00197C40, 0));
    network = D_001A5CD0;
    while (list->addPending != 0) {
        if (func_001961F8() != 0 || *(s32 *)(network + 0x2DC) != 0) {
            lobby->error = 0x38;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x38;
            }
            success = 0;
            break;
        }
        lobby->pumping = 1;
        func_00195410();
        lobby->pumping = 0;
        if (func_L39_006D8AD8((u8 *)lobby) == 0) {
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
/* mp_ignore_add_reply: (reply) Record the add status and release the waiting caller. */
void func_L39_006D6378(void *reply) {
    void *list;
    list = (*(void **)((u8 *)D_L39_0024D760 + 0x40));
    (*(s8 *)((u8 *)(list) + 0x14)) = 0;
    (*(s32 *)((u8 *)(list) + 0x18)) = (s32) (*(s32 *)((u8 *)(reply) + 0x18));
}
/* localdecomp:end func_L39_006D6378 */

/* localdecomp:start func_L39_006D6398 */
typedef struct {
    u8 pad0[0x1C];
    u8 removePending;
    u8 pad1D[3];
    s32 removeStatus;
} RemoveState;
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
} RemoveLobby;
typedef struct {
    u16 messageId;
    u8 pad2[0x26];
    s32 accountId;
} RemoveRequest;
__asm__(".extern D_L39_0024D760, 16");
extern void *D_L39_0024D760;
extern u16 D_L39_00249D50[];
extern u8 D_00197C90[];
extern u8 D_001A5CD0[];
s32 func_001206F4(void *, s32);
s32 func_0012DCB0(void);
long func_00130760(s32, long);
s32 func_0017EEB0(void *, void *, s32);
void func_001961E8(s32);
s32 func_001961F8(void);
void func_00195410(void);
s32 func_L39_006D8AD8(u8 *);

/* mp_ignore_remove: (list, accountId) Remove an account from the ignore list. Return 0 for a
 * failed wait or status -989, otherwise 1. Status -988 sets the lobby error. */
s32 func_L39_006D6398(RemoveState *list, s32 accountId) {
    RemoveRequest request;
    RemoveLobby *lobby;
    u8 *network;
    s32 success;
    s32 sessionKey;

    lobby = D_L39_0024D760;
    sessionKey = lobby->connection;
    request.messageId = D_L39_00249D50[0];
    func_001206F4((u8 *)&request + 0x15, sessionKey);
    request.accountId = accountId;
    list->removePending = 1;
    lobby->pending = 1;
    success = 1;
    lobby->startedAt = func_00130760(func_0012DCB0(), 0x24000);
    func_001961E8(func_0017EEB0(&request, D_00197C90, 0));
    network = D_001A5CD0;
    while (list->removePending != 0) {
        if (func_001961F8() != 0 || *(s32 *)(network + 0x2DC) != 0) {
            lobby->error = 0x13;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x13;
            }
            success = 0;
            break;
        }
        lobby->pumping = 1;
        func_00195410();
        lobby->pumping = 0;
        if (func_L39_006D8AD8((u8 *)lobby) == 0) {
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
typedef struct { char pad[0x1c]; char pending; char pad2[3]; int status; } RemoveReplyState;
typedef struct { char pad[0x40]; RemoveReplyState *ignored; } RemoveReplyLobby;

/* from rac4-decomp's func_L00_00766DB0 */
/* mp_ignore_remove_reply: (reply) Record the removal status and release the waiting caller. */
void func_L39_006D6500(char *reply) {
    RemoveReplyState *list = ((RemoveReplyLobby *)D_L39_0024D760)->ignored;
    list->pending = 0;
    list->status = *(int *)(reply + 0x18);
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

/* mp_ladder_initialize: (ladder) Invalidate the active page and timers and clear the pending
 * flags. Return the ladder service. */
InitializeLadder *func_L39_006D6520(InitializeLadder *ladder) {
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
typedef struct ResetLadder { s32 pad0; s32 current; s8 pending; s8 p9[3]; s32 startedAt; s32 revision; s8 positionPending; } ResetLadder;

/* mp_ladder_reset: (service) Drop the current rank page, timestamps and outstanding queries. */
void func_L39_006D6548(s32 service) {
    ResetLadder *ladder = (ResetLadder *)service;

    ladder->current = -1;
    ladder->positionPending = 0;
    ladder->startedAt = -1;
    ladder->revision = -1;
    ladder->pending = 0;
}
/* localdecomp:end func_L39_006D6548 */

/* localdecomp:start func_L39_006D6568 */
/* mp_ladder_bytes: (base, capacity) Return the aligned pool and pointer storage needed for two
 * player ranking pages. */
s32 func_L39_006D6568(u32 base, s32 capacity) {
    extern s32 func_L39_006E16A0(s32, s32, s32, s32);
    u32 cursor = base;
    u32 alignment;
    u32 remainder;
    u32 aligned;
    cursor += func_L39_006E16A0(cursor, capacity * 2, 0x1D8, 4);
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
s32 func_L39_006E16A0(s32, s32, s32, s32);
s32 func_L39_006E1648(s32, s32, s32, s32);
void func_0011D534(s32 *, s32, s32);

typedef struct {
    s32 compare;
    s32 count;
    s32 entries;
} SetupPage38;

/* mp_ladder_setup: (service, base, size, capacity) Prepare two pages of player rank entries
 * backed by a single pool of 0x1D8-byte records. */
void func_L39_006D65D0(s32 service, s32 base, s32 size, s32 capacity) {
    u8 *list = (u8 *)service;
    u32 cursor;
    u32 alignment;
    u32 remainder;
    u32 aligned;
    s32 poolBytes;
    SetupPage38 *firstPage;
    SetupPage38 *secondPage;

    if (*list == 0) {
        cursor = base;
        list[8] = 0;
        *(s32 *)(list + 0x64) = capacity;
        *list = 1;
        poolBytes = func_L39_006E16A0(cursor, capacity * 2, 0x1D8, 4);
        *(s32 *)(list + 0x80) = func_L39_006E1648(cursor, poolBytes, 0x1D8, 4);
        cursor += poolBytes;
        alignment = 4;
        remainder = cursor % alignment;
        aligned = cursor;
        if (remainder != 0) {
            aligned = cursor + (alignment - remainder);
        }
        cursor = aligned;
        *(s32 *)(list + 0x84) = cursor;
        func_0011D534((s32 *)cursor, 0, *(s32 *)(list + 0x64) * 8);
        firstPage = (SetupPage38 *)(list + 0x68);
        firstPage->compare = 0;
        firstPage->entries = *(s32 *)(list + 0x84);
        firstPage->count = 0;
        secondPage = (SetupPage38 *)(list + 0x74);
        secondPage->compare = 0;
        secondPage->entries = *(s32 *)(list + 0x64) * 4 + *(s32 *)(list + 0x84);
        secondPage->count = 0;
    }
}
/* localdecomp:end func_L39_006D65D0 */

/* localdecomp:start func_L39_006D66B8 */
s32 func_0012DCB0(void);
long func_00130760(s32, long);
s32 func_L39_006D6750(void *, s32, s32, s32);

/* mp_ladder_retry: (ladder) Retry an expired page request from rank one with the saved stat and
 * type. Return 0 on retry, 1 otherwise. */
s32 func_L39_006D66B8(void *ladder) {
    s32 onTime;
    s32 now;

    onTime = 1;
    if (*(u8 *)ladder != 0) {
        if (*(u8 *)((u8 *)ladder + 0x8) != 0) {
            s32 ticks;

            ticks = func_0012DCB0();
            now = (s32) func_00130760(ticks, 0x24000);
            if ((now - *(s32 *)((u8 *)ladder + 0xC)) >= 0x3A99) {
                *(u8 *)((u8 *)ladder + 0x8) = 0;
                onTime = 0;
                func_L39_006D6750(ladder, *(s32 *)((u8 *)ladder + 0x5C), *(s32 *)((u8 *)ladder + 0x60), 1);
            }
        }
    }
    return onTime;
}
/* localdecomp:end func_L39_006D66B8 */

/* localdecomp:start func_L39_006D6750 */
extern u16 D_L39_00249DA8[];
extern u8 D_00197CB8[];
s32 func_0012DCB0(void);
long func_00130760(s32, long);
void func_0014B008(void *);
s32 func_0017F9C0(void *, void *, s32);
void func_001961E8(s32);
s32 func_001961F8(void);

typedef struct {
    u16 messageId;
    u8 pad2[0x16];
    s32 statId;
    s32 ladderType;
    s32 firstRank;
    s32 limit;
} RequestPageRequest;

/* mp_ladder_request_page: (ladder, statId, ladderType, firstRank) Request rankings from the
 * supplied rank and save the sort parameters. Return 0 on send failure, otherwise 1. */
s32 func_L39_006D6750(void *ladder, s32 statId, s32 ladderType, s32 firstRank) {
    RequestPageRequest request;
    u8 scratch[0x10];
    s32 success;

    success = 1;
    if (*(u8 *)ladder != 0) {
        *(s32 *)((u8 *)ladder + 0x60) = ladderType;
        *(s32 *)((u8 *)ladder + 0x5C) = statId;
        /* Ladder requests share the same message id prefix. */
        request.messageId = D_L39_00249DA8[0];
        request.statId = statId;
        request.ladderType = ladderType;
        request.limit = *(s32 *)((u8 *)ladder + 0x64);
        *(u8 *)((u8 *)ladder + 0x8) = 1;
        request.firstRank = firstRank;
        *(s32 *)((u8 *)ladder + 0xC) = func_00130760(func_0012DCB0(), 0x24000);
        func_0014B008(scratch);
        func_001961E8(func_0017F9C0(&request, D_00197CB8, 0));
        if (func_001961F8() != 0) {
            success = 0;
        }
    }
    return success;
}
/* localdecomp:end func_L39_006D6750 */

/* localdecomp:start func_L39_006D6808 */
typedef struct { int words[9]; } PositionReplyBlock;
typedef struct { char pad[0x14]; char positionPending; char pad2[0x23]; PositionReplyBlock position; } PositionReplyState;
typedef struct { char pad[0x44]; PositionReplyState *stats; } PositionReplyLobby;
__asm__(".extern D_L39_0024D760, 16");
extern void *D_L39_0024D760;

/* mp_ladder_position_reply: (reply) Store the individual position reply and clear its wait
 * flag. */
void func_L39_006D6808(PositionReplyBlock *reply) {
    PositionReplyState *ladder = ((PositionReplyLobby *)D_L39_0024D760)->stats;
    ladder->positionPending = 0;
    ladder->position = *reply;
}
/* localdecomp:end func_L39_006D6808 */

/* localdecomp:start func_L39_006D6868 */
__asm__(".extern D_L39_0024D760, 16");
typedef struct { unsigned long words[4]; } __attribute__((packed)) ReceiveSlot81Block;
typedef struct { char pad[0x15]; char pending; char pad2[2]; ReceiveSlot81Block reply; } ReceiveSlot81State;

/* from rac4-decomp's func_L00_00771D80 */
/* mp_ladder_receive_slot_81: (reply) Save the secondary ladder reply from callback 81 and clear
 * its pending flag. */
void func_L39_006D6868(ReceiveSlot81Block *reply) {
    ReceiveSlot81State *ladder = *(ReceiveSlot81State **)((char *)D_L39_0024D760 + 0x44);
    ladder->pending = 0;
    ladder->reply = *reply;
}
/* localdecomp:end func_L39_006D6868 */

/* localdecomp:start func_L39_006D68C0 */
/* Same template as func_L39_006D5DF8 (see its log), offsets for the 0x1D8-byte event. */
typedef struct { s32 words[118]; } ReceiveRankBlock;
typedef struct { u8 pad0[0xC]; s32 linkOffset; u8 pad10[8]; s32 freeCount; u8 *head; } ReceiveRankPool;
typedef struct { s32 (*compare)(void *, void *); s32 count; u8 **entries; } ReceiveRankPage;
typedef struct {
    u8 active; u8 pad1[3]; s32 current; u8 pending; u8 pad9[3]; s32 startedAt; s32 revision;
    u8 pad14[0x50]; s32 capacity; ReceiveRankPage pages[2]; ReceiveRankPool *pool;
} ReceiveRankLadder;
typedef struct { u8 pad0[0x1D]; u8 ignoreReplies; u8 pad1E[0x26]; ReceiveRankLadder *stats; } ReceiveRankLobby;
void func_0011D534(s32 *, s32, s32);
__asm__(".extern D_L39_0024D760, 16");
extern void *D_L39_0024D760;

/* mp_ladder_receive_rank: (reply) Buffer each player rank and publish the completed page with
 * its request timestamp. */
void func_L39_006D68C0(u8 *reply) {
    ReceiveRankLobby *lobby = (ReceiveRankLobby *)D_L39_0024D760;
    ReceiveRankLadder *list = lobby->stats;
    ReceiveRankPage *incoming;
    ReceiveRankPage *previous;
    s32 pageIndex;
    s32 status;

    if (!list->active || lobby->ignoreReplies) {
        return;
    }
    pageIndex = 0; if (!list->current) pageIndex = 1;
    incoming = &list->pages[pageIndex];
    status = *(s32 *)(reply + 0x18);
    if (status == 0) {
        if (incoming->count < list->capacity) {
            ReceiveRankPool *pool = list->pool;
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
        if (reply[0x1D4]) {
            func_0011D534((s32 *)reply, 0, 0x1D8);
            reply[0x1D4] = 1;
        } else {
            func_0011D534((s32 *)reply, 0, 0x1D8);
        }
    } else {
        reply[0x1D4] = status;
    }
    if (reply[0x1D4]) {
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
                ReceiveRankPool *pool = list->pool;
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
typedef struct {
    u8 pad0[0x2DC];
    s32 disconnected;
} GetPositionNetwork;
__asm__(".extern D_L39_0024D760, 16");
extern void *D_L39_0024D760;
extern u16 D_L39_00249DA8[];
extern u8 D_001980D8[];
extern u8 D_001A5CD0[];
s32 func_0012DCB0(void);
long func_00130760(s32, long);
s32 func_0017FA40(void *, void *, s32);
void func_001961E8(s32);
s32 func_001961F8(void);
void func_00195410(void);
s32 func_L39_006D8AD8(u8 *);

/* mp_ladder_get_position: (ladder, accountId, statId, ladderType) Wait for one account's rank
 * in this stat. Return the position record or null on failure. */
void *func_L39_006D6CF8(GetPositionState *ladder, s32 accountId, s32 statId, s32 ladderType) {
    GetPositionRequest request;
    GetPositionLobby *lobby;
    GetPositionNetwork *network;
    s32 success;

    request.messageId = D_L39_00249DA8[0];
    request.accountId = accountId;
    request.statId = statId;
    request.ladderType = ladderType;
    lobby = (GetPositionLobby *)D_L39_0024D760;
    ladder->positionPending = 1;
    lobby->pending = 1;
    success = 1;
    lobby->startedAt = func_00130760(func_0012DCB0(), 0x24000);
    func_001961E8(func_0017FA40(&request, D_001980D8, 0));
    network = (GetPositionNetwork *)D_001A5CD0;
    while (ladder->positionPending != 0) {
        if (func_001961F8() != 0 || network->disconnected != 0) {
            lobby->error = 0x5D;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x5D;
            }
            success = 0;
            break;
        }
        lobby->pumping = 1;
        func_00195410();
        lobby->pumping = 0;
        if (func_L39_006D8AD8((u8 *)lobby) == 0) {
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
void func_00196510(s32, s32);

/* mp_ladder_write_stats: (ladder, type, stats) Forward a local stats update to the network
 * service. The ladder object is unused. */
void func_L39_006D6E30(s32 ladder, s32 type, s32 stats) {
    func_00196510(type, stats);
}
/* localdecomp:end func_L39_006D6E30 */

/* localdecomp:start func_L39_006D6E50 */
void func_00196D08(s32, s32, s32);

/* mp_ladder_read_stats: (ladder, accountId, type, statsOut) Fetch an account's stat block into
 * the output. Callers test the network result even though this wrapper is declared void. */
void func_L39_006D6E50(s32 ladder, s32 accountId, s32 type, s32 statsOut) {
    func_00196D08(accountId, type, statsOut);
}
/* localdecomp:end func_L39_006D6E50 */

/* localdecomp:start func_L39_006D6E78 */
typedef struct {
    s32 compare;
    s32 count;
    s32 entries;
} InitializePage;
typedef struct {
    s8 pending;
    u8 pad1[3];
    s32 startedAt;
    s32 revision;
    s8 secondaryPending;
    s8 available;
    u8 padE[2];
    s32 capacity;
    InitializePage page;
    s32 pool;
    s32 pointers;
} InitializeCityList;
s32 func_L39_006E16A0(s32, s32, s32, s32);
s32 func_L39_006E1648(s32, s32, s32, s32);
void func_0011D534(s32 *, s32, s32);

/* mp_cities_initialize: (storage, size, capacity) Set up a single pool of 100-byte location
 * records and a pointer array. Return the service address. */
s32 func_L39_006D6E78(s32 storage, s32 size, s32 capacity) {
    InitializeCityList *list = (InitializeCityList *)storage;
    u32 cursor;
    u32 alignment;
    u32 remainder;
    u32 aligned;
    u32 base;
    s32 poolBytes;
    InitializePage *page;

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
    poolBytes = func_L39_006E16A0(cursor, capacity, 100, 4);
    list->pool = func_L39_006E1648(cursor, poolBytes, 100, 4);
    cursor += poolBytes;
    remainder = cursor % alignment;
    aligned = cursor;
    if (remainder != 0) {
        aligned = cursor + (alignment - remainder);
    }
    cursor = aligned;
    list->pointers = cursor;
    func_0011D534((s32 *)cursor, 0, list->capacity * 4);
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

/* mp_cities_reset: (service) Invalidate the city list and clear the outstanding request flags. */
void func_L39_006D6F60(s32 service) {
    ResetCityList *list = (ResetCityList *)service;
    list->pending = 0;
    list->startedAt = -1;
    list->revision = -1;
    list->secondaryPending = 0;
    list->available = 0;
}
/* localdecomp:end func_L39_006D6F60 */

/* localdecomp:start func_L39_006D6F80 */
extern s32 func_L39_006E16A0(s32, s32, s32, s32);
/* align_006D6F80: (address, alignment) Return the next aligned address, keeping an aligned one
 * unchanged. */
static __inline__ u32 align_006D6F80(u32 address, u32 alignment) {
    u32 result = address % alignment;
    if (result != 0) {
        address += alignment - result;
    }
    return address;
}
/* mp_cities_bytes: (base, capacity) Return the header, pool and pointer storage required for
 * the given city capacity. */
s32 func_L39_006D6F80(s32 base, s32 capacity) {
    u32 cursor = align_006D6F80(base + 0x28, 4);
    cursor += func_L39_006E16A0(cursor, capacity, 0x64, 4);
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
extern void *D_L39_0024D760;
extern u16 D_L39_00249E00[];
extern u8 D_00197CE0[];
s32 func_001206F4(void *, s32);
s32 func_0012DCB0(void);
long func_00130760(s32, long);
s32 func_0017F4E8(void *, void *, s32);
void func_001961E8(s32);
s32 func_001961F8(void);

/* mp_cities_request: (service) Return cached locations to the pool before requesting the new
 * list. Return 1 on dispatch or 0 on failure. */
s32 func_L39_006D7018(void *service) {
    Request request;
    RequestCityList *list = (RequestCityList *)service;
    RequestLobby *lobby = (RequestLobby *)D_L39_0024D760;
    RequestPage *page;
    RequestPool *pool;
    s32 i;
    s32 item;
    s32 result;
    RequestPage *oldPage;
    s32 sessionKey;

    sessionKey = lobby->connection;
    request.messageId = D_L39_00249E00[0];
    func_001206F4(request.sessionKey, sessionKey);
    list->pending = 1;
    list->startedAt = (s32) func_00130760(func_0012DCB0(), 0x24000);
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
    func_001961E8(func_0017F4E8(&request, D_00197CE0, 0));
    if (func_001961F8() != 0) {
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
/* Best: 428 diff by count (mostly offset shift; 325 before the .data fix put small strings on lui).
 * Structure is right: pool alloc + binary-heap push (cmp(arr[p],arr[i]) swaps, p never recomputed),
 * 5 fixed entries 0x4B..0x4F with 7/16/11/7/6-byte name copies (memcpy from aligned D_ arrays: copies match).
 * Still differs: register allocation (retail arg0=s5, q=s4; mine swapped), retail first block computes
 * h=&q->heap into $v0 before the cap check and keeps item in $a3 (no move/beql), and blocks 2-5 hold h in
 * both s3 and s2 (inline param copy) - hint the first block and the 5 adds are a separate inline taking h.
 * Tried: open-coding alloc in block 1 (worse), next-temp ordering in alloc. */
void *memcpy(void *, const void *, unsigned int);
__asm__(".extern D_L39_0024D760, 16");
extern void *D_L39_0024D760;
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
extern char D_L39_00249E08[7] __attribute__((aligned(4), section(".data")));
extern char D_L39_00249E10[16] __attribute__((aligned(4), section(".data")));
extern char D_L39_00249E20[11] __attribute__((aligned(4), section(".data")));
extern char D_L39_00249E30[7] __attribute__((aligned(4), section(".data")));
extern char D_L39_00249E38[6] __attribute__((aligned(4), section(".data")));

/* mp_cities_receive: (reply) Accept successful location ids 40 through 99. On the last reply
 * supply fallback cities 75 through 79 if the list is empty, then publish it. */
void func_L39_006D7138(ReceiveReply62 *reply) {
    ReceiveLobby66 *lobby = D_L39_0024D760;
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
                    memcpy(item->name, D_L39_00249E08, 7);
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
                    memcpy(item->name, D_L39_00249E10, 16);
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
                    memcpy(item->name, D_L39_00249E20, 11);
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
                    memcpy(item->name, D_L39_00249E30, 7);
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
                    memcpy(item->name, D_L39_00249E38, 6);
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
extern void *D_L39_0024D760;

typedef struct {
    u8 pad0[0xC];
    s8 secondaryPending;
} FinishSecondaryState;
typedef struct {
    u8 pad0[0x1D];
    u8 ignoreReplies;
    u8 pad1[0x78 - 0x1E];
    FinishSecondaryState *locations;
} FinishSecondaryLobby;

/* mp_cities_finish_secondary: Clear the city's secondary wait flag unless callbacks are
 * suppressed. */
void func_L39_006D7818(void) {
    FinishSecondaryLobby *lobby = (FinishSecondaryLobby *)D_L39_0024D760;
    FinishSecondaryState *cities = lobby->locations;
    if (lobby->ignoreReplies == 0) {
        cities->secondaryPending = 0;
    }
}
/* localdecomp:end func_L39_006D7818 */

/* localdecomp:start func_L39_006D7838 */
s32 func_0012DCB0(void);
long func_00130760(s32, long);
s32 func_L39_006D7018(void *);

/* mp_cities_retry: (cities) Retry a city query older than 15 seconds. Return 0 for a retry,
 * otherwise 1. */
s32 func_L39_006D7838(u8 *cities) {
    s32 result = 1;

    if (cities[0] != 0) {
        s32 now = func_00130760(func_0012DCB0(), 0x24000);

        if (now - *(s32 *)(cities + 4) >= 0x3A99) {
            cities[0] = 0;
            func_L39_006D7018(cities);
            result = 0;
        }
    }
    return result;
}
/* localdecomp:end func_L39_006D7838 */

/* localdecomp:start func_L39_006D78B8 */
__asm__(".extern D_L39_0024D760, 16");
extern void *D_L39_0024D760;
s32 func_L01_00521C90(s32, s32);
s32 func_L39_006D7930(s32, s32);

/* mp_lobby_attach: (storage, size) Construct the lobby in caller storage and install its global
 * pointer. */
void func_L39_006D78B8(s32 storage, s32 size) {
    s32 header;
    header = func_L01_00521C90(0x88, storage);
    D_L39_0024D760 = (void *)func_L39_006D7930(header, size);
}
/* localdecomp:end func_L39_006D78B8 */

/* localdecomp:start func_L39_006D78F8 */
__asm__(".extern D_L39_0024D760, 16");
extern void func_L39_006D8060(void *, s32);

/* from rac4-decomp's func_L00_007731F8 */
/* mp_lobby_detach: Clear the active lobby pointer and return its former value. */
s32 func_L39_006D78F8(void) {
    void *previous;
    func_L39_006D8060(D_L39_0024D760, 2);
    previous = D_L39_0024D760;
    D_L39_0024D760 = 0;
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
extern s32 D_0022F280[];
void func_001974D8(s32);
void func_L39_006D80F8(void *);
void *func_L39_006D8EF0(u32);
s32 func_L39_006D8F30(u32);
void *func_L39_006D8F58(u32);
u32 func_L39_006D8F98(u32);
void *func_L39_006D8FC0(u32);
u32 func_L39_006D9000(u32);
void *func_L39_006D9028(u32);
u32 func_L39_006D9068(u32);
void *func_L39_006D9090(u32);
u32 func_L39_006D90D0(u32);
void *func_L39_006D90F8(u32);
u32 func_L39_006D9138(u32);
void *func_L39_006D9160(u32);
u32 func_L39_006D91A0(u32);
void *func_L39_006D91C8(u32);
u32 func_L39_006D9208(u32);
void *func_L39_006D9230(u32);
u32 func_L39_006D9270(u32);
s32 func_L39_006D9298(s32);
u32 func_L39_006D92D8(u32);
void func_L39_006D5440();
void func_L39_006D55C0();
void func_L39_006D6378();
void func_L39_006D6500();
void func_L39_006D6808();
void func_L39_006D6868();
void func_L39_006CD1B8();
void func_L39_006CD218();
void func_L39_006CD270();
void func_L39_006CD2C8();
void func_L39_006CD488();
void func_L39_006CD808();
void func_L39_006CDD90();
void func_L39_006CDF18();
void func_L39_006CED88();
void func_L39_006CF080();
void func_L39_006CF218();
void func_L39_006CF3C8();
void func_L39_006CF588();
void func_L39_006CF750();
void func_L39_006CF900();
void func_L39_006CFAD0();
void func_L39_006CFCB0();
void func_L39_006CFE68();
void func_L39_006CFE88();
void func_L39_006D0058();
void func_L39_006D0208();
void func_L39_006D0398();
void func_L39_006D0550();
void func_L39_006D0990();
void func_L39_006D0F08();
void func_L39_006D12C8();
void func_L39_006D1710();
void func_L39_006D1BF8();
void func_L39_006D20E8();
void func_L39_006D25E0();
void func_L39_006D2AC0();
void func_L39_006D30F8();
void func_L39_006D3318();
void func_L39_006D33E0();
void func_L39_006D3950();
void func_L39_006D4018();
void func_L39_006D4278();
void func_L39_006D44F0();
void func_L39_006D4688();
void func_L39_006D4A68();
void func_L39_006D55E0();
void func_L39_006D5DF8();
void func_L39_006D68C0();
void func_L39_006D7138();
void func_L39_006D7818();
void func_L39_006D8E88();
void func_L39_006D8E90();
void func_L39_006D8EC0();
void func_L39_006D9808();
void func_L39_006D9BC0();
void func_L39_006D9E10();
void func_L39_006DA628();
void func_L39_006DA878();
void func_L39_006DABF0();
void func_L39_006DB098();
void func_L39_006DB5B0();
void func_L39_006DB730();
void func_L39_006DB890();
void func_L39_006DCCE0();
void func_L39_006DCD38();
void func_L39_006DD028();
void func_L39_006DD3C0();
void func_L39_006DD3C8();
void func_L39_006DD3D0();
void func_L39_006DD770();
void func_L39_006DD9B0();
void func_L39_006DDF78();
void func_L39_006DE010();
void func_L39_006DE2D0();
void func_L39_006DE4E0();
void func_L39_006DE548();
void func_L39_006DE948();
void func_L39_006DEA18();
void func_L39_006DEA58();
void func_L39_006DEA78();
void func_L39_006DEAA0();
void func_L39_006DEAC0();

/* mp_lobby_initialize: (storage, size) Place the fixed services after the 0x88-byte header.
 * Save the rest for lists, register reply callbacks and reset the session. Return the lobby
 * address. */
s32 func_L39_006D7930(s32 storage, s32 size) {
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
    lobby->account = func_L39_006D8EF0(lobby->cursor);
    lobby->remaining -= func_L39_006D8F30(lobby->cursor);
    lobby->cursor += func_L39_006D8F30(lobby->cursor);
    lobby->buddies = func_L39_006D8F58(lobby->cursor);
    lobby->remaining -= func_L39_006D8F98(lobby->cursor);
    lobby->cursor += func_L39_006D8F98(lobby->cursor);
    lobby->clans = func_L39_006D8FC0(lobby->cursor);
    lobby->remaining -= func_L39_006D9000(lobby->cursor);
    lobby->cursor += func_L39_006D9000(lobby->cursor);
    lobby->game = func_L39_006D9028(lobby->cursor);
    lobby->remaining -= func_L39_006D9068(lobby->cursor);
    lobby->cursor += func_L39_006D9068(lobby->cursor);
    lobby->stats = func_L39_006D9090(lobby->cursor);
    lobby->remaining -= func_L39_006D90D0(lobby->cursor);
    lobby->cursor += func_L39_006D90D0(lobby->cursor);
    lobby->ignored = func_L39_006D90F8(lobby->cursor);
    lobby->remaining -= func_L39_006D9138(lobby->cursor);
    lobby->cursor += func_L39_006D9138(lobby->cursor);
    lobby->players = func_L39_006D9160(lobby->cursor);
    lobby->remaining -= func_L39_006D91A0(lobby->cursor);
    lobby->cursor += func_L39_006D91A0(lobby->cursor);
    lobby->channels = func_L39_006D91C8(lobby->cursor);
    lobby->remaining -= func_L39_006D9208(lobby->cursor);
    lobby->cursor += func_L39_006D9208(lobby->cursor);
    lobby->connection = func_L39_006D9230(lobby->cursor);
    lobby->remaining -= func_L39_006D9270(lobby->cursor);
    lobby->cursor += func_L39_006D9270(lobby->cursor);
    lobby->news = (void *)func_L39_006D9298(lobby->cursor);
    lobby->remaining -= func_L39_006D92D8(lobby->cursor);
    lobby->cursor += func_L39_006D92D8(lobby->cursor);
    lobby->bufferSize = lobby->remaining;
    lobby->buffer = lobby->cursor;
    /* Each index selects a lobby reply or notification handler. */
    D_0022F280[4] = (s32)func_L39_006CD270;
    D_0022F280[5] = (s32)func_L39_006CD1B8;
    D_0022F280[6] = (s32)func_L39_006CD218;
    D_0022F280[7] = (s32)func_L39_006D9E10;
    D_0022F280[8] = (s32)func_L39_006CD2C8;
    D_0022F280[9] = (s32)func_L39_006CD488;
    D_0022F280[10] = (s32)func_L39_006CDD90;
    D_0022F280[11] = (s32)func_L39_006CD808;
    D_0022F280[12] = (s32)func_L39_006CDF18;
    D_0022F280[13] = (s32)func_L39_006D8E90;
    D_0022F280[14] = (s32)func_L39_006D30F8;
    D_0022F280[15] = (s32)func_L39_006D3318;
    D_0022F280[16] = (s32)func_L39_006CF080;
    D_0022F280[17] = (s32)func_L39_006CF218;
    D_0022F280[18] = (s32)func_L39_006CF3C8;
    D_0022F280[19] = (s32)func_L39_006D0F08;
    D_0022F280[22] = (s32)func_L39_006CED88;
    D_0022F280[23] = (s32)func_L39_006D1BF8;
    D_0022F280[24] = (s32)func_L39_006D0990;
    D_0022F280[25] = (s32)func_L39_006D12C8;
    D_0022F280[26] = (s32)func_L39_006D1710;
    D_0022F280[27] = (s32)func_L39_006D20E8;
    D_0022F280[20] = (s32)func_L39_006D25E0;
    D_0022F280[21] = (s32)func_L39_006D2AC0;
    D_0022F280[28] = (s32)func_L39_006D0058;
    D_0022F280[29] = (s32)func_L39_006D0550;
    D_0022F280[30] = (s32)func_L39_006D0208;
    D_0022F280[32] = (s32)func_L39_006D0398;
    D_0022F280[31] = (s32)func_L39_006D33E0;
    D_0022F280[33] = (s32)func_L39_006CF588;
    D_0022F280[34] = (s32)func_L39_006CFAD0;
    D_0022F280[35] = (s32)func_L39_006CFE68;
    D_0022F280[36] = (s32)func_L39_006CFCB0;
    D_0022F280[37] = (s32)func_L39_006CFE88;
    D_0022F280[38] = (s32)func_L39_006CF750;
    D_0022F280[39] = (s32)func_L39_006CF900;
    D_0022F280[40] = (s32)func_L39_006D8EC0;
    D_0022F280[41] = (s32)func_L39_006D44F0;
    D_0022F280[42] = (s32)func_L39_006D4A68;
    D_0022F280[0] = (s32)func_L39_006D4018;
    D_0022F280[43] = (s32)func_L39_006D3950;
    D_0022F280[44] = (s32)func_L39_006D55C0;
    D_0022F280[45] = (s32)func_L39_006D55E0;
    D_0022F280[46] = (s32)func_L39_006D5440;
    D_0022F280[47] = (s32)func_L39_006D4278;
    D_0022F280[48] = (s32)func_L39_006D4688;
    D_0022F280[49] = (s32)func_L39_006D6378;
    D_0022F280[50] = (s32)func_L39_006D5DF8;
    D_0022F280[51] = (s32)func_L39_006D6500;
    D_0022F280[52] = (s32)func_L39_006D68C0;
    D_0022F280[53] = (s32)func_L39_006D7138;
    D_0022F280[54] = (s32)func_L39_006D7818;
    D_0022F280[55] = (s32)func_L39_006D8E88;
    D_0022F280[56] = (s32)func_L39_006D9808;
    D_0022F280[57] = (s32)func_L39_006D9BC0;
    D_0022F280[58] = (s32)func_L39_006DB730;
    D_0022F280[59] = (s32)func_L39_006DA628;
    D_0022F280[60] = (s32)func_L39_006DB890;
    D_0022F280[61] = (s32)func_L39_006DA878;
    D_0022F280[62] = (s32)func_L39_006DABF0;
    D_0022F280[63] = (s32)func_L39_006DB098;
    D_0022F280[64] = (s32)func_L39_006DB5B0;
    D_0022F280[65] = (s32)func_L39_006DCD38;
    D_0022F280[66] = (s32)func_L39_006DCCE0;
    D_0022F280[3] = (s32)func_L39_006DD028;
    D_0022F280[1] = (s32)func_L39_006DD3C0;
    D_0022F280[2] = (s32)func_L39_006DD3C8;
    D_0022F280[77] = (s32)func_L39_006DD3D0;
    D_0022F280[67] = (s32)func_L39_006DE2D0;
    D_0022F280[68] = (s32)func_L39_006DE4E0;
    D_0022F280[69] = (s32)func_L39_006DD770;
    D_0022F280[70] = (s32)func_L39_006DD9B0;
    D_0022F280[71] = (s32)func_L39_006DDF78;
    D_0022F280[72] = (s32)func_L39_006DE010;
    D_0022F280[73] = (s32)func_L39_006DE948;
    D_0022F280[74] = (s32)func_L39_006DEA18;
    D_0022F280[75] = (s32)func_L39_006DEA58;
    D_0022F280[76] = (s32)func_L39_006DEAC0;
    D_0022F280[78] = (s32)func_L39_006D6808;
    D_0022F280[79] = (s32)func_L39_006DEA78;
    D_0022F280[80] = (s32)func_L39_006DEAA0;
    D_0022F280[81] = (s32)func_L39_006D6868;
    func_001974D8((s32)func_L39_006DE548);
    func_L39_006D80F8(lobby);
    return (s32)lobby;
}
/* localdecomp:end func_L39_006D7930 */

/* localdecomp:start func_L39_006D8060 */
extern s32 D_0022F280[];
void func_0011D534(s32 *, s32, s32);
void func_001974D8(s32);
void func_L39_006D8938(void *);
void func_L01_004BF5B0(void *);

/* mp_lobby_dispose: (lobby, flags) Unregister callbacks and release list storage. Bit zero of
 * flags also frees the lobby object. */
void func_L39_006D8060(void *lobby, s32 flags) {
    func_0011D534(D_0022F280, 0, 0x148);
    func_001974D8(0);
    func_L39_006D8938(lobby);
    if (flags & 1) {
        func_L01_004BF5B0(lobby);
    }
}
/* localdecomp:end func_L39_006D8060 */

/* localdecomp:start func_L39_006D80C8 */
void func_001961E8(s32);

typedef struct {
    /* 0x00 */ u8 pad00[0x10];
    /* 0x10 */ s32 error;
    /* 0x14 */ s32 firstError;
    /* 0x18 */ s32 lastError;
} ClearErrorsLobby;

/* mp_lobby_clear_errors: (lobby) Clear the current and first lobby errors and reset the network
 * result. */
void func_L39_006D80C8(lobby)
ClearErrorsLobby *lobby;
{
    lobby->error = 0;
    lobby->firstError = 0;
    lobby->lastError = 0;
    func_001961E8(0);
}
/* localdecomp:end func_L39_006D80C8 */

/* localdecomp:start func_L39_006D80F8 */
void func_L39_006CCC88(s32);
void func_L39_006CD568(s32);
void func_L39_006CDF38(s32);
void func_L39_006D3490(s32);
void func_L39_006D5208(s32);
void func_L39_006D5B68(s32);
void func_L39_006D6548(s32);
void func_L39_006D6F60(s32);
void func_L39_006D80C8();
void func_L39_006D9318(s32);
void func_L39_006DA038(s32);
void func_L39_006DC7A8(s32);
void func_L39_006DD438(s32);

/* mp_lobby_reset: (lobby) Reset session state in every service, including the optional game and
 * city lists. */
void func_L39_006D80F8(void *lobby) {
    s32 gameList;
    s32 cities;

    func_L39_006D80C8();
    func_L39_006CCC88((*(s32 *)((u8 *)lobby + 0x30)));
    func_L39_006CD568((*(s32 *)((u8 *)lobby + 0x34)));
    func_L39_006CDF38((*(s32 *)((u8 *)lobby + 0x38)));
    gameList = *(s32 *)((u8 *)lobby + 0x70);
    if (gameList != 0) {
        func_L39_006D5208(gameList);
    }
    func_L39_006D3490((*(s32 *)((u8 *)lobby + 0x3C)));
    func_L39_006D5B68((*(s32 *)((u8 *)lobby + 0x40)));
    func_L39_006D6548((*(s32 *)((u8 *)lobby + 0x44)));
    cities = *(s32 *)((u8 *)lobby + 0x78);
    if (cities != 0) {
        func_L39_006D6F60(cities);
    }
    func_L39_006D9318((*(s32 *)((u8 *)lobby + 0x48)));
    func_L39_006DA038((*(s32 *)((u8 *)lobby + 0x4C)));
    func_L39_006DC7A8((*(s32 *)((u8 *)lobby + 0x50)));
    func_L39_006DD438((*(s32 *)((u8 *)lobby + 0x54)));
}
/* localdecomp:end func_L39_006D80F8 */

/* localdecomp:start func_L39_006D8198 */
s32 func_L01_00521C90(s32, s32);
s32 func_L39_006D6E78(s32, s32, s32);
s32 func_L39_006D6F80(s32, s32);

/* mp_lobby_reserve_cities: (lobby, capacity) Reserve city list storage once. Return the
 * initialized or existing city list address. */
s32 func_L39_006D8198(void *lobby, s32 capacity) {
    s32 bytes;

    if ((*(u8 *)((u8 *)lobby + 0x7C)) == 0) {
        bytes = func_L39_006D6F80((*(s32 *)((u8 *)lobby + 0x2C)), capacity);
        *(s32 *)((u8 *)lobby + 0x78) = func_L39_006D6E78(func_L01_00521C90(0x28, (*(s32 *)((u8 *)lobby + 0x2C))), bytes, capacity);
        *(s32 *)((u8 *)lobby + 0x28) = (s32) ((*(s32 *)((u8 *)lobby + 0x28)) - bytes);
        *(s32 *)((u8 *)lobby + 0x2C) = (s32) ((*(s32 *)((u8 *)lobby + 0x2C)) + bytes);
        *(u8 *)((u8 *)lobby + 0x7C) = 1U;
    }
    return (*(s32 *)((u8 *)lobby + 0x78));
}
/* localdecomp:end func_L39_006D8198 */

/* localdecomp:start func_L39_006D8228 */
s32 func_L01_00521C90(s32, s32);
s32 func_L39_006D50F0(s32, s32, s32);
s32 func_L39_006D5238(s32, s32);

/* mp_lobby_reserve_games: (lobby, capacity) Reserve game list and filter storage once. Return
 * the initialized or existing game list address. */
s32 func_L39_006D8228(void *lobby, s32 capacity) {
    s32 bytes;

    if ((*(u8 *)((u8 *)lobby + 0x74)) == 0) {
        bytes = func_L39_006D5238((*(s32 *)((u8 *)lobby + 0x2C)), capacity);
        *(s32 *)((u8 *)lobby + 0x70) = func_L39_006D50F0(func_L01_00521C90(0x4C, (*(s32 *)((u8 *)lobby + 0x2C))), bytes, capacity);
        *(s32 *)((u8 *)lobby + 0x28) = (s32) ((*(s32 *)((u8 *)lobby + 0x28)) - bytes);
        *(s32 *)((u8 *)lobby + 0x2C) = (s32) ((*(s32 *)((u8 *)lobby + 0x2C)) + bytes);
        *(u8 *)((u8 *)lobby + 0x74) = 1U;
    }
    return (*(s32 *)((u8 *)lobby + 0x70));
}
/* localdecomp:end func_L39_006D8228 */

/* localdecomp:start func_L39_006D82B8 */
s32 func_L39_006DD468(s32);
void func_L39_006DD4D0(s32, s32, s32, s32);

/* mp_lobby_reserve_news: (lobby, capacity) Reserve space once for news and advance the lobby
 * buffer by the aligned allocation size. */
void func_L39_006D82B8(void *lobby, s32 capacity) {
    s32 bytes;

    if ((*(u8 *)((u8 *)lobby + 0x58)) == 0) {
        bytes = func_L39_006DD468((*(s32 *)((u8 *)lobby + 0x2C)));
        func_L39_006DD4D0((*(s32 *)((u8 *)lobby + 0x54)), (*(s32 *)((u8 *)lobby + 0x2C)), bytes, capacity);
        *(u8 *)((u8 *)lobby + 0x58) = 1U;
        *(s32 *)((u8 *)lobby + 0x28) = (s32) ((*(s32 *)((u8 *)lobby + 0x28)) - bytes);
        *(s32 *)((u8 *)lobby + 0x2C) = (s32) ((*(s32 *)((u8 *)lobby + 0x2C)) + bytes);
    }
}
/* localdecomp:end func_L39_006D82B8 */

/* localdecomp:start func_L39_006D8338 */
s32 func_L39_006CD588(s32);
void func_L39_006CD5F0(s32, s32, s32, s32);

/* mp_lobby_reserve_buddies: (lobby, capacity) Reserve space once for buddies and advance the
 * lobby buffer by the aligned allocation size. */
void func_L39_006D8338(void *lobby, s32 capacity) {
    s32 bytes;

    if ((*(u8 *)((u8 *)lobby + 0x59)) == 0) {
        bytes = func_L39_006CD588((*(s32 *)((u8 *)lobby + 0x2C)));
        func_L39_006CD5F0((*(s32 *)((u8 *)lobby + 0x34)), (*(s32 *)((u8 *)lobby + 0x2C)), bytes, capacity);
        *(u8 *)((u8 *)lobby + 0x59) = 1U;
        *(s32 *)((u8 *)lobby + 0x28) = (s32) ((*(s32 *)((u8 *)lobby + 0x28)) - bytes);
        *(s32 *)((u8 *)lobby + 0x2C) = (s32) ((*(s32 *)((u8 *)lobby + 0x2C)) + bytes);
    }
}
/* localdecomp:end func_L39_006D8338 */

/* localdecomp:start func_L39_006D83B8 */
s32 func_L39_006D5B88(u32, s32);
void func_L39_006D5BF0(s32, s32, s32, s32);

/* mp_lobby_reserve_ignore: (lobby, capacity) Reserve space once for ignore and advance the
 * lobby buffer by the aligned allocation size. */
void func_L39_006D83B8(void *lobby, s32 capacity) {
    s32 bytes;

    if ((*(u8 *)((u8 *)lobby + 0x61)) == 0) {
        bytes = ((s32 (*)(s32))func_L39_006D5B88)((*(s32 *)((u8 *)lobby + 0x2C)));
        func_L39_006D5BF0((*(s32 *)((u8 *)lobby + 0x40)), (*(s32 *)((u8 *)lobby + 0x2C)), bytes, capacity);
        *(u8 *)((u8 *)lobby + 0x61) = 1U;
        *(s32 *)((u8 *)lobby + 0x28) = (s32) ((*(s32 *)((u8 *)lobby + 0x28)) - bytes);
        *(s32 *)((u8 *)lobby + 0x2C) = (s32) ((*(s32 *)((u8 *)lobby + 0x2C)) + bytes);
    }
}
/* localdecomp:end func_L39_006D83B8 */

/* localdecomp:start func_L39_006D8438 */
s32 func_L39_006D6568(u32, s32);
void func_L39_006D65D0(s32, s32, s32, s32);

/* mp_lobby_reserve_ranks: (lobby, capacity) Reserve space once for ranks and advance the lobby
 * buffer by the aligned allocation size. */
void func_L39_006D8438(void *lobby, s32 capacity) {
    s32 bytes;

    if ((*(u8 *)((u8 *)lobby + 0x62)) == 0) {
        bytes = ((s32 (*)(s32))func_L39_006D6568)((*(s32 *)((u8 *)lobby + 0x2C)));
        func_L39_006D65D0((*(s32 *)((u8 *)lobby + 0x44)), (*(s32 *)((u8 *)lobby + 0x2C)), bytes, capacity);
        *(u8 *)((u8 *)lobby + 0x62) = 1U;
        *(s32 *)((u8 *)lobby + 0x28) = (s32) ((*(s32 *)((u8 *)lobby + 0x28)) - bytes);
        *(s32 *)((u8 *)lobby + 0x2C) = (s32) ((*(s32 *)((u8 *)lobby + 0x2C)) + bytes);
    }
}
/* localdecomp:end func_L39_006D8438 */

/* localdecomp:start func_L39_006D84B8 */
s32 func_L39_006CE000(s32);
void func_L39_006CE068(s32, s32, s32, s32);

/* mp_lobby_reserve_clan_members: (lobby, capacity) Reserve space once for clan members and
 * advance the lobby buffer by the aligned allocation size. */
void func_L39_006D84B8(void *lobby, s32 capacity) {
    s32 bytes;

    if ((*(u8 *)((u8 *)lobby + 0x5A)) == 0) {
        bytes = func_L39_006CE000((*(s32 *)((u8 *)lobby + 0x2C)));
        func_L39_006CE068((*(s32 *)((u8 *)lobby + 0x38)), (*(s32 *)((u8 *)lobby + 0x2C)), bytes, capacity);
        *(u8 *)((u8 *)lobby + 0x5A) = 1U;
        *(s32 *)((u8 *)lobby + 0x28) = (s32) ((*(s32 *)((u8 *)lobby + 0x28)) - bytes);
        *(s32 *)((u8 *)lobby + 0x2C) = (s32) ((*(s32 *)((u8 *)lobby + 0x2C)) + bytes);
    }
}
/* localdecomp:end func_L39_006D84B8 */

/* localdecomp:start func_L39_006D8538 */
s32 func_L39_006CE150(s32);
void func_L39_006CE1B8(s32, s32, s32, s32);

/* mp_lobby_reserve_clan_messages: (lobby, capacity) Reserve space once for clan messages and
 * advance the lobby buffer by the aligned allocation size. */
void func_L39_006D8538(void *lobby, s32 capacity) {
    s32 bytes;

    if ((*(u8 *)((u8 *)lobby + 0x5B)) == 0) {
        bytes = func_L39_006CE150((*(s32 *)((u8 *)lobby + 0x2C)));
        func_L39_006CE1B8((*(s32 *)((u8 *)lobby + 0x38)), (*(s32 *)((u8 *)lobby + 0x2C)), bytes, capacity);
        *(u8 *)((u8 *)lobby + 0x5B) = 1U;
        *(s32 *)((u8 *)lobby + 0x28) = (s32) ((*(s32 *)((u8 *)lobby + 0x28)) - bytes);
        *(s32 *)((u8 *)lobby + 0x2C) = (s32) ((*(s32 *)((u8 *)lobby + 0x2C)) + bytes);
    }
}
/* localdecomp:end func_L39_006D8538 */

/* localdecomp:start func_L39_006D85B8 */
s32 func_L39_006CE2A0(s32);
void func_L39_006CE308(s32, s32, s32, s32);

/* mp_lobby_reserve_outgoing_invitations: (lobby, capacity) Reserve space once for outgoing
 * invitations and advance the lobby buffer by the aligned allocation size. */
void func_L39_006D85B8(void *lobby, s32 capacity) {
    s32 bytes;

    if ((*(u8 *)((u8 *)lobby + 0x5C)) == 0) {
        bytes = func_L39_006CE2A0((*(s32 *)((u8 *)lobby + 0x2C)));
        func_L39_006CE308((*(s32 *)((u8 *)lobby + 0x38)), (*(s32 *)((u8 *)lobby + 0x2C)), bytes, capacity);
        *(u8 *)((u8 *)lobby + 0x5C) = 1U;
        *(s32 *)((u8 *)lobby + 0x28) = (s32) ((*(s32 *)((u8 *)lobby + 0x28)) - bytes);
        *(s32 *)((u8 *)lobby + 0x2C) = (s32) ((*(s32 *)((u8 *)lobby + 0x2C)) + bytes);
    }
}
/* localdecomp:end func_L39_006D85B8 */

/* localdecomp:start func_L39_006D8638 */
s32 func_L39_006CE3F0(s32);
void func_L39_006CE458(s32, s32, s32, s32);

/* mp_lobby_reserve_incoming_invitations: (lobby, capacity) Reserve space once for incoming
 * invitations and advance the lobby buffer by the aligned allocation size. */
void func_L39_006D8638(void *lobby, s32 capacity) {
    s32 bytes;

    if ((*(u8 *)((u8 *)lobby + 0x5D)) == 0) {
        bytes = func_L39_006CE3F0((*(s32 *)((u8 *)lobby + 0x2C)));
        func_L39_006CE458((*(s32 *)((u8 *)lobby + 0x38)), (*(s32 *)((u8 *)lobby + 0x2C)), bytes, capacity);
        *(u8 *)((u8 *)lobby + 0x5D) = 1U;
        *(s32 *)((u8 *)lobby + 0x28) = (s32) ((*(s32 *)((u8 *)lobby + 0x28)) - bytes);
        *(s32 *)((u8 *)lobby + 0x2C) = (s32) ((*(s32 *)((u8 *)lobby + 0x2C)) + bytes);
    }
}
/* localdecomp:end func_L39_006D8638 */

/* localdecomp:start func_L39_006D86B8 */
s32 func_L39_006CE540(s32);
void func_L39_006CE5A8(s32, s32, s32, s32);

/* mp_lobby_reserve_clan_ranks: (lobby, capacity) Reserve space once for clan ranks and advance
 * the lobby buffer by the aligned allocation size. */
void func_L39_006D86B8(void *lobby, s32 capacity) {
    s32 bytes;

    if ((*(u8 *)((u8 *)lobby + 0x5E)) == 0) {
        bytes = func_L39_006CE540((*(s32 *)((u8 *)lobby + 0x2C)));
        func_L39_006CE5A8((*(s32 *)((u8 *)lobby + 0x38)), (*(s32 *)((u8 *)lobby + 0x2C)), bytes, capacity);
        *(u8 *)((u8 *)lobby + 0x5E) = 1U;
        *(s32 *)((u8 *)lobby + 0x28) = (s32) ((*(s32 *)((u8 *)lobby + 0x28)) - bytes);
        *(s32 *)((u8 *)lobby + 0x2C) = (s32) ((*(s32 *)((u8 *)lobby + 0x2C)) + bytes);
    }
}
/* localdecomp:end func_L39_006D86B8 */

/* localdecomp:start func_L39_006D8738 */
s32 func_L39_006CE690(s32);
void func_L39_006CE6F8(s32, s32, s32, s32);

/* mp_lobby_reserve_challenges: (lobby, capacity) Reserve space once for challenges and advance
 * the lobby buffer by the aligned allocation size. */
void func_L39_006D8738(void *lobby, s32 capacity) {
    s32 bytes;

    if ((*(u8 *)((u8 *)lobby + 0x5F)) == 0) {
        bytes = func_L39_006CE690((*(s32 *)((u8 *)lobby + 0x2C)));
        func_L39_006CE6F8((*(s32 *)((u8 *)lobby + 0x38)), (*(s32 *)((u8 *)lobby + 0x2C)), bytes, capacity);
        *(u8 *)((u8 *)lobby + 0x5F) = 1U;
        *(s32 *)((u8 *)lobby + 0x28) = (s32) ((*(s32 *)((u8 *)lobby + 0x28)) - bytes);
        *(s32 *)((u8 *)lobby + 0x2C) = (s32) ((*(s32 *)((u8 *)lobby + 0x2C)) + bytes);
    }
}
/* localdecomp:end func_L39_006D8738 */

/* localdecomp:start func_L39_006D87B8 */
s32 func_L39_006CE7E0(s32);
void func_L39_006CE848(s32, s32, s32, s32);

/* mp_lobby_reserve_challenge_history: (lobby, capacity) Reserve space once for challenge
 * history and advance the lobby buffer by the aligned allocation size. */
void func_L39_006D87B8(void *lobby, s32 capacity) {
    s32 bytes;

    if ((*(u8 *)((u8 *)lobby + 0x60)) == 0) {
        bytes = func_L39_006CE7E0((*(s32 *)((u8 *)lobby + 0x2C)));
        func_L39_006CE848((*(s32 *)((u8 *)lobby + 0x38)), (*(s32 *)((u8 *)lobby + 0x2C)), bytes, capacity);
        *(u8 *)((u8 *)lobby + 0x60) = 1U;
        *(s32 *)((u8 *)lobby + 0x28) = (s32) ((*(s32 *)((u8 *)lobby + 0x28)) - bytes);
        *(s32 *)((u8 *)lobby + 0x2C) = (s32) ((*(s32 *)((u8 *)lobby + 0x2C)) + bytes);
    }
}
/* localdecomp:end func_L39_006D87B8 */

/* localdecomp:start func_L39_006D8838 */
s32 func_L39_006DA158(s32);
void func_L39_006DA1C0(s32, s32, s32, s32);

/* mp_lobby_reserve_channel_players: (lobby, capacity) Reserve space once for channel players
 * and advance the lobby buffer by the aligned allocation size. */
void func_L39_006D8838(void *lobby, s32 capacity) {
    s32 bytes;

    if ((*(u8 *)((u8 *)lobby + 0x63)) == 0) {
        bytes = func_L39_006DA158((*(s32 *)((u8 *)lobby + 0x2C)));
        func_L39_006DA1C0((*(s32 *)((u8 *)lobby + 0x4C)), (*(s32 *)((u8 *)lobby + 0x2C)), bytes, capacity);
        *(u8 *)((u8 *)lobby + 0x63) = 1U;
        *(s32 *)((u8 *)lobby + 0x28) = (s32) ((*(s32 *)((u8 *)lobby + 0x28)) - bytes);
        *(s32 *)((u8 *)lobby + 0x2C) = (s32) ((*(s32 *)((u8 *)lobby + 0x2C)) + bytes);
    }
}
/* localdecomp:end func_L39_006D8838 */

/* localdecomp:start func_L39_006D88B8 */
s32 func_L39_006DA2A8(s32);
void func_L39_006DA310(s32, s32, s32, s32);

/* mp_lobby_reserve_channels: (lobby, capacity) Reserve space once for channels and advance the
 * lobby buffer by the aligned allocation size. */
void func_L39_006D88B8(void *lobby, s32 capacity) {
    s32 bytes;

    if ((*(u8 *)((u8 *)lobby + 0x64)) == 0) {
        bytes = func_L39_006DA2A8((*(s32 *)((u8 *)lobby + 0x2C)));
        func_L39_006DA310((*(s32 *)((u8 *)lobby + 0x4C)), (*(s32 *)((u8 *)lobby + 0x2C)), bytes, capacity);
        *(u8 *)((u8 *)lobby + 0x64) = 1U;
        *(s32 *)((u8 *)lobby + 0x28) = (s32) ((*(s32 *)((u8 *)lobby + 0x28)) - bytes);
        *(s32 *)((u8 *)lobby + 0x2C) = (s32) ((*(s32 *)((u8 *)lobby + 0x2C)) + bytes);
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

void func_L01_004BF5B0(void *);

/* mp_lobby_release_lists: (context) Disable each allocated list, release standalone game and
 * city lists and rewind the buffer to the end of the fixed services. */
void func_L39_006D8938(void *context) {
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
        func_L01_004BF5B0(lobby->gameList);
        lobby->gameList = 0;
        lobby->hasGameList = 0;
    }
    if (lobby->hasLocations) {
        func_L01_004BF5B0(lobby->locations);
        lobby->locations = 0;
        lobby->hasLocations = 0;
    }
    lobby->cursor = lobby->buffer;
    lobby->remaining = lobby->bufferSize;
}
/* localdecomp:end func_L39_006D8938 */

/* localdecomp:start func_L39_006D8AD8 */
extern s32 func_001961F8(void);
extern s32 func_0012DCB0(void);
extern long func_00130760(s32, long);

/* net_request_check_timeout: (request) Return 0 for a network error or expired request,
 * recording the first error as well as the current one. Return 1 otherwise. */
s32 func_L39_006D8AD8(u8 *request) {
    s32 result = 1;
    s32 error;
    s32 elapsed;

    if (func_001961F8() != 0) {
        error = 8;
    } else {
        if (*(u8 *)((u8 *)request + 0x1) == 0) {
            goto done;
        }
        if (*(s32 *)((u8 *)request + 0x8) == 0) {
            goto done;
        }
        if (*(s32 *)((u8 *)request + 0xC) <= 0) {
            goto done;
        }
        elapsed = (s32)func_00130760(func_0012DCB0(), 0x24000) - *(s32 *)((u8 *)request + 0x8);
        if (*(s32 *)((u8 *)request + 0xC) < elapsed) {
            /* Error 2 is a timeout. Error 8 indicates transport failure. */
            error = 2;
        } else {
            goto done;
        }
    }
    *(s32 *)((u8 *)request + 0x10) = error;
    if (*(s32 *)((u8 *)request + 0x14) == 0) {
        *(s32 *)((u8 *)request + 0x14) = error;
    }
    result = 0;
done:
    return result;
}
/* localdecomp:end func_L39_006D8AD8 */

/* localdecomp:start func_L39_006D8B88 */
typedef struct UpdateNetwork {
    u8 pad0[0x2D8];
    s32 gameDisconnected;
    s32 disconnected;
    u8 pad2E0[4];
    u8 online;
} UpdateNetwork;
extern u8 D_001A5CD0[];
s32 func_001961F8(void);
s32 func_0019B7A8(void);
s32 func_0019B5C8(void);
s32 func_L39_006DE2F0(void *);
s32 func_L39_006CD6E0(void *);
s32 func_L39_006D05A0(void *);
s32 func_L39_006D5CE0(u8 *);
s32 func_L39_006D66B8(void *);
s32 func_L39_006D7838(u8 *);
s32 func_L39_006D59D8(void *);
s32 func_L39_006D4B98(void *);
s32 func_L39_006DA958(void *);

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

/* mp_lobby_update: (lobby) Check for sustained disconnects and poll the active lists, game and
 * channel services. Return 0 when offline or a checked update fails, otherwise 1. */
s32 func_L39_006D8B88(UpdateLobby *lobby)
{
    s32 success;
    success = 1;
    if (((UpdateNetwork *)D_001A5CD0)->online == 0) {
        return 0;
    }
    if (func_001961F8() != 0) {
        lobby->error = 8;
        if (lobby->firstError == 0) {
            lobby->firstError = 8;
        }
        success = 0;
    }
    if (((UpdateNetwork *)D_001A5CD0)->disconnected != 0) {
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
    if (func_0019B7A8() != 0) {
        if (((UpdateNetwork *)D_001A5CD0)->gameDisconnected != 0) {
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
        func_L39_006DE2F0(lobby->news);
    }
    if (lobby->buddies != 0) {
        func_L39_006CD6E0(lobby->buddies);
    }
    if (lobby->clans != 0) {
        func_L39_006D05A0(lobby->clans);
    }
    if (lobby->ignored != 0) {
        func_L39_006D5CE0(lobby->ignored);
    }
    if (lobby->stats != 0) {
        func_L39_006D66B8(lobby->stats);
    }
    if (lobby->locations != 0) {
        func_L39_006D7838(lobby->locations);
    }
    if (success != 0) {
        if (lobby->hasGameList) {
            success = func_L39_006D59D8(lobby->gameList);
        }
        if (success != 0) {
            if (lobby->game != 0 && ~func_0019B5C8() != 0) {
                success = func_L39_006D4B98(lobby->game);
            }
            if (success != 0 && lobby->channels != 0) {
                success = func_L39_006DA958(lobby->channels);
            }
        }
    }
    return success;
}
/* localdecomp:end func_L39_006D8B88 */

/* localdecomp:start func_L39_006D8D80 */
extern u8 D_00198028[];
extern u8 D_00198050[];
extern u8 D_00198078[];
extern u8 D_001A5CD0[];

s32 func_0017DE30(void *, void *);
void func_001961E8(s32);
s32 func_001961F8(void);
void func_0019B6D8(s32);
void func_0019B5B8(s32);

/* mp_lobby_start: (lobby) Initialize the lobby transport, mark the network active and clear the
 * world id. Return 1 on success, 0 on transport failure. */
s32 func_L39_006D8D80(void *lobby) {
    s32 callbacks[16];
    u8 *network;
    s32 firstError;

    callbacks[0] = (s32)D_00198028;
    callbacks[4] = 0;
    callbacks[6] = (s32)D_00198050;
    callbacks[8] = (s32)D_00198078;
    func_001961E8(func_0017DE30(callbacks, &callbacks[12]));
    if (func_001961F8() != 0) {
        firstError = *(s32 *)((u8 *)lobby + 0x14);
        *(s32 *)((u8 *)lobby + 0x10) = 5;
        if (firstError == 0) {
            *(s32 *)((u8 *)lobby + 0x14) = 5;
        }
        return 0;
    }
    network = D_001A5CD0;
    *(u8 *)(network + 0x2E6) = 0;
    *(s32 *)(network + 0x2E8) = 0;
    *(u8 *)(network + 0x2E4) = 1;
    func_0019B6D8(1);
    func_0019B5B8(-1);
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
extern u8 D_001A5FB4[];
s32 func_0019B720(void);
void func_0017DF60(void);
void func_L39_006DD340(void *);

/* mp_lobby_stop: (lobby) Clear the online flag, close any active session and shut down the
 * transport. Return 1. */
s32 func_L39_006D8E30(StopLobby *lobby) {
    D_001A5FB4[0] = 0;
    func_0019B720();
    if (lobby->connection->connected) {
        func_L39_006DD340(lobby->connection);
    }
    func_0017DF60();
    return 1;
}
/* localdecomp:end func_L39_006D8E30 */
