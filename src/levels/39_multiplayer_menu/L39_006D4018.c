#include "common.h"

typedef struct S_006CD768 {
    u8 f0;
    u8 pad1[7];
    u8 f8;
    u8 pad9[3];
    s32 fC;
} S_006CD768;

/* declared by functions of L39_006CCE90.c, which this file was cut from */
extern void *D_L39_0024D760;
extern u8 D_001A5CD0[];
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern void func_001961E8(s32);
extern s32 func_001961F8(void);
void func_00120D28(s32, s32, s32);
void *func_001206F4(void *, void *);
long func_0012DCB0(void);
long func_00130760(long, long);
void func_001961E8(s32);
s32 func_001961F8(void);
void func_00195410(void);
s32 func_L39_006D8AD8(u8 *);
void func_L39_006D2EF0(void *, s32, s32);
extern u16 D_L39_00249C18[];
extern void *func_001206F4(void *, void *);

/* declared by functions of L39_006D08E8.c, which this file was cut from */
void func_001961E8(s32);
s32 func_001961F8(void);
extern void *func_001206F4(void *, void *);
extern void *D_L39_0024D760;
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern void func_001961E8(s32);
extern s32 func_001961F8(void);
extern void func_L39_005958A0(s32, s32, s32);
extern void func_00195410(void);
extern u8 D_001A5CD0[];
extern s32 func_L39_006D8AD8(u8 *);

/* localdecomp:start func_L39_006D4018 */
__asm__(".extern D_L39_0024D760, 16");
typedef struct {
    char _p0[0x3C];
    s8 *game;
} FinishCreateLobby;

/* from rac4-decomp's func_L00_0076F1E0 */
/* mp_game_finish_create: Clear the create wait flag on the lobby game service. */
void func_L39_006D4018(void) {
    ((FinishCreateLobby *)D_L39_0024D760)->game[1] = 0;
}
/* localdecomp:end func_L39_006D4018 */

/* localdecomp:start func_L39_006D4030 */
__asm__(".extern D_L39_0024D760, 16");
typedef struct {
    char _p0[0x10];
    s32 error;
    s32 firstError;
    char _p18[0x24];
    s8 *game;
} CreateReplyLobby;
typedef struct {
    char _p0[0x18];
    s32 status;
    s32 worldId;
} CreateReply;
void func_0019B5B8(s32);
void func_0019B798(s32);

/* mp_game_create_reply: (reply) Save the new world id and host flag on success or map the
 * service error. End the create wait. */
