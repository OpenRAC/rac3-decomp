#include "common.h"

typedef struct S_006CD768 {
    u8 f0;
    u8 pad1[7];
    u8 f8;
    u8 pad9[3];
    s32 fC;
} S_006CD768;

/* localdecomp:start func_L39_006CCE90 */
typedef struct {
    u16 messageId;
    char _p02[0x66 - 0x02];
} LoginRequest;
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
    s32 connection;
} LoginLobby;
typedef struct {
    char _p0[0x4];
    char name[0x20];
    u8 nameEnd;
    char _p25[0x30 - 0x25];
    u8 loginPending;
    char _p31[0x6C - 0x31];
    s32 loginStatus;
} LoginAccount;
typedef struct {
    char _p0[0x2DC];
    s32 disconnected;
} LoginNetwork;

void func_00120D28(s32, s32, s32);
void *func_001206F4(void *, void *);
s32 func_00120884(void *);
extern void func_L39_005958A0(s32, s32, s32);
long func_0012DCB0(void);
long func_00130760(long, long);
s32 func_0017E4E0(void *, void *, s32);
void func_001961E8(s32);
s32 func_001961F8(void);
void func_00195410(void);
s32 func_L39_006D8AD8(u8 *);
extern u8 D_00197678[];
extern void *D_001E2050_sda;
extern u16 D_L39_00249B58[];
extern u8 D_001A5CD0[];

/* same shape as func_L39_006DCAD0 */
/* mp_account_login: (account, name, password) Encode credentials and wait for the login reply
 * while pumping the network. Return 1 on success or 0 on failure or timeout. */
s32 func_L39_006CCE90(LoginAccount *account, void *name, void *password) {
    LoginRequest request;
    LoginLobby *lobby;
    LoginNetwork *network;
    s32 success;

    lobby = (LoginLobby *)D_001E2050_sda;
    func_00120D28((s32)account->name, (s32)name, 0x20);
    account->nameEnd = 0;
    /* The message id starts at byte zero. The session key starts at 0x15. */
    request.messageId = D_L39_00249B58[0];
    func_001206F4((u8 *)&request + 0x15, (void *)lobby->connection);
    func_L39_005958A0((s32)((u8 *)&request + 0x26), (s32)account->name, func_00120884(account->name));
    func_L39_005958A0((s32)((u8 *)&request + 0x46), (s32)password, 0x20);
    account->loginPending = 1;
    lobby->pending = 1;
    success = 1;
    lobby->startedAt = func_00130760(func_0012DCB0(), 0x24000);
    func_001961E8(func_0017E4E0(&request, D_00197678, 0));
    network = (LoginNetwork *)D_001A5CD0;
    while (account->loginPending != 0) {
        if (func_001961F8() != 0 || network->disconnected != 0) {
            lobby->error = 9;
            if (lobby->firstError == 0) {
                lobby->firstError = 9;
            }
            success = 0;
            break;
        }
        /* Mark the network pump so callbacks can complete this request. */
        lobby->pumping = 1;
        func_00195410();
        lobby->pumping = 0;
        if (func_L39_006D8AD8((u8 *)lobby) == 0) {
            success = 0;
            break;
        }
    }
    lobby->pending = 0;
    account->loginPending = 0;
    if (success != 0) {
        if (account->loginStatus != 0) {
            lobby->error = 9;
            if (lobby->firstError == 0) {
                lobby->firstError = 9;
            }
            success = 0;
        }
    }
    if (success != 0) {
        lobby->error = 0;
        lobby->firstError = 0;
    }
    return success;
}
/* localdecomp:end func_L39_006CCE90 */

/* localdecomp:start func_L39_006CD038 */
typedef struct {
    u8 pad0[0x31];
    u8 logoutPending;
    u8 pad32[0xFE];
    s32 logoutStatus;
} LogoutState;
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
    u8 pad1D[0x33];
    void *connection;
} LogoutLobby;
typedef struct {
    u16 messageId;
    u8 pad2[0x13];
    u8 sessionKey[0x1B];
} LogoutRequest;
typedef struct {
    u8 pad0[0x2DC];
    s32 disconnected;
} LogoutNetwork;
__asm__(".extern D_L39_0024D760, 16");
extern void *D_L39_0024D760;
extern u16 D_L39_00249B58[];
extern u8 D_001976A0[];
extern u8 D_001A5CD0[];
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern void *func_001206F4(void *, void *);
extern s32 func_0017E568(void *, u8 *, s32);
extern void func_001961E8(s32);
extern s32 func_001961F8(void);
extern void func_00195410(void);
extern s32 func_L39_006D8AD8(u8 *);

/* mp_account_logout: (account, ignoreStatus) Wait for logout. Return 1 for success, including
 * an ignored server status, or 0 on failure. */
s32 func_L39_006CD038(LogoutState *account, s32 ignoreStatus) {
    s32 success;
    LogoutLobby *lobby;
    LogoutRequest request;
    LogoutNetwork *network;

    request.messageId = D_L39_00249B58[0];
    lobby = (LogoutLobby *)D_L39_0024D760;
    func_001206F4(request.sessionKey, lobby->connection);
    account->logoutPending = 1;
    lobby->pending = 1;
    lobby->startedAt = (s32) func_00130760(func_0012DCB0(), 0x24000);
    func_001961E8(func_0017E568(&request, D_001976A0, 0));
    network = (LogoutNetwork *)D_001A5CD0;
    success = 1;
    while (account->logoutPending) {
        if (func_001961F8() != 0 || network->disconnected != 0) {
            lobby->error = 0xB;
            if (lobby->firstError == 0) {
                lobby->firstError = 0xB;
            }
            success = 0;
            break;
        }
        lobby->pumping = 1;
        func_00195410();
        lobby->pumping = 0;
        if (!func_L39_006D8AD8((u8 *)lobby)) {
            success = 0;
            break;
        }
    }
    lobby->pending = 0;
    account->logoutPending = 0;
    if (success) {
        if (account->logoutStatus != 0 && ignoreStatus == 0) {
            lobby->error = 0xB;
            if (lobby->firstError == 0) {
                lobby->firstError = 0xB;
            }
            success = 0;
        }
        if (ignoreStatus) {
            func_001961E8(0);
        }
        if (success) {
            lobby->error = 0;
            lobby->firstError = 0;
        }
    }
    return success;
}
/* localdecomp:end func_L39_006CD038 */

/* localdecomp:start func_L39_006CD1B8 */
typedef struct { u8 bytes[32]; } __attribute__((packed)) ReceiveSlot5Block;
typedef struct { u8 pad[0x2d]; u8 pending; u8 pad2[6]; ReceiveSlot5Block reply; } ReceiveSlot5State;
typedef struct { u8 pad[0x1d]; u8 ignoreReplies; u8 pad2[0x12]; ReceiveSlot5State *account; } ReceiveSlot5Lobby;
__asm__(".extern D_L39_0024D760, 16");
extern void *D_L39_0024D760;

/* from rac4-decomp's func_L00_00765F58 */
/* mp_account_receive_slot_5: (reply) Store the 32-byte account reply for callback slot 5 and
 * clear its wait flag unless replies are disabled. */
void func_L39_006CD1B8(ReceiveSlot5Block *reply) {
    ReceiveSlot5Lobby *lobby = ((ReceiveSlot5Lobby *)D_L39_0024D760);
    ReceiveSlot5State *account = lobby->account;
    if (lobby->ignoreReplies == 0) {
        account->reply = *reply;
        account->pending = 0;
    }
}
/* localdecomp:end func_L39_006CD1B8 */

/* localdecomp:start func_L39_006CD218 */
__asm__(".extern D_L39_0024D760, 16");
typedef struct { int words[7]; } ReceiveSlot6Block;
typedef struct { char pad[0x2E]; unsigned char pending; char pad2[0xE9]; ReceiveSlot6Block reply; } ReceiveSlot6State;
typedef struct { char pad[0x1D]; unsigned char ignoreReplies; char pad2[0x12]; ReceiveSlot6State *account; } ReceiveSlot6Lobby;

/* from rac4-decomp's func_L00_00765FB8 */
/* mp_account_receive_slot_6: (reply) Copy the seven-word reply for account callback 6 and clear
 * its pending flag. */
void func_L39_006CD218(ReceiveSlot6Block *reply) {
    ReceiveSlot6Lobby *lobby = ((ReceiveSlot6Lobby *)D_L39_0024D760);
    ReceiveSlot6State *account = lobby->account;
    if (!lobby->ignoreReplies) {
        account->reply = *reply;
        account->pending = 0;
    }
}
/* localdecomp:end func_L39_006CD218 */

/* localdecomp:start func_L39_006CD270 */
__asm__(".extern D_L39_0024D760, 16");
typedef struct { int words[7]; } ReceiveSlot4Block;
typedef struct { char pad[0x2F]; unsigned char pending; char pad2[0xE8]; ReceiveSlot4Block reply; } ReceiveSlot4State;
typedef struct { char pad[0x1D]; unsigned char ignoreReplies; char pad2[0x12]; ReceiveSlot4State *account; } ReceiveSlot4Lobby;

/* from rac4-decomp's func_L00_00765FB8 */
/* mp_account_receive_slot_4: (reply) Copy the seven-word reply for account callback 4 and clear
 * its pending flag. */
void func_L39_006CD270(ReceiveSlot4Block *reply) {
    ReceiveSlot4Lobby *lobby = ((ReceiveSlot4Lobby *)D_L39_0024D760);
    ReceiveSlot4State *account = lobby->account;
    if (!lobby->ignoreReplies) {
        account->reply = *reply;
        account->pending = 0;
    }
}
/* localdecomp:end func_L39_006CD270 */

/* localdecomp:start func_L39_006CD2C8 */
extern u8 D_001A5CD0[];
typedef struct { s32 words[0x31]; } LoginReplyBlock;
typedef struct {
    s32 accountId;
    u8 pad4[0x24];
    s32 location;
    u8 flag;
    u8 pad2D[3];
    u8 loginPending;
    u8 pad31[0x23];
    LoginReplyBlock loginReply;
} LoginReplyAccount;
typedef struct {
    u8 pad0[0x10];
    s32 error;
    s32 firstError;
    u8 pad18[5];
    u8 ignoreReplies;
    u8 pad1E[0x12];
    LoginReplyAccount *account;
} LoginReplyLobby;
typedef struct {
    u8 pad0[0x34];
    s32 accountId;
    u8 pad38[0x38];
    s32 location;
    u8 flag;
} LoginReplyNetwork;
__asm__(".extern D_L39_0024D760, 16");
extern void *D_L39_0024D760;

/* mp_account_login_reply: (reply) Translate login errors, copy the account id into network
 * state and release the login wait. */
void func_L39_006CD2C8(LoginReplyBlock *reply) {
    LoginReplyLobby *lobby = (LoginReplyLobby *)D_L39_0024D760;
    LoginReplyAccount *account = lobby->account;
    s32 accountId;
    s32 i;

    if (lobby->ignoreReplies == 0) {
        switch (reply->words[6]) {
        case 0:
            i = 1;
            while (--i >= 0) {
            }
            break;
        case -0x3D2:
            lobby->error = 0xA;
            if (lobby->firstError == 0) {
                lobby->firstError = 0xA;
            }
            break;
        case -0x3E6:
            lobby->error = 0xF;
            if (lobby->firstError == 0) {
                lobby->firstError = 0xF;
            }
            break;
        case -0x3E5:
            lobby->error = 0x10;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x10;
            }
            break;
        case -0x3DF:
            lobby->error = 1;
            if (lobby->firstError == 0) {
                lobby->firstError = 1;
            }
            break;
        case -0x3DD:
            lobby->error = 1;
            if (lobby->firstError == 0) {
                lobby->firstError = 1;
            }
            break;
        case -0x3DC:
            lobby->error = 1;
            if (lobby->firstError == 0) {
                lobby->firstError = 1;
            }
            break;
        case -0x3DB:
            lobby->error = 1;
            if (lobby->firstError == 0) {
                lobby->firstError = 1;
            }
            break;
        }
        accountId = reply->words[7];
        account->accountId = accountId;
        ((LoginReplyNetwork *)D_001A5CD0)->accountId = accountId;
        account->location = 0;
        ((LoginReplyNetwork *)D_001A5CD0)->location = 0;
        account->flag = 0;
        ((LoginReplyNetwork *)D_001A5CD0)->flag = 0;
        account->loginReply = *reply;
        account->loginPending = 0;
    }
}
/* localdecomp:end func_L39_006CD2C8 */

/* localdecomp:start func_L39_006CD488 */
typedef struct { u8 bytes[0x18]; s32 status; } LogoutReplyBlock;
typedef struct { u8 pad[0x31]; u8 logoutPending; u8 pad2[0xE6]; LogoutReplyBlock logoutReply; } LogoutReplyState;
typedef struct { u8 pad[0x10]; s32 error; s32 firstError; u8 pad18[5]; u8 ignoreReplies; u8 pad1E[0x12]; LogoutReplyState *account; } LogoutReplyLobby;
__asm__(".extern D_L39_0024D760, 16");
extern void *D_L39_0024D760;

/* mp_account_logout_reply: (reply) Map negative logout status to a lobby error, save the reply
 * and clear the pending flag. */
void func_L39_006CD488(LogoutReplyBlock *reply) {
    LogoutReplyLobby *lobby = ((LogoutReplyLobby *)D_L39_0024D760);
    LogoutReplyState *account = lobby->account;
    s32 status;

    if (lobby->ignoreReplies == 0) {
        status = reply->status;
        switch (status) {
        case -0x3DF:
            status = 1;
            lobby->error = status;
            if (lobby->firstError == 0) {
                lobby->firstError = status;
            }
            break;
        case -0x3DD:
            status = 1;
            lobby->error = status;
            if (lobby->firstError == 0) {
                lobby->firstError = status;
            }
            break;
        case -0x3DC:
            status = 1;
            lobby->error = status;
            if (lobby->firstError == 0) {
                lobby->firstError = status;
            }
            break;
        case -0x3DB:
            status = 1;
            lobby->error = status;
            if (lobby->firstError == 0) {
                lobby->firstError = status;
            }
            break;
        case 0:
            break;
        default:
            if (status < 0) {
                status = 1;
                lobby->error = status;
                if (lobby->firstError == 0) {
                    lobby->firstError = status;
                }
            }
            break;
        }
    }
    account->logoutReply = *reply;
    account->logoutPending = 0;
}
/* localdecomp:end func_L39_006CD488 */

