#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/network/mp_lobby_notify_chat.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/globals_network.h"


/* localdecomp:start func_L39_006D8E90 */
__asm__(".extern D_L39_0024D760, 16");
extern struct MpLobbyContext *mp_lobby_context;

/* from rac4-decomp's func_L00_00774AE0 */
/* Forward the chat notification to the installed application callback if present. */
void mp_lobby_notify_chat(void) {
    void (*callback)(void) = *(void (**)(void))(&mp_lobby_context->chat_message_handler);
    if (callback) callback();
}
/* localdecomp:end func_L39_006D8E90 */

/* localdecomp:start func_L39_006D8EC0 */
typedef struct {
    char pad0[0x24];
    void (*onError)(void);
} NotifyServerErrorLobby;

__asm__(".extern D_L39_0024D760, 16");

/* from rac4-decomp's func_L00_00774AE0 */
/* Invoke the optional server error callback. */
void mp_lobby_notify_server_error(void) {
    if (((NotifyServerErrorLobby *)mp_lobby_context)->onError != 0) {
        ((NotifyServerErrorLobby *)mp_lobby_context)->onError();
    }
}
/* localdecomp:end func_L39_006D8EC0 */

/* localdecomp:start func_L39_006D8EF0 */
s32 placement_new(s32, s32);
void *mp_account_initialize(void *arg0);

/* Align base to four bytes and construct the account service there. Return its address. */
void *mp_lobby_make_account(u32 base) {
    u32 align = 4;
    u32 aligned = base;
    u32 remainder = base % align;
    struct MpAccount *storage;
    if (remainder != 0) {
        aligned = base + (align - remainder);
    }
    storage = (struct MpAccount *) placement_new(0x134, aligned);
    return mp_account_initialize(storage);
}
/* localdecomp:end func_L39_006D8EF0 */

/* localdecomp:start func_L39_006D8F30 */
/* Return the account service size plus padding to the next four-byte boundary. */
s32 mp_lobby_account_bytes(u32 base) {
    u32 align = 4;
    u32 aligned = base;
    u32 remainder = base % align;
    if (remainder != 0) {
        aligned = base + (align - remainder);
    }
    return aligned - base + 0x134;
}
/* localdecomp:end func_L39_006D8F30 */

/* localdecomp:start func_L39_006D8F58 */
void *mp_buddies_initialize(void *arg0);

/* same shape as `mp_lobby_make_account` */
/* Align base to four bytes and construct the buddy service there. Return its address. */
void *mp_lobby_make_buddy(u32 base) {
    u32 align = 4;
    u32 aligned = base;
    u32 remainder = base % align;
    void *storage;
    if (remainder != 0) {
        aligned = base + (align - remainder);
    }
    storage = (void *) placement_new(0x48, aligned);
    return mp_buddies_initialize(storage);
}
/* localdecomp:end func_L39_006D8F58 */

/* localdecomp:start func_L39_006D8F98 */
u32 mp_lobby_buddy_bytes(u32 arg0);
/* Return the buddy service size plus padding to the next four-byte boundary. */
u32 mp_lobby_buddy_bytes(u32 base) {
    u32 align = 4;
    u32 aligned = base;
    u32 remainder = base % align;
    if (remainder != 0) {
        aligned = base + (align - remainder);
    }
    return aligned - base + 0x48;
}
/* localdecomp:end func_L39_006D8F98 */

/* localdecomp:start func_L39_006D8FC0 */
void *mp_clan_initialize(void *arg0);

/* same shape as `mp_lobby_make_account` */
/* Align base to four bytes and construct the clan service there. Return its address. */
void *mp_lobby_make_clan(u32 base) {
    u32 align = 4;
    u32 aligned = base;
    u32 remainder = base % align;
    void *storage;
    if (remainder != 0) {
        aligned = base + (align - remainder);
    }
    storage = (void *) placement_new(0x54C, aligned);
    return mp_clan_initialize(storage);
}
/* localdecomp:end func_L39_006D8FC0 */

