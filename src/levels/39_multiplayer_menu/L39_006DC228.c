#include "common.h"

/* localdecomp:start func_L39_006DC228 */
typedef struct {
    char nameText[0x40];
    char password[0x20];
    s32 maxPlayers;
    s32 kind;
    s32 lowerClan;
    s32 higherClan;
    s32 field4;
    s32 level;
    char pad[0x80 - 0x78];
} JoinChallengeRecord;
extern char D_L39_00249F18[];
s32 func_0011FFA8(char *, s32, const char *, ...);
s32 func_L39_006DA3F8(s32, JoinChallengeRecord *, s32 *);
s32 func_L39_006DA680(s32, s32, s32);

/* mp_channel_join_challenge: (channels, firstClan, secondClan, worldOut) Sort the clan ids to
 * form a shared challenge channel name and join the new or existing world. Return 1 on success
 * or 0 on failure. */
s32 func_L39_006DC228(s32 channels, s32 firstClan, s32 secondClan, s32 *worldOut) {
    JoinChallengeRecord settings;
    s32 worldId;
    s32 *destination;
    s32 result;
    s32 lowerId;
    s32 higherId;
    /* Either clan must derive the same pair of ids. */
    lowerId = firstClan < secondClan ? firstClan : secondClan;
    higherId = firstClan < secondClan ? secondClan : firstClan;
    settings.maxPlayers = 0xE0;
    settings.password[0] = 0;
    settings.kind = 2;
    settings.lowerClan = lowerId;
    settings.higherClan = higherId;
    settings.field4 = 0;
    func_0011FFA8(settings.nameText, 0x40, D_L39_00249F18, lowerId, higherId);
    destination = &worldId;
    if (worldOut != 0) {
        destination = worldOut;
    }
    settings.level = 0x20;
    settings.maxPlayers = 0x8A;
    result = func_L39_006DA3F8(channels, &settings, destination);
    if (result != 0 || *(s32 *)(channels + 0xDC) == -0x3CE) {
        result = func_L39_006DA680(channels, *destination, 0);
    }
    return result;
}
/* localdecomp:end func_L39_006DC228 */

/* localdecomp:start func_L39_006DC308 */
typedef struct {
    char nameText[0x40];
    char password[0x20];
    s32 maxPlayers;
    s32 kind;
    s32 clanId;
    s32 field3;
    s32 field4;
    s32 level;
    char pad[0x80 - 0x78];
} JoinClanRecord;
extern char D_L39_00249F28[];
s32 func_0011FFA8(char *, s32, const char *, ...);
s32 func_L39_006DA680(s32, s32, s32);

/* mp_channel_join_clan: (channels, clanId, worldOut) Create or reuse the private clan channel
 * and join it. Return 1 on success or 0 on failure. */
s32 func_L39_006DC308(s32 channels, s32 clanId, s32 *worldOut) {
    JoinClanRecord settings;
    s32 worldId;
    s32 *destination;
    s32 result;

    settings.maxPlayers = 0xE0;
    settings.kind = 4;
    settings.clanId = clanId;
    settings.password[0] = 0;
    settings.field3 = 0;
    settings.field4 = 0;
    func_0011FFA8(settings.nameText, 0x40, D_L39_00249F28, clanId);
    destination = &worldId;
    if (worldOut != 0) {
        destination = worldOut;
    }
    settings.level = 0x20;
    settings.maxPlayers = 0x4A;
    result = func_L39_006DA3F8(channels, (JoinChallengeRecord *)&settings, destination);
    if (result != 0 || *(s32 *)(channels + 0xDC) == -0x3CE) {
        result = func_L39_006DA680(channels, *destination, 0);
    }
    return result;
}
/* localdecomp:end func_L39_006DC308 */

/* localdecomp:start func_L39_006DC3D0 */
s32 func_0011FFA8(char *, s32, const char *, ...);
s32 func_L39_006DA680(s32, s32, s32);
typedef struct {
    char _p0[0x10];
    u8 pollGames;
    char _p11[0x1C - 0x11];
    u8 gamesPending;
} JoinGameChatState;
typedef struct {
    char _p0[0x1];
    u8 pending;
    char _p2[0x8 - 0x2];
    s32 startedAt;
    char _pC[0x70 - 0xC];
    JoinGameChatState *gameList;
} JoinGameChatRecord;
typedef struct {
    char _p0[0x1C];
    s32 worldId;
    u16 playerCount;
    char _p22[0x3C - 0x22];
    u8 name[2];
    char suffix[1];
} JoinGameChatRecord5;
typedef struct {
    s32 compare;
    s32 count;
    JoinGameChatRecord5 **entries;
} JoinGameChatPage;

__asm__(".extern D_L39_0024D760, 16");
extern void *D_L39_0024D760;
extern char D_L39_00249EF0[];
extern char D_L39_00249EF8[];
extern char D_L39_00249F30[];
s32 func_0012DCB0(void);
long func_00130760(s32, long);
void func_00195410(void);
s32 func_001200E0(void *, void *, ...);
void func_L39_006DC1D8(s32);
s32 func_L39_006DAFC8(void *);
void func_L06_004FCCF8(void);

/* mp_channel_join_game_chat: (service, worldOut) Filter for game chat channels and join one
 * with fewer than 174 occupants or create the next numbered chat channel. Return the search
 * result. The creation branch does not propagate join failure. */
s32 func_L39_006DC3D0(s32 *service, s32 *worldOut) {
    u8 *channels = (u8 *)service;
    JoinGameChatRecord *lobby;
    JoinGameChatState *filterState;
    JoinGameChatPage *page;
    JoinGameChatRecord5 *room;
    u8 *name;
    JoinChallengeRecord settings;
    s32 secondNumber;
    s32 number;
    s32 createdId;
    s32 *out;
    s32 result;
    s32 startedAt;
    s32 j;
    s32 createNumber;
    s32 nextNumber;

    lobby = (JoinGameChatRecord *)D_L39_0024D760;
    result = 1;
    lobby->pending = 1;
    filterState = lobby->gameList;
    lobby->startedAt = func_00130760(func_0012DCB0(), 0x24000);
    channels[0x168] = 0;
    filterState->pollGames = 0;
    startedAt = func_00130760(func_0012DCB0(), 0x24000);
    if (channels[0x199] != 0 && filterState->gamesPending != 0 && channels[0x15D] != 0) {
        do {
            func_00195410();
            if ((s32)func_00130760(func_0012DCB0(), 0x24000) - startedAt > 15000) {
                result = 0;
                break;
            }
        } while (channels[0x199] != 0 && filterState->gamesPending != 0 && channels[0x15D] != 0);
    }
    if (result != 0) {
        result = ((s32 (*)(void *))func_L39_006DC1D8)(channels);
        if (result != 0) {
            result = func_L39_006DAFC8(channels);
            if (result != 0) {
                startedAt = func_00130760(func_0012DCB0(), 0x24000);
                while (channels[0x199] != 0) {
                    func_00195410();
                    if ((s32)func_00130760(func_0012DCB0(), 0x24000) - startedAt > 15000) {
                        result = 0;
                        break;
                    }
                }
            }
        }
    }
    if (result != 0) {
        createNumber = 0;
        nextNumber = 1;
        page = 0;
        if (*(s32 *)(channels + 0x1AC) >= 0) {
            page = (JoinGameChatPage *)(channels + 0x1B4 + *(s32 *)(channels + 0x1AC) * 12);
        }
        if (page != 0) {
            if (page->count > 0) {
                result = 0;
                for (j = 0; j < page->count; j++) {
                    s32 *secondOut;

                    filterState = (JoinGameChatState *)&number;
                    secondOut = &secondNumber;
                    room = page->entries[j];
                    name = room->name;
                    if (name[0] == 'C') {
                        if (name[1] == 'Y' || name[1] == 'R') {
                            func_001200E0(room->suffix, D_L39_00249EF0, (s32 *)filterState);
                        } else if (name[1] == 'C') {
                            func_001200E0(room->suffix, D_L39_00249EF8, (s32 *)filterState, secondOut);
                        }
                    } else if (name[0] == 'H') {
                        func_001200E0(room->suffix, D_L39_00249EF0, (s32 *)filterState);
                    }
                    nextNumber = number >= nextNumber ? number + 1 : nextNumber;
                    if (room->playerCount < 0xAE) {
                        result = func_L39_006DA680((s32)channels, room->worldId, 0);
                        break;
                    }
                }
                if (result == 0) {
                    createNumber = nextNumber;
                    result = 1;
                }
            } else {
                createNumber = 1;
            }
        } else {
            createNumber = 1;
        }
        if (createNumber != 0) {
            settings.maxPlayers = 0xE0;
            settings.password[0] = 0;
            settings.kind = 6;
            settings.lowerClan = 0;
            settings.higherClan = 0;
            settings.field4 = 0;
            func_0011FFA8(settings.nameText, 0x40, D_L39_00249F30, createNumber);
            out = &createdId;
            if (worldOut != 0) {
                out = worldOut;
            }
            settings.level = 0x20;
            if (func_L39_006DA3F8((s32)channels, &settings, out) != 0 || *(s32 *)(channels + 0xDC) == -0x3CE) {
                func_L39_006DA680((s32)channels, *out, 0);
            }
        }
    }
    ((void (*)(void *))func_L06_004FCCF8)(channels);
    lobby->pending = 0;
    return result;
}
/* localdecomp:end func_L39_006DC3D0 */

/* localdecomp:start func_L39_006DC788 */
/* mp_session_initialize: (connection) Clear the six connection and request flags and return the
 * connection object. */
void *func_L39_006DC788(void *connection) {
    *(s8 *)((u8 *)connection + 0x98) = 0;
    *(s8 *)((u8 *)connection + 0x99) = 0;
    *(s8 *)((u8 *)connection + 0x9A) = 0;
    *(s8 *)((u8 *)connection + 0x9B) = 0;
    *(s8 *)((u8 *)connection + 0x9C) = 0;
    *(s8 *)((u8 *)connection + 0x9D) = 0;
    return connection;
}
/* localdecomp:end func_L39_006DC788 */

/* localdecomp:start func_L39_006DC7A8 */
/* mp_session_reset: (connection) Clear the connection and pending request flags when resetting
 * the lobby. */
void func_L39_006DC7A8(void *connection) {
    *(s8 *)((u8 *)connection + 0x98) = 0;
    *(s8 *)((u8 *)connection + 0x99) = 0;
    *(s8 *)((u8 *)connection + 0x9A) = 0;
    *(s8 *)((u8 *)connection + 0x9B) = 0;
    *(s8 *)((u8 *)connection + 0x9C) = 0;
    *(s8 *)((u8 *)connection + 0x9D) = 0;
}
/* localdecomp:end func_L39_006DC7A8 */

/* localdecomp:start func_L39_006DC7C8 */
typedef struct {
    u16 messageId;
    char _p02[0x18 - 0x02];
    s32 mode;
    char _p1C[0x20 - 0x1C];
} OpenSessionRequest;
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
} OpenSessionLobby;
typedef struct {
    char _p0[0x11];
    u8 address[0x94 - 0x11];
    s32 port;
    u8 useKey;
    u8 openPending;
    char _p9A[0x9C - 0x9A];
    u8 localePending;
    char _p9D[0xB8 - 0x9D];
    s32 openStatus;
} OpenSessionState;
typedef struct {
    char _p0[0x2DC];
    s32 disconnected;
} OpenSessionNetwork;