/* localdecomp:start func_L39_006CD540 */
typedef struct { u8 active; u8 p[3]; s32 index; } InitializeListSlot;
typedef struct { InitializeListSlot states[2]; s32 revision; u8 addPending; u8 q[7]; u8 removePending; } InitializeState;
/* mp_buddies_initialize: (buddies) Initialize both list states and clear add and remove waits.
 * Return the buddy service. */
InitializeState *func_L39_006CD540(InitializeState *buddies) {
    buddies->states[0].active = 0; buddies->states[0].index = -1;
    buddies->states[1].active = 0; buddies->states[1].index = -1;
    buddies->revision = -1;
    buddies->addPending = 0;
    buddies->removePending = 0;
    return buddies;
}
/* localdecomp:end func_L39_006CD540 */

/* localdecomp:start func_L39_006CD568 */
typedef struct ResetState {
    s32 pad0;
    s32 current;
    u8 pending;
    u8 p9[3];
    s32 startedAt;
    s32 revision;
    u8 addPending;
    u8 p15[7];
    u8 removePending;
} ResetState;
/* mp_buddies_reset: (buddies) Invalidate the visible page, timestamps and outstanding buddy
 * requests. */
void func_L39_006CD568(ResetState *buddies) {
    buddies->current = -1;
    buddies->pending = 0;
    buddies->startedAt = -1;
    buddies->revision = -1;
    buddies->addPending = 0;
    buddies->removePending = 0;
}
/* localdecomp:end func_L39_006CD568 */

/* localdecomp:start func_L39_006CD588 */
s32 func_L39_006E16A0(s32, s32, s32, s32);

/* mp_buddies_storage_bytes: (base, capacity) Return the space for two pages of buddy records
 * and pointers, including alignment from base. */
s32 func_L39_006CD588(u32 base, s32 capacity) {
    u32 cursor = base;
    u32 alignment;
    u32 remainder;
    u32 aligned;
    cursor += func_L39_006E16A0(cursor, capacity * 2, 0xD0, 4);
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
/* localdecomp:end func_L39_006CD588 */

/* localdecomp:start func_L39_006CD5F0 */
typedef struct {
    s32 compare;
    s32 count;
    u32 entries;
} SetupPage;
typedef struct {
    u8 active;
    u8 pad1[7];
    u8 pending;
    u8 pad9[0x1B];
    s32 capacity;
    SetupPage pages;
    SetupPage secondPage;
    s32 pool;
    u32 pointers;
} SetupState;
extern s32 func_L39_006E16A0(s32, s32, s32, s32);
extern s32 func_L39_006E1648(s32, s32, s32, s32);
extern void func_11D534(void *, s32, s32);

/* mp_buddies_setup: (service, base, unused, capacity) Set up the buddy pool once. Split the
 * pointer array into separate pages for incoming and visible records. */
void func_L39_006CD5F0(SetupState *service, u32 base, s32 unused, s32 capacity) {
    u32 cursor;
    u32 poolBytes;
    u32 align;
    SetupPage *firstPage;
    SetupPage *secondPage;

    if (service->active == 0) {
        service->pending = 0;
        service->capacity = capacity;
        service->active = 1;
        cursor = base;
        poolBytes = func_L39_006E16A0(base, capacity * 2, 0xD0, 4);
        service->pool = func_L39_006E1648(cursor, poolBytes, 0xD0, 4);
        cursor += poolBytes;
        align = 4;
        cursor = (cursor % align) ? cursor + (align - cursor % align) : cursor;
        service->pointers = cursor;
        func_11D534((void *)cursor, 0, service->capacity * 8);
        firstPage = &service->pages;
        secondPage = &service->secondPage;
        firstPage->compare = 0;
        firstPage->entries = service->pointers;
        firstPage->count = 0;
        secondPage->compare = 0;
        secondPage->entries = service->capacity * 4 + service->pointers;
        secondPage->count = 0;
    }
}
/* localdecomp:end func_L39_006CD5F0 */

/* localdecomp:start func_L39_006CD6E0 */
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
s32 func_L39_006CD768(u8 *);

/* mp_buddies_retry: (buddies) Restart an outstanding list request after 15 seconds. Return 0
 * when restarted, 1 otherwise. */
s32 func_L39_006CD6E0(u8 *buddies) {
    s32 result = 1;

    if (buddies[0] != 0) {
        if (buddies[8] != 0) {
            if (((s32) func_00130760(func_0012DCB0(), 0x24000) - *(s32 *) (buddies + 0xC)) >= 0x3A99) {
                buddies[8] = 0;
                result = 0;
                func_L39_006CD768(buddies);
            }
        }
    }
    return result;
}
/* localdecomp:end func_L39_006CD6E0 */

/* localdecomp:start func_L39_006CD768 */
extern u16 D_L39_00249BC0[];
extern u8 D_001976F0[];
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern s32 func_0017F7D8(u16 *, u8 *, s32);
extern void func_001961E8(s32);
extern s32 func_001961F8(void);

/* mp_buddies_request: (buddies) Start an asynchronous buddy list fetch when enabled. Return 0
 * on dispatch failure, 1 otherwise. */
s32 func_L39_006CD768(u8 *buddies) {
    S_006CD768 *list = (S_006CD768 *)buddies;
    s32 success = 1;
    u16 request[16];

    if (list->f0 != 0) {
        request[0] = D_L39_00249BC0[0];
        list->f8 = 1;
        list->fC = (s32) func_00130760(func_0012DCB0(), 0x24000);
        func_001961E8(func_0017F7D8(request, D_001976F0, 0));
        if (func_001961F8() != 0) {
            list->f8 = 0;
            success = 0;
        }
    }
    return success;
}
/* localdecomp:end func_L39_006CD768 */

/* localdecomp:start func_L39_006CD808 */
typedef struct ReceiveReply {
    s32 pad0[6];
    s32 status;
    u8 pad1C[0xCC - 0x1C];
    u8 endOfList;
    u8 padCD[3];
} ReceiveReply;

typedef s32 (*Cmp_006CD808)(ReceiveReply *, ReceiveReply *);

typedef struct ReceivePage {
    Cmp_006CD808 compare;
    s32 count;
    ReceiveReply **entries;
} ReceivePage;

typedef struct ReceivePool {
    u8 pad0[0xC];
    s32 linkOffset;
    u8 pad10[8];
    s32 freeCount;
    u8 *head;
} ReceivePool;

typedef struct ReceiveState {
    u8 active;
    u8 pad1[3];
    s32 current;
    u8 pending;
    u8 pad9[3];
    s32 startedAt;
    s32 revision;
    u8 pad14[0x10];
    s32 capacity;
    ReceivePage pages[2];
    ReceivePool *pool;
} ReceiveState;

typedef struct ReceiveLobby {
    u8 pad0[0x1D];
    u8 ignoreReplies;
    u8 pad1E[0x16];
    ReceiveState *buddies;
} ReceiveLobby;

__asm__(".extern D_L39_0024D760, 16");
extern void *D_L39_0024D760;
void func_0011D534(void *, s32, s32);

/* mp_buddies_receive: (reply) Accumulate buddies in the spare page. At end of list recycle the
 * old records, swap pages and publish the request timestamp. */
void func_L39_006CD808(ReceiveReply *reply) {
    ReceiveLobby *lobby = (ReceiveLobby *)D_L39_0024D760;
    ReceiveState *lists = lobby->buddies;
    ReceivePage *incoming;
    ReceivePage *previous;
    ReceivePool *pool;
    ReceiveReply *node;
    ReceiveReply *freeEntry;
    ReceivePool *oldPool;
    ReceiveReply *oldEntry;
    ReceiveReply *value;
    ReceiveReply *swap;
    s32 pageIndex;
    s32 i;
    s32 k;
    s32 j;
    s32 child;

    if (lists->active == 0 || lobby->ignoreReplies != 0) {
        return;
    }
    if (lists->current == 0) {
        pageIndex = 1;
    } else {
        pageIndex = 0;
    }
    incoming = &lists->pages[pageIndex];
    if (reply->status == 0) {
        if (incoming->count < lists->capacity) {
            pool = lists->pool;
            freeEntry = (ReceiveReply *)pool->head;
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
            func_0011D534(reply, 0, 0xD0);
            reply->endOfList = 1;
        } else {
            func_0011D534(reply, 0, 0xD0);
        }
    } else {
        reply->endOfList = 1;
    }
    /* Keep the visible page intact until the final entry. */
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
    if (lists->active != 0 && lists->current >= 0) {
        previous = &lists->pages[lists->current];
    }
    if (previous != 0) {
        for (k = 0; k < previous->count; k++) {
            oldPool = lists->pool;
            oldEntry = previous->entries[k];
            *(u8 **)((u8 *)oldEntry + oldPool->linkOffset) = oldPool->head;
            oldPool->head = (u8 *)oldEntry;
            oldPool->freeCount++;
        }
        previous->count = 0;
    }
    lists->current = pageIndex;
    lists->revision = lists->startedAt;
    lists->pending = 0;
}
/* localdecomp:end func_L39_006CD808 */

/* localdecomp:start func_L39_006CDC30 */
typedef struct {
    u8 pad0[0x14];
    u8 addPending;
    u8 pad15[3];
    s32 addStatus;
} AddState;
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
} AddLobby;
extern u16 D_L39_00249BC0[];
extern u8 D_001976C8[];
typedef struct { u8 pad[0x2DC]; s32 disconnected; } AddNetwork;
extern u8 D_001A5CD0[];
__asm__(".extern D_L39_0024D760, 16");
extern void *D_L39_0024D760;
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern void *func_001206F4(void *, void *);
extern s32 func_0017ECA8(void *, u8 *, s32);
extern void func_001961E8(s32);
extern s32 func_001961F8(void);
extern void func_00195410(void);
extern s32 func_L39_006D8AD8(u8 *);

/* mp_buddies_add: (buddies, accountId) Wait for the add request. Return 0 for transport failure
 * or the two rejected statuses, otherwise 1. */
s32 func_L39_006CDC30(AddState *buddies, s32 accountId) {
    AddLobby *lobby = (AddLobby *)D_L39_0024D760;
    s32 success;
    struct { u16 messageId[1]; u8 pad2[0x13]; u8 sessionKey[0x13]; s32 accountId; u8 pad3[0x4]; } request;

    void *sessionKey = lobby->connection;
    request.messageId[0] = D_L39_00249BC0[0];
    func_001206F4(request.sessionKey, sessionKey);
    request.accountId = accountId;
    lobby->pending = buddies->addPending = 1;
    lobby->startedAt = (s32) func_00130760(func_0012DCB0(), 0x24000);
    func_001961E8(func_0017ECA8(&request, D_001976C8, 0));
    success = 1;
    while (buddies->addPending != 0) {
        if (func_001961F8() != 0 || ((AddNetwork *)D_001A5CD0)->disconnected != 0) {
            lobby->error = 0x12;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x12;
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
    buddies->addPending = 0;
    if (success != 0) {
        if (buddies->addStatus == -0x3DD) {
            success = 0;
        } else if (buddies->addStatus == -0x3DC) {
            lobby->error = 0x12;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x12;
            }
            success = 0;
        }
    }
    return success;
}
/* localdecomp:end func_L39_006CDC30 */

/* localdecomp:start func_L39_006CDD90 */
typedef struct {
    u8 pad0[0x14];
    s8 addPending;
    s32 addStatus;
} AddReplyState;
typedef struct {
    u8 pad0[0x34];
    AddReplyState *buddies;
} AddReplyLobby;
__asm__(".extern D_L39_0024D760, 16");

/* from rac4-decomp's func_L00_00766C00 */
/* mp_buddies_add_reply: (reply) Save the add status and release the waiting caller. */
void func_L39_006CDD90(AddReplyState *reply) {
    AddReplyState *buddies = ((AddReplyLobby *)D_L39_0024D760)->buddies;
    buddies->addPending = 0;
    buddies->addStatus = reply->addStatus;
}
/* localdecomp:end func_L39_006CDD90 */

/* localdecomp:start func_L39_006CDDB0 */
typedef struct {
    u8 pad0[0x1C];
    u8 removePending;
    u8 pad1D[3];
    s32 removeStatus;
} RemoveState;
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
} RemoveLobby;
extern u16 D_L39_00249BC0[];
extern u8 D_00197718[];
typedef struct { u8 pad[0x2DC]; s32 disconnected; } RemoveNetwork;
extern u8 D_001A5CD0[];
__asm__(".extern D_L39_0024D760, 16");
extern void *D_L39_0024D760;
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern void *func_001206F4(void *, void *);
extern s32 func_0017ED28(void *, u8 *, s32);
extern void func_001961E8(s32);
extern s32 func_001961F8(void);
extern void func_00195410(void);
extern s32 func_L39_006D8AD8(u8 *);

/* mp_buddies_remove: (buddies, accountId) Wait for removal. Return 0 for request failure or
 * status -989. Status -988 sets the error but leaves the result unchanged. */
