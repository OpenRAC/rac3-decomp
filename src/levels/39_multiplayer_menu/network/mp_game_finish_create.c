#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/network/mp_game_finish_create.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/globals_network.h"
#include "structs/network_types.h"


/* declared by functions of L39_006CCE90.c, which this file was cut from */
extern void *mp_lobby_context;
extern struct MpNetworkState mp_network_state[];
extern long timer_ticks(void);
extern long divide_u64(long, long);
extern void net_set_request_status(s32);
extern s32 net_get_request_status(void);
void mp_strncpy(s32, s32, s32);
void *mp_strcpy(void *, void *);
long timer_ticks(void);
long divide_u64(long, long);
void net_set_request_status(s32);
s32 net_get_request_status(void);
void mp_net_pump(void);
s32 net_request_check_timeout(u8 *);
void mp_clan_set_opponent(void *, s32, s32);
extern void *mp_strcpy(void *, void *);

/* declared by functions of L39_006D08E8.c, which this file was cut from */
void net_set_request_status(s32);
s32 net_get_request_status(void);
extern void text_to_utf8_n(s32, s32, s32);
extern void mp_net_pump(void);
extern s32 net_request_check_timeout(u8 *);

/* localdecomp:start func_L39_006D4018 */
__asm__(".extern D_L39_0024D760, 16");
typedef struct {
    char _p0[0x3C];
    s8 *game;
} FinishCreateLobby;

/* from rac4-decomp's func_L00_0076F1E0 */
/* Clear the create wait flag on the lobby game service. */
void mp_game_finish_create(void) {
    ((FinishCreateLobby *)mp_lobby_context)->game[1] = 0;
}
/* localdecomp:end func_L39_006D4018 */

/* localdecomp:start func_L39_006D4030 */
__asm__(".extern D_L39_0024D760, 16");
typedef struct {
    char _p0[0x18];
    s32 status;
    s32 worldId;
} CreateReply;
void net_set_world_id(s32);
void net_set_world_reporting(s32);

/* Save the new world id and host flag on success or map the service error. End the create wait. */
void mp_game_create_reply(CreateReply *reply) {
    struct MpLobbyContext *lobby = mp_lobby_context;
    s8 *game = lobby->games;
    s32 status = reply->status;

    if (status != 0) {
        switch (status) {
        case -0x3CF:
            lobby->error = 0x2B;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x2B;
            }
            break;
        case -0x3C7:
            lobby->error = 3;
            if (lobby->first_error == 0) {
                lobby->first_error = 3;
            }
            break;
        default:
            lobby->error = 0x2A;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x2A;
            }
            break;
        }
    } else {
        net_set_world_id(reply->worldId);
        net_set_world_reporting(1);
    }
    game[1] = 0;
}
/* localdecomp:end func_L39_006D4030 */

/* localdecomp:start func_L39_006D40B0 */
typedef struct LeaveLobby {
    u8 pad0[0x10];
    s32 error;
    s32 firstError;
    u8 pad18[0x38];
    void *connection;
} LeaveLobby;
__asm__(".extern D_L39_0024D760, 16");
extern void net_leave_session(void);
extern void net_set_world_reporting(s32);
extern void net_set_world_id(s32);
extern s32 medius_send_presence_update(void *);

/*
 * Clear host and world state and send leave reports for modes 2 and 1. Return 1 if both sends
 * succeed, otherwise 0.
 */
s32 mp_game_leave(void) {
    LeaveLobby *lobby = mp_lobby_context;
    void *sessionKey = lobby->connection;
    s32 result = 1;
    struct { u8 pad[0x14]; s32 mode; } report;

    net_leave_session();
    net_set_world_reporting(0);
    net_set_world_id(-1);
    mp_strcpy(&report, sessionKey);
    report.mode = 2;
    net_set_request_status(medius_send_presence_update(&report));
    if (net_get_request_status() != 0) {
        lobby->error = 4;
        if (lobby->firstError == 0) {
            lobby->firstError = 4;
        }
        result = 0;
    }
    report.mode = 1;
    net_set_request_status(medius_send_presence_update(&report));
    if (net_get_request_status() != 0) {
        lobby->error = 4;
        if (lobby->firstError == 0) {
            lobby->firstError = 4;
        }
        result = 0;
    }
    return result;
}
/* localdecomp:end func_L39_006D40B0 */

