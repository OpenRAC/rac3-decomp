#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_channel_initialize.h"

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

/* declared by functions of L39_006D8E90.c, which this file was cut from */
extern MpLobbyContextHead *mp_lobby_context;
s32 mp_strcpy(void *, s32);
extern long timer_ticks(void);
extern long func_00130760(long, long);
void net_set_request_status(void *);
s32 net_get_request_status(void);
void mp_net_pump(void);
extern s32 net_request_check_timeout(void *);
void text_to_utf8_n(void *, void *, s32);
extern MpLobbyContextHead *mp_lobby_context __attribute__((section(".data")));

/* localdecomp:start func_L39_006D9FD8 */
typedef struct {
 int worldId; char joinPending; char pad5[0xBB]; char createPending; char padC1[0x23];
 char filterPending; char padE5[7]; char clearPending; char padED[7]; char infoPending;
 char padF5[0x67]; char playersActive, playersPending; char pad15E[2]; int playersStartedAt, playerRevision;
 char pollPlayers; char pad169[3]; int playerInterval, playerPage; char pad174[0x24];
 char listActive, listPending; char pad19A[2]; int listStartedAt, listRevision; char pollList;
 char pad1A5[3]; int listInterval, currentPage;
} InitializeService;

/* from rac4-decomp's func_L00_007770F0, renamed */
/* mp_channel_initialize: (channels) Clear channel membership, filters and both lists. Set
 * ten-second polling intervals and return the service. */
InitializeService *mp_channel_initialize(InitializeService *channels) {
 channels->worldId = -1;
 channels->joinPending = 0; channels->createPending = 0; channels->filterPending = 0; channels->clearPending = 0; channels->infoPending = 0;
 channels->playersActive = 0; channels->playersPending = 0; channels->playersStartedAt = -1; channels->playerRevision = -1;
 channels->pollPlayers = 0; channels->playerInterval = 10000; channels->playerPage = -1;
 channels->listActive = 0; channels->listPending = 0; channels->listStartedAt = -1; channels->listRevision = -1; channels->pollList = 0; channels->currentPage = -1; channels->listInterval = 10000;
 return channels;
}
/* localdecomp:end func_L39_006D9FD8 */

/* localdecomp:start func_L39_006DA038 */
/* mp_channel_reset: (channels) Invalidate the joined world and both visible pages while
 * retaining allocated storage. */
void mp_channel_reset(InitializeService *channels) {
    channels->worldId = -1;
    channels->joinPending = 0;
    channels->createPending = 0;
    channels->filterPending = 0;
    channels->clearPending = 0;
    channels->infoPending = 0;
    channels->playersPending = 0;
    channels->playersStartedAt = -1;
    channels->playerRevision = -1;
    channels->pollPlayers = 0;
    channels->playerInterval = 10000;
    channels->playerPage = -1;
    channels->listPending = 0;
    channels->listStartedAt = -1;
    channels->listRevision = -1;
    channels->pollList = 0;
    channels->currentPage = -1;
    channels->listInterval = 10000;
}
/* localdecomp:end func_L39_006DA038 */

/* localdecomp:start func_L39_006DA090 */
s32 mp_news_check_text(s32, void *, s32);
s32 mp_strcpy(void *, s32);
void text_to_utf8_n(void *, void *, s32);
void *medius_send_chat_line(void *);
void net_set_request_status(void *);
s32 net_get_request_status(void);
__asm__(".extern D_L39_0024D760, 16");
extern u16 mp_channel_message_id[];

/* mp_channel_send_chat: (channels, text) Validate the text and send a public chat line to the
 * channel. Return 1 if accepted, otherwise 0. */
s32 mp_channel_send_chat(s32 channels, void *text) {
    MpPrivateMessageRequest request;
    MpLobbyContextHead *lobby;
    s32 success;
    s32 connection;

    lobby = mp_lobby_context;
    connection = lobby->f50;
    success = mp_news_check_text(lobby->f54, text, 0);
    if (success != 0) {
        request.f00 = mp_channel_message_id[0];
        mp_strcpy((u8 *)&request + 0x15, connection);
        request.f28 = 0;
        request.f2C = -1;
        text_to_utf8_n(request.f30, text, 0x40);
        net_set_request_status(medius_send_chat_line(&request));
        if (net_get_request_status() != 0) {
            lobby->f10 = 0x49;
            if (lobby->f14 == 0) {
                lobby->f14 = 0x49;
            }
            success = 0;
        }
    }
    return success;
}
/* localdecomp:end func_L39_006DA090 */

/* localdecomp:start func_L39_006DA158 */
s32 block_pool_bytes_needed(void *, s32, s32, s32);
/* mp_channel_player_bytes: (base, capacity) Return aligned storage for two pages of channel
 * player records and their pointers. */
s32 mp_channel_player_bytes(u32 base, s32 capacity) {
    u32 cursor = base + block_pool_bytes_needed((void *)base, capacity * 2, 0xD0, 4);
    {
        u32 alignment = 4;
        cursor = (cursor % alignment) ? cursor + (alignment - cursor % alignment) : cursor;
    }
    cursor += capacity * 8;
    return cursor - base;
}
/* localdecomp:end func_L39_006DA158 */

/* localdecomp:start func_L39_006DA1C0 */
typedef struct {
    s32 compare;
    s32 count;
    s32 entries;
} SetupPlayersPage;
typedef struct {
    u8 pad0[0x15C];
    u8 playersActive;
    u8 playersPending;
    u8 pad15E[0x16];
    s32 playerCapacity;
    SetupPlayersPage firstPlayers;
    SetupPlayersPage secondPlayers;
    s32 playerPool;
    s32 playerPointers;
} SetupPlayersState;
s32 block_pool_bytes_needed(void *, s32, s32, s32);
s32 block_pool_create(s32, s32, s32, s32);
void mp_memset(s32, s32, s32);

/* mp_channel_setup_players: (channels, base, size, capacity) Initialize the channel player pool
 * once with a visible page and a spare page. */
void mp_channel_setup_players(SetupPlayersState *channels, s32 base, s32 size, s32 capacity) {
    u32 cursor;
    s32 poolBytes;
    SetupPlayersPage *firstPage;
    SetupPlayersPage *secondPage;

    if (channels->playersActive == 0) {
        channels->playersPending = 0;
        channels->playerCapacity = capacity;
        channels->playersActive = 1;
        cursor = base;
        poolBytes = block_pool_bytes_needed((void *)base, capacity * 2, 0xD0, 4);
        channels->playerPool = block_pool_create(cursor, poolBytes, 0xD0, 4);
        cursor += poolBytes;
        {
            u32 align = 4;
            u32 aligned = cursor;
            u32 remainder = cursor % align;
            if (remainder != 0) {
                aligned = cursor + (align - remainder);
            }
            cursor = aligned;
        }
        channels->playerPointers = cursor;
        mp_memset(cursor, 0, channels->playerCapacity * 8);
        firstPage = &channels->firstPlayers;
        firstPage->compare = 0;
        firstPage->entries = channels->playerPointers;
        firstPage->count = 0;
        secondPage = &channels->secondPlayers;
        secondPage->compare = 0;
        secondPage->entries = channels->playerCapacity * 4 + channels->playerPointers;
        secondPage->count = 0;
    }
}
/* localdecomp:end func_L39_006DA1C0 */

