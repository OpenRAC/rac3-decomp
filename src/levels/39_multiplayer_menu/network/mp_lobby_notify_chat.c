#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/network/mp_lobby_notify_chat.h"

typedef struct MpPrivateMessageRequest {
    s16 f00;
    u8 pad02[0x26];
    s32 f28;
    s32 f2C;
    u8 f30[0x40];
} MpPrivateMessageRequest;
typedef struct MpLobbyContextHead {
    u8 pad00[0x10];
    s32 f10;
    s32 f14;
    u8 pad18[0x38];
    s32 f50;
    s32 f54;
} MpLobbyContextHead;

/* localdecomp:start func_L39_006D8E90 */
__asm__(".extern D_L39_0024D760, 16");
extern MpLobbyContextHead *mp_lobby_context;

/* from rac4-decomp's func_L00_00774AE0 */
/* mp_lobby_notify_chat: Forward the chat notification to the installed application callback if
 * present. */
void mp_lobby_notify_chat(void) {
    void (*callback)(void) = *(void (**)(void))(((u8 *)mp_lobby_context) + 0x20);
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
/* mp_lobby_notify_server_error: Invoke the optional server error callback. */
void mp_lobby_notify_server_error(void) {
    if (((NotifyServerErrorLobby *)mp_lobby_context)->onError != 0) {
        ((NotifyServerErrorLobby *)mp_lobby_context)->onError();
    }
}
/* localdecomp:end func_L39_006D8EC0 */

/* localdecomp:start func_L39_006D8EF0 */
s32 placement_new(s32, s32);
void *mp_account_initialize(void *arg0);

/* mp_lobby_make_account: (base) Align base to four bytes and construct the account service
 * there. Return its address. */
void *mp_lobby_make_account(u32 base) {
    u32 align = 4;
    u32 aligned = base;
    u32 remainder = base % align;
    void *storage;
    if (remainder != 0) {
        aligned = base + (align - remainder);
    }
    storage = (void *) placement_new(0x134, (s32) aligned);
    return mp_account_initialize(storage);
}
/* localdecomp:end func_L39_006D8EF0 */

/* localdecomp:start func_L39_006D8F30 */
/* mp_lobby_account_bytes: (base) Return the account service size plus padding to the next
 * four-byte boundary. */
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
/* mp_lobby_make_buddy: (base) Align base to four bytes and construct the buddy service there.
 * Return its address. */
void *mp_lobby_make_buddy(u32 base) {
    u32 align = 4;
    u32 aligned = base;
    u32 remainder = base % align;
    void *storage;
    if (remainder != 0) {
        aligned = base + (align - remainder);
    }
    storage = (void *) placement_new(0x48, (s32) aligned);
    return mp_buddies_initialize(storage);
}
/* localdecomp:end func_L39_006D8F58 */

/* localdecomp:start func_L39_006D8F98 */
u32 mp_lobby_buddy_bytes(u32 arg0);
/* mp_lobby_buddy_bytes: (base) Return the buddy service size plus padding to the next four-byte
 * boundary. */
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
/* mp_lobby_make_clan: (base) Align base to four bytes and construct the clan service there.
 * Return its address. */
void *mp_lobby_make_clan(u32 base) {
    u32 align = 4;
    u32 aligned = base;
    u32 remainder = base % align;
    void *storage;
    if (remainder != 0) {
        aligned = base + (align - remainder);
    }
    storage = (void *) placement_new(0x54C, (s32) aligned);
    return mp_clan_initialize(storage);
}
/* localdecomp:end func_L39_006D8FC0 */

/* localdecomp:start func_L39_006D9000 */
/* same shape as `mp_lobby_buddy_bytes`: align arg0 up to 4, return the pad plus a constant */
u32 mp_lobby_clan_bytes(u32 arg0);
/* mp_lobby_clan_bytes: (base) Return the clan service size plus padding to the next four-byte
 * boundary. */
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

/* mp_lobby_make_game: (base) Align base to four bytes and construct the game service there.
 * Return its address. */
void *mp_lobby_make_game(u32 base) {
    u32 align = 4;
    u32 aligned = base;
    u32 remainder = base % align;
    void *storage;
    if (remainder != 0) {
        aligned = base + (align - remainder);
    }
    storage = (void *) placement_new(0x1F68, (s32) aligned);
    return mp_game_initialize(storage);
}
/* localdecomp:end func_L39_006D9028 */

/* localdecomp:start func_L39_006D9068 */
/* same shape as `mp_lobby_buddy_bytes`: align arg0 up to 4, return the pad plus a constant */
u32 mp_lobby_game_bytes(u32 arg0);
/* mp_lobby_game_bytes: (base) Return the game service size plus padding to the next four-byte
 * boundary. */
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

/* mp_lobby_make_ladder: (base) Align base to four bytes and construct the ladder service there.
 * Return its address. */
void *mp_lobby_make_ladder(u32 base) {
    u32 align = 4;
    u32 aligned = base;
    u32 remainder = base % align;
    void *storage;
    if (remainder != 0) {
        aligned = base + (align - remainder);
    }
    storage = (void *) placement_new(0x88, (s32) aligned);
    return mp_ladder_initialize(storage);
}
/* localdecomp:end func_L39_006D9090 */

/* localdecomp:start func_L39_006D90D0 */
/* same shape as `mp_lobby_buddy_bytes`: align arg0 up to 4, return the pad plus a constant */
u32 mp_lobby_ladder_bytes(u32 arg0);
/* mp_lobby_ladder_bytes: (base) Return the ladder service size plus padding to the next
 * four-byte boundary. */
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

/* mp_lobby_make_ignore: (base) Align base to four bytes and construct the ignore service there.
 * Return its address. */
void *mp_lobby_make_ignore(u32 base) {
    u32 align = 4;
    u32 aligned = base;
    u32 remainder = base % align;
    void *storage;
    if (remainder != 0) {
        aligned = base + (align - remainder);
    }
    storage = (void *) placement_new(0x48, (s32) aligned);
    return mp_ignore_initialize(storage);
}
/* localdecomp:end func_L39_006D90F8 */

/* localdecomp:start func_L39_006D9138 */
/* same shape as `mp_lobby_buddy_bytes`: align arg0 up to 4, return the pad plus a constant */
u32 mp_lobby_ignore_bytes(u32 arg0);
/* mp_lobby_ignore_bytes: (base) Return the ignore service size plus padding to the next
 * four-byte boundary. */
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
void *mp_player_lookup_initialize(void *);

/* mp_lobby_make_player_lookup: (base) Align base to four bytes and construct the player lookup
 * service there. Return its address. */
void *mp_lobby_make_player_lookup(u32 base) {
    u32 align = 4;
    u32 aligned = base;
    u32 remainder = base % align;
    void *storage;
    if (remainder != 0) {
        aligned = base + (align - remainder);
    }
    storage = (void *) placement_new(0x1E4, (s32) aligned);
    return mp_player_lookup_initialize(storage);
}
/* localdecomp:end func_L39_006D9160 */

/* localdecomp:start func_L39_006D91A0 */
/* same shape as `mp_lobby_buddy_bytes`: align arg0 up to 4, return the pad plus a constant */
u32 mp_lobby_player_lookup_bytes(u32 arg0);
/* mp_lobby_player_lookup_bytes: (base) Return the player lookup service size plus padding to
 * the next four-byte boundary. */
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

/* mp_lobby_make_channel: (base) Align base to four bytes and construct the channel service
 * there. Return its address. */
void *mp_lobby_make_channel(u32 base) {
    u32 align = 4;
    u32 aligned = base;
    u32 remainder = base % align;
    void *storage;
    if (remainder != 0) {
        aligned = base + (align - remainder);
    }
    storage = (void *) placement_new(0x1D4, (s32) aligned);
    return mp_channel_initialize(storage);
}
/* localdecomp:end func_L39_006D91C8 */

/* localdecomp:start func_L39_006D9208 */
/* mp_lobby_channel_bytes: (base) Return the channel service size plus padding to the next
 * four-byte boundary. */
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

/* mp_lobby_make_connection: (base) Align base to four bytes and construct the connection
 * service there. Return its address. */
void *mp_lobby_make_connection(u32 base) {
    u32 align = 4;
    u32 aligned = base;
    u32 remainder = base % align;
    void *storage;
    if (remainder != 0) {
        aligned = base + (align - remainder);
    }
    storage = (void *) placement_new(0xEC, (s32) aligned);
    return mp_session_initialize(storage);
}
/* localdecomp:end func_L39_006D9230 */

/* localdecomp:start func_L39_006D9270 */
/* mp_lobby_connection_bytes: (base) Return the connection service size plus padding to the next
 * four-byte boundary. */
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

/* mp_lobby_make_news: (base) Align base to four bytes and construct the news service there.
 * Return its address. */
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
/* mp_lobby_news_bytes: (base) Return the news service size plus padding to the next four-byte
 * boundary. */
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
/* mp_player_lookup_initialize: (service) Clear account, player search and name lookup waits and
 * return the service. */
void *mp_player_lookup_initialize(void *service) {
    (*(s8 *)service) = 0;
    *(s8 *)((u8 *)service + 0x14C) = 0;
    *(s8 *)((u8 *)service + 0x1C0) = 0;
    return service;
}
/* localdecomp:end func_L39_006D9300 */

/* localdecomp:start func_L39_006D9318 */
typedef struct { u8 infoPending; u8 pad[0x14B]; u8 searchPending; u8 pad2[0x73]; u8 namePending; } ResetState;
/* mp_player_lookup_reset: (service) Clear all three pending player queries when resetting the
 * lobby. */
void mp_player_lookup_reset(ResetState *service) {
    service->infoPending = 0;
    service->searchPending = 0;
    service->namePending = 0;
}
/* localdecomp:end func_L39_006D9318 */

/* localdecomp:start func_L39_006D9328 */
__asm__(".extern D_L39_0024D760, 16");
extern MpLobbyContextHead *mp_lobby_context;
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
    s16 messageId;
    u8 pad02[0x26];
    s32 accountId;
    s32 reserved;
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
typedef struct {
    u8 pad00[0x2DC];
    s32 disconnected;
} AccountInfoNetwork;
typedef union { u32 words[2]; u8 bytes[8]; } AccountInfoBlock;

s32 mp_strcpy(void *, s32);
extern long timer_ticks(void);
extern long func_00130760(long, long);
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

/* hide_006D9328: (slot, buffer, value, size, step) Scatter the stat bytes into the selected
 * storage slot. */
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

/* mp_player_lookup_account_info: (service, accountId) Request account details and cache local
 * stat fields for the signed-in player. Return the reply or null on failure. */
void *mp_player_lookup_account_info(AccountInfoState *service, s32 accountId) {
    AccountInfoRequest request;
    AccountInfoLobby *lobby;
    AccountInfoNetwork *network;
    s32 success;
    s32 sessionKey;
    void *record;

    lobby = (AccountInfoLobby *)mp_lobby_context;
    sessionKey = lobby->connection;
    request.messageId = mp_lookup_message_id[0];
    mp_strcpy((u8 *)&request + 0x15, sessionKey);
    request.accountId = accountId;
    service->infoPending = 1;
    lobby->pending = 1;
    success = 1;
    lobby->startedAt = func_00130760(timer_ticks(), 0x24000);
    net_set_request_status(medius_send_account_info(&request, D_00197D08, 0));
    network = (AccountInfoNetwork *)mp_network_state;
    while (service->infoPending != 0) {
        if (net_get_request_status() != 0 || network->disconnected != 0) {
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
        if (net_request_check_timeout((u8 *)lobby) == 0) {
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
                u8 *stats = service->stats;
                u8 *cursor;
                s32 j;
                AccountInfoBlock scratch;

                poly = ~poly << 4;
                for (cursor = stats; cursor < stats + 0x28; cursor++) {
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

                hide_006D9328(&D_L39_00240410, &scratch, *(u32 *)(stats + 0x28) ^ (crc & 0xFFFF), 4, 5);
                hide_006D9328(&career_second_stat_slot_mp, &scratch, *(u32 *)(stats + 0x2C) ^ ((crc >> 16) & 0xFFFF), 4, 5);
                hide_006D9328(&career_flag_slot_mp, &scratch, stats[0x30] == (crc & 0xFF), 1, 3);
            }
        }
    }
    return record;
}
/* localdecomp:end func_L39_006D9328 */

/* localdecomp:start func_L39_006D9808 */
__asm__(".extern D_L39_0024D760, 16");
extern MpLobbyContextHead *mp_lobby_context;
typedef struct { s32 words[0x52]; } AccountReplyBlock;

/* mp_player_lookup_account_reply: (reply) Store the account information block and clear its
 * pending flag. */
void mp_player_lookup_account_reply(AccountReplyBlock *reply) {
    u8 *service = *(u8 **)((u8 *)mp_lobby_context + 0x48);
    service[0] = 0;
    *(AccountReplyBlock *)(service + 4) = *reply;
}
/* localdecomp:end func_L39_006D9808 */

/* localdecomp:start func_L39_006D98C8 */
typedef struct {
    s16 messageId;
    u8 pad02[0x26];
    s32 searchType;
    s32 accountId;
    u8 pad30[0x20];
} FindByIdRequest;
typedef struct {
    u8 pad00[0x14C];
    u8 searchPending;
    u8 pad14D[3];
    u8 searchReply[0x18];
    s32 status;
} FindByIdState;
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
    u8 pad1D[0x33];
    s32 connection;
} FindByIdLobby;
typedef struct {
    u8 pad00[0x2DC];
    s32 disconnected;
} FindByIdNetwork;

s32 mp_strcpy(void *, s32);
extern long timer_ticks(void);
extern long func_00130760(long, long);
void *medius_send_player_find(void *, void *, s32);
void net_set_request_status(void *);
s32 net_get_request_status(void);
void mp_net_pump(void);
extern s32 net_request_check_timeout(void *);
extern u8 mp_network_state_006D98C8[];
__asm__(".extern D_L39_0024D760, 16");
extern u16 mp_lookup_message_id[];
extern u8 D_00197D30[];

/* mp_player_lookup_find_by_id: (service, accountId) Search for a player by numeric account id.
 * Return the cached location reply or null on failure. */
void *mp_player_lookup_find_by_id(FindByIdState *service, s32 accountId) {
    FindByIdRequest request;
    FindByIdLobby *lobby;
    FindByIdNetwork *network;
    s32 success;
    s32 sessionKey;
    void *record;

    lobby = (FindByIdLobby *)mp_lobby_context;
    sessionKey = lobby->connection;
    request.messageId = mp_lookup_message_id[0];
    mp_strcpy((u8 *)&request + 0x15, sessionKey);
    request.accountId = accountId;
    request.searchType = 0;
    service->searchPending = 1;
    lobby->pending = 1;
    success = 1;
    lobby->startedAt = func_00130760(timer_ticks(), 0x24000);
    net_set_request_status(medius_send_player_find(&request, D_00197D30, 0));
    network = (FindByIdNetwork *)mp_network_state_006D98C8;
    while (service->searchPending != 0) {
        if (net_get_request_status() != 0 || network->disconnected != 0) {
            lobby->error = 0x3E;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x3E;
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
    service->searchPending = 0;
    record = 0;
    if (success != 0) {
        if (service->status == -0x3DD) {
            lobby->error = 0x3D;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x3D;
            }
            success = 0;
        } else if (service->status != 0) {
            lobby->error = 0x3E;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x3E;
            }
            success = 0;
        }
        record = success ? service->searchReply : 0;
    }
    return record;
}
/* localdecomp:end func_L39_006D98C8 */

/* localdecomp:start func_L39_006D9A40 */
typedef struct {
    s16 messageId;
    u8 pad02[0x26];
    s32 searchType;
    s32 accountId;
    u8 pad30[0x20];
} FindByNameRequest;
typedef struct {
    u8 pad00[0x14C];
    u8 searchPending;
    u8 pad14D[3];
    u8 searchReply[0x18];
    s32 status;
} FindByNameState;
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
    u8 pad1D[0x33];
    s32 connection;
} FindByNameLobby;
typedef struct {
    u8 pad00[0x2DC];
    s32 disconnected;
} FindByNameNetwork;