/* localdecomp:start func_L39_006D9000 */
/* same shape as `mp_lobby_buddy_bytes`: align arg0 up to 4, return the pad plus a constant */
u32 mp_lobby_clan_bytes(u32 arg0);
/* Return the clan service size plus padding to the next four-byte boundary. */
u32 mp_lobby_clan_bytes(u32 base) {
    u32 align = 4;
    u32 aligned = base;
    u32 remainder = base % align;
    if (remainder != 0) {
        aligned = base + (align - remainder);
    }
    return aligned - base + 0x54C;
}
/* localdecomp:end func_L39_006D9000 */

/* localdecomp:start func_L39_006D9028 */
s32 placement_new(s32, s32);
void *mp_game_initialize(void *arg0);

/* Align base to four bytes and construct the game service there. Return its address. */
void *mp_lobby_make_game(u32 base) {
    u32 align = 4;
    u32 aligned = base;
    u32 remainder = base % align;
    struct MpGame *storage;
    if (remainder != 0) {
        aligned = base + (align - remainder);
    }
    storage = (struct MpGame *) placement_new(0x1F68, aligned);
    return mp_game_initialize(storage);
}
/* localdecomp:end func_L39_006D9028 */

/* localdecomp:start func_L39_006D9068 */
/* same shape as `mp_lobby_buddy_bytes`: align arg0 up to 4, return the pad plus a constant */
u32 mp_lobby_game_bytes(u32 arg0);
/* Return the game service size plus padding to the next four-byte boundary. */
u32 mp_lobby_game_bytes(u32 base) {
    u32 align = 4;
    u32 aligned = base;
    u32 remainder = base % align;
    if (remainder != 0) {
        aligned = base + (align - remainder);
    }
    return aligned - base + 0x1F68;
}
/* localdecomp:end func_L39_006D9068 */

/* localdecomp:start func_L39_006D9090 */
s32 placement_new(s32, s32);
void *mp_ladder_initialize(void *arg0);

/* Align base to four bytes and construct the ladder service there. Return its address. */
void *mp_lobby_make_ladder(u32 base) {
    u32 align = 4;
    u32 aligned = base;
    u32 remainder = base % align;
    void *storage;
    if (remainder != 0) {
        aligned = base + (align - remainder);
    }
    storage = (void *) placement_new(0x88, aligned);
    return mp_ladder_initialize(storage);
}
/* localdecomp:end func_L39_006D9090 */

/* localdecomp:start func_L39_006D90D0 */
/* same shape as `mp_lobby_buddy_bytes`: align arg0 up to 4, return the pad plus a constant */
u32 mp_lobby_ladder_bytes(u32 arg0);
/* Return the ladder service size plus padding to the next four-byte boundary. */
u32 mp_lobby_ladder_bytes(u32 base) {
    u32 align = 4;
    u32 aligned = base;
    u32 remainder = base % align;
    if (remainder != 0) {
        aligned = base + (align - remainder);
    }
    return aligned - base + 0x88;
}
/* localdecomp:end func_L39_006D90D0 */

/* localdecomp:start func_L39_006D90F8 */
s32 placement_new(s32, s32);
void *mp_ignore_initialize(void *arg0);

/* Align base to four bytes and construct the ignore service there. Return its address. */
void *mp_lobby_make_ignore(u32 base) {
    u32 align = 4;
    u32 aligned = base;
    u32 remainder = base % align;
    void *storage;
    if (remainder != 0) {
        aligned = base + (align - remainder);
    }
    storage = (void *) placement_new(0x48, aligned);
    return mp_ignore_initialize(storage);
}
/* localdecomp:end func_L39_006D90F8 */

/* localdecomp:start func_L39_006D9138 */
/* same shape as `mp_lobby_buddy_bytes`: align arg0 up to 4, return the pad plus a constant */
u32 mp_lobby_ignore_bytes(u32 arg0);
/* Return the ignore service size plus padding to the next four-byte boundary. */
u32 mp_lobby_ignore_bytes(u32 base) {
    u32 align = 4;
    u32 aligned = base;
    u32 remainder = base % align;
    if (remainder != 0) {
        aligned = base + (align - remainder);
    }
    return aligned - base + 0x48;
}
/* localdecomp:end func_L39_006D9138 */

/* localdecomp:start func_L39_006D9160 */
s32 placement_new(s32, s32);
void *mp_player_lookup_initialize(struct MpPlayerLookupInitializeService *);

