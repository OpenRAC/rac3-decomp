#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0066FA90 (src/levels/shared/L39_0066FA90.c) */
/* localdecomp:start func_L39_0066D140 */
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
} MpMatchStateMsg;
typedef struct {
    u8 p0[0x88];
    s32 arr[8];
} MpMatchTeamSlots;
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
} MpMatchStats;
typedef struct {
    s32 w0;
    s32 w4;
    s32 w8;
    s32 wC;
    s32 w10;
    u8 p14[4];
    MpMatchStats q;
    u8 p1A8[0x20C - 0x1A8 - 0x0];
    MpMatchTeamSlots *p20C;
    T210_0066FA90 *p210;
} MpMatchState;
extern MpMatchState D_L39_00352A40;
extern u8 D_001A6624[];
extern u8 D_001A5F0C[];
extern void mp_match_finish_us(s32);

/* Applies a received network or save packet by its type byte: 0x81 is ignored, 0x80 sets a global
 * to 0x40, 0x82 copies its blocks into the global state and calls `mp_match_finish_us`, others copy
 * the header fields and eight bytes. */
void mp_match_state_receive_us(MpMatchStateMsg *pkt) {
    s32 i;
    if (pkt->bC == 0x81) {
        return;
    }
    if (pkt->bC == 0x80) {
        D_001A6624[0] = 0x40;
    } else if (pkt->bC == 0x82) {
        MpMatchStats *q = &D_L39_00352A40.q;
        q->c0 = pkt->c20;
        q->c180 = pkt->c40;
        q->c20 = pkt->c50;
        q->c30 = pkt->c58;
        q->c38 = pkt->c60;
        D_L39_00352A40.p210->wC = pkt->h10;
        D_L39_00352A40.p210->w8 = pkt->hE;
        D_L39_00352A40.w10 = pkt->w1C;
        mp_match_finish_us(pkt->b0);
    } else {
        D_L39_00352A40.w8 = pkt->bC;
        D_L39_00352A40.wC = pkt->bD;
        D_L39_00352A40.w0 = pkt->w4;
        D_L39_00352A40.w4 = pkt->w8;
        D_001A5F0C[0] = 0;
        for (i = 0; i < 8; i++) {
            D_L39_00352A40.p20C->arr[i] = pkt->b12[i];
        }
    }
}
/* localdecomp:end func_L39_0066D140 */
