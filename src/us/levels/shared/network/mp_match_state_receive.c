#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/network_types.h"

/* localdecomp:start func_L39_0066D140 */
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
    u8 unk_00[0x88];
    s32 arr[8];
} MpMatchTeamSlots;
typedef struct {
    u8 unk_00[8];
    s32 unk_08;
    s32 unk_0C;
} T210;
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
    MpMatchStats q;
    u8 unk_1A8[0x20C - 0x1A8 - 0x0];
    MpMatchTeamSlots *unk_20C;
    T210 *unk_210;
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
    if (pkt->unk_0C == 0x81) {
        return;
    }
    if (pkt->unk_0C == 0x80) {
        D_001A6624[0] = 0x40;
    } else if (pkt->unk_0C == 0x82) {
        MpMatchStats *q = &D_L39_00352A40.q;
        q->unk_00 = pkt->unk_20;
        q->unk_180 = pkt->unk_40;
        q->unk_20 = pkt->unk_50;
        q->unk_30 = pkt->unk_58;
        q->unk_38 = pkt->unk_60;
        D_L39_00352A40.unk_210->unk_0C = pkt->unk_10;
        D_L39_00352A40.unk_210->unk_08 = pkt->unk_0E;
        D_L39_00352A40.unk_10 = pkt->unk_1C;
        mp_match_finish_us(pkt->reason);
    } else {
        D_L39_00352A40.unk_08 = pkt->unk_0C;
        D_L39_00352A40.unk_0C = pkt->unk_0D;
        D_L39_00352A40.unk_00 = pkt->unk_04;
        D_L39_00352A40.unk_04 = pkt->unk_08;
        D_001A5F0C[0] = 0;
        for (i = 0; i < 8; i++) {
            D_L39_00352A40.unk_20C->arr[i] = pkt->unk_12[i];
        }
    }
}
/* localdecomp:end func_L39_0066D140 */