/* Align base to four bytes and construct the player lookup service there. Return its address. */
void *mp_lobby_make_player_lookup(u32 base) {
    u32 align = 4;
    u32 aligned = base;
    u32 remainder = base % align;
    void *storage;
    if (remainder != 0) {
        aligned = base + (align - remainder);
    }
    storage = (void *) placement_new(0x1E4, aligned);
    return mp_player_lookup_initialize(storage);
}
/* localdecomp:end func_L39_006D9160 */

/* localdecomp:start func_L39_006D91A0 */
/* same shape as `mp_lobby_buddy_bytes`: align arg0 up to 4, return the pad plus a constant */
u32 mp_lobby_player_lookup_bytes(u32 arg0);
/* Return the player lookup service size plus padding to the next four-byte boundary. */
u32 mp_lobby_player_lookup_bytes(u32 base) {
    u32 align = 4;
    u32 aligned = base;
    u32 remainder = base % align;
    if (remainder != 0) {
        aligned = base + (align - remainder);
    }
    return aligned - base + 0x1E4;
}
/* localdecomp:end func_L39_006D91A0 */

/* localdecomp:start func_L39_006D91C8 */
s32 placement_new(s32, s32);
void *mp_channel_initialize(void *);

/* Align base to four bytes and construct the channel service there. Return its address. */
void *mp_lobby_make_channel(u32 base) {
    u32 align = 4;
    u32 aligned = base;
    u32 remainder = base % align;
    void *storage;
    if (remainder != 0) {
        aligned = base + (align - remainder);
    }
    storage = (void *) placement_new(0x1D4, aligned);
    return mp_channel_initialize(storage);
}
/* localdecomp:end func_L39_006D91C8 */

/* localdecomp:start func_L39_006D9208 */
/* Return the channel service size plus padding to the next four-byte boundary. */
u32 mp_lobby_channel_bytes(u32 base) {
    u32 align = 4;
    u32 aligned = base;
    u32 remainder = base % align;
    if (remainder != 0) {
        aligned = base + (align - remainder);
    }
    return aligned - base + 0x1D4;
}
/* localdecomp:end func_L39_006D9208 */

/* localdecomp:start func_L39_006D9230 */
s32 placement_new(s32, s32);
void *mp_session_initialize(void *arg0);

/* Align base to four bytes and construct the connection service there. Return its address. */
void *mp_lobby_make_connection(u32 base) {
    u32 align = 4;
    u32 aligned = base;
    u32 remainder = base % align;
    struct MpConnection *storage;
    if (remainder != 0) {
        aligned = base + (align - remainder);
    }
    storage = (struct MpConnection *) placement_new(0xEC, aligned);
    return mp_session_initialize(storage);
}
/* localdecomp:end func_L39_006D9230 */

/* localdecomp:start func_L39_006D9270 */
/* Return the connection service size plus padding to the next four-byte boundary. */
u32 mp_lobby_connection_bytes(u32 base) {
    u32 align = 4;
    u32 aligned = base;
    u32 remainder = base % align;
    if (remainder != 0) {
        aligned = base + (align - remainder);
    }
    return aligned - base + 0xEC;
}
/* localdecomp:end func_L39_006D9270 */

/* localdecomp:start func_L39_006D9298 */
s32 placement_new(s32, s32);
s32 mp_news_initialize(s32);

/* Align base to four bytes and construct the news service there. Return its address. */
s32 mp_lobby_make_news(s32 base) {
    u32 align = 4;
    u32 remainder = base % align;
    s32 storage;
    if (remainder != 0) {
        base += align - remainder;
    }
    storage = placement_new(0x30A8, base);
    return mp_news_initialize(storage);
}
/* localdecomp:end func_L39_006D9298 */

/* localdecomp:start func_L39_006D92D8 */
/* Return the news service size plus padding to the next four-byte boundary. */
u32 mp_lobby_news_bytes(u32 base) {
    u32 align = 4;
    u32 aligned = base;
    u32 remainder = base % align;
    if (remainder != 0) {
        aligned = base + (align - remainder);
    }
    return aligned - base + 0x30A8;
}
/* localdecomp:end func_L39_006D92D8 */