/* localdecomp:start func_L39_006DA2A8 */
s32 block_pool_bytes_needed(void *, s32, s32, s32);
/* mp_channel_list_bytes: (base, capacity) Return aligned storage for two pages of channel
 * records and their pointers. */
s32 mp_channel_list_bytes(u32 base, s32 capacity) {
    u32 cursor = base + block_pool_bytes_needed((void *)base, capacity * 2, 0x80, 4);
    {
        u32 alignment = 4;
        cursor = (cursor % alignment) ? cursor + (alignment - cursor % alignment) : cursor;
    }
    cursor += capacity * 8;
    return cursor - base;
}
/* localdecomp:end func_L39_006DA2A8 */

/* localdecomp:start func_L39_006DA310 */
typedef struct {
    s32 compare;
    s32 count;
    s32 entries;
} SetupListPage;
typedef struct {
    u8 pad0[0x198];
    u8 listActive;
    u8 listPending;
    u8 pad19A[0x16];
    s32 capacity;
    SetupListPage pages;
    SetupListPage secondPage;
    s32 pool;
    s32 pointers;
} SetupListState;
s32 block_pool_bytes_needed(void *, s32, s32, s32);
s32 block_pool_create(s32, s32, s32, s32);
void mp_memset(s32, s32, s32);

/* mp_channel_setup_list: (channels, base, size, capacity) Divide channel list storage into a
 * record pool and two arrays of pointers. */
void mp_channel_setup_list(SetupListState *channels, s32 base, s32 size, s32 capacity) {
    u32 cursor;
    s32 poolBytes;
    SetupListPage *firstPage;
    SetupListPage *secondPage;

    if (channels->listActive == 0) {
        channels->listPending = 0;
        channels->capacity = capacity;
        channels->listActive = 1;
        cursor = base;
        poolBytes = block_pool_bytes_needed((void *)base, capacity * 2, 0x80, 4);
        channels->pool = block_pool_create(cursor, poolBytes, 0x80, 4);
        cursor += poolBytes;
        {
            u32 align = 4;
            u32 aligned = cursor;
            u32 remainder = cursor % align;
            if (remainder != 0) {
                aligned = cursor + (align - remainder);
            }
            cursor = aligned;
        }
        channels->pointers = cursor;
        mp_memset(cursor, 0, channels->capacity * 8);
        firstPage = &channels->pages;
        firstPage->compare = 0;
        firstPage->entries = channels->pointers;
        firstPage->count = 0;
        secondPage = &channels->secondPage;
        secondPage->compare = 0;
        secondPage->entries = channels->capacity * 4 + channels->pointers;
        secondPage->count = 0;
    }
}
/* localdecomp:end func_L39_006DA310 */

/* localdecomp:start func_L39_006DA3F8 */
typedef struct {
    u16 messageId;
    u8 pad02[0x26];
    s32 appId;
    s32 maxPlayers;
    char name[0x40];
    char password[0x20];
    s32 kind;
    s32 field2;
    s32 field3;
    s32 field4;
    s32 level;
} CreateRequest;
typedef struct {
    char name[0x40];
    char password[0x20];
    s32 maxPlayers;
    s32 kind;
    s32 field2;
    s32 field3;
    s32 field4;
    s32 level;
} CreateRecord;
typedef struct {
    u8 pad0[0xC0];
    u8 createPending;
    u8 padC1[0x1B];
    s32 createStatus;
    s32 createdWorld;
} CreateState;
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
    s32 connection;
} CreateLobby;
typedef struct {
    u8 pad0[0x2DC];
    s32 disconnected;
} CreateNetwork;

extern long timer_ticks(void);
extern long func_00130760(long, long);
s32 medius_get_application_id(void);
void *medius_send_channel_create(void *, void (*)(void), s32);
void net_forward_channel_create(void);
void mp_net_pump(void);
extern CreateNetwork mp_network_state_006DA3F8;

/* mp_channel_create: (channels, settings, worldOut) Create a named channel with the supplied
 * fields. Return 1 on success and 0 on failure. Status -974 can still supply an existing world
 * id. */
s32 mp_channel_create(CreateState *channels, CreateRecord *settings, s32 *worldOut) {
    CreateRequest request;
    CreateLobby *lobby = (CreateLobby *)mp_lobby_context;
    s32 connection = lobby->connection;
    s32 success;
    CreateNetwork *network;
    s32 status;

    mp_memset((s32)&request, 0, sizeof(request));
    request.messageId = mp_channel_message_id[0];
    mp_strcpy((u8 *)&request + 0x15, connection);
    request.appId = medius_get_application_id();
    request.maxPlayers = settings->maxPlayers;
    request.kind = settings->kind;
    request.field2 = settings->field2;
    request.field3 = settings->field3;
    request.field4 = settings->field4;
    request.level = settings->level;
    text_to_utf8_n(request.name, settings->name, 0x40);
    text_to_utf8_n(request.password, settings->password, 0x20);
    channels->createPending = 1;
    lobby->pending = 1;
    success = 1;
    lobby->startedAt = func_00130760(timer_ticks(), 0x24000);
    net_set_request_status(medius_send_channel_create(&request, net_forward_channel_create, 0));
    network = &mp_network_state_006DA3F8;
    while (channels->createPending != 0) {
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
    channels->createPending = 0;
    if (success != 0) {
        status = channels->createStatus;
        if (status == -0x3DD) {
            lobby->error = 0x41;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x41;
            }
            success = 0;
        } else if (status != 3 && status != 0 && !(settings->kind == 6 && status == -0x3CE)) {
            lobby->error = 0x40;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x40;
            }
            success = 0;
        }
    }
    if (worldOut != 0) {
        if (success != 0 || channels->createStatus == -0x3CE) {
            *worldOut = channels->createdWorld;
        } else {
            *worldOut = -1;
        }
    }
    return success;
}
/* localdecomp:end func_L39_006DA3F8 */

/* localdecomp:start func_L39_006DA628 */
__asm__(".extern D_L39_0024D760, 16");
typedef struct { char bytes[32]; } CreateReplyBlock;
typedef struct { char pad[0xc0]; unsigned char createPending; char pad2[3]; CreateReplyBlock createReply; } CreateReplyState;
typedef struct { char pad[0x4c]; CreateReplyState *channels; } CreateReplyLobby;

/* from rac4-decomp's func_L00_00777750 */
/* mp_channel_create_reply: (reply) Copy the channel creation status and world id and release
 * the caller. */
void mp_channel_create_reply(CreateReplyBlock *reply) {
    CreateReplyState *channels = ((CreateReplyLobby *)mp_lobby_context)->channels;
    channels->createPending = 0;
    channels->createReply = *reply;
}
/* localdecomp:end func_L39_006DA628 */