s32 func_L39_006CDDB0(RemoveState *buddies, s32 accountId) {
    RemoveLobby *lobby = (RemoveLobby *)D_L39_0024D760;
    s32 success;
    struct { u16 messageId[1]; u8 pad2[0x13]; u8 sessionKey[0x13]; s32 accountId; u8 pad3[0x4]; } request;

    void *sessionKey = lobby->connection;
    request.messageId[0] = D_L39_00249BC0[0];
    func_001206F4(request.sessionKey, sessionKey);
    request.accountId = accountId;
    lobby->pending = buddies->removePending = 1;
    lobby->startedAt = (s32) func_00130760(func_0012DCB0(), 0x24000);
    func_001961E8(func_0017ED28(&request, D_00197718, 0));
    success = 1;
    while (buddies->removePending != 0) {
        if (func_001961F8() != 0 || ((RemoveNetwork *)D_001A5CD0)->disconnected != 0) {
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
    buddies->removePending = 0;
    if (success != 0) {
        if (buddies->removeStatus == -0x3DD) {
            success = 0;
        } else if (buddies->removeStatus == -0x3DC) {
            lobby->error = 0x13;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x13;
            }
        }
    }
    return success;
}
/* localdecomp:end func_L39_006CDDB0 */

/* localdecomp:start func_L39_006CDF18 */
__asm__(".extern D_L39_0024D760, 16");
typedef struct { u8 pad0[0x1C]; s8 removePending; u8 pad1[3]; s32 removeStatus; } RemoveReplyState;
typedef struct { u8 pad0[0x34]; RemoveReplyState *buddies; } RemoveReplyLobby;

/* from rac4-decomp's func_L00_00766DB0 */
/* mp_buddies_remove_reply: (reply) Record the removal status and release the wait. */
void func_L39_006CDF18(s32 *reply) {
    RemoveReplyState *buddies = ((RemoveReplyLobby *)D_L39_0024D760)->buddies;
    buddies->removePending = 0;
    buddies->removeStatus = reply[6];
}
/* localdecomp:end func_L39_006CDF18 */

/* localdecomp:start func_L39_006CDF38 */
/* mp_clan_reset: (clan) Clear operation flags and invalidate the current clan and cached list
 * selections. */
void func_L39_006CDF38(void *clan) {
    *(s8 *)((u8 *)clan + 0x34) = 0;
    *(s8 *)((u8 *)clan + 0x5C) = 0;
    *(s8 *)((u8 *)clan + 0x64) = 0;
    *(s8 *)((u8 *)clan + 0x6C) = 0;
    *(s8 *)((u8 *)clan + 0x7C) = 0;
    *(s8 *)((u8 *)clan + 0x84) = 0;
    *(s8 *)((u8 *)clan + 0x8C) = 0;
    *(s8 *)((u8 *)clan + 0x94) = 0;
    *(s8 *)((u8 *)clan + 0x9C) = 0;
    *(s8 *)((u8 *)clan + 0xA4) = 0;
    *(s8 *)((u8 *)clan + 0xAC) = 0;
    *(s8 *)((u8 *)clan + 0xB4) = 0;
    *(s8 *)((u8 *)clan + 0xBC) = 0;
    *(s8 *)((u8 *)clan + 0xC4) = 0;
    *(s8 *)((u8 *)clan + 0xCC) = 0;
    *(s8 *)((u8 *)clan + 0xD4) = 0;
    *(s8 *)((u8 *)clan + 0x220) = 0;
    *(s8 *)((u8 *)clan + 0x38C) = 0;
    *(s32 *)((u8 *)clan + 0x3B8) = -1;
    *(s8 *)((u8 *)clan + 0x3BC) = 0;
    *(s32 *)((u8 *)clan + 0x3C0) = -1;
    *(s32 *)((u8 *)clan + 0x3C4) = -1;
    *(s32 *)((u8 *)clan + 0x3F0) = -1;
    *(s8 *)((u8 *)clan + 0x3F4) = 0;
    *(s32 *)((u8 *)clan + 0x3F8) = -1;
    *(s32 *)((u8 *)clan + 0x3FC) = -1;
    *(s32 *)((u8 *)clan + 0x428) = -1;
    *(s8 *)((u8 *)clan + 0x42C) = 0;
    *(s32 *)((u8 *)clan + 0x430) = -1;
    *(s32 *)((u8 *)clan + 0x434) = -1;
    *(s32 *)((u8 *)clan + 0x460) = -1;
    *(s8 *)((u8 *)clan + 0x464) = 0;
    *(s32 *)((u8 *)clan + 0x468) = -1;
    *(s32 *)((u8 *)clan + 0x46C) = -1;
    *(s32 *)((u8 *)clan + 0x4A0) = -1;
    *(s8 *)((u8 *)clan + 0x4A4) = 0;
    *(s32 *)((u8 *)clan + 0x4A8) = -1;
    *(s32 *)((u8 *)clan + 0x4AC) = -1;
    *(s32 *)((u8 *)clan + 0x4E0) = -1;
    *(s8 *)((u8 *)clan + 0x4E4) = 0;
    *(s32 *)((u8 *)clan + 0x4E8) = -1;
    *(s32 *)((u8 *)clan + 0x4EC) = -1;
    *(s32 *)((u8 *)clan + 0x518) = -1;
    *(s8 *)((u8 *)clan + 0x51C) = 0;
    *(s32 *)((u8 *)clan + 0x520) = -1;
    *(s32 *)((u8 *)clan + 0x524) = -1;
    *(s32 *)((u8 *)clan + 0x0) = -1;
}
/* localdecomp:end func_L39_006CDF38 */

/* localdecomp:start func_L39_006CE000 */
s32 func_L39_006E16A0(s32, s32, s32, s32);

/* mp_clan_member_bytes: (base, capacity) Return the space for two pages of member records and
 * pointers, including alignment from base. */
s32 func_L39_006CE000(u32 base, s32 capacity) {
    u32 cursor = base;
    u32 alignment;
    u32 remainder;
    u32 aligned;
    cursor += func_L39_006E16A0(cursor, capacity * 2, 0x1DC, 4);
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
/* localdecomp:end func_L39_006CE000 */

/* localdecomp:start func_L39_006CE068 */
typedef struct {
    s32 compare;
    s32 count;
    u32 entries;
} MemberSetupPage;
typedef struct {
    u8 pad0[0x3B4];
    u8 membersActive;
    u8 pad1[7];
    u8 membersPending;
    u8 pad9[0xB];
    s32 membersCapacity;
    MemberSetupPage membersPages;
    MemberSetupPage membersSecondPage;
    s32 membersPool;
    u32 membersPointers;
} MemberSetupState;
s32 func_L39_006E16A0(s32, s32, s32, s32);
extern s32 func_L39_006E1648(s32, s32, s32, s32);
extern void func_0011D534(void *, s32, s32);

/* mp_clan_member_setup: (service, base, unused, capacity) Set up the member pool once. Split
 * the pointer array into separate pages for incoming and visible records. */
void func_L39_006CE068(MemberSetupState *service, u32 base, s32 unused, s32 capacity) {
    u32 cursor;
    u32 poolBytes;
    u32 align;
    MemberSetupPage *firstPage;
    MemberSetupPage *secondPage;

    if (service->membersActive == 0) {
        service->membersPending = 0;
        service->membersCapacity = capacity;
        service->membersActive = 1;
        cursor = base;
        poolBytes = (u32)func_L39_006E16A0((s32)base, capacity * 2, 0x1DC, 4);
        service->membersPool = func_L39_006E1648((s32)cursor, (s32)poolBytes, 0x1DC, 4);
        cursor += poolBytes;
        align = 4;
        cursor = (cursor % align) ? cursor + (align - cursor % align) : cursor;
        service->membersPointers = cursor;
        func_0011D534((void *)cursor, 0, service->membersCapacity * 8);
        firstPage = &service->membersPages;
        secondPage = &service->membersSecondPage;
        firstPage->compare = 0;
        firstPage->entries = service->membersPointers;
        firstPage->count = 0;
        secondPage->compare = 0;
        secondPage->entries = service->membersCapacity * 4 + service->membersPointers;
        secondPage->count = 0;
    }
}
/* localdecomp:end func_L39_006CE068 */

/* localdecomp:start func_L39_006CE150 */
s32 func_L39_006E16A0(s32, s32, s32, s32);

/* mp_clan_message_bytes: (base, capacity) Return the space for two pages of message records and
 * pointers, including alignment from base. */
s32 func_L39_006CE150(u32 base, s32 capacity) {
    u32 cursor = base;
    u32 alignment;
    u32 remainder;
    u32 aligned;
    cursor += func_L39_006E16A0(cursor, capacity * 2, 0xD4, 4);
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
/* localdecomp:end func_L39_006CE150 */

/* localdecomp:start func_L39_006CE1B8 */
typedef struct {
    s32 compare;
    s32 count;
    u32 entries;
} MessageSetupPage;
typedef struct {
    u8 pad0[0x3EC];
    u8 messagesActive;
    u8 pad1[7];
    u8 messagesPending;
    u8 pad9[0xB];
    s32 messagesCapacity;
    MessageSetupPage messagesPages;
    MessageSetupPage messagesSecondPage;
    s32 messagesPool;
    u32 messagesPointers;
} MessageSetupState;
s32 func_L39_006E16A0(s32, s32, s32, s32);
extern s32 func_L39_006E1648(s32, s32, s32, s32);
extern void func_0011D534(void *, s32, s32);

/* mp_clan_message_setup: (service, base, unused, capacity) Set up the message pool once. Split
 * the pointer array into separate pages for incoming and visible records. */
void func_L39_006CE1B8(MessageSetupState *service, u32 base, s32 unused, s32 capacity) {
    u32 cursor;
    u32 poolBytes;
    u32 align;
    MessageSetupPage *firstPage;
    MessageSetupPage *secondPage;

    if (service->messagesActive == 0) {
        service->messagesPending = 0;
        service->messagesCapacity = capacity;
        service->messagesActive = 1;
        cursor = base;
        poolBytes = (u32)func_L39_006E16A0((s32)base, capacity * 2, 0xD4, 4);
        service->messagesPool = func_L39_006E1648((s32)cursor, (s32)poolBytes, 0xD4, 4);
        cursor += poolBytes;
        align = 4;
        cursor = (cursor % align) ? cursor + (align - cursor % align) : cursor;
        service->messagesPointers = cursor;
        func_0011D534((void *)cursor, 0, service->messagesCapacity * 8);
        firstPage = &service->messagesPages;
        secondPage = &service->messagesSecondPage;
        firstPage->compare = 0;
        firstPage->entries = service->messagesPointers;
        firstPage->count = 0;
        secondPage->compare = 0;
        secondPage->entries = service->messagesCapacity * 4 + service->messagesPointers;
        secondPage->count = 0;
    }
}
/* localdecomp:end func_L39_006CE1B8 */

/* localdecomp:start func_L39_006CE2A0 */
s32 func_L39_006E16A0(s32, s32, s32, s32);

/* mp_clan_sent_invite_bytes: (base, capacity) Return the space for two pages of sent invite
 * records and pointers, including alignment from base. */
s32 func_L39_006CE2A0(u32 base, s32 capacity) {
    u32 cursor = base;
    u32 alignment;
    u32 remainder;
    u32 aligned;
    cursor += func_L39_006E16A0(cursor, capacity * 2, 0x114, 4);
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
/* localdecomp:end func_L39_006CE2A0 */

/* localdecomp:start func_L39_006CE308 */
typedef struct {
    s32 compare;
    s32 count;
    u32 entries;
} SentInviteSetupPage;
typedef struct {
    u8 pad0[0x424];
    u8 sentActive;
    u8 pad1[7];
    u8 sentPending;
    u8 pad9[0xB];
    s32 sentCapacity;
    SentInviteSetupPage sentPages;
    SentInviteSetupPage sentSecondPage;
    s32 sentPool;
    u32 sentPointers;
} SentInviteSetupState;
s32 func_L39_006E16A0(s32, s32, s32, s32);
extern s32 func_L39_006E1648(s32, s32, s32, s32);
extern void func_0011D534(void *, s32, s32);

/* mp_clan_sent_invite_setup: (service, base, unused, capacity) Set up the sent invite pool
 * once. Split the pointer array into separate pages for incoming and visible records. */
void func_L39_006CE308(SentInviteSetupState *service, u32 base, s32 unused, s32 capacity) {
    u32 cursor;
    u32 poolBytes;
    u32 align;
    SentInviteSetupPage *firstPage;
    SentInviteSetupPage *secondPage;

    if (service->sentActive == 0) {
        service->sentPending = 0;
        service->sentCapacity = capacity;
        service->sentActive = 1;
        cursor = base;
        poolBytes = (u32)func_L39_006E16A0((s32)base, capacity * 2, 0x114, 4);
        service->sentPool = func_L39_006E1648((s32)cursor, (s32)poolBytes, 0x114, 4);
        cursor += poolBytes;
        align = 4;
        cursor = (cursor % align) ? cursor + (align - cursor % align) : cursor;
        service->sentPointers = cursor;
        func_0011D534((void *)cursor, 0, service->sentCapacity * 8);
        firstPage = &service->sentPages;
        secondPage = &service->sentSecondPage;
        firstPage->compare = 0;
        firstPage->entries = service->sentPointers;
        firstPage->count = 0;
        secondPage->compare = 0;
        secondPage->entries = service->sentCapacity * 4 + service->sentPointers;
        secondPage->count = 0;
    }
}
/* localdecomp:end func_L39_006CE308 */

/* localdecomp:start func_L39_006CE3F0 */
s32 func_L39_006E16A0(s32, s32, s32, s32);

/* mp_clan_incoming_invite_bytes: (base, capacity) Return the space for two pages of incoming
 * invite records and pointers, including alignment from base. */
s32 func_L39_006CE3F0(u32 base, s32 capacity) {
    u32 cursor = base;
    u32 alignment;
    u32 remainder;
    u32 aligned;
    cursor += func_L39_006E16A0(cursor, capacity * 2, 0x118, 4);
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
/* localdecomp:end func_L39_006CE3F0 */

/* localdecomp:start func_L39_006CE458 */
typedef struct IncomingInviteSetupPage { s32 compare; s32 count; s32 entries; } IncomingInviteSetupPage;
typedef struct IncomingInviteSetupState {
    u8 pad0[0x45C];
    u8 invitesActive;
    u8 pad45D[7];
    u8 invitesPending;
    u8 pad465[0xB];
    s32 invitesCapacity;
    IncomingInviteSetupPage invitesPages;
    IncomingInviteSetupPage invitesSecondPage;
    s32 invitesPool;
    u32 invitesPointers;
} IncomingInviteSetupState;
extern s32 func_L39_006E16A0(s32, s32, s32, s32);
extern s32 func_L39_006E1648(s32, s32, s32, s32);
/* mp_clan_incoming_invite_setup: (service, base, unused, capacity) Set up the incoming invite
 * pool once. Split the pointer array into separate pages for incoming and visible records. */
extern void func_L39_006CE458(s32 service, s32 base, s32 unused, s32 capacity) {
    IncomingInviteSetupState *lists = (IncomingInviteSetupState *)service;
    IncomingInviteSetupPage *firstPage;
    IncomingInviteSetupPage *secondPage;
    u32 cursor;
    u32 alignment;
    u32 remainder;
    u32 aligned;
    s32 size;

    if (lists->invitesActive == 0) {
        cursor = base;
        lists->invitesPending = 0;
        lists->invitesCapacity = capacity;
        lists->invitesActive = 1;
        size = func_L39_006E16A0(cursor, capacity * 2, 0x118, 4);
        lists->invitesPool = func_L39_006E1648(cursor, size, 0x118, 4);
        cursor += size;
        alignment = 4;
        remainder = cursor % alignment;
        aligned = cursor;
        if (remainder != 0) {
            aligned = cursor + (alignment - remainder);
        }
        cursor = aligned;
        lists->invitesPointers = cursor;
        func_0011D534(cursor, 0, lists->invitesCapacity * 8);
        firstPage = &lists->invitesPages;
        firstPage->compare = 0;
        firstPage->entries = lists->invitesPointers;
        firstPage->count = 0;
        secondPage = &lists->invitesSecondPage;
        secondPage->compare = 0;
        secondPage->entries = lists->invitesCapacity * 4 + lists->invitesPointers;
        secondPage->count = 0;
    }
}
/* localdecomp:end func_L39_006CE458 */

/* localdecomp:start func_L39_006CE540 */
s32 func_L39_006E16A0(s32, s32, s32, s32);

/* mp_clan_ladder_bytes: (base, capacity) Return the space for two pages of ladder records and
 * pointers, including alignment from base. */
s32 func_L39_006CE540(u32 base, s32 capacity) {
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
/* localdecomp:end func_L39_006CE540 */

/* localdecomp:start func_L39_006CE5A8 */
typedef struct {
    s32 compare;
    s32 count;
    u32 entries;
} LadderSetupPage;
typedef struct {
    u8 pad0[0x49C];
    u8 ladderActive;
    u8 pad1[7];
    u8 ladderPending;
    u8 pad9[0xB];
    s32 ladderCapacity;
    LadderSetupPage ladderPages;
    LadderSetupPage ladderSecondPage;
    s32 ladderPool;
    u32 ladderPointers;
} LadderSetupState;
s32 func_L39_006E16A0(s32, s32, s32, s32);
extern s32 func_L39_006E1648(s32, s32, s32, s32);
extern void func_0011D534(void *, s32, s32);

/* mp_clan_ladder_setup: (service, base, unused, capacity) Set up the ladder pool once. Split
 * the pointer array into separate pages for incoming and visible records. */
void func_L39_006CE5A8(LadderSetupState *service, u32 base, s32 unused, s32 capacity) {
    u32 cursor;
    u32 poolBytes;
    u32 align;
    LadderSetupPage *firstPage;
    LadderSetupPage *secondPage;

    if (service->ladderActive == 0) {
        service->ladderPending = 0;
        service->ladderCapacity = capacity;
        service->ladderActive = 1;
        cursor = base;
        poolBytes = (u32)func_L39_006E16A0((s32)base, capacity * 2, 0x48, 4);
        service->ladderPool = func_L39_006E1648((s32)cursor, (s32)poolBytes, 0x48, 4);
        cursor += poolBytes;
        align = 4;
        cursor = (cursor % align) ? cursor + (align - cursor % align) : cursor;
        service->ladderPointers = cursor;
        func_0011D534((void *)cursor, 0, service->ladderCapacity * 8);
        firstPage = &service->ladderPages;
        secondPage = &service->ladderSecondPage;
        firstPage->compare = 0;
        firstPage->entries = service->ladderPointers;
        firstPage->count = 0;
        secondPage->compare = 0;
        secondPage->entries = service->ladderCapacity * 4 + service->ladderPointers;
        secondPage->count = 0;
    }
}
/* localdecomp:end func_L39_006CE5A8 */

/* localdecomp:start func_L39_006CE690 */
s32 func_L39_006E16A0(s32, s32, s32, s32);

/* mp_clan_challenge_bytes: (base, capacity) Return the space for two pages of challenge records
 * and pointers, including alignment from base. */
s32 func_L39_006CE690(u32 base, s32 capacity) {
    u32 cursor = base;
    u32 alignment;
    u32 remainder;
    u32 aligned;
    cursor += func_L39_006E16A0(cursor, capacity * 2, 0x1C4, 4);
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
/* localdecomp:end func_L39_006CE690 */

/* localdecomp:start func_L39_006CE6F8 */
typedef struct {
    s32 compare;
    s32 count;
    u32 entries;
} ChallengeSetupPage;
typedef struct {
    u8 pad0[0x4DC];
    u8 challengesActive;
    u8 pad1[7];
    u8 challengesPending;
    u8 pad9[0xB];
    s32 challengesCapacity;
    ChallengeSetupPage challengesPages;
    ChallengeSetupPage challengesSecondPage;
    s32 challengesPool;
    u32 challengesPointers;
} ChallengeSetupState;
s32 func_L39_006E16A0(s32, s32, s32, s32);
extern s32 func_L39_006E1648(s32, s32, s32, s32);
extern void func_0011D534(void *, s32, s32);

/* mp_clan_challenge_setup: (service, base, unused, capacity) Set up the challenge pool once.
 * Split the pointer array into separate pages for incoming and visible records. */
void func_L39_006CE6F8(ChallengeSetupState *service, u32 base, s32 unused, s32 capacity) {
    u32 cursor;
    u32 poolBytes;
    u32 align;
    ChallengeSetupPage *firstPage;
    ChallengeSetupPage *secondPage;

    if (service->challengesActive == 0) {
        service->challengesPending = 0;
        service->challengesCapacity = capacity;
        service->challengesActive = 1;
        cursor = base;
        poolBytes = (u32)func_L39_006E16A0((s32)base, capacity * 2, 0x1C4, 4);
        service->challengesPool = func_L39_006E1648((s32)cursor, (s32)poolBytes, 0x1C4, 4);
        cursor += poolBytes;
        align = 4;
        cursor = (cursor % align) ? cursor + (align - cursor % align) : cursor;
        service->challengesPointers = cursor;
        func_0011D534((void *)cursor, 0, service->challengesCapacity * 8);
        firstPage = &service->challengesPages;
        secondPage = &service->challengesSecondPage;
        firstPage->compare = 0;
        firstPage->entries = service->challengesPointers;
        firstPage->count = 0;
        secondPage->compare = 0;
        secondPage->entries = service->challengesCapacity * 4 + service->challengesPointers;
        secondPage->count = 0;
    }
}
/* localdecomp:end func_L39_006CE6F8 */

/* localdecomp:start func_L39_006CE7E0 */
s32 func_L39_006E16A0(s32, s32, s32, s32);

/* mp_clan_history_bytes: (base, capacity) Return the space for two pages of history records and
 * pointers, including alignment from base. */
s32 func_L39_006CE7E0(u32 base, s32 capacity) {
    u32 cursor = base;
    u32 alignment;
    u32 remainder;
    u32 aligned;
    cursor += func_L39_006E16A0(cursor, capacity * 2, 0x28, 4);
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
/* localdecomp:end func_L39_006CE7E0 */

/* localdecomp:start func_L39_006CE848 */
typedef struct {
    s32 compare;
    s32 count;
    u32 entries;
} HistorySetupPage;
typedef struct {
    u8 pad0[0x515];
    u8 historyActive;
    u8 pad1[6];
    u8 historyPending;
    u8 pad9[0xB];
    s32 historyCapacity;
    HistorySetupPage historyPages;
    HistorySetupPage historySecondPage;
    s32 historyPool;
    u32 historyPointers;
} HistorySetupState;
s32 func_L39_006E16A0(s32, s32, s32, s32);
extern s32 func_L39_006E1648(s32, s32, s32, s32);
extern void func_0011D534(void *, s32, s32);

/* mp_clan_history_setup: (service, base, unused, capacity) Set up the history pool once. Split
 * the pointer array into separate pages for incoming and visible records. */
void func_L39_006CE848(HistorySetupState *service, u32 base, s32 unused, s32 capacity) {
    u32 cursor;
    u32 poolBytes;
    u32 align;
    HistorySetupPage *firstPage;
    HistorySetupPage *secondPage;

    if (service->historyActive == 0) {
        service->historyPending = 0;
        service->historyCapacity = capacity;
        service->historyActive = 1;
        cursor = base;
        poolBytes = (u32)func_L39_006E16A0((s32)base, capacity * 2, 0x28, 4);
        service->historyPool = func_L39_006E1648((s32)cursor, (s32)poolBytes, 0x28, 4);
        cursor += poolBytes;
        align = 4;
        cursor = (cursor % align) ? cursor + (align - cursor % align) : cursor;
        service->historyPointers = cursor;
        func_0011D534((void *)cursor, 0, service->historyCapacity * 8);
        firstPage = &service->historyPages;
        secondPage = &service->historySecondPage;
        firstPage->compare = 0;
        firstPage->entries = service->historyPointers;
        firstPage->count = 0;
        secondPage->compare = 0;
        secondPage->entries = service->historyCapacity * 4 + service->historyPointers;
        secondPage->count = 0;
    }
}
/* localdecomp:end func_L39_006CE848 */

/* localdecomp:start func_L39_006CE930 */
/* from rac4-decomp's func_L00_00767968 */
/* mp_clan_initialize: (storage) Initialize membership, request flags and all seven clan lists.
 * Return the clan service. */
void *func_L39_006CE930(void *storage) {
    u8 *clan = (u8 *)storage;
    *(s8 *)(clan + 0x34) = 0;
    *(s32 *)(clan + 0x0) = -1;
    *(s8 *)(clan + 0x5C) = 0;
    *(s8 *)(clan + 0x64) = 0;
    *(s8 *)(clan + 0x6C) = 0;
    *(s8 *)(clan + 0x7C) = 0;
    *(s8 *)(clan + 0x84) = 0;
    *(s8 *)(clan + 0x8C) = 0;
    *(s8 *)(clan + 0x94) = 0;
    *(s8 *)(clan + 0x9C) = 0;
    *(s8 *)(clan + 0xA4) = 0;
    *(s8 *)(clan + 0xAC) = 0;
    *(s8 *)(clan + 0xB4) = 0;
    *(s8 *)(clan + 0xBC) = 0;
    *(s8 *)(clan + 0xC4) = 0;
    *(s8 *)(clan + 0xCC) = 0;
    *(s8 *)(clan + 0xD4) = 0;
    *(s8 *)(clan + 0x220) = 0;
    *(s8 *)(clan + 0x38C) = 0;
    *(s8 *)(clan + 0x3B4) = 0;
    *(s32 *)(clan + 0x3B8) = -1;
    *(s8 *)(clan + 0x3BC) = 0;
    *(s32 *)(clan + 0x3C0) = -1;
    *(s32 *)(clan + 0x3C4) = -1;
    *(s8 *)(clan + 0x3EC) = 0;
    *(s32 *)(clan + 0x3F0) = -1;
    *(s8 *)(clan + 0x3F4) = 0;
    *(s32 *)(clan + 0x3F8) = -1;
    *(s32 *)(clan + 0x3FC) = -1;
    *(s8 *)(clan + 0x424) = 0;
    *(s32 *)(clan + 0x428) = -1;
    *(s8 *)(clan + 0x42C) = 0;
    *(s32 *)(clan + 0x430) = -1;
    *(s32 *)(clan + 0x434) = -1;
    *(s8 *)(clan + 0x45C) = 0;
    *(s32 *)(clan + 0x460) = -1;
    *(s8 *)(clan + 0x464) = 0;
    *(s32 *)(clan + 0x468) = -1;
    *(s32 *)(clan + 0x46C) = -1;
    *(s8 *)(clan + 0x49C) = 0;
    *(s32 *)(clan + 0x4A0) = -1;
    *(s8 *)(clan + 0x4A4) = 0;
    *(s32 *)(clan + 0x4A8) = -1;
    *(s32 *)(clan + 0x4AC) = -1;
    *(s8 *)(clan + 0x4DC) = 0;
    *(s32 *)(clan + 0x4E0) = -1;
    *(s8 *)(clan + 0x4E4) = 0;
    *(s32 *)(clan + 0x4E8) = -1;
    *(s32 *)(clan + 0x4EC) = -1;
    *(s8 *)(clan + 0x515) = 0;
    *(s32 *)(clan + 0x518) = -1;
    *(s8 *)(clan + 0x51C) = 0;
    *(s32 *)(clan + 0x520) = -1;
    *(s32 *)(clan + 0x524) = -1;
    return storage;
}
/* localdecomp:end func_L39_006CE930 */

/* localdecomp:start func_L39_006CEA18 */
typedef struct {
    u16 messageId;
    char _p02[0x28 - 0x02];
    s32 first;
    s32 count;
} RefreshRequest;
typedef struct {
    char _p0[0x30];
    s32 clanId;
    char _p34[0x104 - 0x34];
    s32 profileClanId;
    char _p108[0x190 - 0x108];
} RefreshRecord;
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
    char _p1D[0x30 - 0x1D];
    s32 *account;
    char _p34[0x44 - 0x34];
    void *stats;
    void *players;
    char _p4C[0x50 - 0x4C];
    s32 connection;
} RefreshLobby;
typedef struct {
    s32 clanId;
    char _p4[0x30 - 0x4];
    u8 tag[4];
    u8 isLeader;
    u8 leaderOnline;
    char _p36[0x38 - 0x36];
    s32 leaderId;
    char _p3C[0x5C - 0x3C];
    u8 pending;
    char _p5D[0x60 - 0x5D];
    u32 status;
} RefreshMembership;
typedef struct {
    char _p0[0x80];
    u8 tag[4];
    u8 tagEnd;
    char _p85[0xA9 - 0x85];
    u8 isLeader;
    char _pAA[0xAC - 0xAA];
    s32 clanId;
    char _pB0[0x2DC - 0xB0];
    s32 disconnected;
} RefreshNetwork;
typedef struct {
    char _p0[0x40];
    s32 online;
} RefreshPresence;

__asm__(".extern D_L39_0024D760, 16");
extern void *D_L39_0024D760;
void func_00120D28(s32, s32, s32);
void *func_001206F4(void *, void *);
long func_0012DCB0(void);
long func_00130760(long, long);
s32 func_0017D6F8(void *, void *, s32);
void func_001961E8(s32);
s32 func_001961F8(void);
void func_00195410(void);
void func_00196208(void);
s32 func_L39_006D8AD8(u8 *);
s32 func_L39_006D6E50(void *, s32, s32, void *);
void func_L39_006D6E30(void *, s32, void *);
s32 func_L39_006D2F18(void *, void *, void *);
void func_L39_006D2EF0(void *, s32, s32);
RefreshPresence *func_L39_006D9328(void *, s32);
extern u8 D_00197830[];
extern u16 D_L39_00249C18[];
extern u8 D_001A5CD0[];

/* mp_clan_refresh: (clan, forceStats) Look up the current membership, synchronize local stats
 * and check the leader's availability. Return 1 on success, 0 on failure. */
s32 func_L39_006CEA18(RefreshMembership *clan, s32 forceStats) {
    RefreshRequest request;
    RefreshRecord stats;
    s32 opponent;
    s32 leader;
    RefreshLobby *lobby;
    s32 success;
    void *sessionKey;

    lobby = (RefreshLobby *)D_L39_0024D760;
    sessionKey = (void *)lobby->connection;
    request.messageId = D_L39_00249C18[0];
    func_001206F4((u8 *)&request + 0x15, sessionKey);
    request.first = 1;
    request.count = 1;
    clan->pending = 1;
    lobby->pending = 1;
    success = 1;
    lobby->startedAt = func_00130760(func_0012DCB0(), 0x24000);
    func_001961E8(func_0017D6F8(&request, D_00197830, 0));
    while (clan->pending != 0) {
        if (func_001961F8() != 0 || ((RefreshNetwork *)D_001A5CD0)->disconnected != 0) {
            lobby->error = 0x14;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x14;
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
    clan->pending = 0;
    if (clan->status >= 2) {
        lobby->error = 0x14;
        if (lobby->firstError == 0) {
            lobby->firstError = 0x14;
        }
        success = 0;
    }
    if (success != 0) {
        s32 clanId;
        s32 accountId;

        func_00120D28((s32)((RefreshNetwork *)D_001A5CD0)->tag, (s32)clan->tag, 4);
        ((RefreshNetwork *)D_001A5CD0)->tagEnd = 0;
        clanId = clan->clanId;
        accountId = *((RefreshLobby *)D_L39_0024D760)->account;
        if (((RefreshNetwork *)D_001A5CD0)->clanId != clanId || ((RefreshNetwork *)D_001A5CD0)->isLeader != clan->isLeader || forceStats != 0) {
            ((RefreshNetwork *)D_001A5CD0)->clanId = clanId;
            ((RefreshNetwork *)D_001A5CD0)->isLeader = clan->isLeader;
            func_00196208();
            if (func_L39_006D6E50(((RefreshLobby *)D_L39_0024D760)->stats, accountId, 0, &stats) != 0) {
                stats.clanId = clanId;
                stats.profileClanId = clanId;
                func_L39_006D6E30(((RefreshLobby *)D_L39_0024D760)->stats, 0, &stats);
            }
        }
        if (clan->isLeader != 0) {
            clan->leaderOnline = 1;
            if (func_L39_006D2F18(clan, &opponent, &leader) == 0 && opponent >= 0) {
                func_L39_006D2EF0(clan, -1, -1);
            }
        } else {
            RefreshPresence *player = func_L39_006D9328(((RefreshLobby *)D_L39_0024D760)->players, clan->leaderId);
            clan->leaderOnline = player != 0 && player->online != 0;
        }
    }
    return success;
}
/* localdecomp:end func_L39_006CEA18 */

/* localdecomp:start func_L39_006CECA0 */
extern s32 func_00120048(u8 *, u8 *, ...);
extern u8 D_L39_00249BC8[];

/* mp_clan_format_metadata: (text, words) Write opponent, leader and tag as three consecutive
 * eight-character fields and terminate the string. */
void func_L39_006CECA0(u8 *text, s32 *words) {
    u32 i = 0;
    u8 *cursor = text;
    s32 *source = words;

    do {
        func_00120048(cursor, D_L39_00249BC8, *source);
        i++;
        source++;
        cursor += 8;
    } while (i < 3);
    *(u8 *)((u8 *)text + i * 8) = 0;
}
/* localdecomp:end func_L39_006CECA0 */

/* localdecomp:start func_L39_006CED20 */
extern u8 D_L39_00249BC8[];
extern void func_001200E0(void *, void *, void *);

/* mp_clan_parse_metadata: (text, words) Parse the three fixed-width fields used for clan
 * challenge ids and the tag. */
void func_L39_006CED20(u8 *text, s32 *words)
{
    u32 i = 0;
    s32 *destination = words;
    u8 *cursor = text;

    do {
        func_001200E0(cursor, D_L39_00249BC8, destination);
        i++;
        destination++;
        cursor += 8;
    } while (i < 3);
}
/* localdecomp:end func_L39_006CED20 */

/* localdecomp:start func_L39_006CED88 */
typedef struct {
    s32 clanId;
    u8 name[0x24];
    s32 metadata[3];
    u8 isLeader;
    u8 leaderOnline;
    u8 pad36[2];
    s32 leaderId;
    u8 leaderName[0x20];
    u8 pending;
    u8 pad5D[3];
    s32 status;
} RefreshReplyMembership;
typedef struct {
    u8 pad0[0x30];
    s32 *account;
    u8 pad34[4];
    RefreshReplyMembership *clans;
} RefreshReplyLobby;
typedef struct {
    u8 pad0[0x38];
    s32 clanId;
    u8 name[0x20];
    u8 nameEnd;
    u8 isLeader;
    u8 pad5E[0x22];
    u8 tag;
    u8 pad81[0x28];
    u8 cachedLeader;
    u8 padAA[2];
    s32 cachedClan;
} RefreshReplyNetwork;
typedef struct {
    u8 pad0[0x18];
    s32 status;
    s32 clanId;
    u8 pad20[4];
    u8 name[0x20];
    s32 leaderId;
    u8 leaderName[0x20];
    s32 metadata[3];
} RefreshReply;
__asm__(".extern D_L39_0024D760, 16");
extern void *D_L39_0024D760;
extern u8 D_001A5CD0[];
extern u8 D_L39_00249C20[];
extern void *func_001206F4(void *, void *);
extern void func_0011D534(void *, s32, s32);
extern void func_00196208(void);
extern void func_L39_005958F8(s32, s32, s32);
extern void func_L39_006CED20(u8 *, s32 *);

/* mp_clan_refresh_reply: (reply) Publish the clan name, tag and leader or clear them when there
 * is no membership. End the pending query. */
void func_L39_006CED88(RefreshReply *reply) {
    RefreshReplyLobby *lobby = (RefreshReplyLobby *)D_L39_0024D760;
    RefreshReplyMembership *clan = lobby->clans;
    s32 *account = lobby->account;
    u8 clanName[0x20];
    s32 status = reply->status;

    clan->status = status;
    if (status != 0) {
        RefreshReplyNetwork *network = (RefreshReplyNetwork *)D_001A5CD0;
        network->clanId = -1;
        clan->clanId = -1;
        func_001206F4(clan->name, D_L39_00249C20);
        func_001206F4(network->name, D_L39_00249C20);
        clan->isLeader = 0;
        network->isLeader = 0;
        clan->leaderOnline = 0;
        func_0011D534(clan->metadata, 0, 0xC);
        clan->leaderId = -1;
        clan->leaderName[0] = D_L39_00249C20[0];
        network->cachedClan = -1;
        network->tag = 0;
        network->cachedLeader = 0;
        func_00196208();
    } else {
        RefreshReplyNetwork *network = (RefreshReplyNetwork *)D_001A5CD0;
        s32 clanId = reply->clanId;
        network->clanId = clanId;
        clan->clanId = clanId;
        func_L39_005958F8((s32)clanName, (s32)reply->name, 0x20);
        func_001206F4(clan->name, clanName);
        func_001206F4(network->name, clanName);
        /* Compare the returned leader id with this account. */
        if (reply->leaderId == *account) {
            clan->isLeader = 1;
            network->isLeader = 1;
        } else {
            clan->isLeader = 0;
            network->isLeader = 0;
        }
        func_L39_006CED20((u8 *)reply->metadata, clan->metadata);
        clan->leaderId = reply->leaderId;
        func_001206F4(clan->leaderName, reply->leaderName);
    }
    clan->pending = 0;
}
/* localdecomp:end func_L39_006CED88 */

/* localdecomp:start func_L39_006CEEE0 */
__asm__(".extern D_L39_0024D760, 16");
typedef struct {
    u16 messageId;
    u8 pad2[0x13];
    u8 sessionKey[0x13];
    s32 appId;
    u8 clanName[0x20];
} CreateRequest;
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
    u8 pad1D[0x33];
    void *connection;
} CreateLobby;
typedef struct {
    u8 pad0[0x64];
    u8 createPending;
    u8 pad65[3];
    s32 createStatus;
} CreateState;
typedef struct {
    u8 pad0[0x2DC];
    s32 disconnected;
} CreateNetwork;
extern u16 D_L39_00249C18[];
extern u8 D_00197790[];
extern void *func_001206F4(void *, void *);
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern s32 func_0017CD78(void *, u8 *, s32);
extern void func_001961E8(s32);
extern s32 func_001961F8(void);
extern void func_00195410(void);
extern void func_L39_005958A0(s32, s32, s32);
extern s32 func_00183BDC(void);

/* mp_clan_create: (clan, clanName) Create a clan and reload membership. Return 1 on success or
 * 0 on failure. */
s32 func_L39_006CEEE0(CreateState *clan, void *clanName) {
    CreateLobby *lobby;
    CreateRequest request;
    void *sessionKey;
    CreateNetwork *network;
    s32 success;

    lobby = D_L39_0024D760;
    sessionKey = lobby->connection;
    request.messageId = D_L39_00249C18[0];
    func_001206F4(request.sessionKey, sessionKey);
    request.appId = func_00183BDC();
    ((void (*)(void *, void *, s32))func_L39_005958A0)(request.clanName, clanName, 0x20);
    clan->createPending = 1;
    lobby->pending = 1;
    success = 1;
    lobby->startedAt = (s32) func_00130760(func_0012DCB0(), 0x24000);
    func_001961E8(func_0017CD78(&request, D_00197790, 0));
    network = (CreateNetwork *)D_001A5CD0;
    while (clan->createPending) {
        if (func_001961F8() != 0 || network->disconnected != 0) {
            lobby->error = 0x15;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x15;
            }
            success = 0;
            break;
        }
        lobby->pumping = 1;
        func_00195410();
        lobby->pumping = 0;
        if (!func_L39_006D8AD8((u8 *)lobby)) {
            success = 0;
            break;
        }
    }
    lobby->pending = 0;
    clan->createPending = 0;
    if (success) {
        if (clan->createStatus == -0x3CA) {
            lobby->error = 0x18;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x18;
            }
            success = 0;
        } else if (clan->createStatus == -0x3E0) {
            lobby->error = 0x24;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x24;
            }
            success = 0;
        } else if (clan->createStatus != 0) {
            lobby->error = 0x15;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x15;
            }
            success = 0;
        }
        if (success) {
            success = func_L39_006CEA18((RefreshMembership *)clan, 0);
        }
    }
    return success;
}
/* localdecomp:end func_L39_006CEEE0 */

/* localdecomp:start func_L39_006CF080 */
__asm__(".extern D_L39_0024D760, 16");
typedef struct { char pad[0x64]; char createPending; char pad2[3]; int createStatus; } CreateReplyState;
typedef struct { char pad[0x38]; CreateReplyState *clans; } CreateReplyLobby;

/* from rac4-decomp's func_L00_00766C00 */
/* mp_clan_create_reply: (reply) Save the create status and release the waiting request. */
void func_L39_006CF080(char *reply) {
    CreateReplyState *clan = ((CreateReplyLobby *)D_L39_0024D760)->clans;
    clan->createPending = 0;
    clan->createStatus = *(int *)(reply + 0x18);
}
/* localdecomp:end func_L39_006CF080 */


/* localdecomp:start func_L39_006CF0A0 */
typedef struct {
    s32 clanId;
    u8 pad4[0x68];
    u8 disbandPending;
    u8 pad6D[3];
    s32 disbandStatus;
} DisbandState;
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
} DisbandLobby;
extern u16 D_L39_00249C18[];
extern u8 D_L39_001977B8[];
typedef struct { u8 pad[0x2DC]; s32 disconnected; } DisbandNetwork;
extern u8 D_L39_001A5CD0[];
__asm__(".extern D_L39_0024D760, 16");
extern void *D_L39_0024D760;
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern void *func_001206F4(void *, void *);
extern s32 func_0017CDF8(void *, u8 *, s32);
extern void func_L39_001961E8(s32);
extern s32 func_L39_001961F8(void);
extern void func_L39_00195410(void);
extern s32 func_L39_006D8AD8(u8 *);
extern s32 func_L39_006CEA18(RefreshMembership *, s32);

/* mp_clan_disband: (clan) Disband the current clan and reload membership. Return 1 on success
 * or 0 on failure. */
s32 func_L39_006CF0A0(DisbandState *clan) {
    DisbandLobby *lobby = (DisbandLobby *)D_L39_0024D760;
    s32 success;
    struct { u16 messageId[1]; u8 pad2[0x13]; u8 sessionKey[0x13]; s32 clanId; u8 pad3[4]; } request;

    void *sessionKey = lobby->connection;
    request.messageId[0] = D_L39_00249C18[0];
    func_001206F4(request.sessionKey, sessionKey);
    request.clanId = clan->clanId;
    lobby->pending = clan->disbandPending = 1;
    lobby->startedAt = (s32) func_00130760(func_0012DCB0(), 0x24000);
    func_L39_001961E8(func_0017CDF8(&request, D_L39_001977B8, 0));
    success = 1;
    while (clan->disbandPending != 0) {
        if (func_L39_001961F8() != 0 || ((DisbandNetwork *)D_L39_001A5CD0)->disconnected != 0) {
            lobby->error = 0x16;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x16;
            }
            success = 0;
            break;
        }
        lobby->pumping = 1;
        func_L39_00195410();
        lobby->pumping = 0;
        if (func_L39_006D8AD8((u8 *)lobby) == 0) {
            success = 0;
            break;
        }
    }
    lobby->pending = 0;
    clan->disbandPending = 0;
    if (success != 0) {
        s32 status = clan->disbandStatus;
        s32 error;

        if (status == -0x3DE) {
            error = 0x23;
        } else if (status != 0) {
            error = 0x16;
        } else {
            goto done;
        }
        lobby->error = error;
        if (lobby->firstError == 0) {
            lobby->firstError = error;
        }
        success = 0;
    }
done:
    if (success != 0) {
        success = func_L39_006CEA18((RefreshMembership *)clan, 0);
    }
    return success;
}
/* localdecomp:end func_L39_006CF0A0 */

/* localdecomp:start func_L39_006CF218 */
typedef struct {
    u8 pad0[0x6C];
    s8 disbandPending;
    u8 pad1[3];
    s32 disbandStatus;
} DisbandReplyState;
typedef struct {
    u8 pad0[0x18];
    s32 status;
} DisbandReply;
typedef struct {
    u8 pad0[0x38];
    DisbandReplyState *clans;
} DisbandReplyLobby;
__asm__(".extern D_L39_0024D760, 16");

/* from rac4-decomp's func_L00_00766C00 */
/* mp_clan_disband_reply: (reply) Save the disband status and release the waiting request. */
void func_L39_006CF218(DisbandReply *reply) {
    DisbandReplyState *clan = ((DisbandReplyLobby *)D_L39_0024D760)->clans;
    clan->disbandPending = 0;
    clan->disbandStatus = reply->status;
}
/* localdecomp:end func_L39_006CF218 */

/* localdecomp:start func_L39_006CF238 */
typedef struct {
    u8 pad0[0x74];
    u8 transferPending;
    u8 pad75[3];
    s32 transferStatus;
} TransferLeadershipState;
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
    u8 pad1D[0x33];
    void *connection;
} TransferLeadershipLobby;
typedef struct {
    u16 messageId;
    u8 pad2[0x13];
    u8 sessionKey[0x13];
    s32 accountId;
    u8 name[0x24];
} TransferLeadershipRequest;
typedef struct {
    u8 pad0[0x2DC];
    s32 disconnected;
} TransferLeadershipNetwork;
__asm__(".extern D_L39_0024D760, 16");
extern void *D_L39_0024D760;
extern u16 D_L39_00249C18[];
extern u8 D_001977E0[];
extern u8 D_001A5CD0[];
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern void *func_001206F4(void *, void *);
extern void func_L39_005958A0(s32, s32, s32);
extern s32 func_0017CF78(void *, u8 *, s32);
extern void func_001961E8(s32);
extern s32 func_001961F8(void);
extern void func_00195410(void);
extern s32 func_L39_006D8AD8(u8 *);
extern s32 func_L39_006CEA18(RefreshMembership *, s32);

/* mp_clan_transfer_leadership: (clan, accountId, name) Transfer leadership to the named account
 * and refresh membership. Return 1 on success or 0 on failure. */
s32 func_L39_006CF238(TransferLeadershipState *clan, s32 accountId, void *name) {
    s32 success;
    TransferLeadershipLobby *lobby;
    TransferLeadershipRequest request;
    TransferLeadershipNetwork *network;

    void *sessionKey;

    lobby = (TransferLeadershipLobby *)D_L39_0024D760;
    sessionKey = lobby->connection;
    request.messageId = D_L39_00249C18[0];
    func_001206F4(request.sessionKey, sessionKey);
    request.accountId = accountId;
    func_L39_005958A0((s32)request.name, (s32)name, 0x20);
    clan->transferPending = 1;
    lobby->pending = 1;
    lobby->startedAt = (s32) func_00130760(func_0012DCB0(), 0x24000);
    func_001961E8(func_0017CF78(&request, D_001977E0, 0));
    network = (TransferLeadershipNetwork *)D_001A5CD0;
    success = 1;
    while (clan->transferPending) {
        if (func_001961F8() != 0 || network->disconnected != 0) {
            lobby->error = 0x16;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x16;
            }
            success = 0;
            break;
        }
        lobby->pumping = 1;
        func_00195410();
        lobby->pumping = 0;
        if (!func_L39_006D8AD8((u8 *)lobby)) {
            success = 0;
            break;
        }
    }
    lobby->pending = 0;
    clan->transferPending = 0;
    if (success) {
        if (clan->transferStatus == -0x3DE) {
            lobby->error = 0x23;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x23;
            }
            success = 0;
        } else if (clan->transferStatus != 0) {
            lobby->error = 0x17;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x17;
            }
            success = 0;
        }
        if (success) {
            success = func_L39_006CEA18((RefreshMembership *)clan, 0);
        }
    }
    return success;
}
/* localdecomp:end func_L39_006CF238 */

