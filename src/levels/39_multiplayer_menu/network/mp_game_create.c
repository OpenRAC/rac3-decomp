#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

typedef struct BuddyListFetch {
    u8 f0;
    u8 pad1[7];
    u8 f8;
    u8 pad9[3];
    s32 fC;
} BuddyListFetch;

/* declared by functions of L39_006CCE90.c, which this file was cut from */
extern void *mp_lobby_context;
extern u8 mp_network_state[];
extern long timer_ticks(void);
extern long func_00130760(long, long);
extern void net_set_request_status(s32);
extern s32 net_get_request_status(void);
void mp_strncpy(s32, s32, s32);
void *mp_strcpy(void *, void *);
long timer_ticks(void);
long func_00130760(long, long);
void net_set_request_status(s32);
s32 net_get_request_status(void);
void mp_net_pump(void);
s32 net_request_check_timeout(u8 *);
void mp_clan_set_opponent(void *, s32, s32);
extern u16 mp_clan_message_id[];
extern void *mp_strcpy(void *, void *);

/* declared by functions of L39_006D08E8.c, which this file was cut from */
void dme_get_time(void *);
extern void mp_memset(void *, s32, s32);
extern void *mp_strcpy(void *, void *);
extern void dme_get_time(void *);
extern void *mp_lobby_context;
void mp_memset(void *, s32, s32);
extern long timer_ticks(void);
extern long func_00130760(long, long);
extern s32 medius_get_application_id(void);
extern void text_to_utf8_n(s32, s32, s32);
extern void mp_net_pump(void);
extern u8 mp_network_state[];
extern s32 net_request_check_timeout(u8 *);

/* localdecomp:start func_L39_006D3A30 */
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
    u8 pad1D[0x13];
    s32 *account;
    u8 pad34[4];
    s32 *clans;
    u8 pad3C[0x14];
    void *connection;
} CreateLobby;

typedef struct {
    u8 pad0;
    u8 createPending;
    u8 infoValid;
    u8 infoPending;
    u8 pad4[0xD];
    u8 playersValid;
} CreateState;

typedef struct {
    u8 name[0x20];
    s32 minPlayers;
    s32 maxPlayers;
    s32 gameLevel;
    s32 skill;
    u8 pad30[0x104];
    u8 gameName[0x40];
    s32 rulesSet;
    s32 generic1;
    s32 generic2;
    s32 generic3;
} CreateGameInfo;

typedef struct {
    u8 name[0x140];
    u8 password[0x24];
    s32 maxPlayers;
    s32 minPlayers;
    s32 gameLevel;
    s32 skill;
    s32 rulesSet;
    s32 generic1;
    s32 generic2;
    s32 generic3;
    s32 reservedA;
    s32 reservedB;
} CreateSettings;

typedef struct {
    u8 pad0[4];
    s32 connection;
    u8 pad8[4];
    s32 localPlayers;
    u8 pad10[4];
    s32 map;
    s32 team;
    s32 skin;
    u8 pad20[0x3E];
    u8 playerName[0xA0];
    u8 password[0x32];
    s32 playerCount;
    s32 maxPlayers;
    s32 reservedA;
    s32 reservedB;
    s32 initialA;
    s32 initialB;
    u8 pad148[0x34];
    s32 joinFlag;
    u8 pad180[0x148];
    u8 hostFlag;
} CreateNetwork;

typedef union {
    struct {
        u16 messageId;
        u8 pad2[0x13];
        u8 sessionKey[0x13];
        s32 appId;
        s32 minPlayers;
        s32 maxPlayers;
        s32 gameLevel;
        u8 gameName[0x40];
        u8 password[0x40];
        s32 skill;
        s32 rulesSet;
        s32 generic1;
        s32 generic2;
        s32 generic3;
        s32 hostType;
        u8 padD0[4];
    } create;
    struct {
        s32 localPlayers;
        s32 accountId;
        u8 pad8[0x20];
        u16 team0;
        u16 team1;
        u16 skin0;
        u16 skin1;
        u8 name[0x10];
        u8 guestName[0x40];
    } join;
} CreatePacket;