/* localdecomp:start func_L39_006DA680 */
typedef struct {
    u16 messageId;
    u8 pad02[0x26];
    s32 worldId;
    char password[0x20];
} JoinRequest;
typedef struct {
    s32 worldId;
    u8 joinPending;
    u8 pad5[0x1B];
    s32 joinStatus;
    u8 connectionInfo[1];
} JoinState;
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
    s32 connection;
} JoinLobby;
typedef struct {
    u8 pad0[0x78];
    s32 channelId;
    u8 pad7C[0x260];
    s32 disconnected;
} JoinNetwork;

extern long timer_ticks(void);
extern long func_00130760(long, long);
void *medius_send_channel_join(void *, void (*)(void), s32);
void net_forward_channel_join(void);
void mp_net_pump(void);
extern s32 net_request_check_timeout(void *);
s32 mp_session_disconnect(void *);
s32 mp_session_connect_world(void *, void *);
extern JoinNetwork mp_network_state_006DA680;

/* mp_channel_join: (channels, worldId, password) Request admission with an optional password
 * and reconnect using the returned address. Return 1 on success or 0 with the channel id
 * invalidated. */
s32 mp_channel_join(JoinState *channels, s32 worldId, void *password) {
    JoinRequest request;
    JoinLobby *lobby = (JoinLobby *)mp_lobby_context;
    s32 connection = lobby->connection;
    s32 success;

    /* Channel requests use a common id prefix before the session key. */
    request.messageId = mp_channel_message_id[0];
    mp_strcpy((u8 *)&request + 0x15, connection);
    request.worldId = worldId;
    if (password) {
        text_to_utf8_n(request.password, password, 0x20);
    } else {
        request.password[0] = 0;
    }
    channels->joinPending = 1;
    lobby->pending = 1;
    lobby->startedAt = func_00130760(timer_ticks(), 0x24000);
    net_set_request_status(medius_send_channel_join(&request, net_forward_channel_join, 0));
    success = 1;
    while (channels->joinPending != 0) {
        if (net_get_request_status() != 0 || mp_network_state_006DA680.disconnected != 0) {
            lobby->error = 0x42;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x42;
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
    channels->joinPending = 0;
    if (success != 0) {
        if (channels->joinStatus == -0x3DD || channels->joinStatus == -0x3D9) {
            lobby->error = 0x43;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x43;
            }
            success = 0;
        } else if (channels->joinStatus != 0) {
            lobby->error = 0x42;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x42;
            }
            success = 0;
        }
    }
    if (success != 0 && (success = mp_session_disconnect((void *)connection)) != 0
        && (success = mp_session_connect_world((void *)connection, channels->connectionInfo)) != 0) {
        channels->worldId = worldId;
    } else {
        channels->worldId = -1;
    }
    mp_network_state_006DA680.channelId = channels->worldId;
    return success;
}
/* localdecomp:end func_L39_006DA680 */

/* localdecomp:start func_L39_006DA878 */
__asm__(".extern D_L39_0024D760, 16");
typedef struct { char bytes[0xB8]; } JoinReplyBlock;
typedef struct { char pad[4]; unsigned char joinPending; char pad2[3]; JoinReplyBlock joinReply; } JoinReplyState;
typedef struct { char pad[0x4c]; JoinReplyState *channels; } JoinReplyLobby;

/* mp_channel_join_reply: (reply) Cache the connection details and clear the channel join wait. */
void mp_channel_join_reply(JoinReplyBlock *reply) {
    JoinReplyState *channels = ((JoinReplyLobby *)mp_lobby_context)->channels;
    channels->joinPending = 0;
    channels->joinReply = *reply;
}
/* localdecomp:end func_L39_006DA878 */

/* localdecomp:start func_L39_006DA958 */
typedef struct {
    s32 worldId;
    u8 pad4[0x158];
    u8 playersActive, playersPending;
    u8 pad15E[2];
    s32 playersStartedAt;
    u8 pad164[4];
    u8 pollPlayers;
    u8 pad169[3];
    s32 playerInterval;
    u8 pad170[0x28];
    u8 listActive, listPending;
    u8 pad19A[2];
    s32 listStartedAt;
    u8 pad1A0[4];
    u8 pollList;
    u8 pad1A5[3];
    s32 listInterval;
} PollState;
extern long timer_ticks(void);
extern long func_00130760(long, long);
s32 mp_channel_request_players(PollState *);
s32 mp_channel_request_list();

/* mp_channel_poll: (channels) Refresh player and channel lists independently and retry waits
 * older than 15 seconds. Return the last update result, defaulting to 1. */
s32 mp_channel_poll(PollState *channels) {
    s32 result = 1;

    if (channels->playersActive) {
        if (channels->playersPending == 0) {
            if (channels->pollPlayers && channels->worldId >= 0) {
                s32 now = func_00130760(timer_ticks(), 0x24000);
                s32 due = 1;
                if (channels->playersStartedAt >= 0 && now - channels->playersStartedAt < channels->playerInterval) {
                    due = 0;
                }
                if (due) {
                    result = mp_channel_request_players(channels);
                }
            }
        } else if (channels->worldId >= 0) {
            if ((s32)func_00130760(timer_ticks(), 0x24000) - channels->playersStartedAt > 15000) {
                channels->playersPending = 0;
                mp_channel_request_players(channels);
                result = 0;
            }
        }
    }
    if (channels->listActive) {
        if (channels->listPending == 0) {
            if (channels->pollList) {
                s32 now = func_00130760(timer_ticks(), 0x24000);
                s32 due = 1;
                if (channels->listStartedAt >= 0) {
                    if (now - channels->listStartedAt < channels->listInterval) {
                        due = 0;
                    }
                }
                if (due) {
                    result = mp_channel_request_list(channels);
                }
            }
        } else {
            if ((s32)func_00130760(timer_ticks(), 0x24000) - channels->listStartedAt > 15000) {
                channels->listPending = 0;
                mp_channel_request_list(channels);
                result = 0;
            }
        }
    }
    return result;
}
/* localdecomp:end func_L39_006DA958 */

/* localdecomp:start func_L39_006DAB18 */
typedef struct {
    u16 messageId;
    u8 pad02[0x16];
    s32 worldId;
    u8 pad1C[4];
    u8 timestamp[0x10];
} RequestPlayersRequest;
typedef struct {
    s32 worldId;
    u8 pad04[0x159];
    u8 playersPending;
    u8 pad15E[2];
    s32 playersStartedAt;
} RequestPlayersState;
typedef struct {
    u8 pad00[0x10];
    s32 error;
    s32 firstError;
} RequestPlayersLobby;

extern void dme_get_time(void *);
extern void *medius_send_channel_player_list(void *, void *, s32);
extern void net_set_request_status(void *);
extern s32 net_get_request_status(void);
extern u16 mp_channel_message_id[];
extern u8 mp_channel_player_list_reply_forwarder[];

/* follows `mp_channel_request_list` in this file */
/* mp_channel_request_players: (service) Request players in the current channel unless already
 * pending. Return 0 if outside a channel or dispatch fails, otherwise 1. */