/* localdecomp:start func_L39_006CF3C8 */
__asm__(".extern D_L39_0024D760, 16");

/* from rac4-decomp's func_L00_00766C00 */
/* mp_clan_transfer_leadership_reply: (reply) Save the transfer leadership status and release
 * the waiting request. */
void func_L39_006CF3C8(void *reply) {
    void *clan;
    clan = (*(void **)((u8 *)D_L39_0024D760 + 0x38));
    (*(s8 *)((u8 *)(clan) + 0x74)) = 0;
    (*(s32 *)((u8 *)(clan) + 0x78)) = (s32) (*(s32 *)((u8 *)(reply) + 0x18));
}
/* localdecomp:end func_L39_006CF3C8 */

/* localdecomp:start func_L39_006CF3E8 */
__asm__(".extern D_L39_0024D760, 16");
typedef struct {
    u16 messageId;
    u8 pad2[0x13];
    u8 sessionKey[0x11];
    u8 text[0xC8];
} PostMessageRequest;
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
    u8 pad1D[0x33];
    void *connection;
} PostMessageLobby;
typedef struct {
    u8 pad0[0x7C];
    u8 postPending;
    u8 pad7D[3];
    s32 postStatus;
    u8 pad84[0x3EC - 0x84];
    u8 messagesActive;
    u8 pad3ED[7];
    u8 messagesPending;
} PostMessageState;
typedef struct {
    u8 pad0[0x2DC];
    s32 disconnected;
} PostMessageNetwork;
extern u16 D_L39_00249C18[];
extern u8 D_00197A10[];
extern void *func_001206F4(void *, void *);
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern s32 func_0017D378(void *, u8 *, s32);
extern void func_001961E8(s32);
extern s32 func_001961F8(void);
extern void func_00195410(void);
extern void func_L39_005958A0(s32, s32, s32);
s32 func_L39_006D0DD0(u8 *);