void func_L39_006D4030(CreateReply *reply) {
    CreateReplyLobby *lobby = (CreateReplyLobby *)D_L39_0024D760;
    s8 *game = lobby->game;
    s32 status = reply->status;

    if (status != 0) {
        switch (status) {
        case -0x3CF:
            lobby->error = 0x2B;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x2B;
            }
            break;
        case -0x3C7:
            lobby->error = 3;
            if (lobby->firstError == 0) {
                lobby->firstError = 3;
            }
            break;
        default:
            lobby->error = 0x2A;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x2A;
            }
            break;
        }
    } else {
        func_0019B5B8(reply->worldId);
        func_0019B798(1);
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
extern void *D_L39_0024D760;
extern void *func_001206F4(void *, void *);
extern void func_00196038(void);
extern void func_0019B798(s32);
extern void func_0019B5B8(s32);
extern s32 func_0017E310(void *);
extern void func_001961E8(s32);
extern s32 func_001961F8(void);

/* mp_game_leave: Clear host and world state and send leave reports for modes 2 and 1. Return 1
 * if both sends succeed, otherwise 0. */
s32 func_L39_006D40B0(void) {
    LeaveLobby *lobby = (LeaveLobby *)D_L39_0024D760;
    void *sessionKey = lobby->connection;
    s32 result = 1;
    struct { u8 pad[0x14]; s32 mode; } report;

    func_00196038();
    func_0019B798(0);
    func_0019B5B8(-1);
    func_001206F4(&report, sessionKey);
    report.mode = 2;
    func_001961E8(func_0017E310(&report));
    if (func_001961F8() != 0) {
        lobby->error = 4;
        if (lobby->firstError == 0) {
            lobby->firstError = 4;
        }
        result = 0;
    }
    report.mode = 1;
    func_001961E8(func_0017E310(&report));
    if (func_001961F8() != 0) {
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
extern u16 D_L39_00249C78[];
extern u8 D_00197BF0[];
extern void *func_001206F4(void *, void *);
s32 func_0019B5C8(void);
extern s32 func_0017EAB8(void *, u8 *, s32);

/* mp_game_request_info: (game) Start an asynchronous details query for the current world.
 * Return 1 on send success, otherwise 0. */
s32 func_L39_006D4188(u8 *game) {
    RequestInfoLobby *lobby;
    s32 result = 1;
    RequestInfoRequest request;

    request.messageId = D_L39_00249C78[0];
    lobby = (RequestInfoLobby *)D_L39_0024D760;
    func_001206F4(request.sessionKey, lobby->connection);
    request.worldId = func_0019B5C8();
    game[3] = 1;
    *(s32 *)(game + 0xC) = (s32) func_00130760(func_0012DCB0(), 0x24000);
    lobby->pending = 1;
    lobby->startedAt = (s32) func_00130760(func_0012DCB0(), 0x24000);
    func_001961E8(func_0017EAB8(&request, D_00197BF0, 0));
    if (func_001961F8() != 0) {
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
extern void *D_L39_0024D760;
typedef struct { s32 words[0x18C / 4]; } ReceiveInfoBlock;
typedef struct {
    u8 pad0[2];
    u8 infoValid;
    u8 infoPending;
    u8 pad4[8];
    s32 infoTime;
    u8 pad10[0xE4 - 0x10];
    ReceiveInfoBlock info;
} ReceiveInfoState;
typedef struct { u8 pad[0x3C]; ReceiveInfoState *game; } ReceiveInfoLobby;
extern long func_0012DCB0(void);
extern long func_00130760(long, long);

/* mp_game_receive_info: (reply) Cache the current world details and record the completion time
 * for polling. */
void func_L39_006D4278(ReceiveInfoBlock *reply)
{
    ReceiveInfoState *game = ((ReceiveInfoLobby *)D_L39_0024D760)->game;
    game->infoPending = 0;
    game->info = *reply;
    game->infoTime = (s32)func_00130760(func_0012DCB0(), 0x24000);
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
} GetInfoLobby;
extern u16 D_L39_00249C78[];
extern u8 D_00197B00[];
typedef struct { u8 pad[0x2DC]; s32 disconnected; } GetInfoNetwork;
extern u8 D_001A5CD0[];
__asm__(".extern D_L39_0024D760, 16");
extern void *D_L39_0024D760;
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern void *func_001206F4(void *, void *);
extern s32 func_0017EAB8(void *, u8 *, s32);
extern void func_001961E8(s32);
extern s32 func_001961F8(void);
extern void func_00195410(void);

/* mp_game_get_info: (game, worldId) Request details for the specified world and wait. Return
 * the cached record or null on failure. */
u8 *func_L39_006D4380(GetInfoState *game, s32 worldId) {
    GetInfoLobby *lobby = (GetInfoLobby *)D_L39_0024D760;
    s32 success;
    struct { u16 messageId[1]; u8 pad2[0x13]; u8 sessionKey[0x13]; s32 worldId; u8 pad3[0x4]; } request;

    game->infoValid = 0;
    request.messageId[0] = D_L39_00249C78[0];
    func_001206F4(request.sessionKey, lobby->connection);
    request.worldId = worldId;
    lobby->pending = game->queryPending = 1;
    lobby->startedAt = (s32) func_00130760(func_0012DCB0(), 0x24000);
    func_001961E8(func_0017EAB8(&request, D_00197B00, 0));
    success = 1;
    while (game->queryPending != 0) {
        if (func_001961F8() != 0 || ((GetInfoNetwork *)D_001A5CD0)->disconnected != 0) {
            lobby->error = 0x2E;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x2E;
            }
            success = 0;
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
            if (lobby->firstError == 0) {
                lobby->firstError = error;
            }
            success = 0;
        }
    }
    return success ? game->details : 0;
}
/* localdecomp:end func_L39_006D4380 */

/* localdecomp:start func_L39_006D44F0 */
typedef struct { u8 bytes[0x188]; } __attribute__((packed)) InfoReplyBlock;
typedef struct { InfoReplyBlock header; s32 payload; } InfoReplyRecord;
typedef struct { u8 pad[2]; u8 infoValid; u8 pad3[0xD]; u8 queryPending; u8 pad11[0x25F]; InfoReplyRecord details; } InfoReplyState;
typedef struct { u8 pad[0x3C]; InfoReplyState *game; } InfoReplyLobby;
__asm__(".extern D_L39_0024D760, 16");
extern void *D_L39_0024D760;

/* mp_game_info_reply: (reply) Copy the requested world's details, mark them valid and release
 * the synchronous wait. */
void func_L39_006D44F0(InfoReplyRecord *reply) {
    InfoReplyState *game = ((InfoReplyLobby *)D_L39_0024D760)->game;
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
extern u16 D_L39_00249C78[];
extern u8 D_00197C18[];
__asm__(".extern D_L39_0024D760, 16");
extern void *D_L39_0024D760;
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern s32 func_0019B5C8(void);
extern s32 func_0017E9B8(u16 *, u8 *, s32);
extern void func_001961E8(s32);
extern s32 func_001961F8(void);

/* mp_game_request_players: (game) Start a new player list for the current world. Return 1 on
 * send success, otherwise 0. */
s32 func_L39_006D45B8(u8 *game) {
    RequestPlayersState *state = (RequestPlayersState *)game;
    RequestPlayersLobby *lobby = (RequestPlayersLobby *)D_L39_0024D760;
    s32 result = 1;
    struct { u16 messageId[1]; u8 pad2[0x13]; u8 sessionKey[0x13]; s32 worldId; } request;

    *(s32 *)(game + 0xD20) = 0;
    request.messageId[0] = D_L39_00249C78[0];
    func_001206F4(request.sessionKey, (void *)lobby->connection);
    request.worldId = func_0019B5C8();
    state->playersPending = 1;
    state->playerTime = (s32) func_00130760(func_0012DCB0(), 0x24000);
    func_001961E8(func_0017E9B8(request.messageId, D_00197C18, 0));
    if (func_001961F8() != 0) {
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
typedef struct { u8 bytes[0x100]; } ReceivePlayerBlock;
typedef struct {
    char name[0x20];
    s32 accountId;
    ReceivePlayerBlock stats;
} ReceivePlayerRecord;
typedef struct { ReceivePlayerRecord players[8]; } ReceivePlayerRecord25;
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
    u8 _p0[0x10];
    s32 error;
    s32 firstError;
    u8 _p18[0x3C - 0x18];
    ReceivePlayerRoster *game;
} ReceivePlayerLobby;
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
extern void *D_L39_0024D760;
extern void func_L39_005958A0(s32, s32, s32);

/* mp_game_receive_player: (reply) Accumulate player records and publish the list on the last
 * reply. Handle empty lists and stale worlds separately. */
void func_L39_006D4688(ReceivePlayerReply *reply) {
    ReceivePlayerLobby *lobby = (ReceivePlayerLobby *)D_L39_0024D760;
    ReceivePlayerRoster *game = lobby->game;
    s32 error;

    if (reply->status == 0) {
        ReceivePlayerRecord *player = &game->recs.players[game->received++];
        player->accountId = reply->accountId;
        func_L39_005958A0((s32)player->name, (s32)reply->name, 0x20);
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
        if (lobby->firstError == 0) {
            lobby->firstError = error;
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
} GetPlayersLobby;
typedef struct {
    u8 pad0[0x20];
    u8 rosterPending;
    u8 pad21[3];
    s32 status;
    u8 pad28[0x1644 - 0x28];
    s32 rosterCount;
    u8 roster[1];
} GetPlayersState;
typedef struct {
    u8 pad0[0x2DC];
    s32 disconnected;
} GetPlayersNetwork;
extern u16 D_L39_00249C78[];
extern u8 D_00197B28[];
extern void *func_001206F4(void *, void *);
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern void func_001961E8(s32);
extern s32 func_001961F8(void);
extern void func_00195410(void);

/* mp_game_get_players: (game, worldId, countOut) Fetch a world's players synchronously. Return
 * the list and write its count, or return null and write zero on failure. */
u8 *func_L39_006D48C8(GetPlayersState *game, s32 worldId, s32 *countOut) {
    GetPlayersLobby *lobby;
    GetPlayersRequest request;
    GetPlayersNetwork *network;
    s32 success;
    s32 status;
    u8 *players;

    lobby = D_L39_0024D760;
    game->rosterCount = 0;
    request.messageId = D_L39_00249C78[0];
    func_001206F4(request.sessionKey, lobby->connection);
    request.worldId = worldId;
    game->rosterPending = 1;
    lobby->pending = 1;
    success = 1;
    lobby->startedAt = (s32) func_00130760(func_0012DCB0(), 0x24000);
    func_001961E8(func_0017E9B8((u16 *)&request, D_00197B28, 0));
    network = (GetPlayersNetwork *)D_001A5CD0;
    while (game->rosterPending) {
        if (func_001961F8() != 0 || network->disconnected != 0) {
            lobby->error = 0x2F;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x2F;
            }
            success = 0;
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
    game->rosterPending = 0;
    status = game->status;
    if (status == 1) {
        game->rosterCount = 0;
    } else if (status == -0x3DF || status == -0x3D1) {
        lobby->error = 0x35;
        if (lobby->firstError == 0) {
            lobby->firstError = 0x35;
        }
        success = 0;
    } else if (status < 0) {
        lobby->error = 0x2F;
        if (lobby->firstError == 0) {
            lobby->firstError = 0x2F;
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
    u8 pad0[0x3C];
    PlayerReplyState *game;
} PlayerReplyLobby;
typedef struct {
    u8 pad0[0x18];
    s32 status;
    s32 accountId;
    u8 name[0x20];
    PlayerReplyRecord stats;
    u8 pad140[4];
    u8 endOfList;
} PlayerReply;
extern void func_L39_005958A0(s32, s32, s32);
__asm__(".extern D_L39_0024D760, 16");
extern void *D_L39_0024D760;

/* mp_game_player_reply: (reply) Append a returned player. End the synchronous request on the
 * final record or an error. */
void func_L39_006D4A68(PlayerReply *reply) {
    PlayerReplyState *game = ((PlayerReplyLobby *)D_L39_0024D760)->game;

    if (reply->status == 0) {
        PlayerReplyRecord34 *player = &game->roster[game->rosterCount++];
        player->accountId = reply->accountId;
        func_L39_005958A0((s32)player, (s32)reply->name, 0x20);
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
typedef struct { u8 pad[0x10]; s32 error; s32 firstError; } PollLobby;
extern PollLobby *D_001E2050_sda;
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern s32 func_L39_006D45B8(u8 *);
extern s32 func_L39_006D4188(u8 *);

/* mp_game_poll: (game) Renew periodic player and details queries. Retry after 15 seconds and
 * return 0 on timeout or a failed send, otherwise 1. */
s32 func_L39_006D4B98(PollState *game) {
    PollLobby *lobby = D_001E2050_sda;
    s32 result = 1;

    if (game->playersPending != 0) {
        if (((s32) func_00130760(func_0012DCB0(), 0x24000) - game->playerTime) >= 0x3A99) {
            lobby->error = 2;
            if (lobby->firstError == 0) {
                lobby->firstError = 2;
            }
            game->playersPending = 0;
            func_L39_006D45B8((u8 *)game);
            result = 0;
        }
    } else if (game->pollPlayers != 0) {
        if (game->playersInterval < ((s32) func_00130760(func_0012DCB0(), 0x24000) - game->playerTime)) {
            result = func_L39_006D45B8((u8 *)game);
        }
    }
    if (game->infoPending != 0) {
        if (((s32) func_00130760(func_0012DCB0(), 0x24000) - game->infoTime) >= 0x3A99) {
            lobby->error = 2;
            if (lobby->firstError == 0) {
                lobby->firstError = 2;
            }
            game->infoPending = 0;
            func_L39_006D4188((u8 *)game);
            result = 0;
        }
    } else if (game->pollInfo != 0) {
        if (game->infoInterval < ((s32) func_00130760(func_0012DCB0(), 0x24000) - game->infoTime)) {
            result = func_L39_006D4188((u8 *)game);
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
typedef struct {
    u8 pad0[0x10];
    s32 error;
    s32 firstError;
    u8 pad18[4];
    u8 pumping;
} DrainQueriesLobby;
typedef struct {
    u8 pad0[0x2DC];
    s32 disconnected;
} DrainQueriesNetwork;
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern s32 func_001961F8(void);
extern void func_00195410(void);

/* mp_game_drain_queries: (game) Wait for pending info and roster requests before joining or
 * creating. Return 0 only if both waits fail. */
s32 func_L39_006D4D48(DrainQueriesState *game) {
    s32 infoOk = 1;
    s32 playersOk;
    DrainQueriesLobby *lobby = (DrainQueriesLobby *)D_001E2050_sda;

    if (game->infoPending) {
        DrainQueriesNetwork *network = (DrainQueriesNetwork *)D_001A5CD0;

        do {
        if (func_001961F8() != 0 || network->disconnected != 0) {
            lobby->error = 0x2E;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x2E;
            }
            infoOk = 0;
        }
        lobby->pumping = 1;
        func_00195410();
        lobby->pumping = 0;
        if ((s32) func_00130760(func_0012DCB0(), 0x24000) - game->infoTime >= 0x3A99) {
            infoOk = 0;
            break;
        }
        } while (game->infoPending);
    }
    game->infoPending = 0;
    playersOk = 1;
    if (game->playersPending) {
        DrainQueriesNetwork *network = (DrainQueriesNetwork *)D_001A5CD0;

        do {
        if (func_001961F8() != 0 || network->disconnected != 0) {
            lobby->error = 0x2E;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x2E;
            }
            playersOk = 0;
        }
        lobby->pumping = 1;
        func_00195410();
        lobby->pumping = 0;
        if ((s32) func_00130760(func_0012DCB0(), 0x24000) - game->playerTime >= 0x3A99) {
            playersOk = 0;
            break;
        }
        } while (game->playersPending);
    }
    game->playersPending = 0;
    return infoOk || playersOk;
}
/* localdecomp:end func_L39_006D4D48 */
