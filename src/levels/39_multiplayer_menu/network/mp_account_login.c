#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/variants/levels/39_multiplayer_menu/network/mp_account_login.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/gameplay_types.h"
#include "structs/network_types.h"
#include "structs/globals_network.h"

typedef struct BuddyListFetch {
    u8 enabled;
    u8 pad1[7];
    u8 active;
    u8 pad9[3];
    s32 unk_0C;
} BuddyListFetch;

/* localdecomp:start func_L39_006CCE90 */
typedef struct {
    /* 0x00 */ u16 messageId;
    /* 0x02 */ u8 unk_02[0x13];
    /* 0x15 */ u8 unk_15[0x11];
    /* 0x26 */ u8 unk_26[0x20];
    /* 0x46 */ u8 unk_46[0x20];
} LoginRequest;
typedef struct {
    char _p0[0x4];
    char name[0x20];
    u8 nameEnd;
    char _p25[0x30 - 0x25];
    u8 loginPending;
    char _p31[0x6C - 0x31];
    s32 loginStatus;
} LoginAccount;

void mp_strncpy(s32, s32, s32);
void *mp_strcpy(void *, void *);
s32 mp_strlen(void *);
extern void text_to_utf8_n(s32, s32, s32);
long timer_ticks(void);
long divide_u64(long, long);
s32 medius_send_login(void *, void *, s32);
void net_set_request_status(s32);
s32 net_get_request_status(void);
void mp_net_pump(void);
s32 net_request_check_timeout(u8 *);
extern u8 D_00197678[];
extern void *mp_lobby_context_sda;
extern u16 mp_account_message_id[];
extern u8 mp_network_state[];

/* same shape as `mp_session_close_session` */
/*
 * Encode credentials and wait for the login reply while pumping the network. Return 1 on success
 * or 0 on failure or timeout.
 */
s32 mp_account_login(LoginAccount *account, void *name, void *password) {
    LoginRequest request;
    struct MpLobbyContext *lobby;
    struct MpNetworkState *network;
    s32 success;

    lobby = mp_lobby_context_sda;
    mp_strncpy((s32)account->name, (s32)name, 0x20);
    account->nameEnd = 0;
    /* The message id starts at byte zero. The session key starts at 0x15. */
    request.messageId = mp_account_message_id[0];
    mp_strcpy(request.unk_15, (void *)*(s32 *)&lobby->connection);
    text_to_utf8_n((s32)(request.unk_26), (s32)account->name, mp_strlen(account->name));
    text_to_utf8_n((s32)(request.unk_46), (s32)password, 0x20);
    account->loginPending = 1;
    lobby->pending = 1;
    success = 1;
    lobby->started_at = divide_u64(timer_ticks(), 0x24000);
    net_set_request_status(medius_send_login(&request, D_00197678, 0));
    network = (struct MpNetworkState *)mp_network_state;
    while (account->loginPending != 0) {
        if (net_get_request_status() != 0 || network->error != 0) {
            lobby->error = 9;
            if (lobby->first_error == 0) {
                lobby->first_error = 9;
            }
            success = 0;
            break;
        }
        /* Mark the network pump so callbacks can complete this request. */
        lobby->pumping = 1;
        mp_net_pump();
        lobby->pumping = 0;
        if (net_request_check_timeout((u8 *)lobby) == 0) {
            success = 0;
            break;
        }
    }
    lobby->pending = 0;
    account->loginPending = 0;
    if (success != 0) {
        if (account->loginStatus != 0) {
            lobby->error = 9;
            if (lobby->first_error == 0) {
                lobby->first_error = 9;
            }
            success = 0;
        }
    }
    if (success != 0) {
        lobby->error = 0;
        lobby->first_error = 0;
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
    u16 messageId;
    u8 pad2[0x13];
    u8 sessionKey[0x1B];
} LogoutRequest;
__asm__(".extern D_L39_0024D760, 16");
extern void *mp_lobby_context;
extern u8 D_001976A0[];
extern long timer_ticks(void);
extern long divide_u64(long, long);
extern void *mp_strcpy(void *, void *);
extern s32 medius_send_logout(void *, u8 *, s32);
extern void net_set_request_status(s32);
extern s32 net_get_request_status(void);
extern void mp_net_pump(void);
extern s32 net_request_check_timeout(u8 *);

/* Wait for logout. Return 1 for success, including an ignored server status, or 0 on failure. */
s32 mp_account_logout(LogoutState *account, s32 ignoreStatus) {
    s32 success;
    struct MpLobbyContext *lobby;
    LogoutRequest request;
    struct MpNetworkState *network;

    request.messageId = mp_account_message_id[0];
    lobby = mp_lobby_context;
    mp_strcpy(request.sessionKey, lobby->connection);
    account->logoutPending = 1;
    lobby->pending = 1;
    lobby->started_at = divide_u64(timer_ticks(), 0x24000);
    net_set_request_status(medius_send_logout(&request, D_001976A0, 0));
    network = (struct MpNetworkState *)mp_network_state;
    success = 1;
    while (account->logoutPending) {
        if (net_get_request_status() != 0 || network->error != 0) {
            lobby->error = 0xB;
            if (lobby->first_error == 0) {
                lobby->first_error = 0xB;
            }
            success = 0;
            break;
        }
        lobby->pumping = 1;
        mp_net_pump();
        lobby->pumping = 0;
        if (!net_request_check_timeout((u8 *)lobby)) {
            success = 0;
            break;
        }
    }
    lobby->pending = 0;
    account->logoutPending = 0;
    if (success) {
        if (account->logoutStatus != 0 && ignoreStatus == 0) {
            lobby->error = 0xB;
            if (lobby->first_error == 0) {
                lobby->first_error = 0xB;
            }
            success = 0;
        }
        if (ignoreStatus) {
            net_set_request_status(0);
        }
        if (success) {
            lobby->error = 0;
            lobby->first_error = 0;
        }
    }
    return success;
}
/* localdecomp:end func_L39_006CD038 */

/* localdecomp:start func_L39_006CD1B8 */
typedef struct {
    /* 0x00 */ u8 bytes[32];
} __attribute__((packed)) ReceiveSlot5Block;
typedef struct {
    /* 0x00 */ u8 pad[0x2d];
    /* 0x2D */ u8 pending;
    /* 0x2E */ u8 pad2[6];
    /* 0x34 */ ReceiveSlot5Block reply;
} ReceiveSlot5State;
typedef struct {
    /* 0x00 */ u8 pad[0x1d];
    /* 0x1D */ u8 ignoreReplies;
    /* 0x1E */ u8 pad2[0x12];
    /* 0x30 */ ReceiveSlot5State *account;
} ReceiveSlot5Lobby;
__asm__(".extern D_L39_0024D760, 16");

/* from rac4-decomp's func_L00_00765F58 */
/*
 * Store the 32-byte account reply for callback slot 5 and clear its wait flag unless replies are
 * disabled.
 */
void mp_account_receive_slot_5(ReceiveSlot5Block *reply) {
    ReceiveSlot5Lobby *lobby = (mp_lobby_context);
    ReceiveSlot5State *account = lobby->account;
    if (lobby->ignoreReplies == 0) {
        account->reply = *reply;
        account->pending = 0;
    }
}
/* localdecomp:end func_L39_006CD1B8 */

/* localdecomp:start func_L39_006CD218 */
__asm__(".extern D_L39_0024D760, 16");
typedef struct {
    /* 0x00 */ int words[7];
} ReceiveSlot6Block;
typedef struct {
    /* 0x000 */ char pad[0x2E];
    /* 0x02E */ unsigned char pending;
    /* 0x02F */ char pad2[0xE9];
    /* 0x118 */ ReceiveSlot6Block reply;
} ReceiveSlot6State;
typedef struct {
    /* 0x00 */ char pad[0x1D];
    /* 0x1D */ unsigned char ignoreReplies;
    /* 0x1E */ char pad2[0x12];
    /* 0x30 */ ReceiveSlot6State *account;
} ReceiveSlot6Lobby;

/* from rac4-decomp's func_L00_00765FB8 */
/* Copy the seven-word reply for account callback 6 and clear its pending flag. */
void mp_account_receive_slot_6(ReceiveSlot6Block *reply) {
    ReceiveSlot6Lobby *lobby = (mp_lobby_context);
    ReceiveSlot6State *account = lobby->account;
    if (!lobby->ignoreReplies) {
        account->reply = *reply;
        account->pending = 0;
    }
}
/* localdecomp:end func_L39_006CD218 */

/* localdecomp:start func_L39_006CD270 */
__asm__(".extern D_L39_0024D760, 16");
typedef struct {
    /* 0x000 */ char pad[0x2F];
    /* 0x02F */ unsigned char pending;
    /* 0x030 */ char pad2[0xE8];
    /* 0x118 */ ReceiveSlot6Block reply;
} ReceiveSlot4State;
typedef struct {
    /* 0x00 */ char pad[0x1D];
    /* 0x1D */ unsigned char ignoreReplies;
    /* 0x1E */ char pad2[0x12];
    /* 0x30 */ ReceiveSlot4State *account;
} ReceiveSlot4Lobby;

/* from rac4-decomp's func_L00_00765FB8 */
/* Copy the seven-word reply for account callback 4 and clear its pending flag. */
void mp_account_receive_slot_4(ReceiveSlot6Block *reply) {
    ReceiveSlot4Lobby *lobby = (mp_lobby_context);
    ReceiveSlot4State *account = lobby->account;
    if (!lobby->ignoreReplies) {
        account->reply = *reply;
        account->pending = 0;
    }
}
/* localdecomp:end func_L39_006CD270 */

/* localdecomp:start func_L39_006CD2C8 */
typedef struct {
    /* 0x00 */ s32 words[0x31];
} LoginReplyBlock;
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
__asm__(".extern D_L39_0024D760, 16");

/* Translate login errors, copy the account id into network state and release the login wait. */
void mp_account_login_reply(LoginReplyBlock *reply) {
    LoginReplyLobby *lobby = mp_lobby_context;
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
        ((struct MpNetworkState *)mp_network_state)->account = accountId;
        account->location = 0;
        ((struct MpNetworkState *)mp_network_state)->city_id = 0;
        account->flag = 0;
        ((struct MpNetworkState *)mp_network_state)->unk_74[0] = 0;
        account->loginReply = *reply;
        account->loginPending = 0;
    }
}
/* localdecomp:end func_L39_006CD2C8 */

