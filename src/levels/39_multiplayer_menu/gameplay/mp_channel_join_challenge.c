#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/gameplay/mp_channel_join_challenge.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/globals_ui.h"
#include "structs/gameplay_types.h"
#include "structs/globals_network.h"
#include "structs/globals_enemies.h"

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
extern char mp_challenge_channel_format[];
s32 mp_snprintf(char *, s32, const char *, ...);
s32 mp_channel_create(s32, JoinChallengeRecord *, s32 *);
s32 mp_channel_join(s32, s32, s32);

/*
 * Sort the clan ids to form a shared challenge channel name and join the new or existing world.
 * Return 1 on success or 0 on failure.
 */
s32 mp_channel_join_challenge(s32 channels, s32 firstClan, s32 secondClan, s32 *worldOut) {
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
    mp_snprintf(settings.nameText, 0x40, mp_challenge_channel_format, lowerId, higherId);
    destination = &worldId;
    if (worldOut != 0) {
        destination = worldOut;
    }
    settings.level = 0x20;
    settings.maxPlayers = 0x8A;
    result = mp_channel_create(channels, &settings, destination);
    if (result != 0 || ((struct MpCityChannels *)channels)->unk_DC == -0x3CE) {
        result = mp_channel_join(channels, *destination, 0);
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
extern char mp_clan_channel_format[];
s32 mp_snprintf(char *, s32, const char *, ...);
s32 mp_channel_join(s32, s32, s32);

/* Create or reuse the private clan channel and join it. Return 1 on success or 0 on failure. */
s32 mp_channel_join_clan(s32 channels, s32 clanId, s32 *worldOut) {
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
    mp_snprintf(settings.nameText, 0x40, mp_clan_channel_format, clanId);
    destination = &worldId;
    if (worldOut != 0) {
        destination = worldOut;
    }
    settings.level = 0x20;
    settings.maxPlayers = 0x4A;
    result = mp_channel_create(channels, (JoinChallengeRecord *)&settings, destination);
    if (result != 0 || ((struct MpCityChannels *)channels)->unk_DC == -0x3CE) {
        result = mp_channel_join(channels, *destination, 0);
    }
    return result;
}
/* localdecomp:end func_L39_006DC308 */

/* localdecomp:start func_L39_006DC3D0 */
s32 mp_snprintf(char *, s32, const char *, ...);
s32 mp_channel_join(s32, s32, s32);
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
extern struct MpLobbyContext *mp_lobby_context;
extern char mp_chat_room_number_format[];
extern char mp_chat_room_number_pair_format[];
extern char mp_game_chat_channel_format[];
s32 timer_ticks(void);
long divide_u64(s32, long);
void mp_net_pump(void);
s32 mp_sscanf(void *, void *, ...);
void mp_channel_filter_game_chat(s32);
s32 mp_channel_request_list(void *);
void gui_set_screen_size_only(void);

/*
 * Filter for game chat channels and join one with fewer than 174 occupants or create the next
 * numbered chat channel. Return the search result. The creation branch does not propagate join
 * failure.
 */
s32 mp_channel_join_game_chat(s32 *service, s32 *worldOut) {
    struct MpChannelJoinChannels *channels = (struct MpChannelJoinChannels *)service;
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

    lobby = mp_lobby_context;
    result = 1;
    lobby->pending = 1;
    filterState = lobby->gameList;
    lobby->startedAt = divide_u64(timer_ticks(), 0x24000);
    channels->unk_168 = 0;
    filterState->pollGames = 0;
    startedAt = divide_u64(timer_ticks(), 0x24000);
    if (channels->unk_199 != 0 && filterState->gamesPending != 0 && channels->unk_15D != 0) {
        do {
            mp_net_pump();
            if ((s32)divide_u64(timer_ticks(), 0x24000) - startedAt > 15000) {
                result = 0;
                break;
            }
        } while (channels->unk_199 != 0 && filterState->gamesPending != 0 && channels->unk_15D != 0);
    }
    if (result != 0) {
        result = ((s32 (*)(void *))mp_channel_filter_game_chat)(channels);
        if (result != 0) {
            result = mp_channel_request_list(channels);
            if (result != 0) {
                startedAt = divide_u64(timer_ticks(), 0x24000);
                while (channels->unk_199 != 0) {
                    mp_net_pump();
                    if ((s32)divide_u64(timer_ticks(), 0x24000) - startedAt > 15000) {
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
        if (channels->unk_1AC >= 0) {
            page = (JoinGameChatPage *)((u8 *)channels + 0x1B4 + channels->unk_1AC * 12);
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
                            mp_sscanf(room->suffix, mp_chat_room_number_format, filterState);
                        } else if (name[1] == 'C') {
                            mp_sscanf(room->suffix, mp_chat_room_number_pair_format, filterState, secondOut);
                        }
                    } else if (name[0] == 'H') {
                        mp_sscanf(room->suffix, mp_chat_room_number_format, filterState);
                    }
                    nextNumber = number >= nextNumber ? number + 1 : nextNumber;
                    if (room->playerCount < 0xAE) {
                        result = mp_channel_join((s32)channels, room->worldId, 0);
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
            mp_snprintf(settings.nameText, 0x40, mp_game_chat_channel_format, createNumber);
            out = &createdId;
            if (worldOut != 0) {
                out = worldOut;
            }
            settings.level = 0x20;
            if (mp_channel_create((s32)channels, &settings, out) != 0 || channels->unk_DC == -0x3CE) {
                mp_channel_join((s32)channels, *out, 0);
            }
        }
    }
    ((void (*)(void *))gui_set_screen_size_only)(channels);
    lobby->pending = 0;
    return result;
}
/* localdecomp:end func_L39_006DC3D0 */

/* localdecomp:start func_L39_006DC788 */
/* Clear the six connection and request flags and return the connection object. */
struct MpConnection *mp_session_initialize(struct MpConnection *connection) {
    connection->unk_98 = 0;
    connection->unk_99 = 0;
    connection->unk_9A = 0;
    connection->unk_9B = 0;
    connection->unk_9C = 0;
    connection->unk_9D = 0;
    return connection;
}
/* localdecomp:end func_L39_006DC788 */

/* localdecomp:start func_L39_006DC7A8 */
/* Clear the connection and pending request flags when resetting the lobby. */
void mp_session_reset(struct MpSessionResetConnection *connection) {
    connection->unk_98 = 0;
    connection->unk_99 = 0;
    connection->unk_9A = 0;
    connection->unk_9B = 0;
    connection->unk_9C = 0;
    connection->unk_9D = 0;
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
__asm__(".extern D_L39_0024D760, 16");
extern u16 mp_session_message_id[];
extern u8 mp_session_port_format[];
extern struct MpNetworkState mp_network_state[];
extern u8 mp_menu_language_index[];
extern u8 net_session_open_callback[];
extern u8 net_locale_set_callback[];
s32 mp_strcpy(void *, s32);
s32 mp_session_connect_server_006DC7C8(OpenSessionState *);
s32 timer_ticks(void);
long divide_u64(s32, long);
s32 medius_send_session_open(void *, void *, s32);
s32 medius_send_locale_set(void *, void *, s32);
void net_set_request_status(s32);
s32 net_get_request_status();
void mp_net_pump(void);
s32 net_request_check_timeout(u8 *);
s32 mp_session_prepare(void);
s32 mp_sprintf(u8 *, u8 *, ...);
s32 medius_get_application_id(void);
s32 net_mark_session_open(void *, void *, s32);
void mp_memset(void *, s32, s32);

/*
 * Connect to the configured endpoint, open the session and send the game language as a locale.
 * Return 1 on success or 0 on failure.
 */
s32 mp_session_open_session(u8 *service, s32 useKey, char *address, s32 port) {
    OpenSessionState *connection = (OpenSessionState *)service;
    s32 server = (s32)address;
    OpenSessionRequest request;
    u8 message[0x800];
    OpenSessionLobby *lobby;
    struct MpNetworkState *network;
    s32 success;

    connection->useKey = useKey;
    if (server != 0) {
        mp_strcpy(connection->address, server);
    }
    if (port != -1) {
        connection->port = port;
    }
    lobby = mp_lobby_context;
    if (mp_session_connect_server_006DC7C8(connection) == 0) {
        return 0;
    }
    request.messageId = mp_session_message_id[0];
    request.mode = 1;
    connection->openPending = 1;
    lobby->pending = 1;
    success = 1;
    lobby->startedAt = divide_u64(timer_ticks(), 0x24000);
    net_set_request_status(medius_send_session_open(&request, net_session_open_callback, 0));
    network = (struct MpNetworkState *)mp_network_state;
    while (connection->openPending != 0) {
        if (net_get_request_status() != 0 || network->error != 0) {
            lobby->error = 0x4B;
            if (lobby->firstError == 0) {
                lobby->firstError = 0x4B;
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
        success = ((s32 (*)(OpenSessionState *))mp_session_prepare)(connection);
        if (success != 0) {
            mp_sprintf(message, mp_session_port_format, connection->port);
            if (net_mark_session_open(connection->address, message, medius_get_application_id()) != 0) {
                lobby->error = 6;
                if (lobby->firstError == 0) {
                    lobby->firstError = 6;
                }
                success = 0;
            }
            if (success != 0) {
                ((void *(*)(void *, s32, s32))mp_memset)(message, 0, 0x30);
                ((struct MpSessionOpenSessionMessage *)message)->unk_28 = 2;
                /* Translate the game language to the lobby locale. */
                switch (mp_menu_language_index[0]) {
                case 0:
                    ((struct MpSessionOpenSessionMessage *)message)->unk_2C = 2;
                    break;
                case 2:
                    ((struct MpSessionOpenSessionMessage *)message)->unk_2C = 8;
                    break;
                case 3:
                    ((struct MpSessionOpenSessionMessage *)message)->unk_2C = 7;
                    break;
                case 4:
                    ((struct MpSessionOpenSessionMessage *)message)->unk_2C = 6;
                    break;
                case 5:
                    ((struct MpSessionOpenSessionMessage *)message)->unk_2C = 5;
                    break;
                }
                connection->localePending = 1;
                lobby->pending = 1;
                lobby->startedAt = divide_u64(timer_ticks(), 0x24000);
                net_set_request_status(medius_send_locale_set(message, net_locale_set_callback, 0));
                while (connection->localePending != 0) {
                    if (net_get_request_status() != 0 || mp_network_state->error != 0) {
                        lobby->error = 0x51;
                        if (lobby->firstError == 0) {
                            lobby->firstError = 0x51;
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
                connection->localePending = 0;
            }
        }
    }
    return success;
}
/* localdecomp:end func_L39_006DC7C8 */

/* localdecomp:start func_L39_006DCAD0 */
typedef struct {
    /* 0x00 */ u16 messageId;
    /* 0x02 */ u8 unk_02[0x13];
    /* 0x15 */ u8 unk_15[0x1B];
} CloseSessionRequest;
typedef struct {
    char _p0[0x9A];
    u8 closePending;
    char _p9B[0x9D - 0x9B];
    u8 connected;
    char _p9E[0xE8 - 0x9E];
    s32 closeStatus;
} CloseSessionState;

s32 net_can_report_players(void);
s32 net_mark_session_closed(s32);
s32 mp_strcpy(void *, s32);
s32 timer_ticks(void);
long divide_u64(s32, long);
s32 medius_send_session_close(void *, void *, s32);
void net_set_request_status(s32);
s32 net_get_request_status();
void mp_net_pump(void);
void net_forward_session_close(void);
s32 net_request_check_timeout(u8 *);
void mp_lobby_reset(void *);
s32 mp_session_disconnect(void *);
extern void *mp_lobby_context_sda;

/*
 * End the session, disconnect an active transport and optionally reset all lobby services. Return
 * 1 on success, 0 on failure.
 */
s32 mp_session_close_session(CloseSessionState *connection, s32 resetLobby) {
    CloseSessionRequest request;
    struct MpLobbyContext *lobby;
    struct MpNetworkState *network;
    s32 success;

    lobby = mp_lobby_context_sda;
    if (net_can_report_players() != 0 && net_mark_session_closed(1) != 0) {
        lobby->error = 7;
        if (lobby->first_error == 0) {
            lobby->first_error = 7;
        }
        return 0;
    }
    request.messageId = mp_session_message_id[0];
    mp_strcpy(request.unk_15, *(s32 *)&lobby->connection);
    connection->closePending = 1;
    lobby->pending = 1;
    success = 1;
    lobby->started_at = divide_u64(timer_ticks(), 0x24000);
    net_set_request_status(medius_send_session_close(&request, net_forward_session_close, 0));
    network = (struct MpNetworkState *)mp_network_state;
    while (connection->closePending != 0) {
        if (net_get_request_status() != 0 || network->error != 0) {
            lobby->error = 0x4C;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x4C;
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
    connection->closePending = 0;
    if (success != 0) {
        if (connection->closeStatus < 0) {
            lobby->error = 0x4C;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x4C;
            }
            success = 0;
        }
    }
    if (connection->connected != 0) {
        if (mp_session_disconnect(connection) == 0) {
            success = 0;
        }
    }
    if (resetLobby != 0) {
        mp_lobby_reset(lobby);
    }
    return success;
}
/* localdecomp:end func_L39_006DCAD0 */

/* localdecomp:start func_L39_006DCC80 */
s32 medius_get_session_key();
void net_set_request_status(s32);

/*
 * Run the transport setup shared by startup and session opening. Return 1 on success or 0 after
 * recording error 0x4D.
 */
s32 mp_session_prepare(void) {
    s32 status;
    struct MpLobbyContext *lobby;

    lobby = mp_lobby_context_sda;
    status = medius_get_session_key();
    net_set_request_status(status);
    if (status != 0) {
        lobby->error = 0x4D;
        if ((lobby->first_error) == 0) {
            lobby->first_error = 0x4D;
        }
        return 0;
    }
    return 1;
}
/* localdecomp:end func_L39_006DCC80 */

/* localdecomp:start func_L39_006DCCE0 */
typedef struct {
    /* 0x00 */ u32 words[7];
} CloseReplyBlock;
typedef struct {
    /* 0x00 */ char pad[0x9a];
    /* 0x9A */ u8 closePending;
    /* 0x9B */ char pad2[0x35];
    /* 0xD0 */ CloseReplyBlock closeReply;
} CloseReplyState;
typedef struct {
    /* 0x00 */ char pad[0x1d];
    /* 0x1D */ u8 ignoreReplies;
    /* 0x1E */ char pad2[0x2F];
    /* 0x50 */ CloseReplyState *connection;
} CloseReplyLobby;
__asm__(".extern D_L39_0024D760, 16");

/* from rac4-decomp's func_L00_007797B0 */
/* Cache the session close reply and clear its wait flag when callbacks are enabled. */
void mp_session_close_reply(CloseReplyBlock *reply) {
    CloseReplyLobby *lobby = (mp_lobby_context);
    CloseReplyState *connection = lobby->connection;
    if (!lobby->ignoreReplies) {
        connection->closePending = 0;
        connection->closeReply = *reply;
    }
}
/* localdecomp:end func_L39_006DCCE0 */

/* localdecomp:start func_L39_006DCD38 */
__asm__(".extern D_L39_0024D760, 16");
typedef struct {
    /* 0x00 */ int words[12];
} OpenReplyBlock;
typedef struct {
    /* 0x00 */ char pad[0x99];
    /* 0x99 */ unsigned char openPending;
    /* 0x9A */ char pad2[6];
    /* 0xA0 */ OpenReplyBlock openReply;
} OpenReplyState;
typedef struct {
    /* 0x00 */ char pad[0x1D];
    /* 0x1D */ unsigned char ignoreReplies;
    /* 0x1E */ char pad2[0x32];
    /* 0x50 */ OpenReplyState *connection;
} OpenReplyLobby;

/* from rac4-decomp's func_L00_00779808 */
/* Store the session open reply and wake the waiting connection. */
void mp_session_open_reply(OpenReplyBlock *reply) {
    OpenReplyLobby *lobby = (mp_lobby_context);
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
    /* 0x00 */ u8 unk_00[0x11];
    /* 0x11 */ u8 unk_11[0x83];
    /* 0x94 */ s32 port;
    /* 0x98 */ u8 useKey;
    /* 0x99 */ char _p99[0x9B - 0x99];
    /* 0x9B */ u8 connecting;
    /* 0x9C */ char _p9C[0x9D - 0x9C];
    /* 0x9D */ u8 connected;
} ConnectServerRecord24;

void medius_init_connect_config(void *, s32, void *, s32, s32);
void func_00183B3C(void *);
void mp_memset(void *, s32, s32);
s32 medius_connect(void *, void *, s32);
void net_set_request_status(s32);
s32 timer_ticks(void);
long divide_u64(s32, long);
s32 net_get_request_status();
void mp_net_pump(void);
s32 net_request_check_timeout(u8 *);
void func_L39_006D8E80(void *);
void mp_session_connected(s32 arg0);
__asm__(".extern D_L39_0024D760, 16");

/*
 * Connect to the configured server, optionally including the key. Allow four attempts. Return 1
 * when connected, otherwise 0.
 */
s32 mp_session_connect_server(ConnectServerRecord24 *connection) {
    ConnectServerRecord options;
    ConnectServerBlock key;
    s32 handle;
    OpenSessionLobby *lobby;
    s32 success;
    s32 attempt;

    lobby = mp_lobby_context;
    medius_init_connect_config(&options, 0, connection->unk_11, connection->port, 1);
    options.flags = 0xFF;
    options.onConnect = mp_session_connected;
    options.callback1 = 0;
    options.callback2 = 0;
    if (connection->useKey != 0) {
        func_00183B3C(&key);
    } else {
        mp_memset(&key, 0, 0x40);
    }
    options.key = key;
    success = 1;
    attempt = 1;
    while (connection->connected == 0 && success != 0) {
        lobby->pumping = 1;
        mp_net_pump();
        lobby->pumping = 0;
        connection->connecting = 1;
        net_set_request_status(medius_connect(&options, &handle, 0));
        lobby->pending = 1;
        lobby->startedAt = divide_u64(timer_ticks(), 0x24000);
        while (connection->connecting != 0) {
            if (net_get_request_status() != 0 || mp_network_state->error != 0) {
                lobby->error = 0x4E;
                if (lobby->firstError == 0) {
                    lobby->firstError = 0x4E;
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
extern u8 mp_session_connected_flag[];

typedef struct {
    /* 0x00 */ char pad[0x1D];
    /* 0x1D */ u8 ignoreReplies;
    /* 0x1E */ char pad2[0x32];
    /* 0x50 */ u8 *connection;
} ConnectedLobby;

/* Mark the connection active and release the connect wait on a successful notification. */
void mp_session_connected(s32 success) {
    ConnectedLobby *lobby = mp_lobby_context;
    u8 *connection = lobby->connection;
    if (!lobby->ignoreReplies && success) {
        mp_session_connected_flag[0] = 1;
        connection[0x9D] = 1;
        connection[0x9B] = 0;
    }
}
/* localdecomp:end func_L39_006DD028 */

/* localdecomp:start func_L39_006DD060 */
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
    char _p0[0x9B];
    u8 connecting;
    char _p9C[0x9D - 0x9C];
    u8 connected;
} ConnectWorldRecord31;
__asm__(".extern D_L39_0024D760, 16");
void mp_memset(void *, s32, s32);
s32 medius_connect(void *, void *, s32);
s32 medius_send_presence_update(void *);
void func_L39_006D8E80(void *);
void mp_session_connected(s32);
void mp_session_callback_1(void);
void mp_session_callback_2(void);

/*
 * Use the login or channel reply to connect, with up to four attempts. Report presence on success.
 * Return 1 on success, otherwise 0.
 */
s32 mp_session_connect_world(ConnectWorldRecord31 *connection, ConnectWorldBlock *info) {
    OpenSessionLobby *lobby = mp_lobby_context;
    ConnectWorldOptions options;
    char handle[0x10];
    ConnectWorldRecord presence;
    struct MpNetworkState *network;
    s32 success;
    s32 tries;

    lobby->pumping = 1;
    mp_net_pump();
    lobby->pumping = 0;
    mp_memset(&options, 0, 0x100);
    options.data = *info;
    options.flags = 0xFF;
    options.onConnect = mp_session_connected;
    options.callback1 = mp_session_callback_1;
    options.callback2 = mp_session_callback_2;
    success = 1;
    tries = 1;
    while (connection->connected == 0) {
        connection->connecting = 1;
        network = (struct MpNetworkState *)mp_network_state;
        lobby->pending = 1;
        lobby->startedAt = divide_u64(timer_ticks(), 0x24000);
        net_set_request_status(medius_connect(&options, handle, 0));
        while (connection->connecting != 0) {
            if (net_get_request_status() != 0 || network->error != 0) {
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
            mp_strcpy(&presence, (s32)connection);
            presence.mode = 1;
            net_set_request_status(medius_send_presence_update(&presence));
            if (net_get_request_status() != 0) {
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
s32 medius_disconnect();
s32 net_get_request_status();
void net_set_request_status(s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x9D];
    /* 0x9D */ u8 unk_9D;
} MpChannelJoinChallengeConnection;


/* Disconnect and clear both connected flags. Return 1 for success or status -16, otherwise 0. */
s32 mp_session_disconnect(void *connection) {
    struct MpLobbyContext *lobby;
    s32 status;

    lobby = mp_lobby_context_sda;
    status = medius_disconnect();
    net_set_request_status(status);
    status = net_get_request_status();
    if (status != -0x10 && status != 0) {
        lobby->error = 0x50;
        if (lobby->first_error == 0) {
            lobby->first_error = 0x50;
        }
        return 0;
    }
    mp_session_connected_flag[0] = 0;
    ((MpChannelJoinChallengeConnection *)connection)->unk_9D = 0;
    return 1;
}
/* localdecomp:end func_L39_006DD340 */

/* localdecomp:start func_L39_006DD3C0 */
/* Leave connection callback slot 1 with no additional processing. */
void mp_session_callback_1(void) {

}
/* localdecomp:end func_L39_006DD3C0 */

/* localdecomp:start func_L39_006DD3C8 */
/* Leave connection callback slot 2 with no additional processing. */
void mp_session_callback_2(void) {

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

typedef struct {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ s32 status;
    /* 0x1C */ u8 pad_1C[0x90];
    /* 0xAC */ s32 unk_AC;
} MpChannelJoinChallengeReply;


__asm__(".extern D_L39_0024D760, 16");

/* from rac4-decomp's func_L00_0077A320 */
/*
 * End the locale wait. Return zero on success or the previous first error after recording a failed
 * reply.
 */
s32 mp_session_locale_reply(MpChannelJoinChallengeReply *reply)
{
    LocaleReplyLobby *lobby = (mp_lobby_context);
    s32 status = reply->status;
    u8 *connection = lobby->connection;
    if (reply->status) {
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
typedef struct {
    /* 0x0000 */ s8 textPending;
    /* 0x0001 */ s8 pad1[0x5F];
    /* 0x0060 */ s8 licencePending;
    /* 0x0061 */ s8 pad2[0x2EEB];
    /* 0x2F4C */ s8 secondaryPending;
    /* 0x2F4D */ s8 p3[7];
    /* 0x2F54 */ s8 chatPending;
    /* 0x2F55 */ s8 p4[7];
    /* 0x2F5C */ s8 securityPending;
    /* 0x2F5D */ s8 p5[0x2B];
    /* 0x2F88 */ s8 active;
    /* 0x2F89 */ s8 pending;
    /* 0x2F8A */ s8 p6[2];
    /* 0x2F8C */ s32 startedAt;
    /* 0x2F90 */ s32 revision;
    /* 0x2F94 */ s32 current;
} InitializeState;
/* Clear text, policy, chat and world query flags, invalidate news pages and return the service. */
void *mp_news_initialize(InitializeState *service) {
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
/* struct CheckpointLiveRecord pending requests, list timestamps and the selected page while preserving list storage. */
void mp_news_reset(InitializeState *service) {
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
s32 block_pool_bytes_needed(s32, s32, s32, s32);

/* Return storage for two pages of news records plus aligned pointer arrays. */
s32 mp_news_bytes(void *base, s32 capacity) {
    u32 end = (u32)base + block_pool_bytes_needed((s32)base, capacity * 2, 0x40C, 4);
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
s32 block_pool_bytes_needed(s32, s32, s32, s32);
void block_pool_create(s32, s32, s32, s32);
void mp_memset(void *, s32, s32);

/* Set up a shared pool and a pair of pages for announcements on first use. */
void mp_news_setup(s32 service, s32 base, s32 bytes, s32 capacity) {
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
        poolBytes = block_pool_bytes_needed(cursor, capacity * 2, 0x40C, 4);
        news->pool = ((s32 (*)(s32, s32, s32, s32))block_pool_create)(cursor, poolBytes, 0x40C, 4);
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
        mp_memset((void *)cursor, 0, news->capacity * 8);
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
extern u8 ctype_flags[];

/*
 * Convert lowercase bytes in the editable text to uppercase in place using the character class
 * table.
 */
void mp_news_uppercase(s32 service, u8 *text) {
    u8 *cursor = text;
    s32 character;
    s32 upper;
    if (*cursor != 0) {
        do {
            character = *cursor;
            upper = character;
            if (ctype_flags[character] & 2) {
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
    /* 0x00 */ u16 messageId;
    /* 0x02 */ u8 unk_02[0x13];
    /* 0x15 */ u8 unk_15[0x13];
    /* 0x28 */ s32 mode;
    /* 0x2C */ u8 text[0x70 - 0x2C];
} CheckTextRequest;
typedef struct {
    u8 pending;
    char _p1[0x5C - 0x1];
    s32 status;
} CheckTextState;

__asm__(".extern D_L39_0024D760, 16");
extern u16 mp_news_message_id[];
s32 mp_strcpy(void *, s32);
s32 mp_strlen(void *);
s32 timer_ticks(void);
long divide_u64(s32, long);
s32 medius_send_chat_text_check(void *, void *, s32);
void net_set_request_status(s32);
s32 net_get_request_status();
void mp_net_pump(void);
void net_forward_chat_text_check(void);
void text_to_utf8_n(void *, void *, s32);
s32 net_request_check_timeout(u8 *);

/*
 * Validate outgoing text through the lobby. Return 0 on transport failure, timeout or rejected
 * text and 1 otherwise.
 */
s32 mp_news_check_text(s32 service, void *text, s32 mode) {
    CheckTextRequest request;
    CheckTextState *news = (CheckTextState *)service;
    struct MpLobbyContext *lobby;
    u8 *encoded;

    request.messageId = mp_news_message_id[0];
    lobby = mp_lobby_context;
    mp_strcpy(request.unk_15, *(s32 *)&lobby->connection);
    encoded = request.text;
    request.mode = mode;
    text_to_utf8_n(encoded, text, mp_strlen(text));
    news->pending = 1;
    lobby->pending = 1;
    lobby->started_at = divide_u64(timer_ticks(), 0x24000);
    net_set_request_status(medius_send_chat_text_check(&request, net_forward_chat_text_check, 0));
    while (news->pending != 0) {
        if (net_get_request_status() != 0 || mp_network_state->error != 0) {
            lobby->error = 0x52;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x52;
            }
            return 0;
        }
        lobby->pumping = 1;
        mp_net_pump();
        lobby->pumping = 0;
        if (net_request_check_timeout((u8 *)lobby) == 0) {
            return 0;
        }
    }
    lobby->pending = 0;
    if (news->status == -0x3C6) {
        lobby->error = 3;
        if (lobby->first_error == 0) {
            lobby->first_error = 3;
        }
        return 0;
    }
    if (news->status == -0x3C7) {
        lobby->error = 0x52;
        if (lobby->first_error == 0) {
            lobby->first_error = 0x52;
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

/* Store the text check result and end the wait unless callbacks are suppressed. */
void mp_news_text_reply(TextReplyBlock *reply) {
    TextReplyLobby *lobby = mp_lobby_context;
    TextReplyState *news = lobby->news;

    if (lobby->ignoreReplies == 0) {
        news->textPending = 0;
        news->reply = *reply;
    }
}
/* localdecomp:end func_L39_006DD770 */

/* localdecomp:start func_L39_006DD860 */
typedef struct {
    /* 0x00 */ u16 messageId;
    /* 0x02 */ u8 unk_02[0x13];
    /* 0x15 */ u8 unk_15[0x13];
    /* 0x28 */ s32 appId;
    /* 0x2C */ u8 unk_2C[0x4];
    /* 0x30 */ u8 unk_30[0x4];
    /* 0x34 */ u8 unk_34[0xC];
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
s32 timer_ticks(void);
long divide_u64(s32, long);
void net_set_request_status(s32);
void dme_get_time(void *);
s32 medius_send_all_news(void *, void *, s32);
s32 medius_send_news(void *, void *, s32);
void net_forward_news(void);

/*
 * Request all announcements when all is set or the normal feed otherwise. Return 1 when sent, 0 on
 * error.
 */
s32 mp_news_request(void *service, s32 all) {
    RequestRecord *news = service;
    Request request;
    RequestLobby *lobby;
    s32 success;
    s32 sessionKey;

    lobby = mp_lobby_context;
    sessionKey = lobby->connection;
    news->pending = 1;
    news->allNews = all;
    success = 1;
    if (all != 0) {
        request.messageId = mp_news_message_id[0];
        mp_strcpy(request.unk_15, sessionKey);
        request.appId = medius_get_application_id();
        news->startedAt = divide_u64(timer_ticks(), 0x24000);
        dme_get_time(request.unk_30);
        net_set_request_status(medius_send_all_news(&request, net_forward_news, 0));
    } else {
        request.messageId = mp_news_message_id[0];
        mp_strcpy(request.unk_15, sessionKey);
        request.appId = medius_get_application_id();
        news->startedAt = divide_u64(timer_ticks(), 0x24000);
        dme_get_time(request.unk_34);
        net_set_request_status(medius_send_news(&request, net_forward_news, 0));
    }
    if (net_get_request_status() != 0) {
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
extern s32 mp_strncmp(u8 *, u8 *, s32);
extern void mp_news_parse_settings(u8 *);
extern void text_from_utf8_n(void *, void *, s32);
extern u8 mp_lobby_settings_prefix[];

typedef struct {
    /* 0x000 */ s32 words[0x40C / 4];
} ReceiveBlock;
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

/*
 * Route specially prefixed messages to the settings parser. Decode ordinary news into the incoming
 * page and publish it on the last reply.
 */
void mp_news_receive(ReceiveReply *reply) {
    ReceiveLobby *lobby = mp_lobby_context;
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
    ReceiveReply *node;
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
        if ((u32)mp_strlen(reply->text) >= 0x1A && mp_strncmp(reply->text, mp_lobby_settings_prefix, 0x19) == 0) {
            /* Configuration announcements are consumed here instead of displayed as news. */
            mp_news_parse_settings(reply->text);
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
                    i = mp_strlen(reply->text);
                    if (i >= 1000) {
                        i = 999;
                    }
                    text_from_utf8_n(node->text, reply->text, i);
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
typedef struct {
    /* 0x00 */ char pad[0x60];
    /* 0x60 */ char licencePending;
    /* 0x61 */ char pad2[0xb];
    /* 0x6C */ char firstCharacter;
} ClearLicenceState;
/* from rac4-decomp's func_L00_0077C368 */
/* mp_news_clear_licence: Clear the licence wait flag and the first byte of the assembled text. */
void mp_news_clear_licence(void) {
    ClearLicenceState *news = mp_lobby_context->news;
    news->licencePending = 0;
    news->firstCharacter = 0;
}
/* localdecomp:end func_L39_006DDDE8 */

/* localdecomp:start func_L39_006DDE00 */
typedef struct {
    /* 0x00 */ u16 messageId;
    /* 0x02 */ u8 unk_02[0x13];
    /* 0x15 */ u8 unk_15[0x13];
    /* 0x28 */ s32 policyType;
    /* 0x2C */ char _p2C[0x30 - 0x2C];
} GetLicenceRequest;
typedef struct {
    char _p0[0x60];
    u8 licencePending;
    char _p61[0x64 - 0x61];
    s32 status;
    s32 length;
    u8 text[4];
} GetLicenceState;

__asm__(".extern D_L39_0024D760, 16");
s32 mp_strcpy(void *, s32);
s32 timer_ticks(void);
long divide_u64(s32, long);
s32 medius_send_licence_text(void *, void *, s32);
void net_set_request_status(s32);
s32 net_get_request_status();
void mp_net_pump(void);
void net_forward_licence_text(void);
s32 net_request_check_timeout(u8 *);

/* mp_news_get_licence: (service, policyType) Wait for all parts of a policy document. Return
 * the assembled text or null on failure. */
void *mp_news_get_licence(GetLicenceState *service, s32 policyType) {
    GetLicenceRequest request;
    struct MpLobbyContext *lobby;
    struct MpNetworkState *network;
    s32 success;
    s32 sessionKey;
    void *text;

    lobby = mp_lobby_context;
    sessionKey = *(s32 *)&lobby->connection;
    request.messageId = mp_news_message_id[0];
    mp_strcpy(request.unk_15, sessionKey);
    request.policyType = policyType;
    service->licencePending = 1;
    service->length = 0;
    lobby->pending = 1;
    success = 1;
    lobby->started_at = divide_u64(timer_ticks(), 0x24000);
    net_set_request_status(medius_send_licence_text(&request, net_forward_licence_text, 0));
    network = (struct MpNetworkState *)mp_network_state;
    while (service->licencePending != 0) {
        if (net_get_request_status() != 0 || network->error != 0) {
            lobby->error = 0x54;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x54;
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
    service->licencePending = 0;
    text = 0;
    if (success != 0) {
        if (service->status == -0x3DD) {
            lobby->error = 0x55;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x55;
            }
            success = 0;
        } else if (service->status != 0) {
            lobby->error = 0x54;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x54;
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
typedef struct {
    /* 0x00 */ char pad[0x60];
    /* 0x60 */ char pending;
    /* 0x61 */ char pad2[3];
    /* 0x64 */ s32 status;
    /* 0x68 */ s32 len;
    /* 0x6C */ char text[1];
} LicencePartState;
typedef struct {
    /* 0x000 */ char pad[0x18];
    /* 0x018 */ s32 status;
    /* 0x01C */ char text[0x100];
    /* 0x11C */ u8 end;
} LicencePartReply;
void text_from_utf8_n(void *, void *, s32);
s32 mp_strlen(void *);

/* mp_news_licence_part: (reply) Append a decoded licence fragment. Clear the wait after the
 * final fragment or clear the text on error. */
void mp_news_licence_part(LicencePartReply *reply) {
    s32 status = reply->status;
    LicencePartState *news = mp_lobby_context->news;
    news->status = status;
    if (status != 0) {
        news->text[0] = 0;
    } else {
        text_from_utf8_n(&news->text[news->len], reply->text, 0x100);
        if (reply->end == 0) {
            news->len += mp_strlen(reply->text);
            return;
        }
    }
    news->pending = 0;
}
/* localdecomp:end func_L39_006DDF78 */

/* localdecomp:start func_L39_006DE010 */
__asm__(".extern D_L39_0024D760, 16");
typedef struct {
    /* 0x0000 */ char pad[0x2f4c];
    /* 0x2F4C */ char pending;
    /* 0x2F4D */ char pad2[3];
    /* 0x2F50 */ int status;
} ReceiveSlot72State;
/* from rac4-decomp's func_L00_00766C00 */
/* Save the status for notification slot 72 and clear its pending byte at 0x2F4C. */
void mp_news_receive_slot_72(MpChannelJoinChallengeReply *reply) {
    ReceiveSlot72State *news = mp_lobby_context->news;
    news->pending = 0;
    news->status = reply->status;
}
/* localdecomp:end func_L39_006DE010 */

/* localdecomp:start func_L39_006DE030 */
typedef struct {
    /* 0x00 */ u16 messageId;
    /* 0x02 */ u8 unk_02[0x13];
    /* 0x15 */ u8 unk_15[0x13];
    /* 0x28 */ s32 mode;
    /* 0x2C */ char _p2C[0x30 - 0x2C];
} ChatModeZeroRequest;
typedef struct {
    char _p0[0x2F54];
    u8 chatPending;
    char _p2F55[0x2F58 - 0x2F55];
    u32 chatStatus;
} ChatModeZeroState;

s32 medius_send_chat_toggle(void *, void *, s32);
void net_forward_chat_toggle(void);
__asm__(".extern D_L39_0024D760, 16");

/*
 * Send chat toggle 0 during login and wait for a reply. Return 1 for a completed request with
 * status below 2, otherwise 0.
 */
s32 mp_news_chat_mode_zero(ChatModeZeroState *service) {
    ChatModeZeroRequest request;
    struct MpLobbyContext *lobby;
    struct MpNetworkState *network;
    s32 success;
    s32 sessionKey;

    lobby = mp_lobby_context;
    sessionKey = *(s32 *)&lobby->connection;
    request.messageId = mp_news_message_id[0];
    mp_strcpy(request.unk_15, sessionKey);
    request.mode = 0;
    service->chatPending = 1;
    lobby->pending = 1;
    success = 1;
    lobby->started_at = divide_u64(timer_ticks(), 0x24000);
    net_set_request_status(medius_send_chat_toggle(&request, net_forward_chat_toggle, 0));
    network = (struct MpNetworkState *)mp_network_state;
    while (service->chatPending != 0) {
        if (net_get_request_status() != 0 || network->error != 0) {
            lobby->error = 0x57;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x57;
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
    service->chatPending = 0;
    if (success != 0) {
        if (service->chatStatus >= 2) {
            lobby->error = 0x57;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x57;
            }
            success = 0;
        }
    }
    return success;
}
/* localdecomp:end func_L39_006DE030 */

/* localdecomp:start func_L39_006DE180 */

s32 medius_send_chat_toggle(void *, void *, s32);
void net_forward_chat_toggle(void);
__asm__(".extern D_L39_0024D760, 16");

/*
 * Send chat toggle 1 when leaving a session. Return 1 for a completed request with status below 2,
 * otherwise 0.
 */
s32 mp_news_chat_mode_one(ChatModeZeroState *service) {
    ChatModeZeroRequest request;
    struct MpLobbyContext *lobby;
    struct MpNetworkState *network;
    s32 success;
    s32 sessionKey;

    lobby = mp_lobby_context;
    sessionKey = *(s32 *)&lobby->connection;
    request.messageId = mp_news_message_id[0];
    mp_strcpy(request.unk_15, sessionKey);
    request.mode = 1;
    service->chatPending = 1;
    lobby->pending = 1;
    success = 1;
    lobby->started_at = divide_u64(timer_ticks(), 0x24000);
    net_set_request_status(medius_send_chat_toggle(&request, net_forward_chat_toggle, 0));
    network = (struct MpNetworkState *)mp_network_state;
    while (service->chatPending != 0) {
        if (net_get_request_status() != 0 || network->error != 0) {
            lobby->error = 0x58;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x58;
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
    service->chatPending = 0;
    if (success != 0) {
        if (service->chatStatus >= 2) {
            lobby->error = 0x58;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x58;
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
/* Release the chat toggle wait and save the server status for either mode. */
void mp_news_chat_reply(MpChannelJoinChallengeReply *reply) {
    struct MpNewsChatReplyNews *news;
    news = (mp_lobby_context->news);
    (news->unk_2F54) = 0;
    (news->unk_2F58) = (s32) (reply->status);
}
/* localdecomp:end func_L39_006DE2D0 */

/* localdecomp:start func_L39_006DE2F0 */
s32 timer_ticks_short(void *);
long divide_u64_short(void *, long);
s32 mp_news_request(void *, s32);

/*
 * Retry an expired announcement request with its original feed selection. Return 0 for a retry, 1
 * otherwise.
 */
s32 mp_news_retry(struct MpNewsService *service) {
    s32 result = 1;
    s32 now;

    if (service->unk_2F88 != 0) {
        if (service->unk_2F89 != 0) {
            s32 ticks = timer_ticks_short(service);

            now = divide_u64_short((void *)ticks, 0x24000);
            if ((now - service->unk_2F8C) >= 0x3A99) {
                service->unk_2F89 = 0;
                result = 0;
                mp_news_request(service, service->all);
            }
        }
    }
    return result;
}
/* localdecomp:end func_L39_006DE2F0 */

/* localdecomp:start func_L39_006DE380 */
typedef struct {
    /* 0x00 */ u16 messageId;
    /* 0x02 */ u8 unk_02[0x13];
    /* 0x15 */ u8 unk_15[0x13];
    /* 0x28 */ s32 worldId;
    /* 0x2C */ s32 appType;
} WorldSecurityRequest;
typedef struct {
    char _p0[0x2F5C];
    u8 securityPending;
    char _p2F5D[0x2F60 - 0x2F5D];
    u8 reply[0x18];
    s32 status;
} WorldSecurityState;

__asm__(".extern D_L39_0024D760, 16");

typedef struct {
    /* 0x0000 */ u8 pad_00[0x2F60];
    /* 0x2F60 */ s32 unk_2F60;
} MpChannelJoinChallengeNews;

s32 mp_strcpy(void *, s32);
s32 timer_ticks(void);
long divide_u64(s32, long);
s32 medius_send_world_security(void *, void *, s32);
void net_set_request_status(s32);
s32 net_get_request_status();
void mp_net_pump(void);
void net_forward_world_security(void);
s32 net_request_check_timeout(u8 *);

/*
 * Query the security settings of a game or channel. Return the reply pointer on success, null
 * otherwise.
 */
void *mp_news_world_security(WorldSecurityState *service, s32 appType, s32 worldId) {
    WorldSecurityRequest request;
    struct MpLobbyContext *lobby;
    struct MpNetworkState *network;
    s32 success;
    s32 sessionKey;

    lobby = (struct MpLobbyContext *)mp_lobby_context;
    sessionKey = *(s32 *)&lobby->connection;
    request.messageId = mp_news_message_id[0];
    mp_strcpy(request.unk_15, sessionKey);
    request.worldId = worldId;
    request.appType = appType;
    service->securityPending = 1;
    lobby->pending = 1;
    success = 1;
    lobby->started_at = divide_u64(timer_ticks(), 0x24000);
    net_set_request_status(medius_send_world_security(&request, net_forward_world_security, 0));
    network = (struct MpNetworkState *)mp_network_state;
    while (service->securityPending != 0) {
        if (net_get_request_status() != 0 || network->error != 0) {
            lobby->error = 0x59;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x59;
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
    service->securityPending = 0;
    if (success != 0) {
        if (service->status != 0) {
            lobby->error = 0x59;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x59;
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
/* Copy the world security reply and clear its wait flag. */
void mp_news_security_reply(SecurityReplyBlock *reply) {
    unsigned char *news = mp_lobby_context->news;
    news[0x2F5C] = 0;
    *(SecurityReplyBlock *)&((MpChannelJoinChallengeNews *)news)->unk_2F60 = *reply;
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


__asm__(".extern D_L39_0024D760, 16");

/*
 * Return bit 1 for a clan member and bit 0 for a buddy. Both bits are set for a shared match or an
 * otherwise unmatched local account.
 */
s32 mp_lobby_relationship(s32 accountId) {
    struct MpLobbyContext *lobby = (struct MpLobbyContext *)mp_lobby_context;
    s32 *self = lobby->account;
    LobbyRelationshipRecord78 *buddies = lobby->buddies;
    LobbyRelationshipRecord77 *clans = lobby->clan;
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
void mp_news_apply_setting(s32 arg0, s32 arg1);

/*
 * Skip the 25-byte marker, parse bounded key and value strings from each line and apply them to
 * lobby settings.
 */
void mp_news_parse_settings(u8 *text) {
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
                text_from_utf8_n(key, cursor, keyLength);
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
                text_from_utf8_n(value, separator, valueLength);
                value[valueLength] = 0;
                mp_news_apply_setting((s32)key, (s32)value);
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
s32 mp_strcmp(s32, s32);
s32 config_value_set(s32, s32);
void config_array_set(s32, s32);
s32 mp_skill_apply_setting(s32, s32);
extern u8 mp_setting_use_p2p_key[];

/* Skip the reserved key and offer the setting to each handler until one accepts it. */
void mp_news_apply_setting(s32 key, s32 value) {
    if ((mp_strcmp(key, (s32) mp_setting_use_p2p_key) != 0) && (mp_skill_apply_setting(key, value) == 0) && (config_value_set(key, value) == 0)) {
        config_array_set(key, value);
    }
}
/* localdecomp:end func_L39_006DE8D8 */

/* localdecomp:start func_L39_006DE948 */
__asm__(".extern D_L39_0024D760, 16");

typedef struct {
    /* 0x00 */ s32 words[0xAC / 4];
} ReceiveSlot73Block;
/* Retain the complete reply and its field at 0xAC, then release the slot 73 wait. */
void mp_news_receive_slot_73(ReceiveSlot73Block *reply) {
    struct MpNewsReceiveService *service = mp_lobby_context->news;
    service->unk_2FBC = 0;
    service->unk_2FC0 = ((MpChannelJoinChallengeReply *)reply)->unk_AC;
    *(ReceiveSlot73Block *)service->unk_2FF0 = *reply;
}
/* localdecomp:end func_L39_006DE948 */

/* localdecomp:start func_L39_006DEA18 */
__asm__(".extern D_L39_0024D760, 16");


/* Store the transfer status and clear the slot 74 wait on a final part or error. */
void mp_news_receive_slot_74(void *reply) {
    struct MpNewsReceiveSlot74Part *part = (u8 *)reply;
    struct MpNewsReceiveSlot74Service *service = mp_lobby_context->news;
    service->unk_2FD4 = part->unk_1E0;
    if (part->unk_1DC == 3 || part->unk_1E0 != 0) {
        service->unk_2FD0 = 0;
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
__asm__(".extern D_L39_0024D760, 16");

/* from rac4-decomp's func_L00_00766C00 */
/* Store the result at offset 0xAC and end the slot 75 wait. */
void mp_news_receive_slot_75(ReceiveSlot75Record *reply) {
    ReceiveSlot75State *service = mp_lobby_context->news;
    service->pending = 0;
    service->result = reply->result;
}
/* localdecomp:end func_L39_006DEA58 */

/* localdecomp:start func_L39_006DEA78 */
__asm__(".extern D_L39_0024D760, 16");


/* Save the two reply fields at 0x1C0 and 0x98 and clear the pending flag for slot 79. */
void mp_news_receive_slot_79(struct MpNewsReceiveSlot79Reply *reply) {
    struct MpLobbyContext *lobby = (struct MpLobbyContext *)mp_lobby_context;
    struct MpNewsReceiveService *service = lobby->news;
    service->unk_2FC4 = 0;
    service->unk_2FC8 = reply->unk_1C0;
    service->unk_2FCC = reply->unk_98;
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
__asm__(".extern D_L39_0024D760, 16");

/* from rac4-decomp's func_L00_00766C00 */
/* Copy the first result word and clear the pending flag for callback 80. */
void mp_news_receive_slot_80(ReceiveSlot80Record *reply) {
    ReceiveSlot80State *service = mp_lobby_context->news;
    service->pending = 0;
    service->result = reply->result;
}
/* localdecomp:end func_L39_006DEAA0 */

/* localdecomp:start func_L39_006DEAC0 */
__asm__(".extern D_L39_0024D760, 16");

/*
 * Append bytes from a circular 0x1D0-byte payload, counting bytes beyond capacity. Release the
 * wait on part type 3 or a nonzero status.
 */
void mp_news_receive_transfer(struct MpNewsReceivePart *part) {
    struct MpNewsReceiveService *service = mp_lobby_context->news;
    s32 i;
    service->unk_2FEC = part->unk_1E0;
    /* The count measures received bytes even when the destination is full. */
    for (i = 0; i < part->unk_1D4; i++) {
        if (service->unk_30A0 < service->unk_30A4) {
            ((u8 *)service->unk_309C)[service->unk_30A0] = ((u8 *)part)[(part->unk_1D0 + i) % 0x1D0];
        }
        service->unk_30A0 += 1;
    }
    if (part->unk_1DC == 3 || part->unk_1E0 != 0) {
        service->unk_2FE8 = 0;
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
extern PerformanceMatch mp_results_block_006DEB68;
extern struct NetRatingSettings net_rating_settings_006DEB68;
s32 net_rating_index(s32);

/*
 * Return the scaled performance score from the result and six clamped match statistics using the
 * weights for this game mode.
 */
f32 mp_skill_performance(s32 slot) {
    s32 mode = net_rating_index(mp_results_block_006DEB68.mode);
    f32 score = 0.0f;
    f32 win = 0.0f;
    f32 kills = mp_results_block_006DEB68.combat[slot][0];
    f32 deaths = mp_results_block_006DEB68.combat[slot][1];
    f32 contribution = mp_results_block_006DEB68.contribution[slot];
    f32 objectiveCount = mp_results_block_006DEB68.objectives[slot];
    f32 captures = mp_results_block_006DEB68.captures[slot];
    f32 returns = mp_results_block_006DEB68.returns[slot];
    f32 teamTotal;
    s32 target;

    if (net_rating_settings_006DEB68.max_kills[mode] < kills) kills = net_rating_settings_006DEB68.max_kills[mode];
    if (kills < 0.0f) kills = 0.0f;
    if (net_rating_settings_006DEB68.max_deaths[mode] < deaths) deaths = net_rating_settings_006DEB68.max_deaths[mode];
    if (deaths < 0.0f) deaths = 0.0f;
    if (net_rating_settings_006DEB68.max_contribution[mode] < contribution) contribution = net_rating_settings_006DEB68.max_contribution[mode];
    if (contribution < 0.0f) contribution = 0.0f;
    if (net_rating_settings_006DEB68.max_objectives[mode] < objectiveCount) objectiveCount = net_rating_settings_006DEB68.max_objectives[mode];
    if (objectiveCount < 0.0f) objectiveCount = 0.0f;
    target = mp_results_block_006DEB68.target;
    teamTotal = target;
    if (teamTotal < captures) captures = teamTotal;
    if (captures < 0.0f) captures = 0.0f;
    if (net_rating_settings_006DEB68.max_returns < returns) returns = net_rating_settings_006DEB68.max_returns;
    if (returns < 0.0f) returns = 0.0f;
    if (mp_results_block_006DEB68.winner == mp_results_block_006DEB68.teams[slot]) win = 1.0f;
    contribution /= net_rating_settings_006DEB68.max_contribution[mode];
    objectiveCount /= net_rating_settings_006DEB68.max_objectives[mode];
    kills /= net_rating_settings_006DEB68.max_kills[mode];
    deaths /= net_rating_settings_006DEB68.max_deaths[mode];
    if (target > 0) captures /= teamTotal;
    returns /= net_rating_settings_006DEB68.max_returns;
    score = net_rating_settings_006DEB68.scale * (net_rating_settings_006DEB68.unk_00[mode] * win + net_rating_settings_006DEB68.unk_0C[mode] * kills
        + net_rating_settings_006DEB68.unk_18[mode] * deaths + net_rating_settings_006DEB68.unk_24[mode] * contribution + net_rating_settings_006DEB68.unk_30[mode] * objectiveCount
        + net_rating_settings_006DEB68.unk_3C[mode] * captures + net_rating_settings_006DEB68.unk_48[mode] * returns);
    return score;
}
/* localdecomp:end func_L39_006DEB68 */

/* localdecomp:start func_L39_006DEDF8 */
typedef struct {
    u8 pad0[0x140];
    s16 combat[30][2];
    s16 objectives[0x98];
    struct MpResultsBlockTeams teams[8];
} SummarizeTeamsMatch;
extern SummarizeTeamsMatch mp_results_block_006DEDF8;
f32 mp_skill_performance(s32);
f32 mp_skill_mean(s32, f32 *);
f32 mp_skill_standard_deviation(s32, f32 *);

/*
 * Compute team means and population deviations for ratings and performance. Accumulate combat
 * totals for the clan update.
 */
void mp_skill_summarize_teams(void) {
    s32 i;
    s32 j;
    s32 slot;
    struct MpResultsBlockTeams *team;

    for (i = 0; i < 8; i++) {
        if (mp_results_block_006DEDF8.teams[i].count > 0) {
            mp_results_block_006DEDF8.teams[i].mean_rating = mp_skill_mean(mp_results_block_006DEDF8.teams[i].count, mp_results_block_006DEDF8.teams[i].ratings);
            mp_results_block_006DEDF8.teams[i].mean_deviation = mp_skill_mean(mp_results_block_006DEDF8.teams[i].count, mp_results_block_006DEDF8.teams[i].deviations);
            mp_results_block_006DEDF8.teams[i].rating_spread = mp_skill_standard_deviation(mp_results_block_006DEDF8.teams[i].count, mp_results_block_006DEDF8.teams[i].ratings);
            for (j = 0; j < mp_results_block_006DEDF8.teams[i].count; j++) {
                slot = mp_results_block_006DEDF8.teams[i].ids[j];
                team = &mp_results_block_006DEDF8.teams[i];
                team->performance[j] = mp_skill_performance(slot);
                mp_results_block_006DEDF8.teams[i].kills += mp_results_block_006DEDF8.combat[slot][0];
                mp_results_block_006DEDF8.teams[i].deaths += mp_results_block_006DEDF8.combat[slot][1];
                mp_results_block_006DEDF8.teams[i].objective_total += mp_results_block_006DEDF8.objectives[slot];
            }
            mp_results_block_006DEDF8.teams[i].mean_score = mp_skill_mean(mp_results_block_006DEDF8.teams[i].count, mp_results_block_006DEDF8.teams[i].performance);
            mp_results_block_006DEDF8.teams[i].score_spread = mp_skill_standard_deviation(mp_results_block_006DEDF8.teams[i].count, mp_results_block_006DEDF8.teams[i].performance);
        }
    }
}
/* localdecomp:end func_L39_006DEDF8 */

/* localdecomp:start func_L39_006DF018 */
typedef struct {
    /* 0x00 */ char pad[0x18];
    /* 0x18 */ s32 status;
    /* 0x1C */ char pad2[0x2C];
    /* 0x48 */ LoadLocalBlock stats;
} LoadLocalAccountReply;
typedef struct {
    /* 0x00 */ char pad[0x30];
    /* 0x30 */ s32 *account;
    /* 0x34 */ char pad2[0x14];
    /* 0x48 */ void *players;
} LoadLocalLobby;
typedef struct {
    /* 0x00 */ char pad[0x88];
    /* 0x88 */ f32 ratings[4];
    /* 0x98 */ f32 deviations[4];
} LoadLocalNetwork;
__asm__(".extern D_L39_0024D760, 16");
extern LoadLocalBlock mp_local_skill_profile;
extern f32 net_rating_settings[];
extern LoadLocalAccountReply *mp_player_lookup_account_info(void *, s32);

/*
 * Load the signed-in player's rating block and supply initial ratings and deviations for unset
 * entries.
 */
void mp_skill_load_local(void) {
    LoadLocalLobby *lobby = (LoadLocalLobby *)mp_lobby_context;
    LoadLocalAccountReply *reply = mp_player_lookup_account_info(lobby->players, *lobby->account);
    LoadLocalNetwork *network;
    s32 i;

    if (reply != 0 && reply->status == 0) {
        mp_local_skill_profile = reply->stats;
        network = (LoadLocalNetwork *)mp_network_state;
        for (i = 0; i < 4; i++) {
            if (network->ratings[i] <= 0.0f) {
                network->ratings[i] = net_rating_settings[0xE0 / 4];
                network->deviations[i] = net_rating_settings[0xDC / 4];
            }
        }
    }
}
/* localdecomp:end func_L39_006DF018 */

/* localdecomp:start func_L39_006DF118 */
__asm__(".extern D_L39_0024D760, 16");
extern u8 mp_clan_skill_update_gate;
s32 mp_clan_refresh(void *, s32);
s32 mp_clan_request_members(void *);

typedef struct {
    /* 0x00 */ char pad[0x34];
    /* 0x34 */ u8 isLeader;
} RefreshMembershipLobby;

/*
 * Refresh clan membership. For the leader, request the member list and schedule a clan rating
 * update.
 */
void mp_skill_refresh_membership(void) {
    struct MpLobbyContext *lobby = (struct MpLobbyContext *)mp_lobby_context;
    RefreshMembershipLobby *clan = lobby->clan;
    mp_clan_refresh(clan, 0);
    if (clan->isLeader != 0) {
        mp_clan_request_members(clan);
        mp_clan_skill_update_gate = 1;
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
    char _p0[0x1C];
    s32 scores[8];
    char _p3C[0x190 - 0x3C];
} UpdateClanRecord;
__asm__(".extern D_L39_0024D760, 16");
void mp_memset(void *, s32, s32);
f32 mp_skill_mean(s32, f32 *);
extern s32 mp_ladder_read_stats(s32, s32, s32, s32 *);
extern void mp_ladder_write_stats(s32, s32, s32 *);

/*
 * As leader, average up to 64 members and the top four ratings for each category. Store all eight
 * scores in hundredths.
 */
void mp_skill_update_clan(void) {
    struct MpLobbyContext *lobby = (struct MpLobbyContext *)mp_lobby_context;
    UpdateClan *clan = lobby->clan;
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

    mp_clan_skill_update_gate = 0;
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
    mp_memset(sum, 0, sizeof(sum));
    memberCount = limit;
    mp_memset(top, 0, sizeof(top));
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
        topAverage[i] = mp_skill_mean(4, top[i]);
    }
    stats = *(s32 *)&lobby->ladder;
    if (clan->clanId == -1) {
        return;
    }
    if (mp_ladder_read_stats(stats, clan->clanId, 1, (s32 *)&profile) == 0) {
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
    mp_ladder_write_stats(stats, 1, (s32 *)&profile);
}
/* localdecomp:end func_L39_006DF168 */

/* localdecomp:start func_L39_006DF450 */
extern u8 net_rating_settings_short[];

/*
 * Write a scaled ratio once the numerator and games played meet their thresholds. Write zero if
 * ineligible or the divisor is not positive.
 */
void mp_skill_ratio(struct MpSkillStats *stats, s32 resultIndex, s32 numeratorIndex, s32 denominatorIndex) {
    s32 denominator;
    f32 scale;
    f32 divisor;
    f32 numerator;
    struct NetRatingSetting *tuning;

    tuning = net_rating_settings_short;
    numerator = (f32)((s32 *)stats)[numeratorIndex];
    if (tuning->unk_D0 < numerator) {
        denominator = ((s32 *)stats)[denominatorIndex];
        if (denominator > 0) {
            divisor = (f32)stats->divisor;
            if (tuning->unk_EC <= divisor) {
                scale = tuning->scale;
                divisor = (f32)denominator;
                ((s32 *)stats)[resultIndex] = (s32)(scale * numerator / divisor);
                return;
            }
        }
    }
    ((s32 *)stats)[resultIndex] = 0;
}
/* localdecomp:end func_L39_006DF450 */

/* localdecomp:start func_L39_006DF4E8 */

/* Gate a ratio on the combined sample count and games played. Write zero if unavailable. */
void mp_skill_paired_ratio(struct MpSkillStats *stats, s32 resultIndex, s32 numeratorIndex, s32 denominatorIndex) {
    s32 numerator = ((s32 *)stats)[numeratorIndex];
    s32 denominator = ((s32 *)stats)[denominatorIndex];

    if (net_rating_settings[52] < (f32)(numerator + denominator)) {
        if (denominator > 0 && net_rating_settings[59] <= (f32)stats->divisor) {
            ((s32 *)stats)[resultIndex] = (s32)(net_rating_settings[53] * (f32)numerator / (f32)denominator);
            return;
        }
    }
    ((s32 *)stats)[resultIndex] = 0;
}
/* localdecomp:end func_L39_006DF4E8 */

/* localdecomp:start func_L39_006DF598 */

/*
 * Return one to four icons for the player's rating and uncertainty. An unestablished rating
 * receives one icon.
 */
s32 mp_skill_icon_count(f32 rating, f32 deviation) {
    s32 ratingIcons;
    s32 confidenceIcons;
    ratingIcons = 1;
    if (deviation <= net_rating_settings[0x114 / 4]) {
        if (!(rating <= net_rating_settings[0x120 / 4])) {
            if (rating <= net_rating_settings[0x124 / 4]) {
                ratingIcons = 2;
            } else if (rating <= net_rating_settings[0x128 / 4]) {
                ratingIcons = 3;
            } else {
                ratingIcons = 4;
            }
        }
        /* Lower deviation can raise the minimum number of icons. */
        confidenceIcons = 1;
        if (deviation <= net_rating_settings[0x11C / 4]) {
            confidenceIcons = 3;
        } else if (deviation <= net_rating_settings[0x118 / 4]) {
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
    /* 0x00 */ s32 account_id;
    /* 0x04 */ char pad[0x30];
    /* 0x34 */ u8 isLeader;
} UpdateClanResultRecord;
__asm__(".extern D_L39_0024D760, 16");
extern struct MpResultsBlock mp_results_block_006DF640;
extern void mp_skill_paired_ratio(struct MpSkillStats *arg0, s32 arg1, s32 arg2, s32 arg3);

/*
 * For a clan leader, add the team's kills, deaths and result to the clan stats and update both
 * ratios.
 */
void mp_skill_update_clan_result(s32 slot) {
    struct MpLobbyContext *lobby = (struct MpLobbyContext *)mp_lobby_context;
    UpdateClanResultRecord *clan = lobby->clan;
    s32 stats[100];
    s32 ladder;
    s32 team;
    s32 win;
    s32 loss;

    if (clan->isLeader) {
        ladder = *(s32 *)&lobby->ladder;
        if (mp_ladder_read_stats(ladder, clan->account_id, 1, stats)) {
            win = 0;
            team = mp_results_block_006DF640.teams[slot];
            loss = 0;
            if (mp_results_block_006DF640.winning_team != -1) {
                if (mp_results_block_006DF640.winning_team == team) {
                    win = 1;
                    loss = 0;
                } else {
                    win = 0;
                    loss = 1;
                }
            }
            stats[0] += mp_results_block_006DF640.teams_2E8[team].kills;
            stats[1] += mp_results_block_006DF640.teams_2E8[team].deaths;
            mp_skill_paired_ratio(stats, 16, 0, 1);
            stats[2] += win;
            stats[3] += loss;
            mp_skill_paired_ratio(stats, 15, 2, 3);
            mp_ladder_write_stats(ladder, 1, stats);
        }
    }
}
/* localdecomp:end func_L39_006DF640 */