s32 mp_channel_request_players(PollState *service) {
    extern RequestPlayersLobby *mp_lobby_context_sda;
    RequestPlayersState *channels = (RequestPlayersState *)service;
    RequestPlayersRequest request;
    s32 result = 1;
    RequestPlayersLobby *lobby = mp_lobby_context_sda;

    if (channels->worldId >= 0) {
        if (channels->playersPending == 0) {
            request.worldId = channels->worldId;
            request.messageId = mp_channel_message_id[0];
            channels->playersPending = 1;
            channels->playersStartedAt = func_00130760(timer_ticks(), 0x24000);
            dme_get_time(request.timestamp);
            net_set_request_status(medius_send_channel_player_list(&request, mp_channel_player_list_reply_forwarder, 0));
            if (net_get_request_status() != 0) {
                lobby->error = 0x44;
                if (lobby->firstError == 0) {
                    lobby->firstError = 0x44;
                }
                result = 0;
            }
        }
    } else {
        lobby->error = 0x45;
        if (lobby->firstError == 0) {
            lobby->firstError = 0x45;
        }
        result = 0;
    }
    return result;
}
/* localdecomp:end func_L39_006DAB18 */

/* localdecomp:start func_L39_006DABF0 */
typedef struct ReceivePlayerReply {
    u8 pad00[0x18];
    s32 status;
    u8 pad1C[0xCC - 0x1C];
    u8 endOfList;
    u8 padCD[3];
} ReceivePlayerReply;
typedef struct ReceivePlayerPool {
    u8 pad00[0xC];
    s32 linkOffset;
    u8 pad10[8];
    s32 freeCount;
    u8 *head;
} ReceivePlayerPool;
typedef struct ReceivePlayerPage {
    s32 (*compare)(ReceivePlayerReply *, ReceivePlayerReply *);
    s32 count;
    ReceivePlayerReply **entries;
} ReceivePlayerPage;
typedef struct ReceivePlayerState {
    u8 pad00[0x15C];
    u8 playersActive;
    u8 playersPending;
    u8 pad15E[2];
    s32 playersStartedAt;
    s32 playerRevision;
    u8 pad168[8];
    s32 playerPage;
    s32 playerCapacity;
    ReceivePlayerPage pages[2];
    ReceivePlayerPool *playerPool;
} ReceivePlayerState;
typedef struct ReceivePlayerLobby {
    u8 pad00[0x1D];
    u8 ignoreReplies;
    u8 pad1E[0x4C - 0x1E];
    ReceivePlayerState *channels;
} ReceivePlayerLobby;

/* mp_channel_receive_player: (reply) Accumulate channel players. On the final record replace
 * the visible page and return its previous entries to the pool. */
void mp_channel_receive_player(ReceivePlayerReply *reply)
{
    ReceivePlayerLobby *lobby = (ReceivePlayerLobby *)mp_lobby_context;
    ReceivePlayerState *channels = lobby->channels;
    ReceivePlayerPage *incoming;
    ReceivePlayerPage *old;
    ReceivePlayerPool *pool;
    ReceivePlayerPool *oldPool;
    ReceivePlayerReply *item;
    ReceivePlayerReply *oldEntry;
    ReceivePlayerReply *swap;
    ReceivePlayerReply *entry;
    ReceivePlayerReply *top;
    s32 pageIndex;
    s32 i;
    s32 index;
    s32 parent;
    s32 j;
    s32 child;
    s32 right;

    if (channels->playersActive == 0 || lobby->ignoreReplies != 0) {
        return;
    }
    pageIndex = channels->playerPage == 0;
    incoming = &channels->pages[pageIndex];
    if (reply->status == 0 && incoming->count < channels->playerCapacity) {
        pool = channels->playerPool;
        item = (ReceivePlayerReply *)pool->head;
        if (item != 0) {
            pool->head = *(u8 **)((u8 *)item + pool->linkOffset);
            pool->freeCount--;
        }
        entry = item;
        if (entry != 0) {
            *entry = *reply;
            index = incoming->count;
            incoming->count = index + 1;
            incoming->entries[index] = entry;
            if (incoming->compare != 0) {
                parent = index / 2;
                while (index > 0 && (u8)incoming->compare(incoming->entries[parent], incoming->entries[index])) {
                    swap = incoming->entries[parent];
                    incoming->entries[parent] = incoming->entries[index];
                    incoming->entries[index] = swap;
                    index = parent;
                }
            }
        }
    }
    if (reply->endOfList != 0) {
        if (incoming->compare != 0 && incoming->count >= 2) {
            for (i = incoming->count - 1; i > 0; i--) {
                swap = incoming->entries[i];
                incoming->entries[i] = incoming->entries[0];
                incoming->entries[0] = swap;
                if (incoming->compare != 0) {
                    j = i;
                    top = incoming->entries[j];
                    child = j * 2 + 1;
                    if (child < 0) {
                        do {
                            right = child + 1;
                            if (right < 0) {
                                if ((u8)incoming->compare(incoming->entries[child], incoming->entries[right])) {
                                    child = right;
                                }
                                if (!incoming->compare(top, incoming->entries[child])) {
                                    break;
                                }
                                incoming->entries[j] = incoming->entries[child];
                                j = child;
                                child = j * 2 + 1;
                            }
                        } while (child < 0);
                    }
                    incoming->entries[j] = top;
                }
            }
        }
        old = 0;
        if (channels->playerPage >= 0) {
            old = &channels->pages[channels->playerPage];
        }
        if (old != 0) {
            for (i = 0; i < old->count; i++) {
                oldPool = channels->playerPool;
                oldEntry = old->entries[i];
                *(u8 **)((u8 *)oldEntry + oldPool->linkOffset) = oldPool->head;
                oldPool->head = (u8 *)oldEntry;
                oldPool->freeCount++;
            }
            old->count = 0;
        }
        channels->playerPage = pageIndex;
        channels->playerRevision = channels->playersStartedAt;
        channels->playersPending = 0;
    }
}
/* localdecomp:end func_L39_006DABF0 */

/* localdecomp:start func_L39_006DAFC8 */
typedef struct {
    u16 messageId;
    u8 pad02[0x14];
    u16 first;
    u16 limit;
    u8 pad1A[6];
    u8 timestamp[0x10];
} RequestListRequest;
typedef struct {
    u8 pad00[0x199];
    u8 listPending;
    s32 listStartedAt;
    u8 pad1A0[0x10];
    u16 capacity;
} RequestListState;
typedef struct {
    u8 pad00[0x10];
    s32 error;
    s32 firstError;
} RequestListLobby;

extern long timer_ticks(void);
extern long func_00130760(long, long);
extern void dme_get_time(void *);
extern void *medius_send_channel_list(void *, void *, s32);
extern void net_set_request_status(void *);
extern s32 net_get_request_status(void);
extern u16 mp_channel_message_id[];
extern u8 mp_channel_list_reply_forwarder[];
extern RequestListLobby *mp_lobby_context_sda;

/* mp_channel_request_list: (channels) Request channels starting at one, up to capacity. Return
 * 0 on send failure, otherwise 1. */
s32 mp_channel_request_list(RequestListState *channels) {
    RequestListRequest request;
    s32 result = 1;
    RequestListLobby *lobby = mp_lobby_context_sda;

    if (channels->listPending == 0) {
        request.messageId = mp_channel_message_id[0];
        request.limit = channels->capacity;
        request.first = 1;
        channels->listPending = 1;
        channels->listStartedAt = func_00130760(timer_ticks(), 0x24000);
        dme_get_time(request.timestamp);
        net_set_request_status(medius_send_channel_list(&request, mp_channel_list_reply_forwarder, 0));
        if (net_get_request_status() != 0) {
            lobby->error = 0x48;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x48;
            }
            result = 0;
        }
    }
    return result;
}
/* localdecomp:end func_L39_006DAFC8 */