s32 mp_strcpy(void *, s32);
extern long timer_ticks(void);
extern long func_00130760(long, long);
void *medius_send_player_find(void *, void *, s32);
void net_set_request_status(void *);
s32 net_get_request_status(void);
void mp_net_pump(void);
void text_to_utf8_n(void *, void *, s32);
extern s32 net_request_check_timeout(void *);
extern u8 mp_network_state_006D9A40[];
__asm__(".extern D_L39_0024D760, 16");
extern u16 mp_lookup_message_id[];
extern u8 D_00197D30[];

/* mp_player_lookup_find_by_name: (service, name) Search by encoded player name using mode 1.
 * Return the cached location reply or null on failure. */
void *mp_player_lookup_find_by_name(FindByNameState *service, void *name) {
    FindByNameRequest request;
    FindByNameLobby *lobby;
    FindByNameNetwork *network;
    s32 success;
    s32 sessionKey;
    void *record;

    lobby = (FindByNameLobby *)mp_lobby_context;
    sessionKey = lobby->connection;
    request.messageId = mp_lookup_message_id[0];
    mp_strcpy((u8 *)&request + 0x15, sessionKey);
    request.searchType = 1;
    text_to_utf8_n((u8 *)&request + 0x30, name, 0x20);
    service->searchPending = 1;
    lobby->pending = 1;
    success = 1;
    lobby->startedAt = func_00130760(timer_ticks(), 0x24000);
    net_set_request_status(medius_send_player_find(&request, D_00197D30, 0));
    network = (FindByNameNetwork *)mp_network_state_006D9A40;
    while (service->searchPending != 0) {
        if (net_get_request_status() != 0 || network->disconnected != 0) {
            lobby->error = 0x3E;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x3E;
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
    service->searchPending = 0;
    record = 0;
    if (success != 0) {
        if (service->status == -0x3DD) {
            lobby->error = 0x3D;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x3D;
            }
            success = 0;
        } else if (service->status != 0) {
            lobby->error = 0x3E;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x3E;
            }
            success = 0;
        }
        record = success ? service->searchReply : 0;
    }
    return record;
}
/* localdecomp:end func_L39_006D9A40 */