/* localdecomp:start func_L39_006D9300 */
/* Clear account, player search and name lookup waits and return the service. */
void *mp_player_lookup_initialize(struct MpPlayerLookupInitializeService *service) {
    (*(s8 *)service) = 0;
    service->unk_14C = 0;
    service->unk_1C0 = 0;
    return service;
}
/* localdecomp:end func_L39_006D9300 */

/* localdecomp:start func_L39_006D9318 */
typedef struct {
    /* 0x000 */ u8 infoPending;
    /* 0x001 */ u8 pad[0x14B];
    /* 0x14C */ u8 searchPending;
    /* 0x14D */ u8 pad2[0x73];
    /* 0x1C0 */ u8 namePending;
} ResetState;
/* Clear all three pending player queries when resetting the lobby. */
void mp_player_lookup_reset(ResetState *service) {
    service->infoPending = 0;
    service->searchPending = 0;
    service->namePending = 0;
}
/* localdecomp:end func_L39_006D9318 */

/* localdecomp:start func_L39_006D9328 */
__asm__(".extern D_L39_0024D760, 16");
typedef struct {
    u8 infoPending;
    u8 pad1[3];
    u8 infoReply[0x18];
    s32 status;
    u8 pad20[0x2C];
    u8 stats[0x28];
    u32 statA;
    u32 statB;
    u8 flag;
} AccountInfoState;
typedef struct {
    /* 0x00 */ s16 messageId;
    /* 0x02 */ u8 unk_02[0x13];
    /* 0x15 */ u8 unk_15[0x13];
    /* 0x28 */ s32 accountId;
    /* 0x2C */ s32 reserved;
} AccountInfoRequest;
typedef struct {
    u8 pad00;
    u8 pending;
    u8 pad02[6];
    s32 startedAt;
    u8 pad0C[4];
    s32 error;
    s32 firstError;
    u8 pad18[4];
    u8 pumping;
    u8 pad1D[0x13];
    s32 *account;
    u8 pad34[0x1C];
    s32 connection;
} AccountInfoLobby;
typedef union {
    u32 words[2];
    u8 bytes[8];
} AccountInfoBlock;

s32 mp_strcpy(void *, s32);
extern long timer_ticks(void);
extern long divide_u64(long, long);
void *medius_send_account_info(void *, void *, s32);
void net_set_request_status(void *);
s32 net_get_request_status(void);
void mp_net_pump(void);
extern s32 net_request_check_timeout(void *);
extern u8 mp_network_state[];
extern u16 mp_lookup_message_id[];
extern u8 D_00197D08[];
__asm__(".extern D_L39_0024B9C8, 16");
extern u32 mp_menu_frame_count;
__asm__(".extern D_001D59B0_sda, 4");
__asm__(".extern D_L39_00240410, 16");
__asm__(".extern D_L39_00240418, 16");
__asm__(".extern D_L39_00240420, 16");
__asm__(".extern D_L39_002410C1, 16");
__asm__(".extern D_L39_002410C0, 16");
extern u8 D_L39_00240410;
extern u8 career_second_stat_slot_mp;
extern u8 career_flag_slot_mp;
extern u8 mp_scrambled_stat_store;
extern u8 mp_scrambled_stat_free_slot;
extern u8 mp_scrambled_stat_store_sda;

/* Scatter the stat bytes into the selected storage slot. */
static __inline__ void hide_006D9328(u8 *slot, AccountInfoBlock *buffer, u32 value, s32 size, s32 step) {
    u8 *indexPtr = slot;
    u32 key;
    s32 start;
    s32 base;
    s32 i;
    u8 *bytes;

    if (*slot == 0) {
        *slot = mp_scrambled_stat_store_sda = mp_scrambled_stat_store + 1;
    } else {
        s32 oldIndex = *slot;
        *slot = mp_scrambled_stat_free_slot;
        mp_scrambled_stat_free_slot = oldIndex;
    }
    if (size == 1) {
        buffer->bytes[4] = value;
    } else {
        buffer->words[1] = ~value;
    }
    value = buffer->words[1];
    key = ((u32 *)&mp_scrambled_stat_store)[((u32)slot * mp_menu_frame_count) % 8];
    start = ((u32)indexPtr - *indexPtr) & 7;
    buffer->words[0] = (u32)indexPtr ^ key;
    buffer->words[1] = ((value & 0xFFFF) | (value << 16)) ^ key;
    base = *indexPtr + 1;
    bytes = buffer->bytes;
    for (i = 0; i < step * 8; i += step) {
        s32 offset = ((start + i) & 7) * 4;

        (&mp_scrambled_stat_store)[base + offset] = *bytes++;
    }
}