/* localdecomp:start func_L39_006DB098 */
typedef struct ReceiveChannelReply {
    u8 pad00[0x18];
    s32 status;
    u8 pad1C[0x7C - 0x1C];
    u8 endOfList;
    u8 pad7D[3];
} ReceiveChannelReply;
typedef struct ReceiveChannelPool {
    u8 pad00[0xC];
    s32 linkOffset;
    u8 pad10[8];
    s32 freeCount;
    u8 *head;
} ReceiveChannelPool;
typedef struct ReceiveChannelPage {
    s32 (*compare)(ReceiveChannelReply *, ReceiveChannelReply *);
    s32 count;
    ReceiveChannelReply **entries;
} ReceiveChannelPage;
typedef struct ReceiveChannelState {
    u8 pad00[0x198];
    u8 listActive;
    u8 listPending;
    u8 pad19A[2];
    s32 listStartedAt;
    s32 listRevision;
    u8 pad1A4[8];
    s32 currentPage;
    s32 capacity;
    ReceiveChannelPage pages[2];
    ReceiveChannelPool *pool;
} ReceiveChannelState;
typedef struct ReceiveChannelLobby {
    u8 pad00[0x1D];
    u8 ignoreReplies;
    u8 pad1E[0x4C - 0x1E];
    ReceiveChannelState *channels;
} ReceiveChannelLobby;

/* mp_channel_receive_channel: (reply) Stage a returned channel in the spare page and publish
 * the completed list on the last reply. */
void mp_channel_receive_channel(ReceiveChannelReply *reply)
{
    ReceiveChannelLobby *lobby = (ReceiveChannelLobby *)mp_lobby_context;
    ReceiveChannelState *channels = lobby->channels;
    ReceiveChannelPage *incoming;
    ReceiveChannelPage *old;
    ReceiveChannelPool *pool;
    ReceiveChannelPool *oldPool;
    ReceiveChannelReply *item;
    ReceiveChannelReply *oldEntry;
    ReceiveChannelReply *swap;
    ReceiveChannelReply *entry;
    ReceiveChannelReply *top;
    s32 pageIndex;
    s32 i;
    s32 index;
    s32 parent;
    s32 j;
    s32 child;
    s32 right;

    if (channels->listActive == 0 || lobby->ignoreReplies != 0) {
        return;
    }
    pageIndex = channels->currentPage == 0;
    incoming = &channels->pages[pageIndex];
    if (reply->status == 0 && incoming->count < channels->capacity) {
        pool = channels->pool;
        item = (ReceiveChannelReply *)pool->head;
        if (item != 0) {
            pool->head = *(u8 **)((u8 *)item + pool->linkOffset);
            pool->freeCount--;
        }
        entry = item;
        if (entry != 0) {
            *entry = *reply;
            index = incoming->count;
            incoming->count = index + 1;
            incoming->entries[index] = entry;
            if (incoming->compare != 0) {
                parent = index / 2;
                while (index > 0 && (u8)incoming->compare(incoming->entries[parent], incoming->entries[index])) {
                    swap = incoming->entries[parent];
                    incoming->entries[parent] = incoming->entries[index];
                    incoming->entries[index] = swap;
                    index = parent;
                }
            }
        }
    }
    if (reply->endOfList != 0) {
        if (incoming->compare != 0 && incoming->count >= 2) {
            for (i = incoming->count - 1; i > 0; i--) {
                swap = incoming->entries[i];
                incoming->entries[i] = incoming->entries[0];
                incoming->entries[0] = swap;
                if (incoming->compare != 0) {
                    j = i;
                    top = incoming->entries[j];
                    child = j * 2 + 1;
                    if (child < 0) {
                        do {
                            right = child + 1;
                            if (right < 0) {
                                if ((u8)incoming->compare(incoming->entries[child], incoming->entries[right])) {
                                    child = right;
                                }
                                if (!incoming->compare(top, incoming->entries[child])) {
                                    break;
                                }
                                incoming->entries[j] = incoming->entries[child];
                                j = child;
                                child = j * 2 + 1;
                            }
                        } while (child < 0);
                    }
                    incoming->entries[j] = top;
                }
            }
        }
        old = 0;
        if (channels->currentPage >= 0) {
            old = &channels->pages[channels->currentPage];
        }
        if (old != 0) {
            for (i = 0; i < old->count; i++) {
                oldPool = channels->pool;
                oldEntry = old->entries[i];
                *(u8 **)((u8 *)oldEntry + oldPool->linkOffset) = oldPool->head;
                oldPool->head = (u8 *)oldEntry;
                oldPool->freeCount++;
            }
            old->count = 0;
        }
        channels->currentPage = pageIndex;
        channels->listRevision = channels->listStartedAt;
        channels->listPending = 0;
    }
}
/* localdecomp:end func_L39_006DB098 */

/* localdecomp:start func_L39_006DB450 */
typedef struct {
    u16 messageId;
    u8 pad02[0x16];
    s32 field1;
    s32 field2;
    s32 field3;
    s32 field4;
    s32 enabled;
    s32 level;
} SetFilterRequest;
typedef struct {
    u8 pad00[0xE4];
    u8 filterPending;
    u8 padE5[3];
    s32 filterStatus;
} SetFilterState;
typedef struct {
    u8 active;
    u8 pending;
    u8 pad02[6];
    s32 startedAt;
    u8 pad0C[4];
    s32 error;
    s32 firstError;
    u8 pad18[4];
    u8 pumping;
} SetFilterLobby;
typedef struct {
    u8 pad[0x2DC];
    s32 disconnected;
} SetFilterNetwork;

extern long timer_ticks(void);
extern long func_00130760(long, long);
extern void *medius_send_channel_filter(void *, void *, s32);
extern void mp_net_pump(void);
extern void net_set_request_status(void *);
extern s32 net_get_request_status(void);
extern s32 net_request_check_timeout(void *);
extern u16 mp_channel_message_id[];
extern u8 mp_channel_set_filter_reply_forwarder[];
extern SetFilterNetwork mp_network_state_006DB450;
extern SetFilterLobby *mp_lobby_context_006DB450;

/* mp_channel_set_filter: (service, enabled, field1, field2, field3, field4) Send four channel
 * filter fields and the enable flag. Return 1 when acknowledged or 0 on failure. */