/* mp_clan_post_message: (clan, text) Post up to 200 bytes of clan text and refresh an idle
 * message list. Return 1 on success or 0 on failure. */
s32 func_L39_006CF3E8(PostMessageState *clan, void *text) {
    PostMessageLobby *lobby;
    PostMessageRequest request;
    void *sessionKey;
    PostMessageNetwork *network;
    s32 success;

    lobby = D_L39_0024D760;
    sessionKey = lobby->connection;
    request.messageId = D_L39_00249C18[0];
    func_001206F4(request.sessionKey, sessionKey);
    ((void (*)(void *, void *, s32))func_L39_005958A0)(request.text, text, 0xC8);
    clan->postPending = 1;
    lobby->pending = 1;
    success = 1;
    lobby->startedAt = (s32) func_00130760(func_0012DCB0(), 0x24000);
    func_001961E8(func_0017D378(&request, D_00197A10, 0));
    network = (PostMessageNetwork *)D_001A5CD0;
    while (clan->postPending) {
        if (func_001961F8() != 0 || network->disconnected != 0) {
            lobby->error = 0x1D;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x1D;
            }
            success = 0;
            break;
        }
        lobby->pumping = 1;
        func_00195410();
        lobby->pumping = 0;
        if (!func_L39_006D8AD8((u8 *)lobby)) {
            success = 0;
            break;
        }
    }
    lobby->pending = 0;
    clan->postPending = 0;
    if (success) {
        if (clan->postStatus == -0x3DE) {
            lobby->error = 0x23;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x23;
            }
            success = 0;
        } else if (clan->postStatus != 0) {
            lobby->error = 0x1D;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x1D;
            }
            success = 0;
        }
        if (success && clan->messagesActive && !clan->messagesPending) {
            success = func_L39_006D0DD0((u8 *)clan);
        }
    }
    return success;
}
/* localdecomp:end func_L39_006CF3E8 */

