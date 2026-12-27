#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/globals_network.h"
#include "structs/network_types.h"

/* localdecomp:start func_L39_0066FA90 */
typedef struct {
    /* 0x00 */ u8 b[8];
} B8_0066FA90;
typedef struct {
    /* 0x00 */ u8 b[32];
} B32;
typedef struct {
    u8 reason;
    u8 unk_01[3];
    s32 unk_04;
    s32 unk_08;
    u8 unk_0C;
    u8 unk_0D;
    s16 unk_0E;
    s16 unk_10;
    u8 unk_12[8];
    u8 unk_1A[2];
    s32 unk_1C;
    B32 unk_20;
    MpMatchStateReceiveView unk_40;
    B8_0066FA90 unk_50;
    B8_0066FA90 unk_58;
    B8_0066FA90 unk_60;
} MpMatchStateMsg;
typedef struct {
    B32 unk_00;
    B8_0066FA90 unk_20;
    u8 unk_28[8];
    B8_0066FA90 unk_30;
    B8_0066FA90 unk_38;
    u8 unk_40[0x180 - 0x40];
    MpMatchStateReceiveView unk_180;
} MpMatchStats;
typedef struct {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
    u8 unk_14[4];
    MpMatchStats stats;
    u8 unk_1A8[0x20C - 0x1A8 - 0x0];
    struct MpScoreTableTbl *unk_20C;
    struct MpScoreTableUnk210 *unk_210;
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
    if (msg->unk_0C == 0x81) {
        return;
    }
    if (msg->unk_0C == 0x80) {
        D_001A64A4[0] = 0x40;
    } else if (msg->unk_0C == 0x82) {
        MpMatchStats *stats = &mp_score_table.stats;
        stats->unk_00 = msg->unk_20;
        stats->unk_180 = msg->unk_40;
        stats->unk_20 = msg->unk_50;
        stats->unk_30 = msg->unk_58;
        stats->unk_38 = msg->unk_60;
        mp_score_table.unk_210->unk_0C = msg->unk_10;
        mp_score_table.unk_210->unk_08 = msg->unk_0E;
        mp_score_table.unk_10 = msg->unk_1C;
        mp_match_finish(msg->reason);
    } else {
        mp_score_table.unk_08 = msg->unk_0C;
        mp_score_table.unk_0C = msg->unk_0D;
        mp_score_table.unk_00 = msg->unk_04;
        mp_score_table.unk_04 = msg->unk_08;
        D_001A5D8C[0] = 0;
        for (i = 0; i < 8; i++) {
            mp_score_table.unk_20C->arr[i] = msg->unk_12[i];
        }
    }
}
/* localdecomp:end func_L39_0066FA90 */
