#ifndef STRUCTS_MP_NET_H
#define STRUCTS_MP_NET_H

#include "common.h"

typedef struct {
    s32 words[13];
} MpPlayerStats;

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