/* localdecomp:start func_L39_006CF588 */
typedef struct {
    u8 pad0[0x7c];
    s8 postPending;
    u8 pad1[0x80 - 0x7c - 1];
    s32 postStatus;
} PostMessageReplyState;
typedef struct {
    u8 pad0[0x18];
    s32 status;
} PostMessageReply;
typedef struct {
    u8 pad0[0x38];
    PostMessageReplyState *clans;
} PostMessageReplyLobby;
__asm__(".extern D_L39_0024D760, 16");

/* from rac4-decomp's func_L00_00766C00 */
/* mp_clan_post_message_reply: (reply) Save the post message status and release the waiting
 * request. */
void func_L39_006CF588(PostMessageReply *reply) {
    PostMessageReplyState *clan = ((PostMessageReplyLobby *)D_L39_0024D760)->clans;
    clan->postPending = 0;
    clan->postStatus = reply->status;
}
/* localdecomp:end func_L39_006CF588 */

/* localdecomp:start func_L39_006CF5A8 */
typedef struct {
    u16 messageId;
    char _p02[0x28 - 0x02];
    s32 messageIdToEdit;
    char _p2C[0xF4 - 0x2C];
} EditMessageRequest;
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
    s32 connection;
} EditMessageLobby;
typedef struct {
    char _p0[0x84];
    u8 editPending;
    char _p85[0x88 - 0x85];
    s32 editStatus;
    char _p8C[0x3EC - 0x8C];
    u8 messagesActive;
    char _p3ED[0x3F4 - 0x3ED];
    u8 messagesPending;
} EditMessageState;
typedef struct {
    char _p0[0x2DC];
    s32 disconnected;
} EditMessageNetwork;

extern void func_L39_005958A0(s32, s32, s32);
s32 func_0017D3F8(void *, void *, s32);
s32 func_L39_006D0DD0(u8 *);
__asm__(".extern D_L39_0024D760, 16");
extern u8 D_00197AB0[];

/* same shape as func_L39_006DCAD0 */
/* mp_clan_edit_message: (clan, messageId, text) Replace a clan message and refresh the list if
 * idle. Return 1 on success or 0 on failure. */
s32 func_L39_006CF5A8(EditMessageState *clan, s32 messageId, void *text) {
    EditMessageRequest request;
    EditMessageLobby *lobby;
    EditMessageNetwork *network;
    s32 success;
    s32 status;
    void *sessionKey;

    lobby = (EditMessageLobby *)D_L39_0024D760;
    sessionKey = (void *)lobby->connection;
    request.messageId = D_L39_00249C18[0];
    func_001206F4((u8 *)&request + 0x15, sessionKey);
    request.messageIdToEdit = messageId;
    func_L39_005958A0((s32)((u8 *)&request + 0x2C), (s32)text, 0xC8);
    clan->editPending = 1;
    lobby->pending = 1;
    success = 1;
    lobby->startedAt = func_00130760(func_0012DCB0(), 0x24000);
    func_001961E8(func_0017D3F8(&request, D_00197AB0, 0));
    network = (EditMessageNetwork *)D_001A5CD0;
    while (clan->editPending != 0) {
        if (func_001961F8() != 0 || network->disconnected != 0) {
            lobby->error = 0x1E;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x1E;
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
    clan->editPending = 0;
    if (success != 0) {
        if (clan->editStatus == -0x3DE) {
            lobby->error = 0x23;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x23;
            }
            success = 0;
        } else if (clan->editStatus != 0) {
            lobby->error = 0x1E;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x1E;
            }
            success = 0;
        }
    }
    if (success != 0 && clan->messagesActive != 0 && clan->messagesPending == 0) {
        success = func_L39_006D0DD0((u8 *)clan);
    }
    return success;
}
/* localdecomp:end func_L39_006CF5A8 */

/* localdecomp:start func_L39_006CF750 */
__asm__(".extern D_L39_0024D760, 16");
typedef struct { char pad[0x84]; char editPending; char pad2[3]; int editStatus; } EditMessageReplyState;
typedef struct { char pad[0x38]; EditMessageReplyState *clans; } EditMessageReplyLobby;

/* from rac4-decomp's func_L00_00766C00 */
/* mp_clan_edit_message_reply: (reply) Save the edit message status and release the waiting
 * request. */
void func_L39_006CF750(char *reply) {
    EditMessageReplyState *clan = ((EditMessageReplyLobby *)D_L39_0024D760)->clans;
    clan->editPending = 0;
    clan->editStatus = *(int *)(reply + 0x18);
}
/* localdecomp:end func_L39_006CF750 */

/* localdecomp:start func_L39_006CF770 */
typedef struct {
    u8 pad0[0x8C];
    u8 deletePending;
    u8 pad8D[3];
    s32 deleteStatus;
    u8 pad94[0x358];
    u8 messagesActive;
    u8 pad3ED[7];
    u8 messagesPending;
} DeleteMessageState;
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
    u8 pad1D[0x33];
    void *connection;
} DeleteMessageLobby;
typedef struct {
    u16 messageId;
    u8 pad2[0x13];
    u8 sessionKey[0x13];
    s32 messageIdToDelete;
    u8 pad2C[4];
} DeleteMessageRequest;
typedef struct {
    u8 pad0[0x2DC];
    s32 disconnected;
} DeleteMessageNetwork;
__asm__(".extern D_L39_0024D760, 16");
extern void *D_L39_0024D760;
extern u16 D_L39_00249C18[];
extern u8 D_00197AD8[];
extern u8 D_001A5CD0[];
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern void *func_001206F4(void *, void *);
extern s32 func_0017D478(void *, u8 *, s32);
extern void func_001961E8(s32);
extern s32 func_001961F8(void);
extern void func_00195410(void);
extern s32 func_L39_006D8AD8(u8 *);
extern s32 func_L39_006D0DD0(u8 *);

/* mp_clan_delete_message: (clan, messageId) Delete the specified message and refresh the list
 * if idle. Return 1 on success or 0 on failure. */
s32 func_L39_006CF770(DeleteMessageState *clan, s32 messageId) {
    s32 success;
    DeleteMessageLobby *lobby;
    DeleteMessageRequest request;
    DeleteMessageNetwork *network;
    void *sessionKey;

    lobby = (DeleteMessageLobby *)D_L39_0024D760;
    sessionKey = lobby->connection;
    request.messageId = D_L39_00249C18[0];
    func_001206F4(request.sessionKey, sessionKey);
    request.messageIdToDelete = messageId;
    clan->deletePending = 1;
    lobby->pending = 1;
    lobby->startedAt = (s32) func_00130760(func_0012DCB0(), 0x24000);
    func_001961E8(func_0017D478(&request, D_00197AD8, 0));
    network = (DeleteMessageNetwork *)D_001A5CD0;
    success = 1;
    while (clan->deletePending) {
        if (func_001961F8() != 0 || network->disconnected != 0) {
            lobby->error = 0x1F;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x1F;
            }
            success = 0;
            break;
        }
        lobby->pumping = 1;
        func_00195410();
        lobby->pumping = 0;
        if (!func_L39_006D8AD8((u8 *)lobby)) {
            success = 0;
            break;
        }
    }
    lobby->pending = 0;
    clan->deletePending = 0;
    if (success) {
        if (clan->deleteStatus == -0x3DE) {
            lobby->error = 0x23;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x23;
            }
            success = 0;
        } else if (clan->deleteStatus != 0) {
            lobby->error = 0x1F;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x1F;
            }
            success = 0;
        }
        if (success && clan->messagesActive != 0 && clan->messagesPending == 0) {
            success = func_L39_006D0DD0((u8 *)clan);
        }
    }
    return success;
}
/* localdecomp:end func_L39_006CF770 */