s32 mp_channel_set_filter(s32 service, s32 enabled, s32 field1, s32 field2, s32 field3, s32 field4) {
    SetFilterRequest request;
    SetFilterLobby *lobby = mp_lobby_context_006DB450;
    SetFilterState *channels = (SetFilterState *)service;
    s32 ok;

    request.messageId = mp_channel_message_id[0];
    request.field1 = field1;
    request.field2 = field2;
    request.field3 = field3;
    request.field4 = field4;
    if (enabled != 0) {
        request.enabled = 1;
    } else {
        request.enabled = 0;
    }
    /* Channel filters use a 32-bit generic field level. */
    request.level = 0x20;
    channels->filterPending = 1;
    lobby->pending = 1;
    lobby->startedAt = func_00130760(timer_ticks(), 0x24000);
    net_set_request_status(medius_send_channel_filter(&request, mp_channel_set_filter_reply_forwarder, 0));
    ok = 1;
    while (channels->filterPending != 0) {
        if (net_get_request_status() != 0 || mp_network_state_006DB450.disconnected != 0) {
            lobby->error = 0x46;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x46;
            }
            ok = 0;
            break;
        }
        lobby->pumping = 1;
        mp_net_pump();
        lobby->pumping = 0;
        if (net_request_check_timeout(lobby) == 0) {
            ok = 0;
            break;
        }
    }
    lobby->pending = 0;
    channels->filterPending = 0;
    if (ok != 0 && channels->filterStatus != 0) {
        lobby->error = 0x46;
        if (lobby->firstError == 0) {
            lobby->firstError = 0x46;
        }
        ok = 0;
    }
    return ok;
}
/* localdecomp:end func_L39_006DB450 */

/* localdecomp:start func_L39_006DB5B0 */
typedef struct {
    u8 pad0[0xE4];
    s8 filterPending;
    u8 pad1[3];
    s32 filterStatus;
} FilterReplyState;
typedef struct {
    u8 pad0[0x18];
    s32 status;
} FilterReply;

__asm__(".extern D_L39_0024D760, 16");
/* `mp_lobby_context` is already declared (with .extern size 16) as Obj_006DA090 * in this file.
   Landing: give Obj_006DA090 a field `S_6DB5B0_B *f4C` (split pad18 into pad18[0x34] + f4C) and use p = `mp_lobby_context`->f4C. */
/* from rac4-decomp's func_L00_00778848 */
/* mp_channel_filter_reply: (reply) Save the channel filter status and release its wait. */
void mp_channel_filter_reply(FilterReply *reply) {
    FilterReplyState *channels = *(FilterReplyState **)((u8 *)mp_lobby_context + 0x4C);
    channels->filterPending = 0;
    channels->filterStatus = reply->status;
}
/* localdecomp:end func_L39_006DB5B0 */

/* localdecomp:start func_L39_006DB5D0 */
typedef struct {
    u16 messageId;
    u8 pad02[0x16];
    u32 field1;
    u32 field2;
    u32 field3;
    u32 field4;
    s32 enabled;
    s32 level;
} ClearFilterRequest;
typedef struct {
    u8 pad00[0xEC];
    u8 clearPending;
    u8 padED[3];
    s32 clearStatus;
} ClearFilterState;
typedef struct {
    u8 active;
    u8 pending;
    u8 pad02[6];
    s32 startedAt;
    u8 pad0C[4];
    s32 error;
    s32 firstError;
    u8 pad18[4];
    u8 pumping;
} ClearFilterLobby;
typedef struct {
    u8 pad[0x2DC];
    s32 disconnected;
} ClearFilterNetwork;

extern void *medius_send_channel_filter(void *, void *, s32);
extern void mp_net_pump(void);
extern s32 net_request_check_timeout(void *);
extern u8 mp_channel_clear_filter_reply_forwarder[];
extern ClearFilterNetwork mp_network_state_006DB5D0;

/* mp_channel_clear_filter: (channels) Disable the channel filter using four all-ones fields.
 * Return 1 on success or 0 for an error or timeout. */
s32 mp_channel_clear_filter(ClearFilterState *channels) {
    ClearFilterRequest request;
    ClearFilterLobby *lobby = (ClearFilterLobby *)mp_lobby_context;
    s32 ok;

    request.messageId = mp_channel_message_id[0];
    request.field1 = 0xFFFFFFFF;
    request.field2 = 0xFFFFFFFF;
    request.field3 = 0xFFFFFFFF;
    request.field4 = 0xFFFFFFFF;
    request.enabled = 0;
    request.level = 0x20;
    channels->clearPending = 1;
    lobby->pending = 1;
    lobby->startedAt = func_00130760(timer_ticks(), 0x24000);
    net_set_request_status(medius_send_channel_filter(&request, mp_channel_clear_filter_reply_forwarder, 0));
    ok = 1;
    while (channels->clearPending != 0) {
        if (net_get_request_status() != 0 || mp_network_state_006DB5D0.disconnected != 0) {
            lobby->error = 0x47;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x47;
            }
            ok = 0;
            break;
        }
        lobby->pumping = 1;
        mp_net_pump();
        lobby->pumping = 0;
        if (net_request_check_timeout(lobby) == 0) {
            ok = 0;
            break;
        }
    }
    lobby->pending = 0;
    channels->clearPending = 0;
    if (ok != 0 && channels->clearStatus != 0) {
        lobby->error = 0x47;
        if (lobby->firstError == 0) {
            lobby->firstError = 0x47;
        }
        ok = 0;
    }
    return ok;
}
/* localdecomp:end func_L39_006DB5D0 */

/* localdecomp:start func_L39_006DB730 */
extern MpLobbyContextHead *mp_lobby_context __attribute__((section(".data")));

/* mp_channel_clear_filter_reply: (reply) Record the filter reset result and unblock the caller. */
void mp_channel_clear_filter_reply(void *reply) {
    u8 *channels = *(u8 **)((u8 *)mp_lobby_context + 0x4C);
    *(s8 *)(channels + 0xEC) = 0;
    *(s32 *)(channels + 0xF0) = *(s32 *)((u8 *)reply + 0x18);
}
/* localdecomp:end func_L39_006DB730 */

/* localdecomp:start func_L39_006DB750 */
typedef struct {
    u16 messageId;
    u8 pad02[0x26];
    s32 worldId;
    u8 pad2C[4];
} GetInfoRequest;
typedef struct {
    u8 pad00[0xF4];
    u8 infoPending;
    u8 padF5[3];
    u8 infoReply[0x18];
    s32 infoStatus;
} GetInfoState;
typedef struct {
    u8 active;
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
} GetInfoLobby;
typedef struct {
    u8 pad[0x2DC];
    s32 disconnected;
} GetInfoNetwork;

extern s32 mp_strcpy(void *, s32);
extern long timer_ticks(void);
extern long func_00130760(long, long);
extern void *medius_send_channel_info(void *, void *, s32);
extern void net_set_request_status(void *);
extern s32 net_get_request_status(void);
extern void mp_net_pump(void);
extern s32 net_request_check_timeout(void *);
extern u16 mp_channel_message_id[];
extern u8 mp_channel_info_reply_forwarder[];
extern GetInfoNetwork mp_network_state;

/* mp_channel_get_info: (channels, worldId) Fetch details for a single world. Return the cached
 * channel record or null on failure. */
