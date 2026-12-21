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
void func_0014B008(void *);
extern void func_0011D534(void *, s32, s32);
extern void *func_001206F4(void *, void *);
extern void func_0014B008(void *);
extern void *D_L39_0024D760;
void func_0011D534(void *, s32, s32);
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern s32 func_00183BDC(void);
extern void func_L39_005958A0(s32, s32, s32);
extern void func_00195410(void);
extern u8 D_001A5CD0[];
extern s32 func_L39_006D8AD8(u8 *);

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
extern CreateRoomOptions D_L39_00240628 __attribute__((section(".sdata")));
__asm__(".extern D_L39_00241640, 16");
extern u8 *D_L39_00241640;
extern u8 D_L39_00249C80[];
extern u8 D_L39_00249C88[];
extern u8 D_001A5CD0[];
__asm__(".extern D_L39_0024D760, 16");
extern void *D_L39_0024D760;
extern u16 D_L39_00249C78[];
s32 func_L39_006D4188(u8 *);
s32 func_L39_006D40B0(void);

s32 func_L39_006CC458(s32, CreateSettings *);
s32 func_L39_006D4D48();
s32 func_0019B5C8(void);
s32 func_00120048(u8 *, u8 *, ...);
s32 func_L39_006D34D8(CreateState *, s32, void *, s32, s32, s32);
s32 func_L39_006D8AD8(u8 *);
extern void func_0011D534(void *, s32, s32);
s32 func_00183BDC(void);
s32 func_00120884(void *);
s32 func_0017E698(void *, void *, s32);
void func_L39_006D4030();
void func_00195410(void);
void func_0019B5E8(s32);
void func_00196468(void);
s32 func_00195810(void);
void func_0014AD08(s32, s32, s32, s32, s32, void *);
void func_00196380(CreateSettings *, s32, s32, s32, s32, s32, s32, s32, s32);
s32 func_00196478(s32);
s32 func_001205B0(void *, void *);
void func_0019BEB8(s32);
void func_0019CA28(s32);

/* mp_game_create: (game, settings, localPlayers, team) Create and join a world, publish its
 * settings and wait for matching game details. Return 1 on success or 0 after a failed setup. */
s32 func_L39_006D3A30(CreateState *game, CreateSettings *settings, s32 localPlayers, s32 team) {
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

    ok = func_L39_006D4D48(game);
    if (ok == 0) {
        return 0;
    }
    game->infoValid = 0;
    game->playersValid = 0;
    services = (CreateLobby *)D_L39_0024D760;
    D_L39_00240628.gameMode = func_L39_006CC458(0x11, settings);
    D_L39_00240628.rulesSet = func_L39_006CC458(0xC, settings);
    D_L39_00240628.option22 = func_L39_006CC458(0x16, settings);
    if (D_L39_00240628.rulesSet == 2) {
        team = *services->clans != func_L39_006CC458(0xD, settings);
    }
    lobby = (CreateLobby *)D_L39_0024D760;
    sessionKey = lobby->connection;
    func_0011D534(&packet, 0, 0xD4);
    packet.create.appId = func_00183BDC();
    packet.create.gameLevel = settings->gameLevel;
    packet.create.hostType = ((CreateNetwork *)D_001A5CD0)->hostFlag ? 4 : 0;
    func_L39_005958A0((s32)packet.create.gameName, (s32)settings, func_00120884(settings));
    func_L39_005958A0((s32)packet.create.password, (s32)settings->password, func_00120884(settings->password));
    packet.create.generic1 = settings->generic1;
    packet.create.generic2 = settings->generic2;
    packet.create.generic3 = settings->generic3;
    packet.create.maxPlayers = settings->maxPlayers;
    packet.create.minPlayers = settings->minPlayers;
    packet.create.skill = settings->skill;
    packet.create.rulesSet = settings->rulesSet;
    func_001206F4(packet.create.sessionKey, sessionKey);
    packet.create.messageId = D_L39_00249C78[0];
    game->createPending = 1;
    lobby->pending = 1;
    lobby->startedAt = (s32)func_00130760(func_0012DCB0(), 0x24000);
    if (func_0017E698(&packet, func_L39_006D4030, 0) != 0) {
        game->createPending = 0;
        lobby->error = 0x29;
        if (lobby->firstError == 0) {
            lobby->firstError = 0x29;
        }
        return 0;
    }
    while (game->createPending != 0) {
        lobby->pumping = 1;
        func_00195410();
        lobby->pumping = 0;
        if (func_L39_006D8AD8((u8 *)lobby) == 0) {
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
    ok = func_L39_006D34D8(game, func_0019B5C8(), settings->password, localPlayers, team, packet.create.hostType);
    if (ok == 0) {
        goto fail;
    }
    network = (CreateNetwork *)D_001A5CD0;
    func_0019B5E8(1);
    func_00196468();
    network->localPlayers = localPlayers;
    network->playerCount = localPlayers;
    network->maxPlayers = settings->maxPlayers;
    network->team = team;
    network->reservedA = settings->reservedA;
    network->reservedB = settings->reservedB;
    network->initialA = settings->reservedA;
    network->initialB = settings->reservedB;
    network->map = func_L39_006CC458(0x10, settings) + 0x27;
    func_001206F4(network->password, settings->password);
    if (D_L39_00241640 != 0) {
        *(u16 *)(D_L39_00241640 + 0x17C) = network->map;
    }
    if (network->joinFlag != 0) {
        if (func_00195810() != 0) {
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
    func_001206F4(packet.join.name, playerName);
    if ((u32)func_00120884(playerName) < 0xA) {
        func_00120048(packet.join.guestName, D_L39_00249C80, playerName, 2);
    } else {
        func_00120048(packet.join.guestName, D_L39_00249C88, playerName, 2);
    }
    func_0014AD08(0x50, ((CreateNetwork *)D_001A5CD0)->connection, -1, D_L39_00240628.joinMessage, 0x58, &packet);
    func_00196380(settings, settings->minPlayers, settings->maxPlayers, settings->gameLevel, settings->skill, settings->rulesSet, settings->generic1, settings->generic2, settings->generic3);
    func_0014B008(&handle);
    ok = func_00196478(handle);
    if (ok == 0) {
        goto fail;
    }
    details = game->infoValid ? (CreateGameInfo *)((u8 *)game + 0xE4) : 0;
    attempt = 0;
    func_L39_005958A0((s32)&packet, (s32)settings, func_00120884(settings));
    while (details == 0 || func_001205B0(details->gameName, &packet) != 0) {
        attempt++;
        if (game->infoPending == 0) {
            ok = func_L39_006D4188((u8 *)game);
        } else {
            services->pending = 1;
            services->startedAt = (s32)func_00130760(func_0012DCB0(), 0x24000);
        }
        while (game->infoPending != 0) {
            services->pumping = 1;
            func_00195410();
            services->pumping = 0;
            if (func_L39_006D8AD8((u8 *)services) == 0) {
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
        ((s32 (*)(CreateState *))func_L39_006D40B0)(game);
        return ok;
    }
    func_0019BEB8(6);
    func_0019CA28(1);
    return ok;
}
/* localdecomp:end func_L39_006D3A30 */