/* localdecomp:start func_L39_006CF900 */
__asm__(".extern D_L39_0024D760, 16");

/* from rac4-decomp's func_L00_00766C00 */
/* mp_clan_delete_message_reply: (reply) Save the delete message status and release the waiting
 * request. */
void func_L39_006CF900(void *reply) {
    void *clan;
    clan = (*(void **)((u8 *)D_L39_0024D760 + 0x38));
    (*(s8 *)((u8 *)(clan) + 0x8c)) = 0;
    (*(s32 *)((u8 *)(clan) + 0x90)) = (s32) (*(s32 *)((u8 *)(reply) + 0x18));
}
/* localdecomp:end func_L39_006CF900 */

/* localdecomp:start func_L39_006CF920 */
typedef struct {
    u16 messageId;
    u8 pad2[0x13];
    u8 sessionKey[0x13];
    s32 clanId;
    u8 message[0xD0];
} ChallengeRequest;
typedef struct {
    u8 pad0[0x94];
    u8 challengePending;
    u8 pad95[3];
    s32 challengeStatus;
    u8 pad9C[0x438];
    u8 challengeFilter;
    u8 pad4D5[3];
    s32 statusFilter;
    u8 challengesActive;
    u8 pad4DD[7];
    u8 challengesPending;
} ChallengeState;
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
    u8 pad1D[0x33];
    void *connection;
} ChallengeLobby;
typedef struct { u8 pad[0x2DC]; s32 disconnected; } ChallengeNetwork;
extern u16 D_L39_00249C18[];
extern u8 D_00197A38[];
__asm__(".extern D_L39_0024D760, 16");
extern void *D_L39_0024D760;
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern void *func_001206F4(void *, void *);
extern void func_L39_005958A0(s32, s32, s32);
extern s32 func_0017D4F8(void *, u8 *, s32);
extern void func_001961E8(s32);
extern s32 func_001961F8(void);
extern void func_00195410(void);
extern s32 func_L39_006D8AD8(u8 *);
extern s32 func_L39_006D2500(void *, s32, s32);

/* mp_clan_challenge: (clan, clanId, message) Challenge the target clan and reload the current
 * challenge search if idle. Return 1 on success or 0 on failure. */
s32 func_L39_006CF920(ChallengeState *clan, s32 clanId, s32 message) {
    ChallengeLobby *lobby = (ChallengeLobby *)D_L39_0024D760;
    s32 success;
    ChallengeRequest request;

    void *sessionKey = lobby->connection;

    request.messageId = D_L39_00249C18[0];
    func_001206F4(request.sessionKey, sessionKey);
    request.clanId = clanId;
    func_L39_005958A0((s32)request.message, message, 200);
    lobby->pending = clan->challengePending = 1;
    lobby->startedAt = (s32) func_00130760(func_0012DCB0(), 0x24000);
    func_001961E8(func_0017D4F8(&request, D_00197A38, 0));
    success = 1;
    while (clan->challengePending != 0) {
        if (func_001961F8() != 0 || ((ChallengeNetwork *)D_001A5CD0)->disconnected != 0) {
            lobby->error = 0x20;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x20;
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
    clan->challengePending = 0;
    if (success != 0) {
        if (clan->challengeStatus == -0x3DE) {
            lobby->error = 0x23;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x23;
            }
            success = 0;
        } else if (clan->challengeStatus != 0) {
            lobby->error = 0x20;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x20;
            }
            success = 0;
        }
    }
    if (success != 0 && clan->challengesActive != 0 && clan->challengesPending == 0) {
        success = func_L39_006D2500(clan, clan->challengeFilter, clan->statusFilter);
    }
    return success;
}
/* localdecomp:end func_L39_006CF920 */

/* localdecomp:start func_L39_006CFAD0 */
typedef struct {
    u8 pad0[0x94];
    s8 challengePending;
    u8 pad1[3];
    s32 challengeStatus;
} ChallengeReplyState;
typedef struct {
    u8 pad0[0x18];
    s32 status;
} ChallengeReply;
typedef struct {
    u8 pad0[0x38];
    ChallengeReplyState *clans;
} ChallengeReplyLobby;
__asm__(".extern D_L39_0024D760, 16");

/* from rac4-decomp's func_L00_00766C00 */
/* mp_clan_challenge_reply: (reply) Save the challenge status and release the waiting request. */
void func_L39_006CFAD0(ChallengeReply *reply) {
    ChallengeReplyState *clan = ((ChallengeReplyLobby *)D_L39_0024D760)->clans;
    clan->challengePending = 0;
    clan->challengeStatus = reply->status;
}
/* localdecomp:end func_L39_006CFAD0 */

/* localdecomp:start func_L39_006CFAF0 */
typedef struct {
    u16 messageId;
    u8 pad2[0x13];
    u8 sessionKey[0x13];
    s32 challengeId;
    s32 response;
    u8 message[0xCC];
} AnswerChallengeRequest;
typedef struct {
    u8 pad0[0x9C];
    u8 replyPending;
    u8 pad9D[3];
    s32 replyStatus;
    u8 padA4[0x430];
    u8 challengeFilter;
    u8 pad4D5[3];
    s32 statusFilter;
    u8 challengesActive;
    u8 pad4DD[7];
    u8 challengesPending;
} AnswerChallengeState;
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
    u8 pad1D[0x33];
    void *connection;
} AnswerChallengeLobby;
typedef struct { u8 pad[0x2DC]; s32 disconnected; } AnswerChallengeNetwork;
extern u16 D_L39_00249C18[];
extern u8 D_00197A88[];
extern u8 D_001A5CD0[];
__asm__(".extern D_L39_0024D760, 16");
extern void *D_L39_0024D760;
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern void *func_001206F4(void *, void *);
extern void func_L39_005958A0(s32, s32, s32);
extern s32 func_0017D578(void *, u8 *, s32);
extern void func_001961E8(s32);
extern s32 func_001961F8(void);
extern void func_00195410(void);
extern s32 func_L39_006D8AD8(u8 *);
/* defined in L39_006D08E8.c (S_006D2500 *); declared here as func_L39_006CFCD0 and L39_006D05A0.c do, with the return value */
extern s32 func_L39_006D2500(void *, s32, s32);

/* mp_clan_answer_challenge: (clan, challengeId, response, message) Send a response and text for
 * a challenge and refresh the active search if idle. Return 1 on success or 0 on failure. */
s32 func_L39_006CFAF0(AnswerChallengeState *clan, s32 challengeId, s32 response, s32 message) {
    AnswerChallengeLobby *lobby = (AnswerChallengeLobby *)D_L39_0024D760;
    s32 success;
    AnswerChallengeRequest request;

    void *sessionKey = lobby->connection;

    request.messageId = D_L39_00249C18[0];
    func_001206F4(request.sessionKey, sessionKey);
    request.challengeId = challengeId;
    request.response = response;
    func_L39_005958A0((s32)request.message, message, 200);
    lobby->pending = clan->replyPending = 1;
    lobby->startedAt = (s32) func_00130760(func_0012DCB0(), 0x24000);
    func_001961E8(func_0017D578(&request, D_00197A88, 0));
    success = 1;
    while (clan->replyPending != 0) {
        if (func_001961F8() != 0 || ((AnswerChallengeNetwork *)D_001A5CD0)->disconnected != 0) {
            lobby->error = 0x21;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x21;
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
    clan->replyPending = 0;
    if (success != 0) {
        if (clan->replyStatus == -0x3DE) {
            success = 0;
        } else if (clan->replyStatus != 0) {
            lobby->error = 0x19;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x19;
            }
            success = 0;
        }
    }
    if (success != 0 && clan->challengesActive != 0 && clan->challengesPending == 0) {
        success = func_L39_006D2500(clan, clan->challengeFilter, clan->statusFilter);
    }
    return success;
}
/* localdecomp:end func_L39_006CFAF0 */

/* localdecomp:start func_L39_006CFCB0 */
__asm__(".extern D_L39_0024D760, 16");
typedef struct { char pad[0x9c]; char replyPending; char pad2[3]; int replyStatus; } AnswerChallengeReplyState;
typedef struct { char pad[0x38]; AnswerChallengeReplyState *clans; } AnswerChallengeReplyLobby;

/* from rac4-decomp's func_L00_00766C00 */
/* mp_clan_answer_challenge_reply: (reply) Save the answer challenge status and release the
 * waiting request. */
void func_L39_006CFCB0(char *reply) {
    AnswerChallengeReplyState *clan = ((AnswerChallengeReplyLobby *)D_L39_0024D760)->clans;
    clan->replyPending = 0;
    clan->replyStatus = *(int *)(reply + 0x18);
}
/* localdecomp:end func_L39_006CFCB0 */

/* localdecomp:start func_L39_006CFCD0 */
__asm__(".extern D_L39_0024D760, 16");
typedef struct {
    u16 messageId;
    u8 pad2[0x13];
    u8 sessionKey[0x13];
    s32 challengeId;
} RevokeChallengeRequest;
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
    u8 pad1D[0x33];
    void *connection;
} RevokeChallengeLobby;
typedef struct {
    u8 pad0[0xA4];
    u8 revokePending;
    u8 padA5[3];
    s32 revokeStatus;
    u8 padAC[0x4D4 - 0xAC];
    u8 challengeFilter;
    u8 pad4D5[3];
    s32 statusFilter;
    u8 challengesActive;
    u8 pad4DD[7];
    u8 challengesPending;
} RevokeChallengeState;
typedef struct {
    u8 pad0[0x2DC];
    s32 disconnected;
} RevokeChallengeNetwork;
extern u16 D_L39_00249C18[];
extern u8 D_00197A60[];
extern void *func_001206F4(void *, void *);
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern s32 func_0017D5F8(void *, u8 *, s32);
extern void func_001961E8(s32);
extern s32 func_001961F8(void);
extern void func_00195410(void);
extern s32 func_L39_006D8AD8(u8 *);
extern s32 func_L39_006D2500(void *, s32, s32);

/* mp_clan_revoke_challenge: (clan, challengeId) Withdraw the challenge and refresh the active
 * search if idle. Return 1 on success or 0 on failure. */
s32 func_L39_006CFCD0(RevokeChallengeState *clan, s32 challengeId) {
    RevokeChallengeLobby *lobby;
    RevokeChallengeRequest request;
    void *sessionKey;
    RevokeChallengeNetwork *network;
    s32 success;

    lobby = D_L39_0024D760;
    sessionKey = lobby->connection;
    request.messageId = D_L39_00249C18[0];
    func_001206F4(request.sessionKey, sessionKey);
    request.challengeId = challengeId;
    clan->revokePending = 1;
    lobby->pending = 1;
    success = 1;
    lobby->startedAt = (s32) func_00130760(func_0012DCB0(), 0x24000);
    func_001961E8(func_0017D5F8(&request, D_00197A60, 0));
    network = (RevokeChallengeNetwork *)D_001A5CD0;
    while (clan->revokePending) {
        if (func_001961F8() != 0 || network->disconnected != 0) {
            lobby->error = 0x22;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x22;
            }
            success = 0;
            break;
        }
        lobby->pumping = 1;
        func_00195410();
        lobby->pumping = 0;
        if (!func_L39_006D8AD8((u8 *)lobby)) {
            success = 0;
            break;
        }
    }
    lobby->pending = 0;
    clan->revokePending = 0;
    if (success) {
        if (clan->revokeStatus == -0x3DE) {
            lobby->error = 0x23;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x23;
            }
            success = 0;
        } else if (clan->revokeStatus != 0) {
            lobby->error = 0x22;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x22;
            }
            success = 0;
        }
        if (success && clan->challengesActive && !clan->challengesPending) {
            success = func_L39_006D2500(clan, clan->challengeFilter, clan->statusFilter);
        }
    }
    return success;
}
/* localdecomp:end func_L39_006CFCD0 */

/* localdecomp:start func_L39_006CFE68 */
typedef struct {
    u8 pad0[0xa4];
    s8 revokePending;
    u8 pad1[0xa8 - 0xa4 - 1];
    s32 revokeStatus;
} RevokeChallengeReplyState;
typedef struct {
    u8 pad0[0x18];
    s32 status;
} RevokeChallengeReply;
typedef struct {
    u8 pad0[0x38];
    RevokeChallengeReplyState *clans;
} RevokeChallengeReplyLobby;
__asm__(".extern D_L39_0024D760, 16");

/* from rac4-decomp's func_L00_00766C00 */
/* mp_clan_revoke_challenge_reply: (reply) Save the revoke challenge status and release the
 * waiting request. */
void func_L39_006CFE68(RevokeChallengeReply *reply) {
    RevokeChallengeReplyState *clan = ((RevokeChallengeReplyLobby *)D_L39_0024D760)->clans;
    clan->revokePending = 0;
    clan->revokeStatus = reply->status;
}
/* localdecomp:end func_L39_006CFE68 */

/* localdecomp:start func_L39_006CFE88 */
__asm__(".extern D_L39_0024D760, 16");

/* from rac4-decomp's func_L00_00766C00 */
/* mp_clan_receive_slot_37: (reply) Store the status from clan callback slot 37 and clear the
 * wait byte at 0xAC. */
void func_L39_006CFE88(void *reply) {
    void *clan;
    clan = (*(void **)((u8 *)D_L39_0024D760 + 0x38));
    (*(s8 *)((u8 *)(clan) + 0xac)) = 0;
    (*(s32 *)((u8 *)(clan) + 0xb0)) = (s32) (*(s32 *)((u8 *)(reply) + 0x18));
}
/* localdecomp:end func_L39_006CFE88 */

