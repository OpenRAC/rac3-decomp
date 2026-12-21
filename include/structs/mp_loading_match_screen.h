#ifndef STRUCTS_MP_LOADING_MATCH_SCREEN_H
#define STRUCTS_MP_LOADING_MATCH_SCREEN_H

#include "common.h"

/* PAL mp_core layouts from the matched accesses in src/mp_core/loading/match_screen.c. */

typedef struct {
    u8 hiddenRows[0xC];
    s32 mapIndex;
    s32 timer;
    s32 phase;
    u8 pad18[8];
    f32 cameraX;
    f32 cameraY;
    s32 cameraZ;
    u8 pad2C[4];
    f32 rotationX;
    f32 rotationY;
    f32 rotationZ;
    u8 pad3C[4];
    char mapName0[0x20];
    char mapName1[0x20];
    char mapName2[0x20];
    char mapName3[0x20];
    char mapName4[0x20];
    char mapName5[0x20];
    char mapName6[0x20];
    char mapName7[0x20];
    char mapName8[0x20];
    char mapName9[0x20];
    char modeText[0x20];
    char timeText[0x20];
    char scoreText[0x20];
    char option22Text[0x20];
    char option0Text[0x20];
    char option7Text[0x20];
    char option12Text[0x21];
    char option19Text[0x20];
    char option18Text[0x20];
    char option20Text[0x20];
    char weaponsTitle[0x20];
    char mapLabel[0x20];
    char modeLabel[0x20];
    char scoreLabel[0x20];
    char timeLabel[0x20];
    char option22Label[0x20];
    char option0Label[0x20];
    char option7Label[0x20];
    char option12Label[0x20];
    char option19Label[0x20];
    char option18Label[0x20];
    char option20Label[0x20];
    u8 pad441[0x160];
    char tip[0x20];
    u8 pad5C1[0xE3];
    s32 tipId;
    s32 timeLimit;
    u8 weapon3;
    u8 weapon1;
    u8 weapon2;
    u8 weapon4;
    u8 weapon5;
    u8 weapon6;
    u8 weapon9;
    u8 weapon7;
} MatchLoadingScreen;

#endif
