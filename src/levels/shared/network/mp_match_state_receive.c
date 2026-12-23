#include "common.h"

/* localdecomp:start func_L39_0066FA90 */
typedef struct { u8 b[8]; } B8_0066FA90;
typedef struct { u8 b[16]; } B16_0066FA90;
typedef struct { u8 b[32]; } B32_0066FA90;
typedef struct {
    u8 b0;
    u8 p1[3];
    s32 w4;
    s32 w8;
    u8 bC;
    u8 bD;
    s16 hE;
    s16 h10;
    u8 b12[8];
    u8 p1A[2];
    s32 w1C;
    B32_0066FA90 c20;
    B16_0066FA90 c40;
    B8_0066FA90 c50;
    B8_0066FA90 c58;
    B8_0066FA90 c60;
} P_0066FA90;
typedef struct {
    u8 p0[0x88];
    s32 arr[8];
} T20C_0066FA90;
typedef struct {
    u8 p0[8];
    s32 w8;
    s32 wC;
} T210_0066FA90;
typedef struct {
    B32_0066FA90 c0;
    B8_0066FA90 c20;
    u8 p28[8];
    B8_0066FA90 c30;
    B8_0066FA90 c38;
    u8 p40[0x180 - 0x40];
    B16_0066FA90 c180;
} Q_0066FA90;
typedef struct {
    s32 w0;
    s32 w4;
    s32 w8;
    s32 wC;
    s32 w10;
    u8 p14[4];
    Q_0066FA90 q;
    u8 p1A8[0x20C - 0x1A8 - 0x0];
    T20C_0066FA90 *p20C;
    T210_0066FA90 *p210;
} S_0066FA90;
extern S_0066FA90 D_L39_00352940;
extern u8 D_001A64A4[];
extern u8 D_001A5D8C[];
extern void func_L39_00670D90(s32);

/* Handles a match message: 0x82 is the final state, which is copied in before the match is
   ended; 0x80 sets a byte in D_001A64A4; 0x81 is ignored; anything else is the current match
   state to adopt. */
void func_L39_0066FA90(P_0066FA90 *msg) {
    s32 i;
    if (msg->bC == 0x81) {
        return;
    }
    if (msg->bC == 0x80) {
        D_001A64A4[0] = 0x40;
    } else if (msg->bC == 0x82) {
        Q_0066FA90 *stats = &D_L39_00352940.q;
        stats->c0 = msg->c20;
        stats->c180 = msg->c40;
        stats->c20 = msg->c50;
        stats->c30 = msg->c58;
        stats->c38 = msg->c60;
        D_L39_00352940.p210->wC = msg->h10;
        D_L39_00352940.p210->w8 = msg->hE;
        D_L39_00352940.w10 = msg->w1C;
        func_L39_00670D90(msg->b0);
    } else {
        D_L39_00352940.w8 = msg->bC;
        D_L39_00352940.wC = msg->bD;
        D_L39_00352940.w0 = msg->w4;
        D_L39_00352940.w4 = msg->w8;
        D_001A5D8C[0] = 0;
        for (i = 0; i < 8; i++) {
            D_L39_00352940.p20C->arr[i] = msg->b12[i];
        }
    }
}
/* localdecomp:end func_L39_0066FA90 */