/* localdecomp:start func_L39_006CFEA8 */
typedef struct {
    u16 messageId;
    u8 pad2[0x13];
    u8 sessionKey[0x13];
    s32 accountId;
    u8 message[0xD0];
} InviteRequest;
typedef struct {
    u8 pad0[0xB4];
    u8 invitePending;
    u8 padB5[3];
    s32 inviteStatus;
    u8 padBC[0x368];
    u8 sentActive;
    u8 pad425[7];
    u8 sentPending;
} InviteState;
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
    u8 pad1D[0x33];
    void *connection;
} InviteLobby;
typedef struct { u8 pad[0x2DC]; s32 disconnected; } InviteNetwork;
extern u16 D_L39_00249C18[];
extern u8 D_00197970[];
__asm__(".extern D_L39_0024D760, 16");
extern void *D_L39_0024D760;
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern void *func_001206F4(void *, void *);
extern void func_L39_005958A0(s32, s32, s32);
extern s32 func_0017D078(void *, u8 *, s32);
extern void func_001961E8(s32);
extern s32 func_001961F8(void);
extern void func_00195410(void);
extern s32 func_L39_006D8AD8(u8 *);

/* mp_clan_invite: (clan, accountId, message) Send a clan invitation with text and refresh
 * outgoing invitations if idle. Return 1 on success or 0 on failure. */
s32 func_L39_006CFEA8(InviteState *clan, s32 accountId, s32 message) {
    InviteLobby *lobby = (InviteLobby *)D_L39_0024D760;
    s32 success;
    InviteRequest request;

    void *sessionKey = lobby->connection;

    request.messageId = D_L39_00249C18[0];
    func_001206F4(request.sessionKey, sessionKey);
    request.accountId = accountId;
    func_L39_005958A0((s32)request.message, message, 200);
    lobby->pending = clan->invitePending = 1;
    lobby->startedAt = (s32) func_00130760(func_0012DCB0(), 0x24000);
    func_001961E8(func_0017D078(&request, D_00197970, 0));
    success = 1;
    while (clan->invitePending != 0) {
        if (func_001961F8() != 0 || ((InviteNetwork *)D_001A5CD0)->disconnected != 0) {
            lobby->error = 0x19;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x19;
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
    clan->invitePending = 0;
    if (success != 0) {
        if (clan->inviteStatus == -0x3DE) {
            success = 0;
        } else if (clan->inviteStatus == -0x3E6) {
            lobby->error = 0xF;
            if (lobby->firstError == 0) {
                lobby->firstError = 0xF;
            }
            success = 0;
        } else if (clan->inviteStatus != 0) {
            lobby->error = 0x19;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x19;
            }
            success = 0;
        }
    }
    if (success != 0 && clan->sentActive != 0 && clan->sentPending == 0) {
        success = func_L39_006D1658((u8 *)clan);
    }
    return success;
}
/* localdecomp:end func_L39_006CFEA8 */

/* localdecomp:start func_L39_006D0058 */
typedef struct {
    u8 pad0[0xB4];
    s8 invitePending;
    u8 pad1[3];
    s32 inviteStatus;
} InviteReplyState;
typedef struct {
    u8 pad0[0x18];
    s32 status;
} InviteReply;
typedef struct {
    u8 pad0[0x38];
    InviteReplyState *clans;
} InviteReplyLobby;
__asm__(".extern D_L39_0024D760, 16");

/* from rac4-decomp's func_L00_00766C00 */
/* mp_clan_invite_reply: (reply) Save the invite status and release the waiting request. */
void func_L39_006D0058(InviteReply *reply) {
    InviteReplyState *clan = ((InviteReplyLobby *)D_L39_0024D760)->clans;
    clan->invitePending = 0;
    clan->inviteStatus = reply->status;
}
/* localdecomp:end func_L39_006D0058 */

/* localdecomp:start func_L39_006D0078 */
typedef struct {
    u8 pad0[0xC4];
    u8 cancelPending;
    u8 padC5[3];
    s32 cancelStatus;
    u8 padCC[0x358];
    u8 sentActive;
    u8 pad425[7];
    u8 sentPending;
} RevokeInviteState;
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
    u8 pad1D[0x33];
    void *connection;
} RevokeInviteLobby;
typedef struct {
    u16 messageId;
    u8 pad2[0x13];
    u8 sessionKey[0x13];
    s32 accountId;
    u8 pad2C[4];
} RevokeInviteRequest;
typedef struct {
    u8 pad0[0x2DC];
    s32 disconnected;
} RevokeInviteNetwork;
__asm__(".extern D_L39_0024D760, 16");
extern void *D_L39_0024D760;
extern u16 D_L39_00249C18[];
extern u8 D_001979C0[];
extern u8 D_001A5CD0[];
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern void *func_001206F4(void *, void *);
extern s32 func_0017D278(void *, u8 *, s32);
extern void func_001961E8(s32);
extern s32 func_001961F8(void);
extern void func_00195410(void);
extern s32 func_L39_006D8AD8(u8 *);
extern s32 func_L39_006D1658(u8 *);


/* mp_clan_revoke_invite: (clan, accountId) Withdraw the invitation sent to this account and
 * refresh outgoing invitations if idle. Return 1 on success or 0 on failure. */
s32 func_L39_006D0078(RevokeInviteState *clan, s32 accountId) {
    s32 success;
    RevokeInviteLobby *lobby;
    RevokeInviteRequest request;
    RevokeInviteNetwork *network;
    void *sessionKey;

    lobby = (RevokeInviteLobby *)D_L39_0024D760;
    sessionKey = lobby->connection;
    request.messageId = D_L39_00249C18[0];
    func_001206F4(request.sessionKey, sessionKey);
    request.accountId = accountId;
    clan->cancelPending = 1;
    lobby->pending = 1;
    lobby->startedAt = (s32) func_00130760(func_0012DCB0(), 0x24000);
    func_001961E8(func_0017D278(&request, D_001979C0, 0));
    network = (RevokeInviteNetwork *)D_001A5CD0;
    success = 1;
    while (clan->cancelPending) {
        if (func_001961F8() != 0 || network->disconnected != 0) {
            lobby->error = 0x1A;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x1A;
            }
            success = 0;
            break;
        }
        lobby->pumping = 1;
        func_00195410();
        lobby->pumping = 0;
        if (!func_L39_006D8AD8((u8 *)lobby)) {
            success = 0;
            break;
        }
    }
    lobby->pending = 0;
    clan->cancelPending = 0;
    if (success) {
        if (clan->cancelStatus == -0x3DE) {
            lobby->error = 0x23;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x23;
            }
            success = 0;
        } else if (clan->cancelStatus != 0) {
            lobby->error = 0x1A;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x1A;
            }
            success = 0;
        }
        if (success && clan->sentActive != 0 && clan->sentPending == 0) {
            success = func_L39_006D1658((u8 *)clan);
        }
    }
    return success;
}
/* localdecomp:end func_L39_006D0078 */

/* localdecomp:start func_L39_006D0208 */
__asm__(".extern D_L39_0024D760, 16");
typedef struct { char pad[0xc4]; char cancelPending; char pad2[3]; int cancelStatus; } RevokeInviteReplyState;
typedef struct { char pad[0x38]; RevokeInviteReplyState *clans; } RevokeInviteReplyLobby;

/* from rac4-decomp's func_L00_00766C00 */
/* mp_clan_revoke_invite_reply: (reply) Save the revoke invite status and release the waiting
 * request. */
void func_L39_006D0208(char *reply) {
    RevokeInviteReplyState *clan = ((RevokeInviteReplyLobby *)D_L39_0024D760)->clans;
    clan->cancelPending = 0;
    clan->cancelStatus = *(int *)(reply + 0x18);
}
/* localdecomp:end func_L39_006D0208 */

/* localdecomp:start func_L39_006D0228 */
typedef struct {
    s32 clanId;
    u8 pad4[0xC8];
    u8 removePending;
    u8 padCD[3];
    s32 removeStatus;
} RemoveMemberState;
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
} RemoveMemberLobby;
extern u16 D_L39_00249C18[];
extern u8 D_001979E8[];
typedef struct { u8 pad[0x2DC]; s32 disconnected; } RemoveMemberNetwork;
extern u8 D_001A5CD0[];
__asm__(".extern D_L39_0024D760, 16");
extern void *D_L39_0024D760;
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern void *func_001206F4(void *, void *);
extern s32 func_0017CFF8(void *, u8 *, s32);
extern void func_001961E8(s32);
extern s32 func_001961F8(void);
extern void func_00195410(void);
extern s32 func_L39_006D8AD8(u8 *);

/* mp_clan_remove_member: (clan, accountId) Remove the specified account from the current clan
 * and translate any failure to a lobby error. Return 1 on success or 0 on failure. */
s32 func_L39_006D0228(RemoveMemberState *clan, s32 accountId) {
    RemoveMemberLobby *lobby = (RemoveMemberLobby *)D_L39_0024D760;
    s32 success;
    struct { u16 messageId[1]; u8 pad2[0x13]; u8 sessionKey[0x13]; s32 accountId; s32 clanId; } request;

    void *sessionKey = lobby->connection;
    request.messageId[0] = D_L39_00249C18[0];
    func_001206F4(request.sessionKey, sessionKey);
    request.accountId = accountId;
    request.clanId = clan->clanId;
    lobby->pending = clan->removePending = 1;
    lobby->startedAt = (s32) func_00130760(func_0012DCB0(), 0x24000);
    func_001961E8(func_0017CFF8(&request, D_001979E8, 0));
    success = 1;
    while (clan->removePending != 0) {
        if (func_001961F8() != 0 || ((RemoveMemberNetwork *)D_001A5CD0)->disconnected != 0) {
            lobby->error = 0x1C;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x1C;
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
    clan->removePending = 0;
    if (success != 0) {
        s32 status = clan->removeStatus;
        s32 error;

        if (status == -0x3DE) {
            error = 0x23;
        } else if (status != 0) {
            error = 0x1C;
        } else {
            return success;
        }
        lobby->error = error;
        if (lobby->firstError == 0) {
            lobby->firstError = error;
        }
        success = 0;
    }
    return success;
}
/* localdecomp:end func_L39_006D0228 */

/* localdecomp:start func_L39_006D0398 */
typedef struct {
    u8 pad0[0xcc];
    s8 removePending;
    u8 pad1[0xd0 - 0xcc - 1];
    s32 removeStatus;
} RemoveMemberReplyState;
typedef struct {
    u8 pad0[0x18];
    s32 status;
} RemoveMemberReply;
typedef struct {
    u8 pad0[0x38];
    RemoveMemberReplyState *clans;
} RemoveMemberReplyLobby;
__asm__(".extern D_L39_0024D760, 16");

/* from rac4-decomp's func_L00_00766C00 */
/* mp_clan_remove_member_reply: (reply) Save the remove member status and release the waiting
 * request. */
void func_L39_006D0398(RemoveMemberReply *reply) {
    RemoveMemberReplyState *clan = ((RemoveMemberReplyLobby *)D_L39_0024D760)->clans;
    clan->removePending = 0;
    clan->removeStatus = reply->status;
}
/* localdecomp:end func_L39_006D0398 */
extern u8 D_L39_001A5CD0[];

/* localdecomp:start func_L39_006D03B8 */
__asm__(".extern D_L39_0024D760, 16");
typedef struct {
    u16 messageId;
    u8 pad2[0x13];
    u8 sessionKey[0x13];
    s32 invitationId;
    s32 response;
    u8 message[0xC8];
} AnswerInviteRequest;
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
    u8 pad1D[0x33];
    void *connection;
} AnswerInviteLobby;
typedef struct {
    u8 pad0[0xBC];
    u8 answerPending;
    u8 padBD[3];
    s32 answerStatus;
} AnswerInviteState;
typedef struct {
    u8 pad0[0x2DC];
    s32 disconnected;
} AnswerInviteNetwork;
extern u16 D_L39_00249C18[];
extern u8 D_L39_00197998[];
extern void *func_001206F4(void *, void *);
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern s32 func_0017D1F8(void *, u8 *, s32);
extern void func_L39_001961E8(s32);
extern s32 func_L39_001961F8(void);
extern void func_L39_00195410(void);
extern s32 func_L39_006D8AD8(u8 *);
extern s32 func_L39_006CEA18(RefreshMembership *, s32);
extern void func_L39_005958A0(s32, s32, s32);

/* mp_clan_answer_invite: (clan, invitationId, response, message) Respond to an invitation and
 * reload the local account's membership. Return 1 on success or 0 on failure. */
s32 func_L39_006D03B8(AnswerInviteState *clan, s32 invitationId, s32 response, void *message) {
    AnswerInviteLobby *lobby;
    AnswerInviteRequest request;
    void *sessionKey;
    AnswerInviteNetwork *network;
    s32 success;

    lobby = D_L39_0024D760;
    sessionKey = lobby->connection;

    request.messageId = D_L39_00249C18[0];
    func_001206F4(request.sessionKey, sessionKey);
    request.invitationId = invitationId;
    request.response = response;
    ((void (*)(void *, void *, s32))func_L39_005958A0)(request.message, message, 0xC8);
    clan->answerPending = 1;
    lobby->pending = 1;
    success = 1;
    lobby->startedAt = (s32) func_00130760(func_0012DCB0(), 0x24000);
    func_L39_001961E8(func_0017D1F8(&request, D_L39_00197998, 0));
    network = (AnswerInviteNetwork *)D_L39_001A5CD0;
    while (clan->answerPending) {
        if (func_L39_001961F8() != 0 || network->disconnected != 0) {
            lobby->error = 0x1B;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x1B;
            }
            success = 0;
            break;
        }
        lobby->pumping = 1;
        func_L39_00195410();
        lobby->pumping = 0;
        if (!func_L39_006D8AD8((u8 *)lobby)) {
            success = 0;
            break;
        }
    }
    lobby->pending = 0;
    clan->answerPending = 0;
    if (success) {
        if (clan->answerStatus) {
            lobby->error = 0x19;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x19;
            }
            success = 0;
        }
        if (success) {
            success = func_L39_006CEA18((RefreshMembership *)clan, 0);
        }
    }
    return success;
}
/* localdecomp:end func_L39_006D03B8 */

/* localdecomp:start func_L39_006D0550 */
__asm__(".extern D_L39_0024D760, 16");

/* from rac4-decomp's func_L00_00766C00 */
/* mp_clan_answer_invite_reply: (reply) Save the answer invite status and release the waiting
 * request. */
void func_L39_006D0550(void *reply) {
    void *clan;
    clan = (*(void **)((u8 *)D_L39_0024D760 + 0x38));
    (*(s8 *)((u8 *)(clan) + 0xbc)) = 0;
    (*(s32 *)((u8 *)(clan) + 0xc0)) = (s32) (*(s32 *)((u8 *)(reply) + 0x18));
}
/* localdecomp:end func_L39_006D0550 */