void *mp_channel_get_info(GetInfoState *channels, s32 worldId) {
    GetInfoRequest request;
    GetInfoLobby *lobby = (GetInfoLobby *)mp_lobby_context;
    s32 ok;
    s32 connection;
    void *record;

    connection = lobby->connection;
    request.messageId = mp_channel_message_id[0];
    mp_strcpy((u8 *)&request + 0x15, connection);
    request.worldId = worldId;
    channels->infoPending = 1;
    lobby->pending = 1;
    ok = 1;
    lobby->startedAt = func_00130760(timer_ticks(), 0x24000);
    net_set_request_status(medius_send_channel_info(&request, mp_channel_info_reply_forwarder, 0));
    while (channels->infoPending != 0) {
        if (net_get_request_status() != 0 || mp_network_state.disconnected != 0) {
            lobby->error = 0x4A;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x4A;
            }
            ok = 0;
            break;
        }
        lobby->pumping = 1;
        mp_net_pump();
        lobby->pumping = 0;
        if (net_request_check_timeout(lobby) == 0) {
            ok = 0;
            break;
        }
    }
    lobby->pending = 0;
    channels->infoPending = 0;
    record = 0;
    if (ok != 0) {
        record = channels->infoStatus != 0 ? 0 : channels->infoReply;
    }
    return record;
}
/* localdecomp:end func_L39_006DB750 */

/* localdecomp:start func_L39_006DB890 */
typedef struct { s32 words[0x19]; } InfoReplyBlock;

/* mp_channel_info_reply: (reply) Store the channel information reply and release its wait. */
void mp_channel_info_reply(InfoReplyBlock *reply) {
    u8 *channels = *(u8 **)((u8 *)mp_lobby_context + 0x4C);
    channels[0xF4] = 0;
    *(InfoReplyBlock *)(channels + 0xF8) = *reply;
}
/* localdecomp:end func_L39_006DB890 */

/* localdecomp:start func_L39_006DB948 */
typedef struct AutoPickRecord {
    u8 pad00[0x1C];
    s32 worldId;
    u16 playerCount;
    u8 pad22[6];
    s32 kind;
    u8 pad2C[0x10];
    u8 name[0xB];
    u8 suffix[1];
} AutoPickRecord;
typedef struct AutoPickPage {
    s32 compare;
    s32 count;
    AutoPickRecord **entries;
} AutoPickPage;

typedef struct AutoPickRecord57 { u8 pad[0x78]; s32 channelId; } AutoPickRecord57;
extern AutoPickRecord57 mp_network_state_006DB948;
extern u8 mp_channel_number_format[];
s32 mp_strlen(void *);
s32 mp_sscanf(void *, void *, s32 *);
s32 mp_channel_get_or_create();

/* mp_channel_auto_pick: (channels, cityId, worldOut, target, direction) Join the previous or
 * next numbered city room. Target -1 tries the current room, occupancy groups and creation in
 * turn. Return 1 on success with the world id, otherwise 0. */
s32 mp_channel_auto_pick(u8 *channels, s32 cityId, s32 *worldOut, s32 target, s32 direction) {
    s32 result = 0;
    AutoPickPage *list;

    if (channels[0x199] == 0) {
        list = 0;
        if (*(s32 *)(channels + 0x1AC) >= 0) {
            list = (AutoPickPage *)(channels + 0x1B4 + *(s32 *)(channels + 0x1AC) * 12);
        }
        if (list != 0 && list->count > 0) {
            s32 canRejoin = 0;
            s32 upperNumber = 99999;
            s32 smallRoom = -1;
            s32 i = 0;
            s32 mediumRoom = -1, largeRoom = -1, emptyRoom = -1;
            s32 lowerNumber = 0;
            s32 neighbor = -1;
            s32 smallCount = 0, mediumCount = 0, largeCount = 0;
            s32 invalid = -1;

            for (; i < list->count; i++) {
                AutoPickRecord *room = list->entries[i];
                s32 worldId;
                if (target != invalid) {
                    s32 parsedNumber = invalid;
                    s32 number;
                    if (room->kind == 1) {
                        if ((u32)mp_strlen(room->name) < 13) {
                            number = 0;
                            goto have;
                        }
                        mp_sscanf(room->suffix, mp_channel_number_format, &parsedNumber);
                    }
                    number = parsedNumber;
                have:
                    if (direction == 0) {
                        if (number >= lowerNumber && number < target && room->playerCount < 0xDB) {
                            lowerNumber = number;
                            neighbor = room->worldId;
                        }
                    } else if (direction == 1) {
                        if (number <= upperNumber && target < number && room->playerCount < 0xDB) {
                            neighbor = room->worldId;
                            upperNumber = number;
                        }
                    }
                }
                if (room->worldId == mp_network_state_006DB948.channelId && room->worldId != invalid && room->playerCount <= 0xDA) {
                    canRejoin = 1;
                }
                if (room->playerCount >= 1 && room->playerCount < 32) {
                    if (smallRoom == invalid || smallCount < room->playerCount) {
                        smallRoom = room->worldId;
                        smallCount = room->playerCount;
                    }
                }
                if (room->playerCount >= 32 && room->playerCount < 64) {
                    if (mediumRoom == invalid || room->playerCount < mediumCount) {
                        mediumRoom = room->worldId;
                        mediumCount = room->playerCount;
                    }
                }
                if ((room->playerCount >= 64 && room->playerCount < 219 && largeRoom == invalid) || room->playerCount < largeCount) {
                    largeCount = room->playerCount;
                    largeRoom = room->worldId;
                }
                if (room->playerCount == 0 && emptyRoom == invalid) {
                    emptyRoom = room->worldId;
                }
            }
            /* A specified room number requests a neighbor rather than automatic selection. */
            if (target != -1) {
                if (neighbor != -1) {
                    result = mp_channel_join((void *)channels, neighbor, 0);
                    if (result) {
                        *worldOut = neighbor;
                    }
                }
            } else if (canRejoin) {
                result = mp_channel_join((void *)channels, mp_network_state_006DB948.channelId, 0);
                if (result) {
                    *worldOut = mp_network_state_006DB948.channelId;
                }
            } else if (smallRoom != -1) {
                result = mp_channel_join((void *)channels, smallRoom, 0);
                if (result) {
                    *worldOut = smallRoom;
                }
            } else if (mediumRoom != -1) {
                result = mp_channel_join((void *)channels, mediumRoom, 0);
                if (result) {
                    *worldOut = mediumRoom;
                }
            } else if (list->count >= 256 && largeRoom != -1) {
                result = mp_channel_join((void *)channels, largeRoom, 0);
                if (result) {
                    *worldOut = largeRoom;
                }
            } else if (emptyRoom != -1) {
                result = mp_channel_join((void *)channels, emptyRoom, 0);
                if (result) {
                    *worldOut = emptyRoom;
                }
            } else {
                result = mp_channel_get_or_create(channels, cityId, worldOut);
                if (result != 0 || *(s32 *)(channels + 0xDC) == -0x3CE) {
                    result = mp_channel_join((void *)channels, *worldOut, 0);
                }
            }
        } else {
            result = mp_channel_get_or_create(channels, cityId, worldOut);
            if (result != 0 || *(s32 *)(channels + 0xDC) == -0x3CE) {
                result = mp_channel_join((void *)channels, *worldOut, 0);
            }
        }
    }
    return result;
}
/* localdecomp:end func_L39_006DB948 */