__asm__(".extern D_L39_0024D760, 16");
extern void *D_L39_0024D760;
extern u16 D_L39_00249FA0[];
extern u8 D_L39_00249FA8[];
extern u8 D_001A5CD0[];
extern u8 D_001A58C7[];
extern u8 D_00197E70[];
extern u8 D_001980B0[];
s32 func_001206F4(void *, s32);
s32 func_L39_006DCDB8_006DC7C8(OpenSessionState *);
s32 func_0012DCB0(void);
long func_00130760(s32, long);
s32 func_0017E370(void *, void *, s32);
s32 func_0017F748(void *, void *, s32);
void func_001961E8(s32);
s32 func_001961F8();
void func_00195410(void);
s32 func_L39_006D8AD8(u8 *);
s32 func_L39_006DCC80(void);
s32 func_00120048(u8 *, u8 *, ...);
s32 func_00183BDC(void);
s32 func_0019B760(void *, void *, s32);
void func_0011D534(void *, s32, s32);

/* mp_session_open_session: (service, useKey, address, port) Connect to the configured endpoint,
 * open the session and send the game language as a locale. Return 1 on success or 0 on failure. */
s32 func_L39_006DC7C8(u8 *service, s32 useKey, char *address, s32 port) {
    OpenSessionState *connection = (OpenSessionState *)service;
    s32 server = (s32)address;
    OpenSessionRequest request;
    u8 message[0x800];
    OpenSessionLobby *lobby;
    OpenSessionNetwork *network;
    s32 success;

    connection->useKey = useKey;
    if (server != 0) {
        func_001206F4(connection->address, server);
    }
    if (port != -1) {
        connection->port = port;
    }
    lobby = D_L39_0024D760;
    if (func_L39_006DCDB8_006DC7C8(connection) == 0) {
        return 0;
    }
    request.messageId = D_L39_00249FA0[0];
    request.mode = 1;
    connection->openPending = 1;
    lobby->pending = 1;
    success = 1;
    lobby->startedAt = func_00130760(func_0012DCB0(), 0x24000);
    func_001961E8(func_0017E370(&request, D_00197E70, 0));
    network = (OpenSessionNetwork *)D_001A5CD0;
    while (connection->openPending != 0) {
        if (func_001961F8() != 0 || network->disconnected != 0) {
            lobby->error = 0x4B;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x4B;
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
    if (success != 0) {
        if (connection->openStatus != 0) {
            lobby->error = 0x4B;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x4B;
            }
            success = 0;
        }
    }
    if (success != 0) {
        success = ((s32 (*)(OpenSessionState *))func_L39_006DCC80)(connection);
        if (success != 0) {
            func_00120048(message, D_L39_00249FA8, connection->port);
            if (func_0019B760(connection->address, message, func_00183BDC()) != 0) {
                lobby->error = 6;
                if (lobby->firstError == 0) {
                    lobby->firstError = 6;
                }
                success = 0;
            }
            if (success != 0) {
                ((void *(*)(void *, s32, s32))func_0011D534)(message, 0, 0x30);
                *(s32 *)(message + 0x28) = 2;
                /* Translate the game language to the lobby locale. */
                switch (D_001A58C7[0]) {
                case 0:
                    *(s32 *)(message + 0x2C) = 2;
                    break;
                case 2:
                    *(s32 *)(message + 0x2C) = 8;
                    break;
                case 3:
                    *(s32 *)(message + 0x2C) = 7;
                    break;
                case 4:
                    *(s32 *)(message + 0x2C) = 6;
                    break;
                case 5:
                    *(s32 *)(message + 0x2C) = 5;
                    break;
                }
                connection->localePending = 1;
                lobby->pending = 1;
                lobby->startedAt = func_00130760(func_0012DCB0(), 0x24000);
                func_001961E8(func_0017F748(message, D_001980B0, 0));
                while (connection->localePending != 0) {
                    if (func_001961F8() != 0 || ((OpenSessionNetwork *)D_001A5CD0)->disconnected != 0) {
                        lobby->error = 0x51;
                        if (lobby->firstError == 0) {
                            lobby->firstError = 0x51;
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
                connection->localePending = 0;
            }
        }
    }
    return success;
}
/* localdecomp:end func_L39_006DC7C8 */

/* localdecomp:start func_L39_006DCAD0 */
typedef struct {
    u16 messageId;
    char _p02[0x30 - 0x02];
} CloseSessionRequest;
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
} CloseSessionLobby;
typedef struct {
    char _p0[0x9A];
    u8 closePending;
    char _p9B[0x9D - 0x9B];
    u8 connected;
    char _p9E[0xE8 - 0x9E];
    s32 closeStatus;
} CloseSessionState;
typedef struct {
    char _p0[0x2DC];
    s32 disconnected;
} CloseSessionNetwork;

s32 func_0019B710(void);
s32 func_0019B778(s32);
s32 func_001206F4(void *, s32);
s32 func_0012DCB0(void);
long func_00130760(s32, long);
s32 func_0017E3E8(void *, void *, s32);
void func_001961E8(s32);
s32 func_001961F8();
void func_00195410(void);
void func_00197E98(void);
s32 func_L39_006D8AD8(u8 *);
void func_L39_006D80F8(void *);
s32 func_L39_006DD340(void *);
extern void *D_001E2050_sda;
extern u16 D_L39_00249FA0[];
extern u8 D_001A5CD0[];

/* mp_session_close_session: (connection, resetLobby) End the session, disconnect an active
 * transport and optionally reset all lobby services. Return 1 on success, 0 on failure. */
s32 func_L39_006DCAD0(CloseSessionState *connection, s32 resetLobby) {
    CloseSessionRequest request;
    CloseSessionLobby *lobby;
    CloseSessionNetwork *network;
    s32 success;

    lobby = D_001E2050_sda;
    if (func_0019B710() != 0 && func_0019B778(1) != 0) {
        lobby->error = 7;
        if (lobby->firstError == 0) {
            lobby->firstError = 7;
        }
        return 0;
    }
    request.messageId = D_L39_00249FA0[0];
    func_001206F4((u8 *)&request + 0x15, lobby->connection);
    connection->closePending = 1;
    lobby->pending = 1;
    success = 1;
    lobby->startedAt = func_00130760(func_0012DCB0(), 0x24000);
    func_001961E8(func_0017E3E8(&request, func_00197E98, 0));
    network = (CloseSessionNetwork *)D_001A5CD0;
    while (connection->closePending != 0) {
        if (func_001961F8() != 0 || network->disconnected != 0) {
            lobby->error = 0x4C;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x4C;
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
    connection->closePending = 0;
    if (success != 0) {
        if (connection->closeStatus < 0) {
            lobby->error = 0x4C;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x4C;
            }
            success = 0;
        }
    }
    if (connection->connected != 0) {
        if (func_L39_006DD340(connection) == 0) {
            success = 0;
        }
    }
    if (resetLobby != 0) {
        func_L39_006D80F8(lobby);
    }
    return success;
}
/* localdecomp:end func_L39_006DCAD0 */

/* localdecomp:start func_L39_006DCC80 */
s32 func_0017DF20();
void func_001961E8(s32);
extern void *D_001E2050_sda;

/* mp_session_prepare: Run the transport setup shared by startup and session opening. Return 1
 * on success or 0 after recording error 0x4D. */
s32 func_L39_006DCC80(void) {
    s32 status;
    void *lobby;

    lobby = D_001E2050_sda;
    status = func_0017DF20();
    func_001961E8(status);
    if (status != 0) {
        *(s32 *)((u8 *)lobby + 0x10) = 0x4D;
        if ((*(s32 *)((u8 *)lobby + 0x14)) == 0) {
            *(s32 *)((u8 *)lobby + 0x14) = 0x4D;
        }
        return 0;
    }
    return 1;
}
/* localdecomp:end func_L39_006DCC80 */

/* localdecomp:start func_L39_006DCCE0 */
typedef struct { u32 words[7]; } CloseReplyBlock;
typedef struct { char pad[0x9a]; u8 closePending; char pad2[0x35]; CloseReplyBlock closeReply; } CloseReplyState;
typedef struct { char pad[0x1d]; u8 ignoreReplies; char pad2[0x2F]; CloseReplyState *connection; } CloseReplyLobby;
__asm__(".extern D_L39_0024D760, 16");
extern void *D_L39_0024D760;

/* from rac4-decomp's func_L00_007797B0 */
/* mp_session_close_reply: (reply) Cache the session close reply and clear its wait flag when
 * callbacks are enabled. */
void func_L39_006DCCE0(CloseReplyBlock *reply) {
    CloseReplyLobby *lobby = ((CloseReplyLobby *)D_L39_0024D760);
    CloseReplyState *connection = lobby->connection;
    if (!lobby->ignoreReplies) {
        connection->closePending = 0;
        connection->closeReply = *reply;
    }
}
/* localdecomp:end func_L39_006DCCE0 */

/* localdecomp:start func_L39_006DCD38 */
__asm__(".extern D_L39_0024D760, 16");
typedef struct { int words[12]; } OpenReplyBlock;
typedef struct { char pad[0x99]; unsigned char openPending; char pad2[6]; OpenReplyBlock openReply; } OpenReplyState;
typedef struct { char pad[0x1D]; unsigned char ignoreReplies; char pad2[0x32]; OpenReplyState *connection; } OpenReplyLobby;

/* from rac4-decomp's func_L00_00779808 */
/* mp_session_open_reply: (reply) Store the session open reply and wake the waiting connection. */
void func_L39_006DCD38(OpenReplyBlock *reply) {
    OpenReplyLobby *lobby = ((OpenReplyLobby *)D_L39_0024D760);
    OpenReplyState *connection = lobby->connection;
    if (!lobby->ignoreReplies) {
        connection->openPending = 0;
        connection->openReply = *reply;
    }
}
/* localdecomp:end func_L39_006DCD38 */

/* localdecomp:start func_L39_006DCDB8 */
typedef struct {
    u8 bytes[0x40];
} ConnectServerBlock;
typedef struct {
    char _p0[0x38];
    ConnectServerBlock key;
    char _p78[0xF0 - 0x78];
    s32 flags;
    void *onConnect;
    s32 callback1;
    s32 callback2;
} ConnectServerRecord;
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
} ConnectServerLobby;
typedef struct {
    char _p0[0x94];
    s32 port;
    u8 useKey;
    char _p99[0x9B - 0x99];
    u8 connecting;
    char _p9C[0x9D - 0x9C];
    u8 connected;
} ConnectServerRecord24;
typedef struct {
    char _p0[0x2DC];
    s32 disconnected;
} ConnectServerNetwork;

void func_0017F620(void *, s32, void *, s32, s32);
void func_00183B3C(void *);
void func_0011D534(void *, s32, s32);
s32 func_0017DFE0(void *, void *, s32);
void func_001961E8(s32);
s32 func_0012DCB0(void);
long func_00130760(s32, long);
s32 func_001961F8();
void func_00195410(void);
s32 func_L39_006D8AD8(u8 *);
void func_L39_006D8E80(void *);
void func_L39_006DD028(s32 arg0);
__asm__(".extern D_L39_0024D760, 16");
extern void *D_L39_0024D760;
extern u8 D_001A5CD0[];

/* mp_session_connect_server: (connection) Connect to the configured server, optionally
 * including the key. Allow four attempts. Return 1 when connected, otherwise 0. */
s32 func_L39_006DCDB8(ConnectServerRecord24 *connection) {
    ConnectServerRecord options;
    ConnectServerBlock key;
    s32 handle;
    ConnectServerLobby *lobby;
    s32 success;
    s32 attempt;

    lobby = D_L39_0024D760;
    func_0017F620(&options, 0, (u8 *)connection + 0x11, connection->port, 1);
    options.flags = 0xFF;
    options.onConnect = func_L39_006DD028;
    options.callback1 = 0;
    options.callback2 = 0;
    if (connection->useKey != 0) {
        func_00183B3C(&key);
    } else {
        func_0011D534(&key, 0, 0x40);
    }
    options.key = key;
    success = 1;
    attempt = 1;
    while (connection->connected == 0 && success != 0) {
        lobby->pumping = 1;
        func_00195410();
        lobby->pumping = 0;
        connection->connecting = 1;
        func_001961E8(func_0017DFE0(&options, &handle, 0));
        lobby->pending = 1;
        lobby->startedAt = func_00130760(func_0012DCB0(), 0x24000);
        while (connection->connecting != 0) {
            if (func_001961F8() != 0 || ((ConnectServerNetwork *)D_001A5CD0)->disconnected != 0) {
                lobby->error = 0x4E;
                if (lobby->firstError == 0) {
                    lobby->firstError = 0x4E;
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
        connection->connecting = 0;
        if (attempt++ >= 4) {
            break;
        }
    }
    if (success != 0) {
        if (connection->connected == 0) {
            lobby->error = 0x4E;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x4E;
            }
            success = 0;
        } else {
            lobby->error = 0;
            lobby->firstError = 0;
            success = 1;
            func_L39_006D8E80(lobby);
        }
    }
    return success;
}
/* localdecomp:end func_L39_006DCDB8 */

/* localdecomp:start func_L39_006DD028 */
__asm__(".extern D_L39_0024D760, 16");
extern void *D_L39_0024D760;
extern u8 D_001A5FB5[];

typedef struct { char pad[0x1D]; u8 ignoreReplies; char pad2[0x32]; u8 *connection; } ConnectedLobby;

/* mp_session_connected: (success) Mark the connection active and release the connect wait on a
 * successful notification. */
void func_L39_006DD028(s32 success) {
    ConnectedLobby *lobby = (ConnectedLobby *)D_L39_0024D760;
    u8 *connection = lobby->connection;
    if (!lobby->ignoreReplies && success) {
        D_001A5FB5[0] = 1;
        connection[0x9D] = 1;
        connection[0x9B] = 0;
    }
}
/* localdecomp:end func_L39_006DD028 */

/* localdecomp:start func_L39_006DD060 */
typedef struct { s32 words[39]; } ConnectWorldBlock;
typedef struct {
    ConnectWorldBlock data;
    char _p9C[0xF0 - 0x9C];
    s32 flags;
    void (*onConnect)(s32);
    void (*callback1)(void);
    void (*callback2)(void);
} ConnectWorldOptions;
typedef struct {
    char _p0[0x14];
    s32 mode;
    char _p18[0x20 - 0x18];
} ConnectWorldRecord;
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
} ConnectWorldLobby;
typedef struct {
    char _p0[0x9B];
    u8 connecting;
    char _p9C[0x9D - 0x9C];
    u8 connected;
} ConnectWorldRecord31;
__asm__(".extern D_L39_0024D760, 16");
extern void *D_L39_0024D760;
void func_0011D534(void *, s32, s32);
s32 func_0017DFE0(void *, void *, s32);
s32 func_0017E310(void *);
void func_L39_006D8E80(void *);
void func_L39_006DD028(s32);
void func_L39_006DD3C0(void);
void func_L39_006DD3C8(void);

/* mp_session_connect_world: (connection, info) Use the login or channel reply to connect, with
 * up to four attempts. Report presence on success. Return 1 on success, otherwise 0. */
s32 func_L39_006DD060(ConnectWorldRecord31 *connection, ConnectWorldBlock *info) {
    ConnectWorldLobby *lobby = (ConnectWorldLobby *)D_L39_0024D760;
    ConnectWorldOptions options;
    char handle[0x10];
    ConnectWorldRecord presence;
    CloseSessionNetwork *network;
    s32 success;
    s32 tries;

    lobby->pumping = 1;
    func_00195410();
    lobby->pumping = 0;
    func_0011D534(&options, 0, 0x100);
    options.data = *info;
    options.flags = 0xFF;
    options.onConnect = func_L39_006DD028;
    options.callback1 = func_L39_006DD3C0;
    options.callback2 = func_L39_006DD3C8;
    success = 1;
    tries = 1;
    while (connection->connected == 0) {
        connection->connecting = 1;
        network = (CloseSessionNetwork *)D_001A5CD0;
        lobby->pending = 1;
        lobby->startedAt = func_00130760(func_0012DCB0(), 0x24000);
        func_001961E8(func_0017DFE0(&options, handle, 0));
        while (connection->connecting != 0) {
            if (func_001961F8() != 0 || network->disconnected != 0) {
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
        connection->connecting = 0;
        /* Limit the connection handshake to four attempts. */
        if (tries++ >= 4) {
            break;
        }
    }
    if (success != 0) {
        if (connection->connected == 0) {
            lobby->error = 0x4F;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x4F;
            }
            success = 0;
        } else {
            lobby->error = 0;
            lobby->firstError = 0;
            func_L39_006D8E80(lobby);
        }
        if (success != 0) {
            func_001206F4(&presence, (s32)connection);
            presence.mode = 1;
            func_001961E8(func_0017E310(&presence));
            if (func_001961F8() != 0) {
                lobby->error = 4;
                if (lobby->firstError == 0) {
                    lobby->firstError = 4;
                }
                success = 0;
            }
        }
    }
    return success;
}
/* localdecomp:end func_L39_006DD060 */

/* localdecomp:start func_L39_006DD340 */
s32 func_0017E140();
s32 func_001961F8();
void func_001961E8(s32);
extern void *D_001E2050_sda;
extern u8 D_001A5FB5[];

/* mp_session_disconnect: (connection) Disconnect and clear both connected flags. Return 1 for
 * success or status -16, otherwise 0. */
s32 func_L39_006DD340(void *connection) {
    void *lobby;
    s32 status;

    lobby = D_001E2050_sda;
    status = func_0017E140();
    func_001961E8(status);
    status = func_001961F8();
    if (status != -0x10 && status != 0) {
        *(s32 *)((u8 *)lobby + 0x10) = 0x50;
        if (*(s32 *)((u8 *)lobby + 0x14) == 0) {
            *(s32 *)((u8 *)lobby + 0x14) = 0x50;
        }
        return 0;
    }
    D_001A5FB5[0] = 0;
    *(u8 *)((u8 *)connection + 0x9D) = 0;
    return 1;
}
/* localdecomp:end func_L39_006DD340 */

/* localdecomp:start func_L39_006DD3C0 */
/* mp_session_callback_1: Leave connection callback slot 1 with no additional processing. */
void func_L39_006DD3C0(void) {

}
/* localdecomp:end func_L39_006DD3C0 */

/* localdecomp:start func_L39_006DD3C8 */
/* mp_session_callback_2: Leave connection callback slot 2 with no additional processing. */
void func_L39_006DD3C8(void) {

}
/* localdecomp:end func_L39_006DD3C8 */

/* localdecomp:start func_L39_006DD3D0 */
typedef struct {
    char pad0[0x10];
    s32 error;
    s32 firstError;
    char pad18[0x38];
    u8 *connection;
} LocaleReplyLobby;

__asm__(".extern D_L39_0024D760, 16");

/* from rac4-decomp's func_L00_0077A320 */
/* mp_session_locale_reply: (reply) End the locale wait. Return zero on success or the previous
 * first error after recording a failed reply. */
s32 func_L39_006DD3D0(void *reply)
{
    LocaleReplyLobby *lobby = ((LocaleReplyLobby *)D_L39_0024D760);
    s32 status = *(s32 *)((u8 *)reply + 0x18);
    u8 *connection = lobby->connection;
    if (*(s32 *)((u8 *)reply + 0x18)) {
        status = lobby->firstError;
        lobby->error = 0x51;
        if (!status)
            lobby->firstError = 0x51;
    }
    connection[0x9c] = 0;
    return status;
}
/* localdecomp:end func_L39_006DD3D0 */

/* localdecomp:start func_L39_006DD400 */
typedef struct { s8 textPending; s8 pad1[0x5F]; s8 licencePending; s8 pad2[0x2EEB]; s8 secondaryPending; s8 p3[7]; s8 chatPending; s8 p4[7]; s8 securityPending; s8 p5[0x2B]; s8 active; s8 pending; s8 p6[2]; s32 startedAt; s32 revision; s32 current; } InitializeState;
/* mp_news_initialize: (service) Clear text, policy, chat and world query flags, invalidate news
 * pages and return the service. */
void *func_L39_006DD400(InitializeState *service) {
    service->textPending = 0;
    service->licencePending = 0;
    service->secondaryPending = 0;
    service->chatPending = 0;
    service->securityPending = 0;
    service->active = 0;
    service->pending = 0;
    service->startedAt = -1;
    service->revision = -1;
    service->current = -1;
    return service;
}
/* localdecomp:end func_L39_006DD400 */

/* localdecomp:start func_L39_006DD438 */
typedef struct { s8 textPending; s8 pad1[0x5F]; s8 licencePending; s8 pad2[0x2EEB]; s8 secondaryPending; s8 p3[7]; s8 chatPending; s8 p4[7]; s8 securityPending; s8 p5[0x2B]; s8 active; s8 pending; s8 p6[2]; s32 startedAt; s32 revision; s32 current; } ResetState;
/* mp_news_reset: (service) Drop pending requests, list timestamps and the selected page while
 * preserving list storage. */
void func_L39_006DD438(ResetState *service) {
service->textPending = 0;
service->licencePending = 0;
service->secondaryPending = 0;
service->chatPending = 0;
service->securityPending = 0;
service->pending = 0;
service->startedAt = -1;
service->revision = -1;
service->current = -1;
}
/* localdecomp:end func_L39_006DD438 */

/* localdecomp:start func_L39_006DD468 */
s32 func_L39_006E16A0(s32, s32, s32, s32);

/* mp_news_bytes: (base, capacity) Return storage for two pages of news records plus aligned
 * pointer arrays. */
s32 func_L39_006DD468(void *base, s32 capacity) {
    u32 end = (u32)base + func_L39_006E16A0((s32)base, capacity * 2, 0x40C, 4);
    u32 aligned;
    {
        u32 cursor = end;
        u32 alignment = 4;
        u32 remainder = cursor % alignment;
        if (remainder != 0) {
            cursor += alignment - remainder;
        }
        aligned = cursor;
    }
    end = aligned + capacity * 8;
    return end - (u32)base;
}
/* localdecomp:end func_L39_006DD468 */

/* localdecomp:start func_L39_006DD4D0 */
typedef struct {
    u8 *compare;
    s32 count;
    s32 entries;
} SetupPage;
typedef struct {
    char _p0[0x2F88];
    u8 active;
    u8 pending;
    char _p2F8A[0x2F98 - 0x2F8A];
    s32 capacity;
    SetupPage firstPage;
    SetupPage secondPage;
    s32 pool;
    s32 pointers;
} SetupState;
s32 func_L39_006E16A0(s32, s32, s32, s32);
void func_L39_006E1648(s32, s32, s32, s32);
void func_0011D534(void *, s32, s32);

/* mp_news_setup: (service, base, bytes, capacity) Set up a shared pool and a pair of pages for
 * announcements on first use. */
void func_L39_006DD4D0(s32 service, s32 base, s32 bytes, s32 capacity) {
    SetupState *news = (SetupState *)service;
    u32 cursor;
    s32 poolBytes;
    SetupPage *firstPage;
    SetupPage *secondPage;

    if (news->active == 0) {
        cursor = base;
        news->pending = 0;
        news->capacity = capacity;
        news->active = 1;
        poolBytes = func_L39_006E16A0(cursor, capacity * 2, 0x40C, 4);
        news->pool = ((s32 (*)(s32, s32, s32, s32))func_L39_006E1648)(cursor, poolBytes, 0x40C, 4);
        cursor += poolBytes;
        {
            u32 aligned = cursor;
            u32 alignment = 4;
            u32 remainder = aligned % alignment;
            if (remainder != 0) {
                aligned += alignment - remainder;
            }
            cursor = aligned;
        }
        news->pointers = cursor;
        func_0011D534((void *)cursor, 0, news->capacity * 8);
        firstPage = &news->firstPage;
        secondPage = &news->secondPage;
        firstPage->compare = 0;
        firstPage->entries = news->pointers;
        firstPage->count = 0;
        secondPage->compare = 0;
        secondPage->entries = news->capacity * 4 + news->pointers;
        secondPage->count = 0;
    }
}
/* localdecomp:end func_L39_006DD4D0 */

/* localdecomp:start func_L39_006DD5B8 */
extern u8 D_001B3331[];

/* mp_news_uppercase: (service, text) Convert lowercase bytes in the editable text to uppercase
 * in place using the character class table. */
void func_L39_006DD5B8(s32 service, u8 *text) {
    u8 *cursor = text;
    s32 character;
    s32 upper;
    if (*cursor != 0) {
        do {
            character = *cursor;
            upper = character;
            if (D_001B3331[character] & 2) {
                upper = character - 0x20;
            }
            *cursor = upper;
            cursor++;
        } while (*cursor != 0);
    }
}
/* localdecomp:end func_L39_006DD5B8 */

LINKER_REMNANT("asm/levels", func_L39_006DD600);

/* localdecomp:start func_L39_006DD608 */
typedef struct {
    u16 messageId;
    char _p02[0x28 - 0x02];
    s32 mode;
    u8 text[0x70 - 0x2C];
} CheckTextRequest;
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
} CheckTextLobby;
typedef struct {
    u8 pending;
    char _p1[0x5C - 0x1];
    s32 status;
} CheckTextState;
typedef struct {
    char _p0[0x2DC];
    s32 disconnected;
} CheckTextNetwork;

__asm__(".extern D_L39_0024D760, 16");
extern void *D_L39_0024D760;
extern u16 D_L39_0024A010[];
extern u8 D_001A5CD0[];
s32 func_001206F4(void *, s32);
s32 func_00120884(void *);
s32 func_0012DCB0(void);
long func_00130760(s32, long);
s32 func_0017E720(void *, void *, s32);
void func_001961E8(s32);
s32 func_001961F8();
void func_00195410(void);
void func_00197F10(void);
void func_L39_005958A0(void *, void *, s32);
s32 func_L39_006D8AD8(u8 *);

/* mp_news_check_text: (service, text, mode) Validate outgoing text through the lobby. Return 0
 * on transport failure, timeout or rejected text and 1 otherwise. */
s32 func_L39_006DD608(s32 service, void *text, s32 mode) {
    CheckTextRequest request;
    CheckTextState *news = (CheckTextState *)service;
    CheckTextLobby *lobby;
    u8 *encoded;

    request.messageId = D_L39_0024A010[0];
    lobby = (CheckTextLobby *)D_L39_0024D760;
    func_001206F4((u8 *)&request + 0x15, lobby->connection);
    encoded = request.text;
    request.mode = mode;
    func_L39_005958A0(encoded, text, func_00120884(text));
    news->pending = 1;
    lobby->pending = 1;
    lobby->startedAt = func_00130760(func_0012DCB0(), 0x24000);
    func_001961E8(func_0017E720(&request, func_00197F10, 0));
    while (news->pending != 0) {
        if (func_001961F8() != 0 || ((CheckTextNetwork *)D_001A5CD0)->disconnected != 0) {
            lobby->error = 0x52;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x52;
            }
            return 0;
        }
        lobby->pumping = 1;
        func_00195410();
        lobby->pumping = 0;
        if (func_L39_006D8AD8((u8 *)lobby) == 0) {
            return 0;
        }
    }
    lobby->pending = 0;
    if (news->status == -0x3C6) {
        lobby->error = 3;
        if (lobby->firstError == 0) {
            lobby->firstError = 3;
        }
        return 0;
    }
    if (news->status == -0x3C7) {
        lobby->error = 0x52;
        if (lobby->firstError == 0) {
            lobby->firstError = 0x52;
        }
        return 0;
    }
    return 1;
}
/* localdecomp:end func_L39_006DD608 */

/* localdecomp:start func_L39_006DD770 */
__asm__(".extern D_L39_0024D760, 16");
typedef struct {
    s32 words[0x5C / 4];
} TextReplyBlock;
typedef struct {
    u8 textPending;
    TextReplyBlock reply;
} TextReplyState;
typedef struct {
    char _p0[0x1D];
    u8 ignoreReplies;
    char _p1E[0x54 - 0x1E];
    TextReplyState *news;
} TextReplyLobby;

/* mp_news_text_reply: (reply) Store the text check result and end the wait unless callbacks are
 * suppressed. */
void func_L39_006DD770(TextReplyBlock *reply) {
    TextReplyLobby *lobby = (TextReplyLobby *)D_L39_0024D760;
    TextReplyState *news = lobby->news;

    if (lobby->ignoreReplies == 0) {
        news->textPending = 0;
        news->reply = *reply;
    }
}
/* localdecomp:end func_L39_006DD770 */

/* localdecomp:start func_L39_006DD860 */
typedef struct {
    u16 messageId;
    char _p02[0x28 - 0x02];
    s32 appId;
    char _p2C[0x40 - 0x2C];
} Request;
typedef struct {
    char _p0[0x10];
    s32 error;
    s32 firstError;
    char _p18[0x50 - 0x18];
    s32 connection;
} RequestLobby;
typedef struct {
    char _p0[0x2F89];
    u8 pending;
    u8 allNews;
    char _p2F8B;
    s32 startedAt;
} RequestRecord;

__asm__(".extern D_L39_0024D760, 16");
extern void *D_L39_0024D760;
extern u16 D_L39_0024A010[];
s32 func_0012DCB0(void);
long func_00130760(s32, long);
void func_001961E8(s32);
void func_0014B008(void *);
s32 func_0017F158(void *, void *, s32);
s32 func_0017F0D8(void *, void *, s32);
void func_00197F38(void);

/* mp_news_request: (service, all) Request all announcements when all is set or the normal feed
 * otherwise. Return 1 when sent, 0 on error. */
s32 func_L39_006DD860(void *service, s32 all) {
    RequestRecord *news = service;
    Request request;
    RequestLobby *lobby;
    s32 success;
    s32 sessionKey;

    lobby = D_L39_0024D760;
    sessionKey = lobby->connection;
    news->pending = 1;
    news->allNews = all;
    success = 1;
    if (all != 0) {
        request.messageId = D_L39_0024A010[0];
        func_001206F4((u8 *)&request + 0x15, sessionKey);
        request.appId = func_00183BDC();
        news->startedAt = func_00130760(func_0012DCB0(), 0x24000);
        func_0014B008((u8 *)&request + 0x30);
        func_001961E8(func_0017F158(&request, func_00197F38, 0));
    } else {
        request.messageId = D_L39_0024A010[0];
        func_001206F4((u8 *)&request + 0x15, sessionKey);
        request.appId = func_00183BDC();
        news->startedAt = func_00130760(func_0012DCB0(), 0x24000);
        func_0014B008((u8 *)&request + 0x34);
        func_001961E8(func_0017F0D8(&request, func_00197F38, 0));
    }
    if (func_001961F8() != 0) {
        lobby->error = 0x53;
        if (lobby->firstError == 0) {
            lobby->firstError = 0x53;
        }
        success = 0;
    }
    return success;
}
/* localdecomp:end func_L39_006DD860 */

/* localdecomp:start func_L39_006DD9B0 */
__asm__(".extern D_L39_0024D760, 16");
extern s32 func_00120B70(u8 *, u8 *, s32);
extern void func_L39_006DE688(u8 *);
extern void func_L39_005958F8(void *, void *, s32);
extern u8 D_L39_0024A018[];

typedef struct { s32 words[0x40C / 4]; } ReceiveBlock;
typedef struct {
    char _p0[0x18];
    s32 status;
    char _p1C[4];
    u8 text[0x3E8];
    char _p408[0x408 - 0x3E8 - 0x20];
    u8 endOfList;
} ReceiveReply;
typedef struct {
    s32 (*compare)(void *, void *);
    s32 count;
    void **entries;
} ReceivePage;
typedef struct {
    char _p0[0xC];
    s32 linkOffset;
    char _p10[8];
    s32 freeCount;
    void *head;
} ReceivePool;
typedef struct {
    char _p0[0x2F88];
    u8 active;
    u8 pending;
    char _p2F8A[2];
    s32 startedAt;
    s32 revision;
    s32 cur;
    s32 max;
    ReceivePage heaps[2];
    ReceivePool *pool;
} ReceiveNewsList;
typedef struct {
    char _p0[0x1D];
    u8 ignoreReplies;
    char _p1E[0x54 - 0x1E];
    ReceiveNewsList *news;
} ReceiveLobby;

/* mp_news_receive: (reply) Route specially prefixed messages to the settings parser. Decode
 * ordinary news into the incoming page and publish it on the last reply. */
void func_L39_006DD9B0(ReceiveReply *reply) {
    ReceiveLobby *lobby = (ReceiveLobby *)D_L39_0024D760;
    ReceiveNewsList *news = lobby->news;
    ReceivePage *heap;
    ReceivePage *old;
    s32 pageIndex;
    s32 i;
    s32 k;
    s32 oldIndex;
    s32 j;
    s32 child;
    s32 parent;
    s32 right;
    s32 got;
    void *node;
    void *top;
    void *swap;
    ReceivePool *pool;

    if (news->active == 0) {
        return;
    }
    if (lobby->ignoreReplies != 0) {
        return;
    }
    pageIndex = news->cur == 0;
    heap = &news->heaps[pageIndex];
    if (reply->status == 0) {
        if ((u32)func_00120884(reply->text) >= 0x1A && func_00120B70(reply->text, D_L39_0024A018, 0x19) == 0) {
            /* Configuration announcements are consumed here instead of displayed as news. */
            func_L39_006DE688(reply->text);
        } else {
            if (heap->count < news->max) {
                pool = news->pool;
                node = pool->head;
                if (pool->head != 0) {
                    pool->head = *(void **)((u8 *)node + pool->linkOffset);
                    pool->freeCount--;
                }
                got = node != 0;
                if (got) {
                    *(ReceiveBlock *)node = *(ReceiveBlock *)reply;
                    i = func_00120884(reply->text);
                    if (i >= 1000) {
                        i = 999;
                    }
                    func_L39_005958F8(((ReceiveReply *)node)->text, reply->text, i);
                    i = heap->count++;
                    heap->entries[i] = node;
                    if (heap->compare != 0) {
                        parent = i / 2;
                        while (i > 0 && (u8)heap->compare(heap->entries[parent], heap->entries[i])) {
                            swap = heap->entries[parent];
                            heap->entries[parent] = heap->entries[i];
                            heap->entries[i] = swap;
                            i = parent;
                        }
                    }
                }
            }
        }
    }
    /* Keep the old list visible until the final announcement. */
    if (reply->endOfList == 0) {
        return;
    }
    if (heap->compare != 0 && heap->count >= 2) {
        for (k = heap->count - 1; k > 0; k--) {
            swap = heap->entries[k];
            heap->entries[k] = heap->entries[0];
            heap->entries[0] = swap;
            if (heap->compare != 0) {
                j = k;
                top = heap->entries[j];
                child = j * 2 + 1;
                if (child < 0) do {
                    right = child + 1;
                    if (right < 0) {
                        if ((u8)heap->compare(heap->entries[child], heap->entries[right])) {
                            child = right;
                        }
                        if (heap->compare(top, heap->entries[child]) == 0) {
                            break;
                        }
                        heap->entries[j] = heap->entries[child];
                        j = child;
                        child = j * 2 + 1;
                    }
                } while (child < 0);
                heap->entries[j] = top;
            }
        }
    }
    old = 0;
    if (news->cur >= 0) {
        old = &news->heaps[news->cur];
    }
    if (old != 0) {
        for (oldIndex = 0; oldIndex < old->count; oldIndex++) {
            ReceivePool *oldPool = news->pool;
            void *oldEntry = old->entries[oldIndex];
            *(void **)((u8 *)oldEntry + oldPool->linkOffset) = oldPool->head;
            oldPool->head = oldEntry;
            oldPool->freeCount++;
        }
        old->count = 0;
    }
    news->cur = pageIndex;
    news->revision = news->startedAt;
    news->pending = 0;
}
/* localdecomp:end func_L39_006DD9B0 */

/* localdecomp:start func_L39_006DDDE8 */
__asm__(".extern D_L39_0024D760, 16");
typedef struct { char pad[0x60]; char licencePending; char pad2[0xb]; char firstCharacter; } ClearLicenceState;
typedef struct { char pad[0x54]; ClearLicenceState *news; } ClearLicenceLobby;

/* from rac4-decomp's func_L00_0077C368 */
/* mp_news_clear_licence: Clear the licence wait flag and the first byte of the assembled text. */
void func_L39_006DDDE8(void) {
    ClearLicenceState *news = ((ClearLicenceLobby *)D_L39_0024D760)->news;
    news->licencePending = 0;
    news->firstCharacter = 0;
}
/* localdecomp:end func_L39_006DDDE8 */

/* localdecomp:start func_L39_006DDE00 */
typedef struct {
    u16 messageId;
    char _p02[0x28 - 0x02];
    s32 policyType;
    char _p2C[0x30 - 0x2C];
} GetLicenceRequest;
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
} GetLicenceLobby;
typedef struct {
    char _p0[0x60];
    u8 licencePending;
    char _p61[0x64 - 0x61];
    s32 status;
    s32 length;
    u8 text[4];
} GetLicenceState;
typedef struct {
    char _p0[0x2DC];
    s32 disconnected;
} GetLicenceNetwork;

__asm__(".extern D_L39_0024D760, 16");
extern void *D_L39_0024D760;
extern u16 D_L39_0024A010[];
extern u8 D_001A5CD0[];
s32 func_001206F4(void *, s32);
s32 func_0012DCB0(void);
long func_00130760(s32, long);
s32 func_0017EF30(void *, void *, s32);
void func_001961E8(s32);
s32 func_001961F8();
void func_00195410(void);
void func_00197F60(void);
s32 func_L39_006D8AD8(u8 *);

/* mp_news_get_licence: (service, policyType) Wait for all parts of a policy document. Return
 * the assembled text or null on failure. */
void *func_L39_006DDE00(GetLicenceState *service, s32 policyType) {
    GetLicenceRequest request;
    GetLicenceLobby *lobby;
    GetLicenceNetwork *network;
    s32 success;
    s32 sessionKey;
    void *text;

    lobby = (GetLicenceLobby *)D_L39_0024D760;
    sessionKey = lobby->connection;
    request.messageId = D_L39_0024A010[0];
    func_001206F4((u8 *)&request + 0x15, sessionKey);
    request.policyType = policyType;
    service->licencePending = 1;
    service->length = 0;
    lobby->pending = 1;
    success = 1;
    lobby->startedAt = func_00130760(func_0012DCB0(), 0x24000);
    func_001961E8(func_0017EF30(&request, func_00197F60, 0));
    network = (GetLicenceNetwork *)D_001A5CD0;
    while (service->licencePending != 0) {
        if (func_001961F8() != 0 || network->disconnected != 0) {
            lobby->error = 0x54;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x54;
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
    service->licencePending = 0;
    text = 0;
    if (success != 0) {
        if (service->status == -0x3DD) {
            lobby->error = 0x55;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x55;
            }
            success = 0;
        } else if (service->status != 0) {
            lobby->error = 0x54;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x54;
            }
            success = 0;
        }
        text = success != 0 ? service->text : 0;
    }
    return text;
}
/* localdecomp:end func_L39_006DDE00 */

/* localdecomp:start func_L39_006DDF78 */
__asm__(".extern D_L39_0024D760, 16");
typedef struct { char pad[0x60]; char pending; char pad2[3]; s32 status; s32 len; char text[1]; } LicencePartState;
typedef struct { char pad[0x54]; LicencePartState *news; } LicencePartLobby;
typedef struct { char pad[0x18]; s32 status; char text[0x100]; u8 end; } LicencePartReply;
extern void *D_L39_0024D760;
void func_L39_005958F8(void *, void *, s32);
s32 func_00120884(void *);

/* mp_news_licence_part: (reply) Append a decoded licence fragment. Clear the wait after the
 * final fragment or clear the text on error. */
void func_L39_006DDF78(LicencePartReply *reply) {
    s32 status = reply->status;
    LicencePartState *news = ((LicencePartLobby *)D_L39_0024D760)->news;
    news->status = status;
    if (status != 0) {
        news->text[0] = 0;
    } else {
        func_L39_005958F8(&news->text[news->len], reply->text, 0x100);
        if (reply->end == 0) {
            news->len += func_00120884(reply->text);
            return;
        }
    }
    news->pending = 0;
}
/* localdecomp:end func_L39_006DDF78 */

/* localdecomp:start func_L39_006DE010 */
__asm__(".extern D_L39_0024D760, 16");
typedef struct { char pad[0x2f4c]; char pending; char pad2[3]; int status; } ReceiveSlot72State;
typedef struct { char pad[0x54]; ReceiveSlot72State *news; } ReceiveSlot72Lobby;

/* from rac4-decomp's func_L00_00766C00 */
/* mp_news_receive_slot_72: (reply) Save the status for notification slot 72 and clear its
 * pending byte at 0x2F4C. */
void func_L39_006DE010(char *reply) {
    ReceiveSlot72State *news = ((ReceiveSlot72Lobby *)D_L39_0024D760)->news;
    news->pending = 0;
    news->status = *(int *)(reply + 0x18);
}
/* localdecomp:end func_L39_006DE010 */

/* localdecomp:start func_L39_006DE030 */
typedef struct {
    u16 messageId;
    char _p02[0x28 - 0x02];
    s32 mode;
    char _p2C[0x30 - 0x2C];
} ChatModeZeroRequest;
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
} ChatModeZeroLobby;
typedef struct {
    char _p0[0x2F54];
    u8 chatPending;
    char _p2F55[0x2F58 - 0x2F55];
    u32 chatStatus;
} ChatModeZeroState;

s32 func_0017F590(void *, void *, s32);
void func_00197EC0(void);
extern u16 D_L39_0024A010[];
__asm__(".extern D_L39_0024D760, 16");
extern void *D_L39_0024D760;

/* mp_news_chat_mode_zero: (service) Send chat toggle 0 during login and wait for a reply.
 * Return 1 for a completed request with status below 2, otherwise 0. */
s32 func_L39_006DE030(ChatModeZeroState *service) {
    ChatModeZeroRequest request;
    ChatModeZeroLobby *lobby;
    CloseSessionNetwork *network;
    s32 success;
    s32 sessionKey;

    lobby = D_L39_0024D760;
    sessionKey = lobby->connection;
    request.messageId = D_L39_0024A010[0];
    func_001206F4((u8 *)&request + 0x15, sessionKey);
    request.mode = 0;
    service->chatPending = 1;
    lobby->pending = 1;
    success = 1;
    lobby->startedAt = func_00130760(func_0012DCB0(), 0x24000);
    func_001961E8(func_0017F590(&request, func_00197EC0, 0));
    network = (CloseSessionNetwork *)D_001A5CD0;
    while (service->chatPending != 0) {
        if (func_001961F8() != 0 || network->disconnected != 0) {
            lobby->error = 0x57;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x57;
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
    service->chatPending = 0;
    if (success != 0) {
        if (service->chatStatus >= 2) {
            lobby->error = 0x57;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x57;
            }
            success = 0;
        }
    }
    return success;
}
/* localdecomp:end func_L39_006DE030 */

/* localdecomp:start func_L39_006DE180 */
typedef struct {
    u16 messageId;
    char _p02[0x28 - 0x02];
    s32 mode;
    char _p2C[0x30 - 0x2C];
} ChatModeOneRequest;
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
} ChatModeOneLobby;
typedef struct {
    char _p0[0x2F54];
    u8 chatPending;
    char _p2F55[0x2F58 - 0x2F55];
    u32 chatStatus;
} ChatModeOneState;

s32 func_0017F590(void *, void *, s32);
void func_00197EC0(void);
extern u16 D_L39_0024A010[];
__asm__(".extern D_L39_0024D760, 16");
extern void *D_L39_0024D760;

/* mp_news_chat_mode_one: (service) Send chat toggle 1 when leaving a session. Return 1 for a
 * completed request with status below 2, otherwise 0. */
s32 func_L39_006DE180(ChatModeOneState *service) {
    ChatModeOneRequest request;
    ChatModeOneLobby *lobby;
    CloseSessionNetwork *network;
    s32 success;
    s32 sessionKey;

    lobby = D_L39_0024D760;
    sessionKey = lobby->connection;
    request.messageId = D_L39_0024A010[0];
    func_001206F4((u8 *)&request + 0x15, sessionKey);
    request.mode = 1;
    service->chatPending = 1;
    lobby->pending = 1;
    success = 1;
    lobby->startedAt = func_00130760(func_0012DCB0(), 0x24000);
    func_001961E8(func_0017F590(&request, func_00197EC0, 0));
    network = (CloseSessionNetwork *)D_001A5CD0;
    while (service->chatPending != 0) {
        if (func_001961F8() != 0 || network->disconnected != 0) {
            lobby->error = 0x58;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x58;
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
    service->chatPending = 0;
    if (success != 0) {
        if (service->chatStatus >= 2) {
            lobby->error = 0x58;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x58;
            }
            success = 0;
        }
    }
    return success;
}
/* localdecomp:end func_L39_006DE180 */

/* localdecomp:start func_L39_006DE2D0 */
__asm__(".extern D_L39_0024D760, 16");

/* from rac4-decomp's func_L00_0077C700 */
/* mp_news_chat_reply: (reply) Release the chat toggle wait and save the server status for
 * either mode. */
void func_L39_006DE2D0(void *reply) {
    void *news;
    news = (*(void **)((u8 *)D_L39_0024D760 + 0x54));
    (*(s8 *)((u8 *)(news) + 0x2f54)) = 0;
    (*(s32 *)((u8 *)(news) + 0x2f58)) = (s32) (*(s32 *)((u8 *)(reply) + 0x18));
}
/* localdecomp:end func_L39_006DE2D0 */

/* localdecomp:start func_L39_006DE2F0 */
s32 func_12DCB0(void *);
long func_130760(void *, long);
s32 func_L39_006DD860(void *, s32);

/* mp_news_retry: (service) Retry an expired announcement request with its original feed
 * selection. Return 0 for a retry, 1 otherwise. */
s32 func_L39_006DE2F0(void *service) {
    s32 result = 1;
    s32 now;

    if (*(u8 *)((u8 *)service + 0x2F88) != 0) {
        if (*(u8 *)((u8 *)service + 0x2F89) != 0) {
            s32 ticks = func_12DCB0(service);

            now = func_130760((void *)ticks, 0x24000);
            if ((now - *(s32 *)((u8 *)service + 0x2F8C)) >= 0x3A99) {
                *(u8 *)((u8 *)service + 0x2F89) = 0;
                result = 0;
                func_L39_006DD860(service, *(u8 *)((u8 *)service + 0x2F8A));
            }
        }
    }
    return result;
}
/* localdecomp:end func_L39_006DE2F0 */

/* localdecomp:start func_L39_006DE380 */
typedef struct {
    u16 messageId;
    char _p02[0x28 - 0x02];
    s32 worldId;
    s32 appType;
} WorldSecurityRequest;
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
} WorldSecurityLobby;
typedef struct {
    char _p0[0x2F5C];
    u8 securityPending;
    char _p2F5D[0x2F60 - 0x2F5D];
    u8 reply[0x18];
    s32 status;
} WorldSecurityState;
typedef struct {
    char _p0[0x2DC];
    s32 disconnected;
} WorldSecurityNetwork;

__asm__(".extern D_L39_0024D760, 16");
extern void *D_L39_0024D760;
extern u16 D_L39_0024A010[];
extern u8 D_001A5CD0[];
s32 func_001206F4(void *, s32);
s32 func_0012DCB0(void);
long func_00130760(s32, long);
s32 func_0017F3E0(void *, void *, s32);
void func_001961E8(s32);
s32 func_001961F8();
void func_00195410(void);
void func_00197EE8(void);
s32 func_L39_006D8AD8(u8 *);

/* mp_news_world_security: (service, appType, worldId) Query the security settings of a game or
 * channel. Return the reply pointer on success, null otherwise. */
void *func_L39_006DE380(WorldSecurityState *service, s32 appType, s32 worldId) {
    WorldSecurityRequest request;
    WorldSecurityLobby *lobby;
    WorldSecurityNetwork *network;
    s32 success;
    s32 sessionKey;

    lobby = (WorldSecurityLobby *)D_L39_0024D760;
    sessionKey = lobby->connection;
    request.messageId = D_L39_0024A010[0];
    func_001206F4((u8 *)&request + 0x15, sessionKey);
    request.worldId = worldId;
    request.appType = appType;
    service->securityPending = 1;
    lobby->pending = 1;
    success = 1;
    lobby->startedAt = func_00130760(func_0012DCB0(), 0x24000);
    func_001961E8(func_0017F3E0(&request, func_00197EE8, 0));
    network = (WorldSecurityNetwork *)D_001A5CD0;
    while (service->securityPending != 0) {
        if (func_001961F8() != 0 || network->disconnected != 0) {
            lobby->error = 0x59;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x59;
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
    service->securityPending = 0;
    if (success != 0) {
        if (service->status != 0) {
            lobby->error = 0x59;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x59;
            }
            success = 0;
        }
    }
    return success != 0 ? service->reply : 0;
}
/* localdecomp:end func_L39_006DE380 */

/* localdecomp:start func_L39_006DE4E0 */
__asm__(".extern D_L39_0024D760, 16");
typedef struct { unsigned long words[5]; } __attribute__((packed)) SecurityReplyBlock;

/* from rac4-decomp's func_L00_0077C7B0 */
/* mp_news_security_reply: (reply) Copy the world security reply and clear its wait flag. */
void func_L39_006DE4E0(SecurityReplyBlock *reply) {
    unsigned char *news = *(unsigned char **)((unsigned char *)D_L39_0024D760 + 0x54);
    news[0x2F5C] = 0;
    *(SecurityReplyBlock *)(news + 0x2F60) = *reply;
}
/* localdecomp:end func_L39_006DE4E0 */

/* localdecomp:start func_L39_006DE548 */
typedef struct {
    char _p0[0x1C];
    s32 accountId;
} LobbyRelationshipRecord;

typedef struct {
    s32 compare;
    s32 count;
    LobbyRelationshipRecord **entries;
} LobbyRelationshipPage;

typedef struct {
    char _p0[0x3B4];
    u8 membersActive;
    char _p3B5[0x3B8 - 0x3B5];
    s32 currentPage;
    char _p3BC[0x3CC - 0x3BC];
    LobbyRelationshipPage pages[1];
} LobbyRelationshipRecord77;

typedef struct {
    u8 active;
    char _p1[0x4 - 0x1];
    s32 currentPage;
    char _p8[0x28 - 0x8];
    LobbyRelationshipPage pages[1];
} LobbyRelationshipRecord78;

typedef struct {
    char _p0[0x30];
    s32 *account;
    LobbyRelationshipRecord78 *buddies;
    LobbyRelationshipRecord77 *clans;
} LobbyRelationshipLobby;

__asm__(".extern D_L39_0024D760, 16");
extern void *D_L39_0024D760;

/* mp_lobby_relationship: (accountId) Return bit 1 for a clan member and bit 0 for a buddy. Both
 * bits are set for a shared match or an otherwise unmatched local account. */
s32 func_L39_006DE548(s32 accountId) {
    LobbyRelationshipLobby *lobby = (LobbyRelationshipLobby *)D_L39_0024D760;
    s32 *self = lobby->account;
    LobbyRelationshipRecord78 *buddies = lobby->buddies;
    LobbyRelationshipRecord77 *clans = lobby->clans;
    LobbyRelationshipPage *members;
    LobbyRelationshipPage *buddyPage;
    s32 memberFound;
    s32 buddyFound;
    s32 i;
    s8 inClan;
    s8 isBuddy;
    s32 result;

    memberFound = 0;
    members = 0;
    if (clans->membersActive != 0 && clans->currentPage >= 0) {
        members = &clans->pages[clans->currentPage];
    }
    if (members != 0) {
        for (i = 0; i < members->count; i++) {
            if (members->entries[i]->accountId == accountId) {
                memberFound = 1;
                break;
            }
        }
    }
    inClan = memberFound;
    buddyFound = 0;
    buddyPage = 0;
    if (buddies->active != 0 && buddies->currentPage >= 0) {
        buddyPage = &buddies->pages[buddies->currentPage];
    }
    if (buddyPage != 0) {
        for (i = 0; i < buddyPage->count; i++) {
            if (buddyPage->entries[i]->accountId == accountId) {
                buddyFound = 1;
                break;
            }
        }
    }
    isBuddy = buddyFound;
    if (inClan && isBuddy) {
        result = 3;
    } else if (inClan) {
        result = 2;
    } else if (isBuddy) {
        result = 1;
    } else if (accountId == *self) {
        result = 3;
    } else {
        result = 0;
    }
    return result;
}
/* localdecomp:end func_L39_006DE548 */

/* localdecomp:start func_L39_006DE688 */
void func_L39_006DE8D8(s32 arg0, s32 arg1);

/* mp_news_parse_settings: (text) Skip the 25-byte marker, parse bounded key and value strings
 * from each line and apply them to lobby settings. */
void func_L39_006DE688(u8 *text) {
    u8 key[0x100];
    u8 value[0x100];
    u8 *cursor;
    u8 *separator;
    s32 keyLength;
    s32 valueLength;

    cursor = text + 0x19;
    separator = cursor;
    do {
        keyLength = 0;
        while (cursor - text < 1000 && (*cursor == ' ' || *cursor == '\n' || *cursor == '\t')) {
            cursor++;
        }
        for (; separator - text < 1000 && *separator != 0; separator++) {
            if (*separator == '=' || *separator == ' ' || *separator == '\t') {
                keyLength = separator - cursor;
                if (keyLength >= 0x100) {
                    keyLength = 0xFF;
                }
                func_L39_005958F8(key, cursor, keyLength);
                key[keyLength] = 0;
                while (separator - text < 1000 && (*separator == ' ' || *separator == '=' || *separator == '\t')) {
                    separator++;
                }
                cursor = separator;
                break;
            }
        }
        if (keyLength == 0) {
            return;
        }
        valueLength = 0;
        for (; cursor - text < 1000 && *cursor != 0; cursor++) {
            if (*cursor == '\n' || cursor - text == 999) {
                valueLength = cursor - separator;
                if (valueLength >= 0x100) {
                    valueLength = 0xFF;
                }
                func_L39_005958F8(value, separator, valueLength);
                value[valueLength] = 0;
                func_L39_006DE8D8((s32)key, (s32)value);
                while (cursor - text < 1000 && (*cursor == ' ' || *cursor == '\n')) {
                    cursor++;
                }
                separator = cursor;
                break;
            }
        }
    } while (valueLength != 0);
}
/* localdecomp:end func_L39_006DE688 */

/* localdecomp:start func_L39_006DE8D8 */
s32 func_001205B0(s32, s32);
s32 func_L39_0057D548(s32, s32);
void func_L39_00672470(s32, s32);
s32 func_L39_006E1478(s32, s32);
extern u8 D_L39_0024A038[];

/* mp_news_apply_setting: (key, value) Skip the reserved key and offer the setting to each
 * handler until one accepts it. */
void func_L39_006DE8D8(s32 key, s32 value) {
    if ((func_001205B0(key, (s32) D_L39_0024A038) != 0) && (func_L39_006E1478(key, value) == 0) && (func_L39_0057D548(key, value) == 0)) {
        func_L39_00672470(key, value);
    }
}
/* localdecomp:end func_L39_006DE8D8 */

/* localdecomp:start func_L39_006DE948 */
__asm__(".extern D_L39_0024D760, 16");
extern void *D_L39_0024D760;

typedef struct { s32 words[0xAC / 4]; } ReceiveSlot73Block;
typedef struct { char pad[0x54]; u8 *news; } ReceiveSlot73Lobby;

/* mp_news_receive_slot_73: (reply) Retain the complete reply and its field at 0xAC, then
 * release the slot 73 wait. */
void func_L39_006DE948(ReceiveSlot73Block *reply) {
    u8 *service = ((ReceiveSlot73Lobby *)D_L39_0024D760)->news;
    service[0x2FBC] = 0;
    *(s32 *)(service + 0x2FC0) = *(s32 *)((u8 *)reply + 0xAC);
    *(ReceiveSlot73Block *)(service + 0x2FF0) = *reply;
}
/* localdecomp:end func_L39_006DE948 */

/* localdecomp:start func_L39_006DEA18 */
__asm__(".extern D_L39_0024D760, 16");
extern void *D_L39_0024D760;

typedef struct { char pad[0x54]; u8 *news; } ReceiveSlot74Lobby;

/* mp_news_receive_slot_74: (reply) Store the transfer status and clear the slot 74 wait on a
 * final part or error. */
void func_L39_006DEA18(void *reply) {
    u8 *part = (u8 *)reply;
    u8 *service = ((ReceiveSlot74Lobby *)D_L39_0024D760)->news;
    *(s32 *)(service + 0x2FD4) = *(s32 *)(part + 0x1E0);
    if (*(s32 *)(part + 0x1DC) == 3 || *(s32 *)(part + 0x1E0) != 0) {
        service[0x2FD0] = 0;
    }
}
/* localdecomp:end func_L39_006DEA18 */

/* localdecomp:start func_L39_006DEA58 */
typedef struct {
    u8 pad0[0x2FD8];
    s8 pending;
    u8 pad1[3];
    s32 result;
} ReceiveSlot75State;
typedef struct {
    u8 pad0[0xAC];
    s32 result;
} ReceiveSlot75Record;
typedef struct {
    u8 pad0[0x54];
    ReceiveSlot75State *news;
} ReceiveSlot75Lobby;
__asm__(".extern D_L39_0024D760, 16");

/* from rac4-decomp's func_L00_00766C00 */
/* mp_news_receive_slot_75: (reply) Store the result at offset 0xAC and end the slot 75 wait. */
void func_L39_006DEA58(ReceiveSlot75Record *reply) {
    ReceiveSlot75State *service = ((ReceiveSlot75Lobby *)D_L39_0024D760)->news;
    service->pending = 0;
    service->result = reply->result;
}
/* localdecomp:end func_L39_006DEA58 */

/* localdecomp:start func_L39_006DEA78 */
__asm__(".extern D_L39_0024D760, 16");
extern void *D_L39_0024D760;

typedef struct { char pad[0x54]; void *news; } ReceiveSlot79Lobby;

/* mp_news_receive_slot_79: (reply) Save the two reply fields at 0x1C0 and 0x98 and clear the
 * pending flag for slot 79. */
void func_L39_006DEA78(void *reply) {
    ReceiveSlot79Lobby *lobby = (ReceiveSlot79Lobby *)D_L39_0024D760;
    u8 *service = lobby->news;
    *(u8 *)(service + 0x2FC4) = 0;
    *(s32 *)(service + 0x2FC8) = *(s32 *)((u8 *)reply + 0x1C0);
    *(s32 *)(service + 0x2FCC) = *(s32 *)((u8 *)reply + 0x98);
}
/* localdecomp:end func_L39_006DEA78 */

/* localdecomp:start func_L39_006DEAA0 */
typedef struct {
    u8 pad0[0x2fe0];
    s8 pending;
    u8 pad1[0x2fe4 - 0x2fe0 - 1];
    s32 result;
} ReceiveSlot80State;
typedef struct {
    s32 result;
} ReceiveSlot80Record;
typedef struct {
    u8 pad0[0x54];
    ReceiveSlot80State *news;
} ReceiveSlot80Lobby;
__asm__(".extern D_L39_0024D760, 16");

/* from rac4-decomp's func_L00_00766C00 */
/* mp_news_receive_slot_80: (reply) Copy the first result word and clear the pending flag for
 * callback 80. */
void func_L39_006DEAA0(ReceiveSlot80Record *reply) {
    ReceiveSlot80State *service = ((ReceiveSlot80Lobby *)D_L39_0024D760)->news;
    service->pending = 0;
    service->result = reply->result;
}
/* localdecomp:end func_L39_006DEAA0 */

/* localdecomp:start func_L39_006DEAC0 */
__asm__(".extern D_L39_0024D760, 16");
extern void *D_L39_0024D760;
typedef struct { char pad[0x54]; u8 *news; } ReceiveTransferLobby;

/* mp_news_receive_transfer: (part) Append bytes from a circular 0x1D0-byte payload, counting
 * bytes beyond capacity. Release the wait on part type 3 or a nonzero status. */
void func_L39_006DEAC0(u8 *part) {
    u8 *service = ((ReceiveTransferLobby *)D_L39_0024D760)->news;
    s32 i;
    *(s32 *)(service + 0x2FEC) = *(s32 *)(part + 0x1E0);
    /* The count measures received bytes even when the destination is full. */
    for (i = 0; i < *(s32 *)(part + 0x1D4); i++) {
        if (*(s32 *)(service + 0x30A0) < *(s32 *)(service + 0x30A4)) {
            (*(u8 **)(service + 0x309C))[*(s32 *)(service + 0x30A0)] = part[(*(s32 *)(part + 0x1D0) + i) % 0x1D0];
        }
        *(s32 *)(service + 0x30A0) += 1;
    }
    if (*(s32 *)(part + 0x1DC) == 3 || *(s32 *)(part + 0x1E0) != 0) {
        service[0x2FE8] = 0;
    }
}
/* localdecomp:end func_L39_006DEAC0 */

/* localdecomp:start func_L39_006DEB68 */
typedef struct {
    char _p0[0x120];
    s32 teams[8];
    s16 combat[8][2];
    u8 objectives[16];
    u8 captures[8];
    u8 returns[8];
    f32 contribution[8];
    char _p1A0[0x1A8 - 0x1A0];
    s32 winner;
    s32 target;
    char _p1B0[0x80C - 0x1B0];
    s32 mode;
} PerformanceMatch;
extern PerformanceMatch D_001FD7E8_006DEB68;
typedef struct {
    f32 weights[7][3];
    f32 maxKills[3];
    f32 maxDeaths[3];
    f32 maxObjectives[3];
    f32 maxContribution[3];
    f32 maxReturns;
    char _p88[0xD8 - 0x88];
    f32 scale;
} PerformanceSettings;
extern PerformanceSettings D_001A6950_006DEB68;
s32 func_00197550(s32);

/* mp_skill_performance: (slot) Return the scaled performance score from the result and six
 * clamped match statistics using the weights for this game mode. */
f32 func_L39_006DEB68(s32 slot) {
    s32 mode = func_00197550(D_001FD7E8_006DEB68.mode);
    f32 score = 0.0f;
    f32 win = 0.0f;
    f32 kills = D_001FD7E8_006DEB68.combat[slot][0];
    f32 deaths = D_001FD7E8_006DEB68.combat[slot][1];
    f32 contribution = D_001FD7E8_006DEB68.contribution[slot];
    f32 objectiveCount = D_001FD7E8_006DEB68.objectives[slot];
    f32 captures = D_001FD7E8_006DEB68.captures[slot];
    f32 returns = D_001FD7E8_006DEB68.returns[slot];
    f32 teamTotal;
    s32 target;

    if (D_001A6950_006DEB68.maxKills[mode] < kills) kills = D_001A6950_006DEB68.maxKills[mode];
    if (kills < 0.0f) kills = 0.0f;
    if (D_001A6950_006DEB68.maxDeaths[mode] < deaths) deaths = D_001A6950_006DEB68.maxDeaths[mode];
    if (deaths < 0.0f) deaths = 0.0f;
    if (D_001A6950_006DEB68.maxContribution[mode] < contribution) contribution = D_001A6950_006DEB68.maxContribution[mode];
    if (contribution < 0.0f) contribution = 0.0f;
    if (D_001A6950_006DEB68.maxObjectives[mode] < objectiveCount) objectiveCount = D_001A6950_006DEB68.maxObjectives[mode];
    if (objectiveCount < 0.0f) objectiveCount = 0.0f;
    target = D_001FD7E8_006DEB68.target;
    teamTotal = target;
    if (teamTotal < captures) captures = teamTotal;
    if (captures < 0.0f) captures = 0.0f;
    if (D_001A6950_006DEB68.maxReturns < returns) returns = D_001A6950_006DEB68.maxReturns;
    if (returns < 0.0f) returns = 0.0f;
    if (D_001FD7E8_006DEB68.winner == D_001FD7E8_006DEB68.teams[slot]) win = 1.0f;
    contribution /= D_001A6950_006DEB68.maxContribution[mode];
    objectiveCount /= D_001A6950_006DEB68.maxObjectives[mode];
    kills /= D_001A6950_006DEB68.maxKills[mode];
    deaths /= D_001A6950_006DEB68.maxDeaths[mode];
    if (target > 0) captures /= teamTotal;
    returns /= D_001A6950_006DEB68.maxReturns;
    score = D_001A6950_006DEB68.scale * (D_001A6950_006DEB68.weights[0][mode] * win + D_001A6950_006DEB68.weights[1][mode] * kills
        + D_001A6950_006DEB68.weights[2][mode] * deaths + D_001A6950_006DEB68.weights[3][mode] * contribution + D_001A6950_006DEB68.weights[4][mode] * objectiveCount
        + D_001A6950_006DEB68.weights[5][mode] * captures + D_001A6950_006DEB68.weights[6][mode] * returns);
    return score;
}
/* localdecomp:end func_L39_006DEB68 */

/* localdecomp:start func_L39_006DEDF8 */
typedef struct {
    s32 ids[8];
    f32 ratings[8];
    f32 deviations[8];
    f32 performance[8];
    f32 ratingSpread;
    f32 meanRating;
    f32 meanDeviation;
    s32 count;
    f32 meanScore;
    f32 scoreSpread;
    s32 kills;
    s32 deaths;
    s32 objectiveTotal;
} SummarizeTeamsTeam;
typedef struct {
    u8 pad0[0x140];
    s16 combat[30][2];
    s16 objectives[0x98];
    SummarizeTeamsTeam teams[8];
} SummarizeTeamsMatch;
extern SummarizeTeamsMatch D_001FD7E8_006DEDF8;
f32 func_L39_006DEB68(s32);
f32 func_L39_006E0FF8(s32, f32 *);
f32 func_L39_006E1040(s32, f32 *);

/* mp_skill_summarize_teams: Compute team means and population deviations for ratings and
 * performance. Accumulate combat totals for the clan update. */
void func_L39_006DEDF8(void) {
    s32 i;
    s32 j;
    s32 slot;
    SummarizeTeamsTeam *team;

    for (i = 0; i < 8; i++) {
        if (D_001FD7E8_006DEDF8.teams[i].count > 0) {
            D_001FD7E8_006DEDF8.teams[i].meanRating = func_L39_006E0FF8(D_001FD7E8_006DEDF8.teams[i].count, D_001FD7E8_006DEDF8.teams[i].ratings);
            D_001FD7E8_006DEDF8.teams[i].meanDeviation = func_L39_006E0FF8(D_001FD7E8_006DEDF8.teams[i].count, D_001FD7E8_006DEDF8.teams[i].deviations);
            D_001FD7E8_006DEDF8.teams[i].ratingSpread = func_L39_006E1040(D_001FD7E8_006DEDF8.teams[i].count, D_001FD7E8_006DEDF8.teams[i].ratings);
            for (j = 0; j < D_001FD7E8_006DEDF8.teams[i].count; j++) {
                slot = D_001FD7E8_006DEDF8.teams[i].ids[j];
                team = &D_001FD7E8_006DEDF8.teams[i];
                team->performance[j] = func_L39_006DEB68(slot);
                D_001FD7E8_006DEDF8.teams[i].kills += D_001FD7E8_006DEDF8.combat[slot][0];
                D_001FD7E8_006DEDF8.teams[i].deaths += D_001FD7E8_006DEDF8.combat[slot][1];
                D_001FD7E8_006DEDF8.teams[i].objectiveTotal += D_001FD7E8_006DEDF8.objectives[slot];
            }
            D_001FD7E8_006DEDF8.teams[i].meanScore = func_L39_006E0FF8(D_001FD7E8_006DEDF8.teams[i].count, D_001FD7E8_006DEDF8.teams[i].performance);
            D_001FD7E8_006DEDF8.teams[i].scoreSpread = func_L39_006E1040(D_001FD7E8_006DEDF8.teams[i].count, D_001FD7E8_006DEDF8.teams[i].performance);
        }
    }
}
/* localdecomp:end func_L39_006DEDF8 */

/* localdecomp:start func_L39_006DF018 */
typedef struct { s32 words[13]; } LoadLocalBlock;
typedef struct { char pad[0x18]; s32 status; char pad2[0x2C]; LoadLocalBlock stats; } LoadLocalAccountReply;
typedef struct { char pad[0x30]; s32 *account; char pad2[0x14]; void *players; } LoadLocalLobby;
typedef struct { char pad[0x88]; f32 ratings[4]; f32 deviations[4]; } LoadLocalNetwork;
__asm__(".extern D_L39_0024D760, 16");
extern void *D_L39_0024D760;
extern LoadLocalBlock D_001A5D58;
extern f32 D_001A6950[];
extern LoadLocalAccountReply *func_L39_006D9328(void *, s32);

/* mp_skill_load_local: Load the signed-in player's rating block and supply initial ratings and
 * deviations for unset entries. */
void func_L39_006DF018(void) {
    LoadLocalLobby *lobby = (LoadLocalLobby *)D_L39_0024D760;
    LoadLocalAccountReply *reply = func_L39_006D9328(lobby->players, *lobby->account);
    LoadLocalNetwork *network;
    s32 i;

    if (reply != 0 && reply->status == 0) {
        D_001A5D58 = reply->stats;
        network = (LoadLocalNetwork *)D_001A5CD0;
        for (i = 0; i < 4; i++) {
            if (network->ratings[i] <= 0.0f) {
                network->ratings[i] = D_001A6950[0xE0 / 4];
                network->deviations[i] = D_001A6950[0xDC / 4];
            }
        }
    }
}
/* localdecomp:end func_L39_006DF018 */

/* localdecomp:start func_L39_006DF118 */
__asm__(".extern D_L39_0024D760, 16");
extern void *D_L39_0024D760;
extern u8 D_001DE9D4_sda;
s32 func_L39_006CEA18(void *, s32);
s32 func_L39_006D08E8(void *);

typedef struct { char pad[0x34]; u8 isLeader; } RefreshMembershipLobby;
typedef struct { char pad[0x38]; RefreshMembershipLobby *clans; } RefreshMembershipLobby100;

/* mp_skill_refresh_membership: Refresh clan membership. For the leader, request the member list
 * and schedule a clan rating update. */
void func_L39_006DF118(void) {
    RefreshMembershipLobby100 *lobby = (RefreshMembershipLobby100 *)D_L39_0024D760;
    RefreshMembershipLobby *clan = lobby->clans;
    func_L39_006CEA18(clan, 0);
    if (clan->isLeader != 0) {
        func_L39_006D08E8(clan);
        D_001DE9D4_sda = 1;
    }
}
/* localdecomp:end func_L39_006DF118 */

/* localdecomp:start func_L39_006DF168 */
typedef struct {
    char _p0[0x40];
    f32 ratings[4];
} UpdateClanMember;
typedef struct {
    s32 compare;
    s32 count;
    UpdateClanMember **entries;
} UpdateClanPage;
typedef struct {
    s32 clanId;
    char _p4[0x34 - 0x4];
    u8 isLeader;
    char _p35[0x3B4 - 0x35];
    u8 membersActive;
    char _p3B5[0x3B8 - 0x3B5];
    s32 currentPage;
    char _p3BC[0x3CC - 0x3BC];
    UpdateClanPage pages[1];
} UpdateClan;
typedef struct {
    char _p0[0x38];
    UpdateClan *clans;
    char _p3C[0x44 - 0x3C];
    s32 stats;
} UpdateClanLobby;
typedef struct {
    char _p0[0x1C];
    s32 scores[8];
    char _p3C[0x190 - 0x3C];
} UpdateClanRecord;
__asm__(".extern D_L39_0024D760, 16");
extern void *D_L39_0024D760;
extern u8 D_001DE9D4_sda;
void func_0011D534(void *, s32, s32);
f32 func_L39_006E0FF8(s32, f32 *);
extern s32 func_L39_006D6E50(s32, s32, s32, s32 *);
extern void func_L39_006D6E30(s32, s32, s32 *);

/* mp_skill_update_clan: As leader, average up to 64 members and the top four ratings for each
 * category. Store all eight scores in hundredths. */
void func_L39_006DF168(void) {
    UpdateClanLobby *lobby = (UpdateClanLobby *)D_L39_0024D760;
    UpdateClan *clan = lobby->clans;
    UpdateClanPage *list;
    f32 sum[4];
    f32 top[4][4];
    f32 average[4];
    f32 topAverage[4];
    UpdateClanRecord profile;
    f32 memberCount;
    UpdateClanMember *member;
    s32 limit;
    s32 available;
    s32 i;
    s32 j;
    s32 k;
    s32 m;
    s32 stats;

    D_001DE9D4_sda = 0;
    if (clan->isLeader == 0) {
        return;
    }
    list = 0;
    if (clan->membersActive != 0 && clan->currentPage >= 0) {
        list = &clan->pages[clan->currentPage];
    }
    available = list->count;
    limit = 64;
    if (available <= 63) {
        limit = available;
    }
    func_0011D534(sum, 0, sizeof(sum));
    memberCount = limit;
    func_0011D534(top, 0, sizeof(top));
    for (i = 0; i < limit; i++) {
        member = list->entries[i];
        for (j = 0; j < 4; j++) {
            sum[j] += member->ratings[j];
            for (k = 0; k < 4; k++) {
                /* Shift lower scores down to retain the best four for this category. */
                if (top[j][k] < member->ratings[j]) {
                    for (m = 3; m > k; m--) {
                        top[j][m] = top[j][m - 1];
                    }
                    top[j][k] = member->ratings[j];
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        average[i] = sum[i] / memberCount;
        topAverage[i] = func_L39_006E0FF8(4, top[i]);
    }
    stats = lobby->stats;
    if (clan->clanId == -1) {
        return;
    }
    if (func_L39_006D6E50(stats, clan->clanId, 1, (s32 *)&profile) == 0) {
        return;
    }
    profile.scores[0] = average[3] * 100.0f;
    profile.scores[1] = average[0] * 100.0f;
    profile.scores[2] = average[1] * 100.0f;
    profile.scores[3] = average[2] * 100.0f;
    profile.scores[4] = topAverage[3] * 100.0f;
    profile.scores[5] = topAverage[0] * 100.0f;
    profile.scores[6] = topAverage[1] * 100.0f;
    profile.scores[7] = topAverage[2] * 100.0f;
    func_L39_006D6E30(stats, 1, (s32 *)&profile);
}
/* localdecomp:end func_L39_006DF168 */

/* localdecomp:start func_L39_006DF450 */
extern u8 D_1A6950[];

/* mp_skill_ratio: (stats, resultIndex, numeratorIndex, denominatorIndex) Write a scaled ratio
 * once the numerator and games played meet their thresholds. Write zero if ineligible or the
 * divisor is not positive. */
void func_L39_006DF450(s32 *stats, s32 resultIndex, s32 numeratorIndex, s32 denominatorIndex) {
    s32 denominator;
    f32 scale;
    f32 divisor;
    f32 numerator;
    u8 *tuning;

    tuning = D_1A6950;
    numerator = (f32)stats[numeratorIndex];
    if (*(f32 *)(tuning + 0xD0) < numerator) {
        denominator = stats[denominatorIndex];
        if (denominator > 0) {
            divisor = (f32)stats[11];
            if (*(f32 *)(tuning + 0xEC) <= divisor) {
                scale = *(f32 *)(tuning + 0xD4);
                divisor = (f32)denominator;
                stats[resultIndex] = (s32)(scale * numerator / divisor);
                return;
            }
        }
    }
    stats[resultIndex] = 0;
}
/* localdecomp:end func_L39_006DF450 */

/* localdecomp:start func_L39_006DF4E8 */
extern f32 D_001A6950[];

/* mp_skill_paired_ratio: (stats, resultIndex, numeratorIndex, denominatorIndex) Gate a ratio on
 * the combined sample count and games played. Write zero if unavailable. */
void func_L39_006DF4E8(s32 *stats, s32 resultIndex, s32 numeratorIndex, s32 denominatorIndex) {
    s32 numerator = stats[numeratorIndex];
    s32 denominator = stats[denominatorIndex];

    if (D_001A6950[52] < (f32)(numerator + denominator)) {
        if (denominator > 0 && D_001A6950[59] <= (f32)stats[11]) {
            stats[resultIndex] = (s32)(D_001A6950[53] * (f32)numerator / (f32)denominator);
            return;
        }
    }
    stats[resultIndex] = 0;
}
/* localdecomp:end func_L39_006DF4E8 */

/* localdecomp:start func_L39_006DF598 */
extern f32 D_001A6950[];

/* mp_skill_icon_count: (rating, deviation) Return one to four icons for the player's rating and
 * uncertainty. An unestablished rating receives one icon. */
s32 func_L39_006DF598(f32 rating, f32 deviation) {
    s32 ratingIcons;
    s32 confidenceIcons;
    ratingIcons = 1;
    if (deviation <= D_001A6950[0x114 / 4]) {
        if (!(rating <= D_001A6950[0x120 / 4])) {
            if (rating <= D_001A6950[0x124 / 4]) {
                ratingIcons = 2;
            } else if (rating <= D_001A6950[0x128 / 4]) {
                ratingIcons = 3;
            } else {
                ratingIcons = 4;
            }
        }
        /* Lower deviation can raise the minimum number of icons. */
        confidenceIcons = 1;
        if (deviation <= D_001A6950[0x11C / 4]) {
            confidenceIcons = 3;
        } else if (deviation <= D_001A6950[0x118 / 4]) {
            confidenceIcons = 2;
        }
        if (confidenceIcons >= ratingIcons) {
            ratingIcons = confidenceIcons;
        }
    } else {
        ratingIcons = 1;
    }
    return ratingIcons;
}
/* localdecomp:end func_L39_006DF598 */

/* localdecomp:start func_L39_006DF640 */
typedef struct {
    char pad[0x98];
    s32 kills;
    s32 deaths;
    char pad2[0xA4 - 0xA0];
} UpdateClanResultTotals;
typedef struct {
    char pad[0x120];
    s32 teams[34];
    s32 winner;
    char pad2[0x2E8 - 0x1AC];
    UpdateClanResultTotals results[8];
} UpdateClanResultMatch;
typedef struct { s32 id; char pad[0x30]; u8 isLeader; } UpdateClanResultRecord;
typedef struct { char pad[0x38]; UpdateClanResultRecord *clan; char pad2[8]; s32 ladder; } UpdateClanResultLobby;
__asm__(".extern D_L39_0024D760, 16");
extern void *D_L39_0024D760;
extern UpdateClanResultMatch D_001FD7E8_006DF640;
extern s32 func_L39_006D6E50(s32, s32, s32, s32 *);
extern void func_L39_006D6E30(s32, s32, s32 *);
extern void func_L39_006DF4E8(s32 *arg0, s32 arg1, s32 arg2, s32 arg3);

/* mp_skill_update_clan_result: (slot) For a clan leader, add the team's kills, deaths and
 * result to the clan stats and update both ratios. */
void func_L39_006DF640(s32 slot) {
    UpdateClanResultLobby *lobby = (UpdateClanResultLobby *)D_L39_0024D760;
    UpdateClanResultRecord *clan = lobby->clan;
    s32 stats[100];
    s32 ladder;
    s32 team;
    s32 win;
    s32 loss;

    if (clan->isLeader) {
        ladder = lobby->ladder;
        if (func_L39_006D6E50(ladder, clan->id, 1, stats)) {
            win = 0;
            team = D_001FD7E8_006DF640.teams[slot];
            loss = 0;
            if (D_001FD7E8_006DF640.winner != -1) {
                if (D_001FD7E8_006DF640.winner == team) {
                    win = 1;
                    loss = 0;
                } else {
                    win = 0;
                    loss = 1;
                }
            }
            stats[0] += D_001FD7E8_006DF640.results[team].kills;
            stats[1] += D_001FD7E8_006DF640.results[team].deaths;
            func_L39_006DF4E8(stats, 16, 0, 1);
            stats[2] += win;
            stats[3] += loss;
            func_L39_006DF4E8(stats, 15, 2, 3);
            func_L39_006D6E30(ladder, 1, stats);
        }
    }
}
/* localdecomp:end func_L39_006DF640 */