/*
 * Request account details and cache local stat fields for the signed-in player. Return the reply
 * or null on failure.
 */
void *mp_player_lookup_account_info(AccountInfoState *service, s32 accountId) {
    AccountInfoRequest request;
    AccountInfoLobby *lobby;
    struct MpNetworkState *network;
    s32 success;
    s32 sessionKey;
    void *record;

    lobby = (AccountInfoLobby *)mp_lobby_context;
    sessionKey = lobby->connection;
    request.messageId = mp_lookup_message_id[0];
    mp_strcpy(request.unk_15, sessionKey);
    request.accountId = accountId;
    service->infoPending = 1;
    lobby->pending = 1;
    success = 1;
    lobby->startedAt = divide_u64(timer_ticks(), 0x24000);
    net_set_request_status(medius_send_account_info(&request, D_00197D08, 0));
    network = (struct MpNetworkState *)mp_network_state;
    while (service->infoPending != 0) {
        if (net_get_request_status() != 0 || network->error != 0) {
            lobby->error = 0x40;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x40;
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
    service->infoPending = 0;
    record = 0;
    if (success != 0) {
        u32 poly = 0xF12477CD;
        if (service->status == -0x3DD) {
            lobby->error = 0x3B;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x3B;
            }
            success = 0;
        } else if (service->status != 0) {
            lobby->error = 0x3C;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x3C;
            }
            success = 0;
        }
        if (success != 0) {
            record = service->infoReply;
            /* Only cache these profile fields for the local account. */
            if (*lobby->account == accountId) {
                s32 crc = -1;
                struct MpPlayerLookupStats *stats = service->stats;
                u8 *cursor;
                s32 j;
                AccountInfoBlock scratch;

                poly = ~poly << 4;
                for (cursor = stats; cursor < (u8 *)&stats->unk_28; cursor++) {
                    crc ^= *cursor;
                    for (j = 7; j >= 0; j--) {
                        if (crc & 1) {
                            crc = (crc >> 1) ^ poly;
                        } else {
                            crc >>= 1;
                        }
                    }
                }
                crc ^= 0x1725DFAD;

                hide_006D9328(&D_L39_00240410, &scratch, stats->unk_28 ^ (crc & 0xFFFF), 4, 5);
                hide_006D9328(&career_second_stat_slot_mp, &scratch, stats->unk_2C ^ ((crc >> 16) & 0xFFFF), 4, 5);
                hide_006D9328(&career_flag_slot_mp, &scratch, stats->unk_30 == (crc & 0xFF), 1, 3);
            }
        }
    }
    return record;
}
/* localdecomp:end func_L39_006D9328 */

/* localdecomp:start func_L39_006D9808 */
__asm__(".extern D_L39_0024D760, 16");

typedef struct {
    /* 0x000 */ u8 pad_00[0x4];
    /* 0x004 */ s32 unk_04;
    /* 0x008 */ u8 pad_08[0x148];
    /* 0x150 */ s32 unk_150;
} MpLobbyNotifyChatService;

typedef struct {
    /* 0x000 */ s32 words[0x52];
} AccountReplyBlock;

/* Store the account information block and clear its pending flag. */
void mp_player_lookup_account_reply(AccountReplyBlock *reply) {
    u8 *service = mp_lobby_context->accounts;
    service[0] = 0;
    *(AccountReplyBlock *)&((MpLobbyNotifyChatService *)service)->unk_04 = *reply;
}
/* localdecomp:end func_L39_006D9808 */

