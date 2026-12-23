#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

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
extern MpMatchState mp_score_table;
extern u8 D_001A64A4[];
extern u8 D_001A5D8C[];
extern void mp_match_finish(s32);

/* Handles a match message: 0x82 is the final state, which is copied in before the match is
   ended; 0x80 sets a byte in D_001A64A4; 0x81 is ignored; anything else is the current match
   state to adopt. */
void mp_match_state_receive(MpMatchStateMsg *msg) {
    s32 i;
    if (msg->bC == 0x81) {
        return;
    }
    if (msg->bC == 0x80) {
        D_001A64A4[0] = 0x40;
    } else if (msg->bC == 0x82) {
        MpMatchStats *stats = &mp_score_table.q;
        stats->c0 = msg->c20;
        stats->c180 = msg->c40;
        stats->c20 = msg->c50;
        stats->c30 = msg->c58;
        stats->c38 = msg->c60;
        mp_score_table.p210->wC = msg->h10;
        mp_score_table.p210->w8 = msg->hE;
        mp_score_table.w10 = msg->w1C;
        mp_match_finish(msg->b0);
    } else {
        mp_score_table.w8 = msg->bC;
        mp_score_table.wC = msg->bD;
        mp_score_table.w0 = msg->w4;
        mp_score_table.w4 = msg->w8;
        D_001A5D8C[0] = 0;
        for (i = 0; i < 8; i++) {
            mp_score_table.p20C->arr[i] = msg->b12[i];
        }
    }
}
/* localdecomp:end func_L39_0066FA90 */