/* localdecomp:start func_L39_006D4188 */
__asm__(".extern D_L39_0024D760, 16");
typedef struct {
    u16 messageId;
    u8 pad2[0x13];
    u8 sessionKey[0x13];
    s32 worldId;
    u8 pad2C[4];
} RequestInfoRequest;
typedef struct {
    u8 pad0;
    u8 pending;
    u8 pad2[6];
    s32 startedAt;
    u8 padC[4];
    s32 error;
    s32 firstError;
    u8 pad18[0x38];
    void *connection;
} RequestInfoLobby;
extern u16 mp_game_message_id[];
extern u8 mp_game_request_info_callback[];
s32 net_get_world_id(void);
extern s32 medius_send_game_info(void *, u8 *, s32);

/*
 * Start an asynchronous details query for the current world. Return 1 on send success, otherwise
 * 0.
 */
s32 mp_game_request_info(struct MpGameRequestInfoGame *game) {
    RequestInfoLobby *lobby;
    s32 result = 1;
    RequestInfoRequest request;

    request.messageId = mp_game_message_id[0];
    lobby = mp_lobby_context;
    mp_strcpy(request.sessionKey, lobby->connection);
    request.worldId = net_get_world_id();
    game->unk_03 = 1;
    game->unk_0C = divide_u64(timer_ticks(), 0x24000);
    lobby->pending = 1;
    lobby->startedAt = divide_u64(timer_ticks(), 0x24000);
    net_set_request_status(medius_send_game_info(&request, mp_game_request_info_callback, 0));
    if (net_get_request_status() != 0) {
        lobby->error = 0x2E;
        if (lobby->firstError == 0) {
            lobby->firstError = 0x2E;
        }
        result = 0;
    }
    lobby->pending = 0;
    return result;
}
/* localdecomp:end func_L39_006D4188 */

/* localdecomp:start func_L39_006D4278 */
__asm__(".extern D_L39_0024D760, 16");
typedef struct {
    /* 0x000 */ s32 words[0x18C / 4];
} ReceiveInfoBlock;
typedef struct {
    u8 pad0[2];
    u8 infoValid;
    u8 infoPending;
    u8 pad4[8];
    s32 infoTime;
    u8 pad10[0xE4 - 0x10];
    ReceiveInfoBlock info;
} ReceiveInfoState;

/* Cache the current world details and record the completion time for polling. */
void mp_game_receive_info(ReceiveInfoBlock *reply)
{
    ReceiveInfoState *game = ((struct MpLobbyContext *)mp_lobby_context)->games;
    game->infoPending = 0;
    game->info = *reply;
    game->infoTime = divide_u64(timer_ticks(), 0x24000);
    game->infoValid = 1;
}
/* localdecomp:end func_L39_006D4278 */

/* localdecomp:start func_L39_006D4380 */
typedef struct {
    u8 pad0[2];
    u8 infoValid;
    u8 pad3[0xD];
    u8 queryPending;
    u8 pad11[0x25F];
    u8 details[0x18];
    s32 status;
} GetInfoState;
extern u8 mp_game_get_info_callback[];
__asm__(".extern D_L39_0024D760, 16");