/* localdecomp:start func_L39_006D98C8 */
typedef struct {
    /* 0x00 */ s16 messageId;
    /* 0x02 */ u8 unk_02[0x13];
    /* 0x15 */ u8 unk_15[0x13];
    /* 0x28 */ s32 searchType;
    /* 0x2C */ s32 accountId;
    /* 0x30 */ u8 pad30[0x20];
} FindByIdRequest;
typedef struct {
    u8 pad00[0x14C];
    u8 searchPending;
    u8 pad14D[3];
    u8 searchReply[0x18];
    s32 status;
} FindByIdState;

s32 mp_strcpy(void *, s32);
void *medius_send_player_find(void *, void *, s32);
void net_set_request_status(void *);
s32 net_get_request_status(void);
void mp_net_pump(void);
extern u8 mp_network_state_006D98C8[];
__asm__(".extern D_L39_0024D760, 16");
extern u8 D_00197D30[];

/*
 * Search for a player by numeric account id. Return the cached location reply or null on failure.
 */
void *mp_player_lookup_find_by_id(FindByIdState *service, s32 accountId) {
    FindByIdRequest request;
    struct MpLobbyContext *lobby;
    struct MpNetworkState *network;
    s32 success;
    s32 sessionKey;
    void *record;

    lobby = (struct MpLobbyContext *)mp_lobby_context;
    sessionKey = *(s32 *)&lobby->connection;
    request.messageId = mp_lookup_message_id[0];
    mp_strcpy(request.unk_15, sessionKey);
    request.accountId = accountId;
    request.searchType = 0;
    service->searchPending = 1;
    lobby->pending = 1;
    success = 1;
    lobby->started_at = divide_u64(timer_ticks(), 0x24000);
    net_set_request_status(medius_send_player_find(&request, D_00197D30, 0));
    network = (struct MpNetworkState *)mp_network_state_006D98C8;
    while (service->searchPending != 0) {
        if (net_get_request_status() != 0 || network->error != 0) {
            lobby->error = 0x3E;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x3E;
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
    service->searchPending = 0;
    record = 0;
    if (success != 0) {
        if (service->status == -0x3DD) {
            lobby->error = 0x3D;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x3D;
            }
            success = 0;
        } else if (service->status != 0) {
            lobby->error = 0x3E;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x3E;
            }
            success = 0;
        }
        record = success ? service->searchReply : 0;
    }
    return record;
}
/* localdecomp:end func_L39_006D98C8 */

/* localdecomp:start func_L39_006D9A40 */

s32 mp_strcpy(void *, s32);
void *medius_send_player_find(void *, void *, s32);
void net_set_request_status(void *);
s32 net_get_request_status(void);
void mp_net_pump(void);
void text_to_utf8_n(void *, void *, s32);
extern u8 mp_network_state_006D9A40[];
__asm__(".extern D_L39_0024D760, 16");

/*
 * Search by encoded player name using mode 1. Return the cached location reply or null on failure.
 */
void *mp_player_lookup_find_by_name(FindByIdState *service, void *name) {
    FindByIdRequest request;
    struct MpLobbyContext *lobby;
    struct MpNetworkState *network;
    s32 success;
    s32 sessionKey;
    void *record;

    lobby = (struct MpLobbyContext *)mp_lobby_context;
    sessionKey = *(s32 *)&lobby->connection;
    request.messageId = mp_lookup_message_id[0];
    mp_strcpy(request.unk_15, sessionKey);
    request.searchType = 1;
    text_to_utf8_n(request.pad30, name, 0x20);
    service->searchPending = 1;
    lobby->pending = 1;
    success = 1;
    lobby->started_at = divide_u64(timer_ticks(), 0x24000);
    net_set_request_status(medius_send_player_find(&request, D_00197D30, 0));
    network = (struct MpNetworkState *)mp_network_state_006D9A40;
    while (service->searchPending != 0) {
        if (net_get_request_status() != 0 || network->error != 0) {
            lobby->error = 0x3E;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x3E;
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
    service->searchPending = 0;
    record = 0;
    if (success != 0) {
        if (service->status == -0x3DD) {
            lobby->error = 0x3D;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x3D;
            }
            success = 0;
        } else if (service->status != 0) {
            lobby->error = 0x3E;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x3E;
            }
            success = 0;
        }
        record = success ? service->searchReply : 0;
    }
    return record;
}
/* localdecomp:end func_L39_006D9A40 */

