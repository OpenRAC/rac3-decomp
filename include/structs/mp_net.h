#ifndef STRUCTS_MP_NET_H
#define STRUCTS_MP_NET_H

#include "common.h"

typedef struct {
    s32 words[13];
} MpPlayerStats;

/* PAL I5BOOTN, net state at 0x001A5CD0 and the settings object reached
 * through 0x00241640. The receive callbacks access both by player slot. */
typedef struct {
    u8 pad00[4];
    s32 connection;
    u8 pad08[0xBD - 8];
    u8 fieldbd;
    u8 padbe[0x128 - 0xBE];
    s32 time;
    s32 clientCount;
    s32 playerCount;
    s32 maxPlayers;
    s32 reservedA;
    s32 reservedB;
    u8 pad140[8];
    s32 clients[8];
    u8 host;
    u8 pad169[0x170 - 0x169];
    s32 offline;
    u8 pad174[0x2D8 - 0x174];
    s32 updateStatus;
    u8 pad2dc[0x480 - 0x2DC];
    s32 field480;
    u8 pad484[4];
    s32 field488;
    u8 pad48c[0x5F8 - 0x48C];
    s32 mode;
    u8 pad5fc[0x630 - 0x5FC];
    u8 waitingForAnswer;
    u8 pad631[3];
    s32 joinResult;
    s16 mapOption;
    u8 pad63a[2];
    s32 field63c;
    s32 requestClient[8];
    s32 requestState[8];
    s32 updatePending;
    s32 updateState;
    s32 updateIndex;
    s32 lastMessage[8];
    u8 pad6ac;
    u8 slotByClient[8];
    u8 pad6b5[0x7b0 - 0x6b5];
    s32 lastState[8];
    s32 lastHost;
} MpNetworkState;

typedef struct {
    char names[8][16];
    char clanTags[8][8];
    s16 skins[8];
    s16 teams[8];
    s16 clients[8];
    s16 states[8];
    s16 reservations[8];
    f32 ratingA[8];
    f32 ratingB[8];
    s32 accounts[8];
    s32 mapStart;
    s32 matchStart;
    s32 playerCount;
    s16 map;
    s16 field17e;
    s32 gameType;
    s32 rules;
    u8 options[21];
    s8 teamsEnabled;
    u8 talking;
    u8 option16;
    s32 objectId;
} MpGameSettings;

#endif