/* localdecomp:start func_L39_006D9BC0 */
extern MpLobbyContextHead *mp_lobby_context __attribute__((section(".data")));
typedef struct { u8 bytes[0x70]; } FindReplyBlock;

/* mp_player_lookup_find_reply: (reply) Save the player search result for either search mode and
 * release the wait. */
void mp_player_lookup_find_reply(FindReplyBlock *reply) {
    u8 *service = *(u8 **)((u8 *)mp_lobby_context + 0x48);
    service[0x14C] = 0;
    *(FindReplyBlock *)(service + 0x150) = *reply;
}
/* localdecomp:end func_L39_006D9BC0 */

/* localdecomp:start func_L39_006D9C90 */
typedef struct {
    s16 messageId;
    u8 pad02[0x26];
    s32 reservedA;
    s32 reservedB;
    u8 pad30[0x20];
} AccountByNameRequest;
typedef struct {
    u8 pad00[0x1C0];
    u8 namePending;
    u8 pad1C1[3];
    u8 nameReply[0x1C];
    s32 nameStatus;
} AccountByNameState;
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
    u8 pad1D[0x33];
    s32 connection;
} AccountByNameLobby;
typedef struct {
    u8 pad00[0x2DC];
    s32 disconnected;
} AccountByNameNetwork;