typedef struct {
    s32 gameMode;
    s32 rulesSet;
    u8 pad8[4];
    s32 option22;
    u8 pad10[0x10];
    s32 joinMessage;
} CreateRoomOptions;
extern CreateRoomOptions mp_match_rules __attribute__((section(".sdata")));
__asm__(".extern D_L39_00241640, 16");
extern u8 *mp_match_settings_ptr;
extern u8 mp_guest_name_format[];
extern u8 mp_guest_long_name_format[];
extern u8 mp_network_state[];
__asm__(".extern D_L39_0024D760, 16");
extern void *mp_lobby_context;
extern u16 mp_game_message_id[];
s32 mp_game_request_info(u8 *);
s32 mp_game_leave(void);

s32 mp_game_settings_extract_request(s32, CreateSettings *);
s32 mp_game_drain_queries();
s32 net_get_world_id(void);
s32 mp_sprintf(u8 *, u8 *, ...);
s32 mp_game_join(CreateState *, s32, void *, s32, s32, s32);
s32 net_request_check_timeout(u8 *);
extern void mp_memset(void *, s32, s32);
s32 medius_get_application_id(void);
s32 mp_strlen(void *);
s32 medius_send_game_create(void *, void *, s32);
void mp_game_create_reply();
void mp_net_pump(void);
void net_set_world_status(s32);
void net_request_world_report(void);
s32 net_join_session(void);
void dme_send_app(s32, s32, s32, s32, s32, void *);
void net_prepare_world_report(CreateSettings *, s32, s32, s32, s32, s32, s32, s32, s32);
s32 net_send_world_report(s32);
s32 mp_strcmp(void *, void *);
void net_start_voice_timer(s32);
void voice_set_team_route(s32);

/* mp_game_create: (game, settings, localPlayers, team) Create and join a world, publish its
 * settings and wait for matching game details. Return 1 on success or 0 after a failed setup. */