/* localdecomp:start func_L39_006D9BC0 */
extern struct MpLobbyContext *mp_lobby_context __attribute__((section(".data")));
typedef struct {
    /* 0x00 */ u8 bytes[0x70];
} FindReplyBlock;

/* Save the player search result for either search mode and release the wait. */
void mp_player_lookup_find_reply(FindReplyBlock *reply) {
    u8 *service = mp_lobby_context->accounts;
    service[0x14C] = 0;
    *(FindReplyBlock *)&((MpLobbyNotifyChatService *)service)->unk_150 = *reply;
}
/* localdecomp:end func_L39_006D9BC0 */

/* localdecomp:start func_L39_006D9C90 */
typedef struct {
    /* 0x00 */ s16 messageId;
    /* 0x02 */ u8 unk_02[0x13];
    /* 0x15 */ u8 unk_15[0x11];
    /* 0x26 */ u8 unk_26[0x2];
    /* 0x28 */ s32 reservedA;
    /* 0x2C */ s32 reservedB;
    /* 0x30 */ u8 pad30[0x20];
} AccountByNameRequest;
typedef struct {
    u8 pad00[0x1C0];
    u8 namePending;
    u8 pad1C1[3];
    u8 nameReply[0x1C];
    s32 nameStatus;
} AccountByNameState;

s32 mp_strcpy(void *, s32);
void *medius_send_account_id(void *, void *, s32);
void net_set_request_status(void *);
s32 net_get_request_status(void);
void mp_net_pump(void);
void text_to_utf8_n(void *, void *, s32);
extern u8 mp_network_state_006D9C90[];
__asm__(".extern D_L39_0024D760, 16");
extern u8 D_00197650[];

/* Resolve an encoded player name to an account. Return the account id reply or null on failure. */
void *mp_player_lookup_account_by_name(AccountByNameState *service, void *name) {
    AccountByNameRequest request;
    struct MpLobbyContext *lobby;
    struct MpNetworkState *network;
    s32 success;
    s32 sessionKey;
    void *record;

    lobby = (struct MpLobbyContext *)mp_lobby_context;
    sessionKey = *(s32 *)&lobby->connection;
    request.messageId = mp_lookup_message_id[0];
    mp_strcpy(request.unk_15, sessionKey);
    text_to_utf8_n(request.unk_26, name, 0x20);
    service->namePending = 1;
    lobby->pending = 1;
    success = 1;
    lobby->started_at = divide_u64(timer_ticks(), 0x24000);
    net_set_request_status(medius_send_account_id(&request, D_00197650, 0));
    network = (struct MpNetworkState *)mp_network_state_006D9C90;
    while (service->namePending != 0) {
        if (net_get_request_status() != 0 || network->error != 0) {
            lobby->error = 0x3E;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x3E;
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
    service->namePending = 0;
    record = 0;
    if (success != 0) {
        if (service->nameStatus == -0x3DD) {
            lobby->error = 0x3D;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x3D;
            }
            success = 0;
        } else if (service->nameStatus != 0) {
            lobby->error = 0x3E;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x3E;
            }
            success = 0;
        }
        record = success ? service->nameReply : 0;
    }
    return record;
}
/* localdecomp:end func_L39_006D9C90 */

/* localdecomp:start func_L39_006D9E10 */
typedef struct {
    /* 0x00 */ unsigned char bytes[32];
} __attribute__((packed)) NameReplyBlock;
typedef struct {
    /* 0x000 */ char pad[0x1c0];
    /* 0x1C0 */ char pending;
    /* 0x1C1 */ char pad2[3];
    /* 0x1C4 */ NameReplyBlock reply;
} NameReplyState;
__asm__(".extern D_L39_0024D760, 16");

/* from rac4-decomp's func_L00_00776E88 */
/* Store the name lookup result and release the waiting caller. */
void mp_player_lookup_name_reply(NameReplyBlock *reply) {
    NameReplyState *service = ((struct MpLobbyContext *)mp_lobby_context)->accounts;
    service->pending = 0;
    service->reply = *reply;
}
/* localdecomp:end func_L39_006D9E10 */