s32 mp_strcpy(void *, s32);
extern long timer_ticks(void);
extern long func_00130760(long, long);
void *medius_send_account_id(void *, void *, s32);
void net_set_request_status(void *);
s32 net_get_request_status(void);
void mp_net_pump(void);
void text_to_utf8_n(void *, void *, s32);
extern s32 net_request_check_timeout(void *);
extern u8 mp_network_state_006D9C90[];
__asm__(".extern D_L39_0024D760, 16");
extern u16 mp_lookup_message_id[];
extern u8 D_00197650[];

/* mp_player_lookup_account_by_name: (service, name) Resolve an encoded player name to an
 * account. Return the account id reply or null on failure. */
void *mp_player_lookup_account_by_name(AccountByNameState *service, void *name) {
    AccountByNameRequest request;
    AccountByNameLobby *lobby;
    AccountByNameNetwork *network;
    s32 success;
    s32 sessionKey;
    void *record;

    lobby = (AccountByNameLobby *)mp_lobby_context;
    sessionKey = lobby->connection;
    request.messageId = mp_lookup_message_id[0];
    mp_strcpy((u8 *)&request + 0x15, sessionKey);
    text_to_utf8_n((u8 *)&request + 0x26, name, 0x20);
    service->namePending = 1;
    lobby->pending = 1;
    success = 1;
    lobby->startedAt = func_00130760(timer_ticks(), 0x24000);
    net_set_request_status(medius_send_account_id(&request, D_00197650, 0));
    network = (AccountByNameNetwork *)mp_network_state_006D9C90;
    while (service->namePending != 0) {
        if (net_get_request_status() != 0 || network->disconnected != 0) {
            lobby->error = 0x3E;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x3E;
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
    service->namePending = 0;
    record = 0;
    if (success != 0) {
        if (service->nameStatus == -0x3DD) {
            lobby->error = 0x3D;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x3D;
            }
            success = 0;
        } else if (service->nameStatus != 0) {
            lobby->error = 0x3E;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x3E;
            }
            success = 0;
        }
        record = success ? service->nameReply : 0;
    }
    return record;
}
/* localdecomp:end func_L39_006D9C90 */

/* localdecomp:start func_L39_006D9E10 */
typedef struct { unsigned char bytes[32]; } __attribute__((packed)) NameReplyBlock;
typedef struct { char pad[0x1c0]; char pending; char pad2[3]; NameReplyBlock reply; } NameReplyState;
typedef struct { char pad[0x48]; NameReplyState *players; } NameReplyLobby;
__asm__(".extern D_L39_0024D760, 16");

/* from rac4-decomp's func_L00_00776E88 */
/* mp_player_lookup_name_reply: (reply) Store the name lookup result and release the waiting
 * caller. */
void mp_player_lookup_name_reply(NameReplyBlock *reply) {
    NameReplyState *service = ((NameReplyLobby *)mp_lobby_context)->players;
    service->pending = 0;
    service->reply = *reply;
}
/* localdecomp:end func_L39_006D9E10 */