s32 mp_game_create(CreateState *game, CreateSettings *settings, s32 localPlayers, s32 team) {
    CreateLobby *lobby;
    CreateLobby *services;
    CreateNetwork *network;
    CreateGameInfo *details;
    void *sessionKey;
    u8 *playerName;
    s32 ok;
    s32 attempt;
    s32 handle;
    u16 firstTeam;
    u16 firstSkin;
    CreatePacket packet;

    ok = mp_game_drain_queries(game);
    if (ok == 0) {
        return 0;
    }
    game->infoValid = 0;
    game->playersValid = 0;
    services = (CreateLobby *)mp_lobby_context;
    mp_match_rules.gameMode = mp_game_settings_extract_request(0x11, settings);
    mp_match_rules.rulesSet = mp_game_settings_extract_request(0xC, settings);
    mp_match_rules.option22 = mp_game_settings_extract_request(0x16, settings);
    if (mp_match_rules.rulesSet == 2) {
        team = *services->clans != mp_game_settings_extract_request(0xD, settings);
    }
    lobby = (CreateLobby *)mp_lobby_context;
    sessionKey = lobby->connection;
    mp_memset(&packet, 0, 0xD4);
    packet.create.appId = medius_get_application_id();
    packet.create.gameLevel = settings->gameLevel;
    packet.create.hostType = ((CreateNetwork *)mp_network_state)->hostFlag ? 4 : 0;
    text_to_utf8_n((s32)packet.create.gameName, (s32)settings, mp_strlen(settings));
    text_to_utf8_n((s32)packet.create.password, (s32)settings->password, mp_strlen(settings->password));
    packet.create.generic1 = settings->generic1;
    packet.create.generic2 = settings->generic2;
    packet.create.generic3 = settings->generic3;
    packet.create.maxPlayers = settings->maxPlayers;
    packet.create.minPlayers = settings->minPlayers;
    packet.create.skill = settings->skill;
    packet.create.rulesSet = settings->rulesSet;
    mp_strcpy(packet.create.sessionKey, sessionKey);
    packet.create.messageId = mp_game_message_id[0];
    game->createPending = 1;
    lobby->pending = 1;
    lobby->startedAt = (s32)func_00130760(timer_ticks(), 0x24000);
    if (medius_send_game_create(&packet, mp_game_create_reply, 0) != 0) {
        game->createPending = 0;
        lobby->error = 0x29;
        if (lobby->firstError == 0) {
            lobby->firstError = 0x29;
        }
        return 0;
    }
    while (game->createPending != 0) {
        lobby->pumping = 1;
        mp_net_pump();
        lobby->pumping = 0;
        if (net_request_check_timeout((u8 *)lobby) == 0) {
            ok = 0;
            break;
        }
    }
    lobby->pending = 0;
    game->createPending = 0;
    if (lobby->error != 0) {
        ok = 0;
    }
    lobby->error = 0;
    if (ok == 0) {
        goto fail;
    }
    ok = mp_game_join(game, net_get_world_id(), settings->password, localPlayers, team, packet.create.hostType);
    if (ok == 0) {
        goto fail;
    }
    network = (CreateNetwork *)mp_network_state;
    net_set_world_status(1);
    net_request_world_report();
    network->localPlayers = localPlayers;
    network->playerCount = localPlayers;
    network->maxPlayers = settings->maxPlayers;
    network->team = team;
    network->reservedA = settings->reservedA;
    network->reservedB = settings->reservedB;
    network->initialA = settings->reservedA;
    network->initialB = settings->reservedB;
    network->map = mp_game_settings_extract_request(0x10, settings) + 0x27;
    mp_strcpy(network->password, settings->password);
    if (mp_match_settings_ptr != 0) {
        *(u16 *)(mp_match_settings_ptr + 0x17C) = network->map;
    }
    if (network->joinFlag != 0) {
        if (net_join_session() != 0) {
            ok = 0;
        }
    }
    if (ok == 0) {
        goto fail;
    }
    playerName = network->playerName;
    packet.join.accountId = *services->account;
    packet.join.localPlayers = network->localPlayers;
    firstSkin = network->skin;
    firstTeam = network->team;
    packet.join.team0 = firstTeam;
    packet.join.team1 = firstTeam;
    packet.join.skin0 = firstSkin;
    packet.join.skin1 = firstSkin;
    mp_strcpy(packet.join.name, playerName);
    if ((u32)mp_strlen(playerName) < 0xA) {
        mp_sprintf(packet.join.guestName, mp_guest_name_format, playerName, 2);
    } else {
        mp_sprintf(packet.join.guestName, mp_guest_long_name_format, playerName, 2);
    }
    dme_send_app(0x50, ((CreateNetwork *)mp_network_state)->connection, -1, mp_match_rules.joinMessage, 0x58, &packet);
    net_prepare_world_report(settings, settings->minPlayers, settings->maxPlayers, settings->gameLevel, settings->skill, settings->rulesSet, settings->generic1, settings->generic2, settings->generic3);
    dme_get_time(&handle);
    ok = net_send_world_report(handle);
    if (ok == 0) {
        goto fail;
    }
    details = game->infoValid ? (CreateGameInfo *)((u8 *)game + 0xE4) : 0;
    attempt = 0;
    text_to_utf8_n((s32)&packet, (s32)settings, mp_strlen(settings));
    while (details == 0 || mp_strcmp(details->gameName, &packet) != 0) {
        attempt++;
        if (game->infoPending == 0) {
            ok = mp_game_request_info((u8 *)game);
        } else {
            services->pending = 1;
            services->startedAt = (s32)func_00130760(timer_ticks(), 0x24000);
        }
        while (game->infoPending != 0) {
            services->pumping = 1;
            mp_net_pump();
            services->pumping = 0;
            if (net_request_check_timeout((u8 *)services) == 0) {
                ok = 0;
                break;
            }
        }
        services->pending = 0;
        details = game->infoValid ? (CreateGameInfo *)((u8 *)game + 0xE4) : 0;
        if (details != 0 && (details->generic3 != settings->generic3 || details->generic2 != settings->generic2
                || details->generic1 != settings->generic1 || details->skill != settings->skill
                || details->rulesSet != settings->rulesSet || details->gameLevel != settings->gameLevel
                || details->minPlayers != settings->minPlayers || details->maxPlayers != settings->maxPlayers)) {
            details = 0;
        }
        /* Stop after 21 attempts to read back the published settings. */
        if (attempt >= 0x15) {
            services->error = 2;
            if (services->firstError == 0) {
                services->firstError = 2;
            }
            ok = 0;
            break;
        }
    }
    if (ok == 0) {
fail:
        ((s32 (*)(CreateState *))mp_game_leave)(game);
        return ok;
    }
    net_start_voice_timer(6);
    voice_set_team_route(1);
    return ok;
}
/* localdecomp:end func_L39_006D3A30 */