/* Request details for the specified world and wait. Return the cached record or null on failure. */
u8 *mp_game_get_info(GetInfoState *game, s32 worldId) {
    struct MpLobbyContext *lobby = mp_lobby_context;
    s32 success;
    struct { u16 messageId[1]; u8 pad2[0x13]; u8 sessionKey[0x13]; s32 worldId; u8 pad3[0x4]; } request;

    game->infoValid = 0;
    request.messageId[0] = mp_game_message_id[0];
    mp_strcpy(request.sessionKey, lobby->connection);
    request.worldId = worldId;
    lobby->pending = game->queryPending = 1;
    lobby->started_at = divide_u64(timer_ticks(), 0x24000);
    net_set_request_status(medius_send_game_info(&request, mp_game_get_info_callback, 0));
    success = 1;
    while (game->queryPending != 0) {
        if (net_get_request_status() != 0 || mp_network_state->error != 0) {
            lobby->error = 0x2E;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x2E;
            }
            success = 0;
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
    game->queryPending = 0;
    if (success != 0) {
        s32 status = game->status;
        s32 error;

        if (status == -0x3DF || status == -0x3D1) {
            error = 0x35;
            goto set;
        }
        if (status != 0) {
            error = 0x2E;
        set:
            lobby->error = error;
            if (lobby->first_error == 0) {
                lobby->first_error = error;
            }
            success = 0;
        }
    }
    return success ? game->details : 0;
}
/* localdecomp:end func_L39_006D4380 */

/* localdecomp:start func_L39_006D44F0 */
typedef struct {
    /* 0x000 */ u8 bytes[0x188];
} __attribute__((packed)) InfoReplyBlock;
typedef struct {
    /* 0x000 */ InfoReplyBlock header;
    /* 0x188 */ s32 payload;
} InfoReplyRecord;
typedef struct {
    /* 0x000 */ u8 pad[2];
    /* 0x002 */ u8 infoValid;
    /* 0x003 */ u8 pad3[0xD];
    /* 0x010 */ u8 queryPending;
    /* 0x011 */ u8 pad11[0x25F];
    /* 0x270 */ InfoReplyRecord details;
} InfoReplyState;
__asm__(".extern D_L39_0024D760, 16");

/* Copy the requested world's details, mark them valid and release the synchronous wait. */
void mp_game_info_reply(InfoReplyRecord *reply) {
    InfoReplyState *game = ((struct MpLobbyContext *)mp_lobby_context)->games;
    game->details = *reply;
    game->infoValid = 1;
    game->queryPending = 0;
}
/* localdecomp:end func_L39_006D44F0 */

/* localdecomp:start func_L39_006D45B8 */
typedef struct RequestPlayersState {
    u8 pad0[0x12];
    u8 playersPending;
    u8 pad13[5];
    s32 playerTime;
} RequestPlayersState;
typedef struct RequestPlayersLobby {
    u8 pad0[0x10];
    s32 error;
    s32 firstError;
    u8 pad18[0x38];
    s32 connection;
} RequestPlayersLobby;
extern u8 mp_game_request_players_callback[];
__asm__(".extern D_L39_0024D760, 16");
extern s32 net_get_world_id(void);
extern s32 medius_send_game_player_list(u16 *, u8 *, s32);

/* Start a new player list for the current world. Return 1 on send success, otherwise 0. */
s32 mp_game_request_players(struct MpGameRecord *game) {
    RequestPlayersState *state = (RequestPlayersState *)game;
    RequestPlayersLobby *lobby = mp_lobby_context;
    s32 result = 1;
    struct { u16 messageId[1]; u8 pad2[0x13]; u8 sessionKey[0x13]; s32 worldId; } request;

    game->unk_D20 = 0;
    request.messageId[0] = mp_game_message_id[0];
    mp_strcpy(request.sessionKey, (void *)lobby->connection);
    request.worldId = net_get_world_id();
    state->playersPending = 1;
    state->playerTime = divide_u64(timer_ticks(), 0x24000);
    net_set_request_status(medius_send_game_player_list(request.messageId, mp_game_request_players_callback, 0));
    if (net_get_request_status() != 0) {
        lobby->error = 0x2F;
        if (lobby->firstError == 0) {
            lobby->firstError = 0x2F;
        }
        result = 0;
    }
    return result;
}
/* localdecomp:end func_L39_006D45B8 */

/* localdecomp:start func_L39_006D4688 */
typedef struct {
    /* 0x00 */ u8 bytes[0x100];
} ReceivePlayerBlock;
typedef struct {
    char name[0x20];
    s32 accountId;
    ReceivePlayerBlock stats;
} ReceivePlayerRecord;
typedef struct {
    /* 0x000 */ ReceivePlayerRecord players[8];
} ReceivePlayerRecord25;
typedef struct {
    u8 _p0[0x11];
    u8 playersValid;
    u8 playersPending;
    u8 _p13[0x18 - 0x13];
    s32 playerTime;
    s32 startedAt;
    u8 _p20[0x3FC - 0x20];
    s32 count;
    ReceivePlayerRecord25 saved;
    u8 _pD20[0xD20 - 0xD20];
    s32 received;
    ReceivePlayerRecord25 recs;
} ReceivePlayerRoster;
typedef struct {
    u8 _p0[0x18];
    s32 status;
    s32 accountId;
    char name[0x20];
    ReceivePlayerBlock stats;
    u8 _p140[0x144 - 0x140];
    u8 endOfList;
} ReceivePlayerReply;

__asm__(".extern D_L39_0024D760, 16");

/*
 * Accumulate player records and publish the list on the last reply. Handle empty lists and stale
 * worlds separately.
 */
void mp_game_receive_player(ReceivePlayerReply *reply) {
    struct MpLobbyContext *lobby = mp_lobby_context;
    ReceivePlayerRoster *game = lobby->games;
    s32 error;

    if (reply->status == 0) {
        ReceivePlayerRecord *player = &game->recs.players[game->received++];
        player->accountId = reply->accountId;
        text_to_utf8_n((s32)player->name, (s32)reply->name, 0x20);
        player->stats = reply->stats;
        if (reply->endOfList == 1) {
            game->saved = game->recs;
            game->playersValid = 1;
            game->count = game->received;
            game->playerTime = game->startedAt;
            game->playersPending = 0;
        }
    } else if (reply->status == 1) {
        game->playersValid = 1;
        game->playerTime = game->startedAt;
        game->playersPending = 0;
        game->count = 0;
    } else {
        if (reply->status == -0x3DF || reply->status == -0x3D1) {
            game->playersValid = 0;
            error = 0x35;
        } else if (reply->status < 0) {
            game->playersValid = 0;
            error = 0x2F;
        } else {
            return;
        }
        game->playersPending = 0;
        game->count = 0;
        lobby->error = error;
        if (lobby->first_error == 0) {
            lobby->first_error = error;
        }
    }
}
/* localdecomp:end func_L39_006D4688 */

/* localdecomp:start func_L39_006D48C8 */
__asm__(".extern D_L39_0024D760, 16");
typedef struct {
    u16 messageId;
    u8 pad2[0x13];
    u8 sessionKey[0x13];
    s32 worldId;
} GetPlayersRequest;
typedef struct {
    u8 pad0[0x20];
    u8 rosterPending;
    u8 pad21[3];
    s32 status;
    u8 pad28[0x1644 - 0x28];
    s32 rosterCount;
    u8 roster[1];
} GetPlayersState;
extern u8 mp_game_get_players_callback[];

/*
 * Fetch a world's players synchronously. Return the list and write its count, or return null and
 * write zero on failure.
 */
u8 *mp_game_get_players(GetPlayersState *game, s32 worldId, s32 *countOut) {
    struct MpLobbyContext *lobby;
    GetPlayersRequest request;
    struct MpNetworkState *network;
    s32 success;
    s32 status;
    u8 *players;

    lobby = mp_lobby_context;
    game->rosterCount = 0;
    request.messageId = mp_game_message_id[0];
    mp_strcpy(request.sessionKey, lobby->connection);
    request.worldId = worldId;
    game->rosterPending = 1;
    lobby->pending = 1;
    success = 1;
    lobby->started_at = divide_u64(timer_ticks(), 0x24000);
    net_set_request_status(medius_send_game_player_list((u16 *)&request, mp_game_get_players_callback, 0));
    network = (struct MpNetworkState *)mp_network_state;
    while (game->rosterPending) {
        if (net_get_request_status() != 0 || network->error != 0) {
            lobby->error = 0x2F;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x2F;
            }
            success = 0;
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
    game->rosterPending = 0;
    status = game->status;
    if (status == 1) {
        game->rosterCount = 0;
    } else if (status == -0x3DF || status == -0x3D1) {
        lobby->error = 0x35;
        if (lobby->first_error == 0) {
            lobby->first_error = 0x35;
        }
        success = 0;
    } else if (status < 0) {
        lobby->error = 0x2F;
        if (lobby->first_error == 0) {
            lobby->first_error = 0x2F;
        }
        success = 0;
    }
    players = 0;
    *countOut = 0;
    if (success) {
        *countOut = game->rosterCount;
        players = game->roster;
    }
    return players;
}
/* localdecomp:end func_L39_006D48C8 */

/* localdecomp:start func_L39_006D4A68 */
typedef struct {
    u8 data[0x100];
} PlayerReplyRecord;
typedef struct {
    u8 name[0x20];
    s32 accountId;
    PlayerReplyRecord stats;
} PlayerReplyRecord34;
typedef struct {
    u8 pad0[0x20];
    u8 rosterPending;
    u8 pad21[3];
    s32 status;
    u8 pad28[0x161C];
    s32 rosterCount;
    PlayerReplyRecord34 roster[1];
} PlayerReplyState;
typedef struct {
    u8 pad0[0x18];
    s32 status;
    s32 accountId;
    u8 name[0x20];
    PlayerReplyRecord stats;
    u8 pad140[4];
    u8 endOfList;
} PlayerReply;
__asm__(".extern D_L39_0024D760, 16");

/* Append a returned player. End the synchronous request on the final record or an error. */
void mp_game_player_reply(PlayerReply *reply) {
    PlayerReplyState *game = ((struct MpLobbyContext *)mp_lobby_context)->games;

    if (reply->status == 0) {
        PlayerReplyRecord34 *player = &game->roster[game->rosterCount++];
        player->accountId = reply->accountId;
        text_to_utf8_n((s32)player, (s32)reply->name, 0x20);
        player->stats = reply->stats;
        if (reply->endOfList != 1) {
            return;
        }
    }
    game->rosterPending = 0;
    game->status = reply->status;
}
/* localdecomp:end func_L39_006D4A68 */

/* localdecomp:start func_L39_006D4B98 */
typedef struct PollState {
    u8 pad0[3];
    u8 infoPending;
    u8 pollInfo;
    u8 pad5[3];
    s32 infoInterval;
    s32 infoTime;
    u8 pad10[2];
    u8 playersPending;
    u8 pollPlayers;
    s32 playersInterval;
    s32 playerTime;
} PollState;
extern struct MpLobbyContext *mp_lobby_context_sda;
extern s32 mp_game_request_players(struct MpGameRecord *);
extern s32 mp_game_request_info(struct MpGameRequestInfoGame *);

/*
 * Renew periodic player and details queries. Retry after 15 seconds and return 0 on timeout or a
 * failed send, otherwise 1.
 */
s32 mp_game_poll(PollState *game) {
    struct MpLobbyContext *lobby = mp_lobby_context_sda;
    s32 result = 1;

    if (game->playersPending != 0) {
        if (((s32) divide_u64(timer_ticks(), 0x24000) - game->playerTime) >= 0x3A99) {
            lobby->error = 2;
            if (lobby->first_error == 0) {
                lobby->first_error = 2;
            }
            game->playersPending = 0;
            mp_game_request_players(game);
            result = 0;
        }
    } else if (game->pollPlayers != 0) {
        if (game->playersInterval < ((s32) divide_u64(timer_ticks(), 0x24000) - game->playerTime)) {
            result = mp_game_request_players(game);
        }
    }
    if (game->infoPending != 0) {
        if (((s32) divide_u64(timer_ticks(), 0x24000) - game->infoTime) >= 0x3A99) {
            lobby->error = 2;
            if (lobby->first_error == 0) {
                lobby->first_error = 2;
            }
            game->infoPending = 0;
            mp_game_request_info(game);
            result = 0;
        }
    } else if (game->pollInfo != 0) {
        if (game->infoInterval < ((s32) divide_u64(timer_ticks(), 0x24000) - game->infoTime)) {
            result = mp_game_request_info(game);
        }
    }
    return result;
}
/* localdecomp:end func_L39_006D4B98 */

/* localdecomp:start func_L39_006D4D48 */
typedef struct {
    u8 pad0[3];
    u8 infoPending;
    u8 pad4[8];
    s32 infoTime;
    u8 pad10[2];
    u8 playersPending;
    u8 pad13[5];
    s32 playerTime;
} DrainQueriesState;

/*
 * Wait for pending info and roster requests before joining or creating. Return 0 only if both
 * waits fail.
 */
s32 mp_game_drain_queries(DrainQueriesState *game) {
    s32 infoOk = 1;
    s32 playersOk;
    struct MpLobbyContext *lobby = (struct MpLobbyContext *)mp_lobby_context_sda;

    if (game->infoPending) {
        struct MpNetworkState *network = (struct MpNetworkState *)mp_network_state;

        do {
        if (net_get_request_status() != 0 || network->error != 0) {
            lobby->error = 0x2E;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x2E;
            }
            infoOk = 0;
        }
        lobby->pumping = 1;
        mp_net_pump();
        lobby->pumping = 0;
        if ((s32) divide_u64(timer_ticks(), 0x24000) - game->infoTime >= 0x3A99) {
            infoOk = 0;
            break;
        }
        } while (game->infoPending);
    }
    game->infoPending = 0;
    playersOk = 1;
    if (game->playersPending) {
        struct MpNetworkState *network = (struct MpNetworkState *)mp_network_state;

        do {
        if (net_get_request_status() != 0 || network->error != 0) {
            lobby->error = 0x2E;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x2E;
            }
            playersOk = 0;
        }
        lobby->pumping = 1;
        mp_net_pump();
        lobby->pumping = 0;
        if ((s32) divide_u64(timer_ticks(), 0x24000) - game->playerTime >= 0x3A99) {
            playersOk = 0;
            break;
        }
        } while (game->playersPending);
    }
    game->playersPending = 0;
    return infoOk || playersOk;
}
/* localdecomp:end func_L39_006D4D48 */