/* localdecomp:start func_L39_006DBD58 */
typedef struct {
    u8 pad00[0x1C];
    s32 worldId;
    u16 playerCount;
    u8 pad22[6];
    s32 kind;
    u8 pad2C[0x10];
    u8 name[0xB];
    u8 suffix[1];
} NeighborsRecord;
typedef struct {
    s32 compare;
    s32 count;
    NeighborsRecord **entries;
} NeighborsPage;
typedef struct {
    u8 pad00[0x1AC];
    s32 currentPage;
    u8 pad1B0[4];
    NeighborsPage pages[1];
} NeighborsRecord60;

s32 mp_strlen(void *);
s32 mp_sscanf(void *, void *, s32 *);
extern u8 mp_channel_number_format[];

/* mp_channel_neighbors: (channels, worldId, hasPrevious, hasNext) Return the current room
 * number and report whether a lower or higher numbered room has at most 218 occupants. */
s32 mp_channel_neighbors(NeighborsRecord60 *channels, s32 worldId, s32 *hasPrevious, s32 *hasNext) {
    s32 lowest = 999999;
    s32 highest = 0;
    s32 current = 0;
    NeighborsPage *page;
    s32 i;
    s32 parsedNumber;
    s32 number;

    *hasPrevious = 0;
    *hasNext = 0;
    page = 0;
    if (channels->currentPage >= 0) {
        page = &channels->pages[channels->currentPage];
    }
    if (page != 0 && page->count > 0) {
        for (i = 0; i < page->count; i++) {
            NeighborsRecord *room = page->entries[i];
            parsedNumber = -1;
            if (room->kind == 1) {
                if ((u32)mp_strlen(room->name) < 13) {
                    number = 0;
                    goto have;
                }
                mp_sscanf(room->suffix, mp_channel_number_format, &parsedNumber);
            }
            number = parsedNumber;
have:
            if (worldId == room->worldId) {
                current = number;
            }
            if (number < lowest && room->playerCount <= 0xDA) {
                lowest = number;
            }
            if (highest < number && room->playerCount <= 0xDA) {
                highest = number;
            }
        }
    }
    if (lowest < current) {
        *hasPrevious = 1;
    }
    if (current < highest) {
        *hasNext = 1;
    }
    return current;
}
/* localdecomp:end func_L39_006DBD58 */

/* localdecomp:start func_L39_006DBEE0 */
typedef struct {
    u8 pad0[0x1C];
    s32 worldId;
    u16 playerCount;
    u8 pad22[6];
    s32 kind;
    u8 pad2C[0x10];
    char name[0xB];
    char suffix[1];
} GetOrCreateRecord;
typedef struct {
    s32 compare;
    s32 count;
    GetOrCreateRecord **entries;
} GetOrCreatePage;
typedef struct {
    u8 pad0[0x199];
    u8 listPending;
    u8 pad19A[0x12];
    s32 currentPage;
    u8 pad1B0[4];
    GetOrCreatePage pages[1];
} GetOrCreateState;
typedef struct {
    char name[0x40];
    char password[0x20];
    s32 maxPlayers;
    s32 kind;
    s32 field2;
    s32 field3;
    s32 field4;
    s32 level;
} GetOrCreateRecord64;

extern s32 mp_snprintf(char *, s32, const char *, ...);
extern char mp_city_channel_name_format[];
extern u8 mp_channel_number_format[];
s32 mp_channel_create();

/* mp_channel_get_or_create: (channels, cityId, worldOut) Reuse an empty channel or create the
 * next numbered room for this city. Return 1 on success, otherwise 0. */
s32 mp_channel_get_or_create(GetOrCreateState *channels, s32 cityId, s32 *worldOut) {
    GetOrCreateRecord64 settings;
    s32 result = 0;
    s32 highest;
    s32 i;
    s32 cityIndex;
    GetOrCreatePage *page;
    GetOrCreateRecord64 *request;
    s32 roomNumber;

    if (channels->listPending == 0) {
        highest = -1;
        page = 0;
        if (channels->currentPage >= 0) {
            page = &channels->pages[channels->currentPage];
        }
        if (page != 0 && page->count > 0) {
            for (i = 0; i < page->count; i++) {
                GetOrCreateRecord *room = page->entries[i];
                s32 parsedNumber;
                s32 number;
                /* Reuse an empty room before allocating another number. */
                if (room->playerCount == 0) {
                    *worldOut = room->worldId;
                    return 1;
                }
                parsedNumber = -1;
                if (room->kind == 1) {
                    if ((u32)mp_strlen(room->name) < 13) {
                        number = 0;
                        goto have;
                    }
                    mp_sscanf(room->suffix, mp_channel_number_format, &parsedNumber);
                }
                number = parsedNumber;
have:
                if (highest < number) {
                    highest = number;
                }
            }
            if (highest >= 0 && highest < 0xFF) {
                /* Location ids start at 40. The two words hold one bit per city. */
                cityIndex = cityId - 0x28;
                roomNumber = highest + 1;
                settings.maxPlayers = 0xE0;
                request = &settings;
                settings.kind = 1;
                settings.password[0] = 0;
                if (cityIndex < 32) {
                    settings.field2 = (s32)(1L << cityIndex);
                    settings.field3 = 0;
                    settings.field4 = 0;
                } else if (cityIndex < 64) {
                    settings.field2 = 0;
                    settings.field3 = (s32)(1L << (cityIndex - 32));
                    settings.field4 = 0;
                }
                mp_snprintf(request->name, 0x40, mp_city_channel_name_format, cityIndex, roomNumber);
                request->level = 0x20;
                result = mp_channel_create(channels, &settings, worldOut);
            }
        } else {
            cityIndex = cityId;
            cityIndex = cityIndex - 0x28;
            roomNumber = 0;
            settings.maxPlayers = 0xE0;
            request = &settings;
            settings.kind = 1;
            settings.password[0] = 0;
            if (cityIndex < 32) {
                settings.field2 = (s32)(1L << cityIndex);
                settings.field3 = 0;
                settings.field4 = 0;
            } else if (cityIndex < 64) {
                settings.field2 = 0;
                settings.field3 = (s32)(1L << (cityIndex - 32));
                settings.field4 = 0;
            }
            mp_snprintf(request->name, 0x40, mp_city_channel_name_format, cityIndex, roomNumber);
            request->level = 0x20;
            result = mp_channel_create(channels, &settings, worldOut);
        }
    }
    return result;
}
/* localdecomp:end func_L39_006DBEE0 */

/* localdecomp:start func_L39_006DC148 */
s32 mp_channel_set_filter(s32, s32, s32, s32, s32, s32);

/* mp_channel_filter_city: (channels, cityId) Map a city id starting at 40 into the two 32-bit
 * filter words for type 1 rooms. */
void mp_channel_filter_city(s32 channels, s32 cityId) {
    s32 lowMask = 0;
    s32 highMask = 0;
    cityId -= 0x28;
    if (cityId < 32) {
        lowMask = (s32)(1L << cityId);
    } else if (cityId < 64) {
        highMask = (s32)(1L << (cityId - 32));
    }
    mp_channel_set_filter(channels, 1, 1, lowMask, highMask, 0);
}
/* localdecomp:end func_L39_006DC148 */