/* localdecomp:start func_L39_006CD488 */
typedef struct {
    /* 0x00 */ u8 bytes[0x18];
    /* 0x18 */ s32 status;
} LogoutReplyBlock;
typedef struct {
    /* 0x000 */ u8 pad[0x31];
    /* 0x031 */ u8 logoutPending;
    /* 0x032 */ u8 pad2[0xE6];
    /* 0x118 */ LogoutReplyBlock logoutReply;
} LogoutReplyState;
typedef struct {
    /* 0x00 */ u8 pad[0x10];
    /* 0x10 */ s32 error;
    /* 0x14 */ s32 firstError;
    /* 0x18 */ u8 pad18[5];
    /* 0x1D */ u8 ignoreReplies;
    /* 0x1E */ u8 pad1E[0x12];
    /* 0x30 */ LogoutReplyState *account;
} LogoutReplyLobby;
__asm__(".extern D_L39_0024D760, 16");

/* Map negative logout status to a lobby error, save the reply and clear the pending flag. */
void mp_account_logout_reply(LogoutReplyBlock *reply) {
    LogoutReplyLobby *lobby = (mp_lobby_context);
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
typedef struct {
    /* 0x00 */ u8 active;
    /* 0x01 */ u8 p[3];
    /* 0x04 */ s32 index;
} InitializeListSlot;
typedef struct {
    /* 0x00 */ InitializeListSlot states[2];
    /* 0x10 */ s32 revision;
    /* 0x14 */ u8 addPending;
    /* 0x15 */ u8 q[7];
    /* 0x1C */ u8 removePending;
} InitializeState;
/* Initialize both list states and clear add and remove waits. Return the buddy service. */
InitializeState *mp_buddies_initialize(InitializeState *buddies) {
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
    u8 unk_09[3];
    s32 startedAt;
    s32 revision;
    u8 addPending;
    u8 unk_15[7];
    u8 removePending;
} ResetState;
/* Invalidate the visible page, timestamps and outstanding buddy requests. */
void mp_buddies_reset(ResetState *buddies) {
    buddies->current = -1;
    buddies->pending = 0;
    buddies->startedAt = -1;
    buddies->revision = -1;
    buddies->addPending = 0;
    buddies->removePending = 0;
}
/* localdecomp:end func_L39_006CD568 */

/* localdecomp:start func_L39_006CD588 */
s32 block_pool_bytes_needed(s32, s32, s32, s32);

/* Return the space for two pages of buddy records and pointers, including alignment from base. */
s32 mp_buddies_storage_bytes(u32 base, s32 capacity) {
    u32 cursor = base;
    u32 alignment;
    u32 remainder;
    u32 aligned;
    cursor += block_pool_bytes_needed(cursor, capacity * 2, 0xD0, 4);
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
extern s32 block_pool_bytes_needed(s32, s32, s32, s32);
extern s32 block_pool_create(s32, s32, s32, s32);
extern void mp_memset_short(void *, s32, s32);

/*
 * Set up the buddy pool once. Split the pointer array into separate pages for incoming and visible
 * records.
 */
void mp_buddies_setup(SetupState *service, u32 base, s32 unused, s32 capacity) {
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
        poolBytes = block_pool_bytes_needed(base, capacity * 2, 0xD0, 4);
        service->pool = block_pool_create(cursor, poolBytes, 0xD0, 4);
        cursor += poolBytes;
        align = 4;
        cursor = (cursor % align) ? cursor + (align - cursor % align) : cursor;
        service->pointers = cursor;
        mp_memset_short((void *)cursor, 0, service->capacity * 8);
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
s32 mp_buddies_request(struct MpBuddiesRequestRecord *);

/* Restart an outstanding list request after 15 seconds. Return 0 when restarted, 1 otherwise. */
s32 mp_buddies_retry(struct MpBuddiesRequestRecord *buddies) {
    s32 result = 1;

    if (buddies->buddies != 0) {
        if (buddies->unk_08 != 0) {
            if (((s32) divide_u64(timer_ticks(), 0x24000) - buddies->unk_0C) >= 0x3A99) {
                buddies->unk_08 = 0;
                result = 0;
                mp_buddies_request(buddies);
            }
        }
    }
    return result;
}
/* localdecomp:end func_L39_006CD6E0 */

/* localdecomp:start func_L39_006CD768 */
extern u16 mp_buddy_message_id[];
extern u8 D_001976F0[];
extern s32 medius_send_buddy_list(u16 *, u8 *, s32);

/*
 * Start an asynchronous buddy list fetch when enabled. Return 0 on dispatch failure, 1 otherwise.
 */
s32 mp_buddies_request(struct MpBuddiesRequestRecord *buddies) {
    BuddyListFetch *list = (BuddyListFetch *)buddies;
    s32 success = 1;
    u16 request[16];

    if (list->enabled != 0) {
        request[0] = mp_buddy_message_id[0];
        list->active = 1;
        list->unk_0C = divide_u64(timer_ticks(), 0x24000);
        net_set_request_status(medius_send_buddy_list(request, D_001976F0, 0));
        if (net_get_request_status() != 0) {
            list->active = 0;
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
void mp_memset(void *, s32, s32);

/*
 * Accumulate buddies in the spare page. At end of list recycle the old records, swap pages and
 * publish the request timestamp.
 */
void mp_buddies_receive(ReceiveReply *reply) {
    ReceiveLobby *lobby = mp_lobby_context;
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
            mp_memset(reply, 0, 0xD0);
            reply->endOfList = 1;
        } else {
            mp_memset(reply, 0, 0xD0);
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
extern u8 D_001976C8[];
__asm__(".extern D_L39_0024D760, 16");
extern s32 medius_send_buddy_add(void *, u8 *, s32);

/*
 * Wait for the add request. Return 0 for transport failure or the two rejected statuses, otherwise
 * 1.
 */
s32 mp_buddies_add(AddState *buddies, s32 accountId) {
    struct MpLobbyContext *lobby = mp_lobby_context;
    s32 success;
    struct { u16 messageId[1]; u8 pad2[0x13]; u8 sessionKey[0x13]; s32 accountId; u8 pad3[0x4]; } request;

    void *sessionKey = lobby->connection;
    request.messageId[0] = mp_buddy_message_id[0];
    mp_strcpy(request.sessionKey, sessionKey);
    request.accountId = accountId;
    lobby->pending = buddies->addPending = 1;
    lobby->started_at = divide_u64(timer_ticks(), 0x24000);
    net_set_request_status(medius_send_buddy_add(&request, D_001976C8, 0));
    success = 1;
    while (buddies->addPending != 0) {
        if (net_get_request_status() != 0 || ((struct MpNetworkState *)mp_network_state)->error != 0) {
            lobby->error = 0x12;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x12;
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
    buddies->addPending = 0;
    if (success != 0) {
        if (buddies->addStatus == -0x3DD) {
            success = 0;
        } else if (buddies->addStatus == -0x3DC) {
            lobby->error = 0x12;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x12;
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
__asm__(".extern D_L39_0024D760, 16");

/* from rac4-decomp's func_L00_00766C00 */
/* Save the add status and release the waiting caller. */
void mp_buddies_add_reply(AddReplyState *reply) {
    AddReplyState *buddies = ((struct MpLobbyContext *)mp_lobby_context)->buddies;
    buddies->addPending = 0;
    buddies->addStatus = reply->addStatus;
}
/* localdecomp:end func_L39_006CDD90 */

/* localdecomp:start func_L39_006CDDB0 */
extern u8 D_00197718[];
__asm__(".extern D_L39_0024D760, 16");
extern s32 medius_send_buddy_remove(void *, u8 *, s32);

/*
 * Wait for removal. Return 0 for request failure or status -989. Status -988 sets the error but
 * leaves the result unchanged.
 */
s32 mp_buddies_remove(RemoveState *buddies, s32 accountId) {
    struct MpLobbyContext *lobby = mp_lobby_context;
    s32 success;
    struct { u16 messageId[1]; u8 pad2[0x13]; u8 sessionKey[0x13]; s32 accountId; u8 pad3[0x4]; } request;

    void *sessionKey = lobby->connection;
    request.messageId[0] = mp_buddy_message_id[0];
    mp_strcpy(request.sessionKey, sessionKey);
    request.accountId = accountId;
    lobby->pending = buddies->removePending = 1;
    lobby->started_at = divide_u64(timer_ticks(), 0x24000);
    net_set_request_status(medius_send_buddy_remove(&request, D_00197718, 0));
    success = 1;
    while (buddies->removePending != 0) {
        if (net_get_request_status() != 0 || ((struct MpNetworkState *)mp_network_state)->error != 0) {
            lobby->error = 0x13;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x13;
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
    buddies->removePending = 0;
    if (success != 0) {
        if (buddies->removeStatus == -0x3DD) {
            success = 0;
        } else if (buddies->removeStatus == -0x3DC) {
            lobby->error = 0x13;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x13;
            }
        }
    }
    return success;
}
/* localdecomp:end func_L39_006CDDB0 */

/* localdecomp:start func_L39_006CDF18 */
__asm__(".extern D_L39_0024D760, 16");
typedef struct {
    /* 0x00 */ u8 pad0[0x1C];
    /* 0x1C */ s8 removePending;
    /* 0x1D */ u8 pad1[3];
    /* 0x20 */ s32 removeStatus;
} RemoveReplyState;

/* from rac4-decomp's func_L00_00766DB0 */
/* Record the removal status and release the wait. */
void mp_buddies_remove_reply(s32 *reply) {
    RemoveReplyState *buddies = ((struct MpLobbyContext *)mp_lobby_context)->buddies;
    buddies->removePending = 0;
    buddies->removeStatus = reply[6];
}
/* localdecomp:end func_L39_006CDF18 */

/* localdecomp:start func_L39_006CDF38 */
/* Clear operation flags and invalidate the current clan and cached list selections. */
void mp_clan_reset(struct MpClanResetRecord *clan) {
    clan->unk_34 = 0;
    clan->unk_5C = 0;
    clan->unk_64 = 0;
    clan->unk_6C = 0;
    clan->unk_7C = 0;
    clan->unk_84 = 0;
    clan->unk_8C = 0;
    clan->unk_94 = 0;
    clan->unk_9C = 0;
    clan->unk_A4 = 0;
    clan->unk_AC = 0;
    clan->unk_B4 = 0;
    clan->unk_BC = 0;
    clan->unk_C4 = 0;
    clan->unk_CC = 0;
    clan->unk_D4 = 0;
    clan->unk_220 = 0;
    clan->unk_38C = 0;
    clan->unk_3B8 = -1;
    clan->unk_3BC = 0;
    clan->unk_3C0 = -1;
    clan->unk_3C4 = -1;
    clan->unk_3F0 = -1;
    clan->unk_3F4 = 0;
    clan->unk_3F8 = -1;
    clan->unk_3FC = -1;
    clan->unk_428 = -1;
    clan->unk_42C = 0;
    clan->unk_430 = -1;
    clan->unk_434 = -1;
    clan->unk_460 = -1;
    clan->unk_464 = 0;
    clan->unk_468 = -1;
    clan->unk_46C = -1;
    clan->unk_4A0 = -1;
    clan->unk_4A4 = 0;
    clan->unk_4A8 = -1;
    clan->unk_4AC = -1;
    clan->unk_4E0 = -1;
    clan->unk_4E4 = 0;
    clan->unk_4E8 = -1;
    clan->unk_4EC = -1;
    clan->unk_518 = -1;
    clan->unk_51C = 0;
    clan->unk_520 = -1;
    clan->unk_524 = -1;
    clan->unk_00 = -1;
}
/* localdecomp:end func_L39_006CDF38 */

/* localdecomp:start func_L39_006CE000 */
s32 block_pool_bytes_needed(s32, s32, s32, s32);

/* Return the space for two pages of member records and pointers, including alignment from base. */
s32 mp_clan_member_bytes(u32 base, s32 capacity) {
    u32 cursor = base;
    u32 alignment;
    u32 remainder;
    u32 aligned;
    cursor += block_pool_bytes_needed(cursor, capacity * 2, 0x1DC, 4);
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
    u8 pad0[0x3B4];
    u8 membersActive;
    u8 pad1[7];
    u8 membersPending;
    u8 pad9[0xB];
    s32 membersCapacity;
    SetupPage membersPages;
    SetupPage membersSecondPage;
    s32 membersPool;
    u32 membersPointers;
} MemberSetupState;
s32 block_pool_bytes_needed(s32, s32, s32, s32);
extern void mp_memset(void *, s32, s32);

/*
 * Set up the member pool once. Split the pointer array into separate pages for incoming and
 * visible records.
 */
void mp_clan_member_setup(MemberSetupState *service, u32 base, s32 unused, s32 capacity) {
    u32 cursor;
    u32 poolBytes;
    u32 align;
    SetupPage *firstPage;
    SetupPage *secondPage;

    if (service->membersActive == 0) {
        service->membersPending = 0;
        service->membersCapacity = capacity;
        service->membersActive = 1;
        cursor = base;
        poolBytes = block_pool_bytes_needed(base, capacity * 2, 0x1DC, 4);
        service->membersPool = block_pool_create(cursor, poolBytes, 0x1DC, 4);
        cursor += poolBytes;
        align = 4;
        cursor = (cursor % align) ? cursor + (align - cursor % align) : cursor;
        service->membersPointers = cursor;
        mp_memset((void *)cursor, 0, service->membersCapacity * 8);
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
s32 block_pool_bytes_needed(s32, s32, s32, s32);

/* Return the space for two pages of message records and pointers, including alignment from base. */
s32 mp_clan_message_bytes(u32 base, s32 capacity) {
    u32 cursor = base;
    u32 alignment;
    u32 remainder;
    u32 aligned;
    cursor += block_pool_bytes_needed(cursor, capacity * 2, 0xD4, 4);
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
    u8 pad0[0x3EC];
    u8 messagesActive;
    u8 pad1[7];
    u8 messagesPending;
    u8 pad9[0xB];
    s32 messagesCapacity;
    SetupPage messagesPages;
    SetupPage messagesSecondPage;
    s32 messagesPool;
    u32 messagesPointers;
} MessageSetupState;
s32 block_pool_bytes_needed(s32, s32, s32, s32);

/*
 * Set up the message pool once. Split the pointer array into separate pages for incoming and
 * visible records.
 */
void mp_clan_message_setup(MessageSetupState *service, u32 base, s32 unused, s32 capacity) {
    u32 cursor;
    u32 poolBytes;
    u32 align;
    SetupPage *firstPage;
    SetupPage *secondPage;

    if (service->messagesActive == 0) {
        service->messagesPending = 0;
        service->messagesCapacity = capacity;
        service->messagesActive = 1;
        cursor = base;
        poolBytes = block_pool_bytes_needed(base, capacity * 2, 0xD4, 4);
        service->messagesPool = block_pool_create(cursor, poolBytes, 0xD4, 4);
        cursor += poolBytes;
        align = 4;
        cursor = (cursor % align) ? cursor + (align - cursor % align) : cursor;
        service->messagesPointers = cursor;
        mp_memset((void *)cursor, 0, service->messagesCapacity * 8);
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
s32 block_pool_bytes_needed(s32, s32, s32, s32);

/*
 * Return the space for two pages of sent invite records and pointers, including alignment from
 * base.
 */
s32 mp_clan_sent_invite_bytes(u32 base, s32 capacity) {
    u32 cursor = base;
    u32 alignment;
    u32 remainder;
    u32 aligned;
    cursor += block_pool_bytes_needed(cursor, capacity * 2, 0x114, 4);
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
    u8 pad0[0x424];
    u8 sentActive;
    u8 pad1[7];
    u8 sentPending;
    u8 pad9[0xB];
    s32 sentCapacity;
    SetupPage sentPages;
    SetupPage sentSecondPage;
    s32 sentPool;
    u32 sentPointers;
} SentInviteSetupState;
s32 block_pool_bytes_needed(s32, s32, s32, s32);

/*
 * Set up the sent invite pool once. Split the pointer array into separate pages for incoming and
 * visible records.
 */
void mp_clan_sent_invite_setup(SentInviteSetupState *service, u32 base, s32 unused, s32 capacity) {
    u32 cursor;
    u32 poolBytes;
    u32 align;
    SetupPage *firstPage;
    SetupPage *secondPage;

    if (service->sentActive == 0) {
        service->sentPending = 0;
        service->sentCapacity = capacity;
        service->sentActive = 1;
        cursor = base;
        poolBytes = block_pool_bytes_needed(base, capacity * 2, 0x114, 4);
        service->sentPool = block_pool_create(cursor, poolBytes, 0x114, 4);
        cursor += poolBytes;
        align = 4;
        cursor = (cursor % align) ? cursor + (align - cursor % align) : cursor;
        service->sentPointers = cursor;
        mp_memset((void *)cursor, 0, service->sentCapacity * 8);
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
s32 block_pool_bytes_needed(s32, s32, s32, s32);

/*
 * Return the space for two pages of incoming invite records and pointers, including alignment from
 * base.
 */
s32 mp_clan_incoming_invite_bytes(u32 base, s32 capacity) {
    u32 cursor = base;
    u32 alignment;
    u32 remainder;
    u32 aligned;
    cursor += block_pool_bytes_needed(cursor, capacity * 2, 0x118, 4);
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
typedef struct IncomingInviteSetupPage {
    /* 0x00 */ s32 compare;
    /* 0x04 */ s32 count;
    /* 0x08 */ s32 entries;
} IncomingInviteSetupPage;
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
/* mp_clan_incoming_invite_setup: (service, base, unused, capacity) Set up the incoming invite
 * pool once. Split the pointer array into separate pages for incoming and visible records. */
extern void mp_clan_incoming_invite_setup(s32 service, s32 base, s32 unused, s32 capacity) {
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
        size = block_pool_bytes_needed(cursor, capacity * 2, 0x118, 4);
        lists->invitesPool = block_pool_create(cursor, size, 0x118, 4);
        cursor += size;
        alignment = 4;
        remainder = cursor % alignment;
        aligned = cursor;
        if (remainder != 0) {
            aligned = cursor + (alignment - remainder);
        }
        cursor = aligned;
        lists->invitesPointers = cursor;
        mp_memset(cursor, 0, lists->invitesCapacity * 8);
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
s32 block_pool_bytes_needed(s32, s32, s32, s32);

/* Return the space for two pages of ladder records and pointers, including alignment from base. */
s32 mp_clan_ladder_bytes(u32 base, s32 capacity) {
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
/* localdecomp:end func_L39_006CE540 */

/* localdecomp:start func_L39_006CE5A8 */
typedef struct {
    u8 pad0[0x49C];
    u8 ladderActive;
    u8 pad1[7];
    u8 ladderPending;
    u8 pad9[0xB];
    s32 ladderCapacity;
    SetupPage ladderPages;
    SetupPage ladderSecondPage;
    s32 ladderPool;
    u32 ladderPointers;
} LadderSetupState;
s32 block_pool_bytes_needed(s32, s32, s32, s32);

/*
 * Set up the ladder pool once. Split the pointer array into separate pages for incoming and
 * visible records.
 */
void mp_clan_ladder_setup(LadderSetupState *service, u32 base, s32 unused, s32 capacity) {
    u32 cursor;
    u32 poolBytes;
    u32 align;
    SetupPage *firstPage;
    SetupPage *secondPage;

    if (service->ladderActive == 0) {
        service->ladderPending = 0;
        service->ladderCapacity = capacity;
        service->ladderActive = 1;
        cursor = base;
        poolBytes = (u32)block_pool_bytes_needed((s32)base, capacity * 2, 0x48, 4);
        service->ladderPool = block_pool_create((s32)cursor, (s32)poolBytes, 0x48, 4);
        cursor += poolBytes;
        align = 4;
        cursor = (cursor % align) ? cursor + (align - cursor % align) : cursor;
        service->ladderPointers = cursor;
        mp_memset((void *)cursor, 0, service->ladderCapacity * 8);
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
s32 block_pool_bytes_needed(s32, s32, s32, s32);

/*
 * Return the space for two pages of challenge records and pointers, including alignment from base.
 */
s32 mp_clan_challenge_bytes(u32 base, s32 capacity) {
    u32 cursor = base;
    u32 alignment;
    u32 remainder;
    u32 aligned;
    cursor += block_pool_bytes_needed(cursor, capacity * 2, 0x1C4, 4);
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
    u8 pad0[0x4DC];
    u8 challengesActive;
    u8 pad1[7];
    u8 challengesPending;
    u8 pad9[0xB];
    s32 challengesCapacity;
    SetupPage challengesPages;
    SetupPage challengesSecondPage;
    s32 challengesPool;
    u32 challengesPointers;
} ChallengeSetupState;
s32 block_pool_bytes_needed(s32, s32, s32, s32);

/*
 * Set up the challenge pool once. Split the pointer array into separate pages for incoming and
 * visible records.
 */
void mp_clan_challenge_setup(ChallengeSetupState *service, u32 base, s32 unused, s32 capacity) {
    u32 cursor;
    u32 poolBytes;
    u32 align;
    SetupPage *firstPage;
    SetupPage *secondPage;

    if (service->challengesActive == 0) {
        service->challengesPending = 0;
        service->challengesCapacity = capacity;
        service->challengesActive = 1;
        cursor = base;
        poolBytes = (u32)block_pool_bytes_needed((s32)base, capacity * 2, 0x1C4, 4);
        service->challengesPool = block_pool_create((s32)cursor, (s32)poolBytes, 0x1C4, 4);
        cursor += poolBytes;
        align = 4;
        cursor = (cursor % align) ? cursor + (align - cursor % align) : cursor;
        service->challengesPointers = cursor;
        mp_memset((void *)cursor, 0, service->challengesCapacity * 8);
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
s32 block_pool_bytes_needed(s32, s32, s32, s32);

/* Return the space for two pages of history records and pointers, including alignment from base. */
s32 mp_clan_history_bytes(u32 base, s32 capacity) {
    u32 cursor = base;
    u32 alignment;
    u32 remainder;
    u32 aligned;
    cursor += block_pool_bytes_needed(cursor, capacity * 2, 0x28, 4);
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
    u8 pad0[0x515];
    u8 historyActive;
    u8 pad1[6];
    u8 historyPending;
    u8 pad9[0xB];
    s32 historyCapacity;
    SetupPage historyPages;
    SetupPage historySecondPage;
    s32 historyPool;
    u32 historyPointers;
} HistorySetupState;
s32 block_pool_bytes_needed(s32, s32, s32, s32);

/*
 * Set up the history pool once. Split the pointer array into separate pages for incoming and
 * visible records.
 */
void mp_clan_history_setup(HistorySetupState *service, u32 base, s32 unused, s32 capacity) {
    u32 cursor;
    u32 poolBytes;
    u32 align;
    SetupPage *firstPage;
    SetupPage *secondPage;

    if (service->historyActive == 0) {
        service->historyPending = 0;
        service->historyCapacity = capacity;
        service->historyActive = 1;
        cursor = base;
        poolBytes = (u32)block_pool_bytes_needed((s32)base, capacity * 2, 0x28, 4);
        service->historyPool = block_pool_create((s32)cursor, (s32)poolBytes, 0x28, 4);
        cursor += poolBytes;
        align = 4;
        cursor = (cursor % align) ? cursor + (align - cursor % align) : cursor;
        service->historyPointers = cursor;
        mp_memset((void *)cursor, 0, service->historyCapacity * 8);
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
/* Initialize membership, request flags and all seven clan lists. Return the clan service. */
void *mp_clan_initialize(struct MpClanInitializeRecord *storage) {
    struct MpClanInitializeRecord *clan = storage;
    clan->unk_34 = 0;
    clan->unk_00 = -1;
    clan->unk_5C = 0;
    clan->unk_64 = 0;
    clan->unk_6C = 0;
    clan->unk_7C = 0;
    clan->unk_84 = 0;
    clan->unk_8C = 0;
    clan->unk_94 = 0;
    clan->unk_9C = 0;
    clan->unk_A4 = 0;
    clan->unk_AC = 0;
    clan->unk_B4 = 0;
    clan->unk_BC = 0;
    clan->unk_C4 = 0;
    clan->unk_CC = 0;
    clan->unk_D4 = 0;
    clan->unk_220 = 0;
    clan->unk_38C = 0;
    clan->unk_3B4 = 0;
    clan->unk_3B8 = -1;
    clan->unk_3BC = 0;
    clan->unk_3C0 = -1;
    clan->unk_3C4 = -1;
    clan->unk_3EC = 0;
    clan->unk_3F0 = -1;
    clan->unk_3F4 = 0;
    clan->unk_3F8 = -1;
    clan->unk_3FC = -1;
    clan->unk_424 = 0;
    clan->unk_428 = -1;
    clan->unk_42C = 0;
    clan->unk_430 = -1;
    clan->unk_434 = -1;
    clan->unk_45C = 0;
    clan->unk_460 = -1;
    clan->unk_464 = 0;
    clan->unk_468 = -1;
    clan->unk_46C = -1;
    clan->unk_49C = 0;
    clan->unk_4A0 = -1;
    clan->unk_4A4 = 0;
    clan->unk_4A8 = -1;
    clan->unk_4AC = -1;
    clan->unk_4DC = 0;
    clan->unk_4E0 = -1;
    clan->unk_4E4 = 0;
    clan->unk_4E8 = -1;
    clan->unk_4EC = -1;
    clan->unk_515 = 0;
    clan->unk_518 = -1;
    clan->unk_51C = 0;
    clan->unk_520 = -1;
    clan->unk_524 = -1;
    return storage;
}
/* localdecomp:end func_L39_006CE930 */

/* localdecomp:start func_L39_006CEA18 */
typedef struct {
    /* 0x00 */ u16 messageId;
    /* 0x02 */ u8 unk_02[0x13];
    /* 0x15 */ u8 unk_15[0x13];
    /* 0x28 */ s32 first;
    /* 0x2C */ s32 count;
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
} MpAccountLoginRefreshMembership;
typedef struct {
    char _p0[0x40];
    s32 online;
} RefreshPresence;

__asm__(".extern D_L39_0024D760, 16");
void mp_strncpy(s32, s32, s32);
void *mp_strcpy(void *, void *);
long timer_ticks(void);
long divide_u64(long, long);
s32 medius_send_my_clan(void *, void *, s32);
void net_set_request_status(s32);
s32 net_get_request_status(void);
void mp_net_pump(void);
void net_request_player_report(void);
s32 net_request_check_timeout(u8 *);
s32 mp_ladder_read_stats(void *, s32, s32, void *);
void mp_ladder_write_stats(void *, s32, void *);
s32 mp_clan_get_opponent(void *, void *, void *);
void mp_clan_set_opponent(void *, s32, s32);
RefreshPresence *mp_player_lookup_account_info(void *, s32);
extern u8 D_00197830[];
extern u16 mp_clan_message_id[];

/*
 * Look up the current membership, synchronize local stats and check the leader's availability.
 * Return 1 on success, 0 on failure.
 */
s32 mp_clan_refresh(MpAccountLoginRefreshMembership *clan, s32 forceStats) {
    RefreshRequest request;
    RefreshRecord stats;
    s32 opponent;
    s32 leader;
    RefreshLobby *lobby;
    s32 success;
    void *sessionKey;

    lobby = (RefreshLobby *)mp_lobby_context;
    sessionKey = (void *)lobby->connection;
    request.messageId = mp_clan_message_id[0];
    mp_strcpy(request.unk_15, sessionKey);
    request.first = 1;
    request.count = 1;
    clan->pending = 1;
    lobby->pending = 1;
    success = 1;
    lobby->startedAt = divide_u64(timer_ticks(), 0x24000);
    net_set_request_status(medius_send_my_clan(&request, D_00197830, 0));
    while (clan->pending != 0) {
        if (net_get_request_status() != 0 || ((struct MpNetworkState *)mp_network_state)->error != 0) {
            lobby->error = 0x14;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x14;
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

        mp_strncpy((s32)(u8 *)&((struct MpNetworkState *)mp_network_state)->clan_tag, (s32)clan->tag, 4);
        ((struct MpNetworkState *)mp_network_state)->unk_81[3] = 0;
        clanId = clan->clanId;
        accountId = *((RefreshLobby *)mp_lobby_context)->account;
        if (((struct MpNetworkState *)mp_network_state)->unk_AC != clanId || ((struct MpNetworkState *)mp_network_state)->unk_A8[1] != clan->isLeader || forceStats != 0) {
            ((struct MpNetworkState *)mp_network_state)->unk_AC = clanId;
            ((struct MpNetworkState *)mp_network_state)->unk_A8[1] = clan->isLeader;
            net_request_player_report();
            if (mp_ladder_read_stats(((RefreshLobby *)mp_lobby_context)->stats, accountId, 0, &stats) != 0) {
                stats.clanId = clanId;
                stats.profileClanId = clanId;
                mp_ladder_write_stats(((RefreshLobby *)mp_lobby_context)->stats, 0, &stats);
            }
        }
        if (clan->isLeader != 0) {
            clan->leaderOnline = 1;
            if (mp_clan_get_opponent(clan, &opponent, &leader) == 0 && opponent >= 0) {
                mp_clan_set_opponent(clan, -1, -1);
            }
        } else {
            RefreshPresence *player = mp_player_lookup_account_info(((RefreshLobby *)mp_lobby_context)->players, clan->leaderId);
            clan->leaderOnline = player != 0 && player->online != 0;
        }
    }
    return success;
}
/* localdecomp:end func_L39_006CEA18 */

/* localdecomp:start func_L39_006CECA0 */
extern s32 mp_sprintf(u8 *, u8 *, ...);
extern u8 mp_clan_metadata_format[];

typedef struct {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 pad_01[0x7];
} MpAccountLoginTextEntry;


/*
 * Write opponent, leader and tag as three consecutive eight-character fields and terminate the
 * string.
 */
void mp_clan_format_metadata(u8 *text, s32 *words) {
    u32 i = 0;
    u8 *cursor = text;
    s32 *source = words;

    do {
        mp_sprintf(cursor, mp_clan_metadata_format, *source);
        i++;
        source++;
        cursor += 8;
    } while (i < 3);
    ((MpAccountLoginTextEntry *)text)[i].unk_00 = 0;
}
/* localdecomp:end func_L39_006CECA0 */

/* localdecomp:start func_L39_006CED20 */
extern void mp_sscanf(void *, void *, void *);

/* Parse the three fixed-width fields used for clan challenge ids and the tag. */
void mp_clan_parse_metadata(u8 *text, s32 *words)
{
    u32 i = 0;
    s32 *destination = words;
    u8 *cursor = text;

    do {
        mp_sscanf(cursor, mp_clan_metadata_format, destination);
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
extern u8 D_L39_00249C20[];
extern void net_request_player_report(void);
extern void text_from_utf8_n(s32, s32, s32);
extern void mp_clan_parse_metadata(u8 *, s32 *);

/*
 * Publish the clan name, tag and leader or clear them when there is no membership. End the pending
 * query.
 */
void mp_clan_refresh_reply(RefreshReply *reply) {
    struct MpLobbyContext *lobby = (struct MpLobbyContext *)mp_lobby_context;
    RefreshReplyMembership *clan = lobby->clan;
    s32 *account = lobby->account;
    u8 clanName[0x20];
    s32 status = reply->status;

    clan->status = status;
    if (status != 0) {
        struct MpNetworkState *network = (struct MpNetworkState *)mp_network_state;
        network->clan_id = -1;
        clan->clanId = -1;
        mp_strcpy(clan->name, D_L39_00249C20);
        mp_strcpy(network->unk_3C, D_L39_00249C20);
        clan->isLeader = 0;
        network->unk_3C[33] = 0;
        clan->leaderOnline = 0;
        mp_memset(clan->metadata, 0, 0xC);
        clan->leaderId = -1;
        clan->leaderName[0] = D_L39_00249C20[0];
        network->unk_AC = -1;
        network->clan_tag = 0;
        network->unk_A8[1] = 0;
        net_request_player_report();
    } else {
        struct MpNetworkState *network = (struct MpNetworkState *)mp_network_state;
        s32 clanId = reply->clanId;
        network->clan_id = clanId;
        clan->clanId = clanId;
        text_from_utf8_n((s32)clanName, (s32)reply->name, 0x20);
        mp_strcpy(clan->name, clanName);
        mp_strcpy(network->unk_3C, clanName);
        /* Compare the returned leader id with this account. */
        if (reply->leaderId == *account) {
            clan->isLeader = 1;
            network->unk_3C[33] = 1;
        } else {
            clan->isLeader = 0;
            network->unk_3C[33] = 0;
        }
        mp_clan_parse_metadata((u8 *)reply->metadata, clan->metadata);
        clan->leaderId = reply->leaderId;
        mp_strcpy(clan->leaderName, reply->leaderName);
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
    u8 pad0[0x64];
    u8 createPending;
    u8 pad65[3];
    s32 createStatus;
} CreateState;
extern u8 D_00197790[];
extern s32 medius_send_clan_create(void *, u8 *, s32);
extern s32 medius_get_application_id(void);

typedef struct {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ int unk_18;
} MpAccountLoginReply;


/* Create a clan and reload membership. Return 1 on success or 0 on failure. */
s32 mp_clan_create(CreateState *clan, void *clanName) {
    struct MpLobbyContext *lobby;
    CreateRequest request;
    void *sessionKey;
    struct MpNetworkState *network;
    s32 success;

    lobby = mp_lobby_context;
    sessionKey = lobby->connection;
    request.messageId = mp_clan_message_id[0];
    mp_strcpy(request.sessionKey, sessionKey);
    request.appId = medius_get_application_id();
    ((void (*)(void *, void *, s32))text_to_utf8_n)(request.clanName, clanName, 0x20);
    clan->createPending = 1;
    lobby->pending = 1;
    success = 1;
    lobby->started_at = (s32) divide_u64(timer_ticks(), 0x24000);
    net_set_request_status(medius_send_clan_create(&request, D_00197790, 0));
    network = (struct MpNetworkState *)mp_network_state;
    while (clan->createPending) {
        if (net_get_request_status() != 0 || network->error != 0) {
            lobby->error = 0x15;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x15;
            }
            success = 0;
            break;
        }
        lobby->pumping = 1;
        mp_net_pump();
        lobby->pumping = 0;
        if (!net_request_check_timeout((u8 *)lobby)) {
            success = 0;
            break;
        }
    }
    lobby->pending = 0;
    clan->createPending = 0;
    if (success) {
        if (clan->createStatus == -0x3CA) {
            lobby->error = 0x18;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x18;
            }
            success = 0;
        } else if (clan->createStatus == -0x3E0) {
            lobby->error = 0x24;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x24;
            }
            success = 0;
        } else if (clan->createStatus != 0) {
            lobby->error = 0x15;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x15;
            }
            success = 0;
        }
        if (success) {
            success = mp_clan_refresh((MpAccountLoginRefreshMembership *)clan, 0);
        }
    }
    return success;
}
/* localdecomp:end func_L39_006CEEE0 */

/* localdecomp:start func_L39_006CF080 */
__asm__(".extern D_L39_0024D760, 16");
typedef struct {
    /* 0x00 */ char pad[0x64];
    /* 0x64 */ char createPending;
    /* 0x65 */ char pad2[3];
    /* 0x68 */ int createStatus;
} CreateReplyState;

/* from rac4-decomp's func_L00_00766C00 */
/* Save the create status and release the waiting request. */
void mp_clan_create_reply(MpAccountLoginReply *reply) {
    CreateReplyState *clan = ((struct MpLobbyContext *)mp_lobby_context)->clan;
    clan->createPending = 0;
    clan->createStatus = reply->unk_18;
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
extern u8 D_L39_001977B8[];
extern u8 D_L39_001A5CD0[];
__asm__(".extern D_L39_0024D760, 16");
extern s32 medius_send_clan_disband(void *, u8 *, s32);
extern void func_L39_001961E8(s32);
extern s32 func_L39_001961F8(void);
extern void func_L39_00195410(void);
extern s32 mp_clan_refresh(MpAccountLoginRefreshMembership *, s32);

/* Disband the current clan and reload membership. Return 1 on success or 0 on failure. */
s32 mp_clan_disband(DisbandState *clan) {
    struct MpLobbyContext *lobby = (struct MpLobbyContext *)mp_lobby_context;
    s32 success;
    struct { u16 messageId[1]; u8 pad2[0x13]; u8 sessionKey[0x13]; s32 clanId; u8 pad3[4]; } request;

    void *sessionKey = lobby->connection;
    request.messageId[0] = mp_clan_message_id[0];
    mp_strcpy(request.sessionKey, sessionKey);
    request.clanId = clan->clanId;
    lobby->pending = clan->disbandPending = 1;
    lobby->started_at = (s32) divide_u64(timer_ticks(), 0x24000);
    func_L39_001961E8(medius_send_clan_disband(&request, D_L39_001977B8, 0));
    success = 1;
    while (clan->disbandPending != 0) {
        if (func_L39_001961F8() != 0 || ((struct MpNetworkState *)D_L39_001A5CD0)->error != 0) {
            lobby->error = 0x16;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x16;
            }
            success = 0;
            break;
        }
        lobby->pumping = 1;
        func_L39_00195410();
        lobby->pumping = 0;
        if (net_request_check_timeout((u8 *)lobby) == 0) {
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
        if (lobby->first_error == 0) {
            lobby->first_error = error;
        }
        success = 0;
    }
done:
    if (success != 0) {
        success = mp_clan_refresh((MpAccountLoginRefreshMembership *)clan, 0);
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
__asm__(".extern D_L39_0024D760, 16");

/* from rac4-decomp's func_L00_00766C00 */
/* Save the disband status and release the waiting request. */
void mp_clan_disband_reply(DisbandReply *reply) {
    DisbandReplyState *clan = ((struct MpLobbyContext *)mp_lobby_context)->clan;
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
    u16 messageId;
    u8 pad2[0x13];
    u8 sessionKey[0x13];
    s32 accountId;
    u8 name[0x24];
} TransferLeadershipRequest;
__asm__(".extern D_L39_0024D760, 16");
extern u8 D_001977E0[];
extern s32 medius_send_clan_leader_transfer(void *, u8 *, s32);

/*
 * Transfer leadership to the named account and refresh membership. Return 1 on success or 0 on
 * failure.
 */
s32 mp_clan_transfer_leadership(TransferLeadershipState *clan, s32 accountId, void *name) {
    s32 success;
    struct MpLobbyContext *lobby;
    TransferLeadershipRequest request;
    struct MpNetworkState *network;

    void *sessionKey;

    lobby = (struct MpLobbyContext *)mp_lobby_context;
    sessionKey = lobby->connection;
    request.messageId = mp_clan_message_id[0];
    mp_strcpy(request.sessionKey, sessionKey);
    request.accountId = accountId;
    text_to_utf8_n((s32)request.name, (s32)name, 0x20);
    clan->transferPending = 1;
    lobby->pending = 1;
    lobby->started_at = (s32) divide_u64(timer_ticks(), 0x24000);
    net_set_request_status(medius_send_clan_leader_transfer(&request, D_001977E0, 0));
    network = (struct MpNetworkState *)mp_network_state;
    success = 1;
    while (clan->transferPending) {
        if (net_get_request_status() != 0 || network->error != 0) {
            lobby->error = 0x16;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x16;
            }
            success = 0;
            break;
        }
        lobby->pumping = 1;
        mp_net_pump();
        lobby->pumping = 0;
        if (!net_request_check_timeout((u8 *)lobby)) {
            success = 0;
            break;
        }
    }
    lobby->pending = 0;
    clan->transferPending = 0;
    if (success) {
        if (clan->transferStatus == -0x3DE) {
            lobby->error = 0x23;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x23;
            }
            success = 0;
        } else if (clan->transferStatus != 0) {
            lobby->error = 0x17;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x17;
            }
            success = 0;
        }
        if (success) {
            success = mp_clan_refresh((MpAccountLoginRefreshMembership *)clan, 0);
        }
    }
    return success;
}
/* localdecomp:end func_L39_006CF238 */

/* localdecomp:start func_L39_006CF3C8 */
__asm__(".extern D_L39_0024D760, 16");

/* from rac4-decomp's func_L00_00766C00 */
/* Save the transfer leadership status and release the waiting request. */
void mp_clan_transfer_leadership_reply(MpAccountLoginReply *reply) {
    struct MpClanAnswerInviteReplyClan *clan;
    clan = (((struct MpLobbyContext *)mp_lobby_context)->clan);
    (clan->unk_74) = 0;
    (clan->unk_78) = (s32) (reply->unk_18);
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
    u8 pad0[0x7C];
    u8 postPending;
    u8 pad7D[3];
    s32 postStatus;
    u8 pad84[0x3EC - 0x84];
    u8 messagesActive;
    u8 pad3ED[7];
    u8 messagesPending;
} PostMessageState;
extern u8 D_00197A10[];
extern s32 medius_send_clan_message_post(void *, u8 *, s32);
s32 mp_clan_request_messages(u8 *);

/*
 * Post up to 200 bytes of clan text and refresh an idle message list. Return 1 on success or 0 on
 * failure.
 */
s32 mp_clan_post_message(PostMessageState *clan, void *text) {
    struct MpLobbyContext *lobby;
    PostMessageRequest request;
    void *sessionKey;
    struct MpNetworkState *network;
    s32 success;

    lobby = mp_lobby_context;
    sessionKey = lobby->connection;
    request.messageId = mp_clan_message_id[0];
    mp_strcpy(request.sessionKey, sessionKey);
    ((void (*)(void *, void *, s32))text_to_utf8_n)(request.text, text, 0xC8);
    clan->postPending = 1;
    lobby->pending = 1;
    success = 1;
    lobby->started_at = (s32) divide_u64(timer_ticks(), 0x24000);
    net_set_request_status(medius_send_clan_message_post(&request, D_00197A10, 0));
    network = (struct MpNetworkState *)mp_network_state;
    while (clan->postPending) {
        if (net_get_request_status() != 0 || network->error != 0) {
            lobby->error = 0x1D;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x1D;
            }
            success = 0;
            break;
        }
        lobby->pumping = 1;
        mp_net_pump();
        lobby->pumping = 0;
        if (!net_request_check_timeout((u8 *)lobby)) {
            success = 0;
            break;
        }
    }
    lobby->pending = 0;
    clan->postPending = 0;
    if (success) {
        if (clan->postStatus == -0x3DE) {
            lobby->error = 0x23;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x23;
            }
            success = 0;
        } else if (clan->postStatus != 0) {
            lobby->error = 0x1D;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x1D;
            }
            success = 0;
        }
        if (success && clan->messagesActive && !clan->messagesPending) {
            success = mp_clan_request_messages((u8 *)clan);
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
__asm__(".extern D_L39_0024D760, 16");

/* from rac4-decomp's func_L00_00766C00 */
/* Save the post message status and release the waiting request. */
void mp_clan_post_message_reply(DisbandReply *reply) {
    PostMessageReplyState *clan = ((struct MpLobbyContext *)mp_lobby_context)->clan;
    clan->postPending = 0;
    clan->postStatus = reply->status;
}
/* localdecomp:end func_L39_006CF588 */

/* localdecomp:start func_L39_006CF5A8 */
typedef struct {
    /* 0x00 */ u16 messageId;
    /* 0x02 */ u8 unk_02[0x13];
    /* 0x15 */ u8 unk_15[0x13];
    /* 0x28 */ s32 messageIdToEdit;
    /* 0x2C */ char _p2C[0xF4 - 0x2C];
} EditMessageRequest;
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

s32 medius_send_clan_message_edit(void *, void *, s32);
s32 mp_clan_request_messages(u8 *);
__asm__(".extern D_L39_0024D760, 16");
extern u8 D_00197AB0[];

/* same shape as `mp_session_close_session` */
/* Replace a clan message and refresh the list if idle. Return 1 on success or 0 on failure. */
s32 mp_clan_edit_message(EditMessageState *clan, s32 messageId, void *text) {
    EditMessageRequest request;
    struct MpLobbyContext *lobby;
    struct MpNetworkState *network;
    s32 success;
    s32 status;
    void *sessionKey;

    lobby = (struct MpLobbyContext *)mp_lobby_context;
    sessionKey = (void *)*(s32 *)&lobby->connection;
    request.messageId = mp_clan_message_id[0];
    mp_strcpy(request.unk_15, sessionKey);
    request.messageIdToEdit = messageId;
    text_to_utf8_n((s32)(request._p2C), (s32)text, 0xC8);
    clan->editPending = 1;
    lobby->pending = 1;
    success = 1;
    lobby->started_at = divide_u64(timer_ticks(), 0x24000);
    net_set_request_status(medius_send_clan_message_edit(&request, D_00197AB0, 0));
    network = (struct MpNetworkState *)mp_network_state;
    while (clan->editPending != 0) {
        if (net_get_request_status() != 0 || network->error != 0) {
            lobby->error = 0x1E;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x1E;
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
    clan->editPending = 0;
    if (success != 0) {
        if (clan->editStatus == -0x3DE) {
            lobby->error = 0x23;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x23;
            }
            success = 0;
        } else if (clan->editStatus != 0) {
            lobby->error = 0x1E;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x1E;
            }
            success = 0;
        }
    }
    if (success != 0 && clan->messagesActive != 0 && clan->messagesPending == 0) {
        success = mp_clan_request_messages((u8 *)clan);
    }
    return success;
}
/* localdecomp:end func_L39_006CF5A8 */

/* localdecomp:start func_L39_006CF750 */
__asm__(".extern D_L39_0024D760, 16");
typedef struct {
    /* 0x00 */ char pad[0x84];
    /* 0x84 */ char editPending;
    /* 0x85 */ char pad2[3];
    /* 0x88 */ int editStatus;
} EditMessageReplyState;

/* from rac4-decomp's func_L00_00766C00 */
/* Save the edit message status and release the waiting request. */
void mp_clan_edit_message_reply(MpAccountLoginReply *reply) {
    EditMessageReplyState *clan = ((struct MpLobbyContext *)mp_lobby_context)->clan;
    clan->editPending = 0;
    clan->editStatus = reply->unk_18;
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
    u16 messageId;
    u8 pad2[0x13];
    u8 sessionKey[0x13];
    s32 messageIdToDelete;
    u8 pad2C[4];
} DeleteMessageRequest;
__asm__(".extern D_L39_0024D760, 16");
extern u8 D_00197AD8[];
extern s32 medius_send_clan_message_delete(void *, u8 *, s32);
extern s32 mp_clan_request_messages(u8 *);

/*
 * Delete the specified message and refresh the list if idle. Return 1 on success or 0 on failure.
 */
s32 mp_clan_delete_message(DeleteMessageState *clan, s32 messageId) {
    s32 success;
    struct MpLobbyContext *lobby;
    DeleteMessageRequest request;
    struct MpNetworkState *network;
    void *sessionKey;

    lobby = (struct MpLobbyContext *)mp_lobby_context;
    sessionKey = lobby->connection;
    request.messageId = mp_clan_message_id[0];
    mp_strcpy(request.sessionKey, sessionKey);
    request.messageIdToDelete = messageId;
    clan->deletePending = 1;
    lobby->pending = 1;
    lobby->started_at = (s32) divide_u64(timer_ticks(), 0x24000);
    net_set_request_status(medius_send_clan_message_delete(&request, D_00197AD8, 0));
    network = (struct MpNetworkState *)mp_network_state;
    success = 1;
    while (clan->deletePending) {
        if (net_get_request_status() != 0 || network->error != 0) {
            lobby->error = 0x1F;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x1F;
            }
            success = 0;
            break;
        }
        lobby->pumping = 1;
        mp_net_pump();
        lobby->pumping = 0;
        if (!net_request_check_timeout((u8 *)lobby)) {
            success = 0;
            break;
        }
    }
    lobby->pending = 0;
    clan->deletePending = 0;
    if (success) {
        if (clan->deleteStatus == -0x3DE) {
            lobby->error = 0x23;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x23;
            }
            success = 0;
        } else if (clan->deleteStatus != 0) {
            lobby->error = 0x1F;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x1F;
            }
            success = 0;
        }
        if (success && clan->messagesActive != 0 && clan->messagesPending == 0) {
            success = mp_clan_request_messages((u8 *)clan);
        }
    }
    return success;
}
/* localdecomp:end func_L39_006CF770 */

/* localdecomp:start func_L39_006CF900 */
__asm__(".extern D_L39_0024D760, 16");

/* from rac4-decomp's func_L00_00766C00 */
/* Save the delete message status and release the waiting request. */
void mp_clan_delete_message_reply(MpAccountLoginReply *reply) {
    struct MpClanAnswerInviteReplyClan *clan;
    clan = (((struct MpLobbyContext *)mp_lobby_context)->clan);
    (clan->unk_8C) = 0;
    (clan->unk_90) = (s32) (reply->unk_18);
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
extern u8 D_00197A38[];
__asm__(".extern D_L39_0024D760, 16");
extern s32 medius_send_clan_challenge(void *, u8 *, s32);
extern s32 mp_clan_request_challenges(void *, s32, s32);

/*
 * Challenge the target clan and reload the current challenge search if idle. Return 1 on success
 * or 0 on failure.
 */
s32 mp_clan_challenge(ChallengeState *clan, s32 clanId, s32 message) {
    struct MpLobbyContext *lobby = (struct MpLobbyContext *)mp_lobby_context;
    s32 success;
    ChallengeRequest request;

    void *sessionKey = lobby->connection;

    request.messageId = mp_clan_message_id[0];
    mp_strcpy(request.sessionKey, sessionKey);
    request.clanId = clanId;
    text_to_utf8_n((s32)request.message, message, 200);
    lobby->pending = clan->challengePending = 1;
    lobby->started_at = (s32) divide_u64(timer_ticks(), 0x24000);
    net_set_request_status(medius_send_clan_challenge(&request, D_00197A38, 0));
    success = 1;
    while (clan->challengePending != 0) {
        if (net_get_request_status() != 0 || ((struct MpNetworkState *)mp_network_state)->error != 0) {
            lobby->error = 0x20;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x20;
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
    clan->challengePending = 0;
    if (success != 0) {
        if (clan->challengeStatus == -0x3DE) {
            lobby->error = 0x23;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x23;
            }
            success = 0;
        } else if (clan->challengeStatus != 0) {
            lobby->error = 0x20;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x20;
            }
            success = 0;
        }
    }
    if (success != 0 && clan->challengesActive != 0 && clan->challengesPending == 0) {
        success = mp_clan_request_challenges(clan, clan->challengeFilter, clan->statusFilter);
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
__asm__(".extern D_L39_0024D760, 16");

/* from rac4-decomp's func_L00_00766C00 */
/* Save the challenge status and release the waiting request. */
void mp_clan_challenge_reply(DisbandReply *reply) {
    ChallengeReplyState *clan = ((struct MpLobbyContext *)mp_lobby_context)->clan;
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
extern u8 D_00197A88[];
__asm__(".extern D_L39_0024D760, 16");
extern s32 medius_send_clan_challenge_reply(void *, u8 *, s32);
/* defined in L39_006D08E8.c (S_006D2500 *); declared here as `mp_clan_revoke_challenge` and L39_006D05A0.c do, with the return value */

/*
 * Send a response and text for a challenge and refresh the active search if idle. Return 1 on
 * success or 0 on failure.
 */
s32 mp_clan_answer_challenge(AnswerChallengeState *clan, s32 challengeId, s32 response, s32 message) {
    struct MpLobbyContext *lobby = (struct MpLobbyContext *)mp_lobby_context;
    s32 success;
    AnswerChallengeRequest request;

    void *sessionKey = lobby->connection;

    request.messageId = mp_clan_message_id[0];
    mp_strcpy(request.sessionKey, sessionKey);
    request.challengeId = challengeId;
    request.response = response;
    text_to_utf8_n((s32)request.message, message, 200);
    lobby->pending = clan->replyPending = 1;
    lobby->started_at = (s32) divide_u64(timer_ticks(), 0x24000);
    net_set_request_status(medius_send_clan_challenge_reply(&request, D_00197A88, 0));
    success = 1;
    while (clan->replyPending != 0) {
        if (net_get_request_status() != 0 || ((struct MpNetworkState *)mp_network_state)->error != 0) {
            lobby->error = 0x21;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x21;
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
    clan->replyPending = 0;
    if (success != 0) {
        if (clan->replyStatus == -0x3DE) {
            success = 0;
        } else if (clan->replyStatus != 0) {
            lobby->error = 0x19;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x19;
            }
            success = 0;
        }
    }
    if (success != 0 && clan->challengesActive != 0 && clan->challengesPending == 0) {
        success = mp_clan_request_challenges(clan, clan->challengeFilter, clan->statusFilter);
    }
    return success;
}
/* localdecomp:end func_L39_006CFAF0 */

/* localdecomp:start func_L39_006CFCB0 */
__asm__(".extern D_L39_0024D760, 16");
typedef struct {
    /* 0x00 */ char pad[0x9c];
    /* 0x9C */ char replyPending;
    /* 0x9D */ char pad2[3];
    /* 0xA0 */ int replyStatus;
} AnswerChallengeReplyState;

/* from rac4-decomp's func_L00_00766C00 */
/* Save the answer challenge status and release the waiting request. */
void mp_clan_answer_challenge_reply(MpAccountLoginReply *reply) {
    AnswerChallengeReplyState *clan = ((struct MpLobbyContext *)mp_lobby_context)->clan;
    clan->replyPending = 0;
    clan->replyStatus = reply->unk_18;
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
extern u8 D_00197A60[];
extern s32 medius_send_clan_challenge_revoke(void *, u8 *, s32);

/*
 * Withdraw the challenge and refresh the active search if idle. Return 1 on success or 0 on
 * failure.
 */
s32 mp_clan_revoke_challenge(RevokeChallengeState *clan, s32 challengeId) {
    struct MpLobbyContext *lobby;
    RevokeChallengeRequest request;
    void *sessionKey;
    struct MpNetworkState *network;
    s32 success;

    lobby = mp_lobby_context;
    sessionKey = lobby->connection;
    request.messageId = mp_clan_message_id[0];
    mp_strcpy(request.sessionKey, sessionKey);
    request.challengeId = challengeId;
    clan->revokePending = 1;
    lobby->pending = 1;
    success = 1;
    lobby->started_at = (s32) divide_u64(timer_ticks(), 0x24000);
    net_set_request_status(medius_send_clan_challenge_revoke(&request, D_00197A60, 0));
    network = (struct MpNetworkState *)mp_network_state;
    while (clan->revokePending) {
        if (net_get_request_status() != 0 || network->error != 0) {
            lobby->error = 0x22;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x22;
            }
            success = 0;
            break;
        }
        lobby->pumping = 1;
        mp_net_pump();
        lobby->pumping = 0;
        if (!net_request_check_timeout((u8 *)lobby)) {
            success = 0;
            break;
        }
    }
    lobby->pending = 0;
    clan->revokePending = 0;
    if (success) {
        if (clan->revokeStatus == -0x3DE) {
            lobby->error = 0x23;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x23;
            }
            success = 0;
        } else if (clan->revokeStatus != 0) {
            lobby->error = 0x22;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x22;
            }
            success = 0;
        }
        if (success && clan->challengesActive && !clan->challengesPending) {
            success = mp_clan_request_challenges(clan, clan->challengeFilter, clan->statusFilter);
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
__asm__(".extern D_L39_0024D760, 16");

/* from rac4-decomp's func_L00_00766C00 */
/* Save the revoke challenge status and release the waiting request. */
void mp_clan_revoke_challenge_reply(DisbandReply *reply) {
    RevokeChallengeReplyState *clan = ((struct MpLobbyContext *)mp_lobby_context)->clan;
    clan->revokePending = 0;
    clan->revokeStatus = reply->status;
}
/* localdecomp:end func_L39_006CFE68 */

/* localdecomp:start func_L39_006CFE88 */
__asm__(".extern D_L39_0024D760, 16");

/* from rac4-decomp's func_L00_00766C00 */
/* Store the status from clan callback slot 37 and clear the wait byte at 0xAC. */
void mp_clan_receive_slot_37(MpAccountLoginReply *reply) {
    struct MpClanAnswerInviteReplyClan *clan;
    clan = (((struct MpLobbyContext *)mp_lobby_context)->clan);
    (clan->unk_AC) = 0;
    (clan->unk_B0) = (s32) (reply->unk_18);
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
extern u8 D_00197970[];
__asm__(".extern D_L39_0024D760, 16");
extern s32 medius_send_clan_invite(void *, u8 *, s32);

/*
 * Send a clan invitation with text and refresh outgoing invitations if idle. Return 1 on success
 * or 0 on failure.
 */
s32 mp_clan_invite(InviteState *clan, s32 accountId, s32 message) {
    struct MpLobbyContext *lobby = (struct MpLobbyContext *)mp_lobby_context;
    s32 success;
    InviteRequest request;

    void *sessionKey = lobby->connection;

    request.messageId = mp_clan_message_id[0];
    mp_strcpy(request.sessionKey, sessionKey);
    request.accountId = accountId;
    text_to_utf8_n((s32)request.message, message, 200);
    lobby->pending = clan->invitePending = 1;
    lobby->started_at = (s32) divide_u64(timer_ticks(), 0x24000);
    net_set_request_status(medius_send_clan_invite(&request, D_00197970, 0));
    success = 1;
    while (clan->invitePending != 0) {
        if (net_get_request_status() != 0 || ((struct MpNetworkState *)mp_network_state)->error != 0) {
            lobby->error = 0x19;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x19;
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
    clan->invitePending = 0;
    if (success != 0) {
        if (clan->inviteStatus == -0x3DE) {
            success = 0;
        } else if (clan->inviteStatus == -0x3E6) {
            lobby->error = 0xF;
            if (lobby->first_error == 0) {
                lobby->first_error = 0xF;
            }
            success = 0;
        } else if (clan->inviteStatus != 0) {
            lobby->error = 0x19;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x19;
            }
            success = 0;
        }
    }
    if (success != 0 && clan->sentActive != 0 && clan->sentPending == 0) {
        success = mp_clan_request_sent_invites((u8 *)clan);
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
__asm__(".extern D_L39_0024D760, 16");

/* from rac4-decomp's func_L00_00766C00 */
/* Save the invite status and release the waiting request. */
void mp_clan_invite_reply(DisbandReply *reply) {
    InviteReplyState *clan = ((struct MpLobbyContext *)mp_lobby_context)->clan;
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
    u16 messageId;
    u8 pad2[0x13];
    u8 sessionKey[0x13];
    s32 accountId;
    u8 pad2C[4];
} RevokeInviteRequest;
__asm__(".extern D_L39_0024D760, 16");
extern u8 D_001979C0[];
extern s32 medius_send_clan_invitation_revoke(void *, u8 *, s32);
extern s32 mp_clan_request_sent_invites(u8 *);


/*
 * Withdraw the invitation sent to this account and refresh outgoing invitations if idle. Return 1
 * on success or 0 on failure.
 */
s32 mp_clan_revoke_invite(RevokeInviteState *clan, s32 accountId) {
    s32 success;
    struct MpLobbyContext *lobby;
    RevokeInviteRequest request;
    struct MpNetworkState *network;
    void *sessionKey;

    lobby = (struct MpLobbyContext *)mp_lobby_context;
    sessionKey = lobby->connection;
    request.messageId = mp_clan_message_id[0];
    mp_strcpy(request.sessionKey, sessionKey);
    request.accountId = accountId;
    clan->cancelPending = 1;
    lobby->pending = 1;
    lobby->started_at = (s32) divide_u64(timer_ticks(), 0x24000);
    net_set_request_status(medius_send_clan_invitation_revoke(&request, D_001979C0, 0));
    network = (struct MpNetworkState *)mp_network_state;
    success = 1;
    while (clan->cancelPending) {
        if (net_get_request_status() != 0 || network->error != 0) {
            lobby->error = 0x1A;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x1A;
            }
            success = 0;
            break;
        }
        lobby->pumping = 1;
        mp_net_pump();
        lobby->pumping = 0;
        if (!net_request_check_timeout((u8 *)lobby)) {
            success = 0;
            break;
        }
    }
    lobby->pending = 0;
    clan->cancelPending = 0;
    if (success) {
        if (clan->cancelStatus == -0x3DE) {
            lobby->error = 0x23;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x23;
            }
            success = 0;
        } else if (clan->cancelStatus != 0) {
            lobby->error = 0x1A;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x1A;
            }
            success = 0;
        }
        if (success && clan->sentActive != 0 && clan->sentPending == 0) {
            success = mp_clan_request_sent_invites((u8 *)clan);
        }
    }
    return success;
}
/* localdecomp:end func_L39_006D0078 */

/* localdecomp:start func_L39_006D0208 */
__asm__(".extern D_L39_0024D760, 16");
typedef struct {
    /* 0x00 */ char pad[0xc4];
    /* 0xC4 */ char cancelPending;
    /* 0xC5 */ char pad2[3];
    /* 0xC8 */ int cancelStatus;
} RevokeInviteReplyState;

/* from rac4-decomp's func_L00_00766C00 */
/* Save the revoke invite status and release the waiting request. */
void mp_clan_revoke_invite_reply(MpAccountLoginReply *reply) {
    RevokeInviteReplyState *clan = ((struct MpLobbyContext *)mp_lobby_context)->clan;
    clan->cancelPending = 0;
    clan->cancelStatus = reply->unk_18;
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
extern u8 D_001979E8[];
__asm__(".extern D_L39_0024D760, 16");
extern s32 medius_send_clan_member_remove(void *, u8 *, s32);

/*
 * Remove the specified account from the current clan and translate any failure to a lobby error.
 * Return 1 on success or 0 on failure.
 */
s32 mp_clan_remove_member(RemoveMemberState *clan, s32 accountId) {
    struct MpLobbyContext *lobby = (struct MpLobbyContext *)mp_lobby_context;
    s32 success;
    struct { u16 messageId[1]; u8 pad2[0x13]; u8 sessionKey[0x13]; s32 accountId; s32 clanId; } request;

    void *sessionKey = lobby->connection;
    request.messageId[0] = mp_clan_message_id[0];
    mp_strcpy(request.sessionKey, sessionKey);
    request.accountId = accountId;
    request.clanId = clan->clanId;
    lobby->pending = clan->removePending = 1;
    lobby->started_at = (s32) divide_u64(timer_ticks(), 0x24000);
    net_set_request_status(medius_send_clan_member_remove(&request, D_001979E8, 0));
    success = 1;
    while (clan->removePending != 0) {
        if (net_get_request_status() != 0 || ((struct MpNetworkState *)mp_network_state)->error != 0) {
            lobby->error = 0x1C;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x1C;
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
        if (lobby->first_error == 0) {
            lobby->first_error = error;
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
__asm__(".extern D_L39_0024D760, 16");

/* from rac4-decomp's func_L00_00766C00 */
/* Save the remove member status and release the waiting request. */
void mp_clan_remove_member_reply(DisbandReply *reply) {
    RemoveMemberReplyState *clan = ((struct MpLobbyContext *)mp_lobby_context)->clan;
    clan->removePending = 0;
    clan->removeStatus = reply->status;
}
/* localdecomp:end func_L39_006D0398 */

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
    u8 pad0[0xBC];
    u8 answerPending;
    u8 padBD[3];
    s32 answerStatus;
} AnswerInviteState;
extern u8 D_L39_00197998[];
extern s32 medius_send_clan_invitation_reply(void *, u8 *, s32);

/*
 * Respond to an invitation and reload the local account's membership. Return 1 on success or 0 on
 * failure.
 */
s32 mp_clan_answer_invite(AnswerInviteState *clan, s32 invitationId, s32 response, void *message) {
    struct MpLobbyContext *lobby;
    AnswerInviteRequest request;
    void *sessionKey;
    struct MpNetworkState *network;
    s32 success;

    lobby = mp_lobby_context;
    sessionKey = lobby->connection;

    request.messageId = mp_clan_message_id[0];
    mp_strcpy(request.sessionKey, sessionKey);
    request.invitationId = invitationId;
    request.response = response;
    ((void (*)(void *, void *, s32))text_to_utf8_n)(request.message, message, 0xC8);
    clan->answerPending = 1;
    lobby->pending = 1;
    success = 1;
    lobby->started_at = (s32) divide_u64(timer_ticks(), 0x24000);
    func_L39_001961E8(medius_send_clan_invitation_reply(&request, D_L39_00197998, 0));
    network = (struct MpNetworkState *)D_L39_001A5CD0;
    while (clan->answerPending) {
        if (func_L39_001961F8() != 0 || network->error != 0) {
            lobby->error = 0x1B;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x1B;
            }
            success = 0;
            break;
        }
        lobby->pumping = 1;
        func_L39_00195410();
        lobby->pumping = 0;
        if (!net_request_check_timeout((u8 *)lobby)) {
            success = 0;
            break;
        }
    }
    lobby->pending = 0;
    clan->answerPending = 0;
    if (success) {
        if (clan->answerStatus) {
            lobby->error = 0x19;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x19;
            }
            success = 0;
        }
        if (success) {
            success = mp_clan_refresh((MpAccountLoginRefreshMembership *)clan, 0);
        }
    }
    return success;
}
/* localdecomp:end func_L39_006D03B8 */

/* localdecomp:start func_L39_006D0550 */
__asm__(".extern D_L39_0024D760, 16");

/* from rac4-decomp's func_L00_00766C00 */
/* Save the answer invite status and release the waiting request. */
void mp_clan_answer_invite_reply(MpAccountLoginReply *reply) {
    struct MpClanAnswerInviteReplyClan *clan;
    clan = (((struct MpLobbyContext *)mp_lobby_context)->clan);
    (clan->unk_BC) = 0;
    (clan->unk_C0) = (s32) (reply->unk_18);
}
/* localdecomp:end func_L39_006D0550 */
