#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/globals_network.h"
#include "structs/network_types.h"

/* localdecomp:start func_L39_0066F948 */
typedef struct {
    /* 0x00 */ u8 b[8];
} T8_0066F948;


typedef struct {
    s32 unk_00;
    s32 unk_04;
    u8 unk_08;
    u8 pad9[3];
    u8 unk_0C;
    u8 pad_D[3];
    s32 unk_10;
    u8 pad14[4];
    MpMatchEndBroadcastView unk_18;
    T8_0066F948 unk_38;
    u8 pad40[8];
    T8_0066F948 unk_48;
    T8_0066F948 unk_50;
    u8 pad58[0x198 - 0x58];
    MpMatchStateSendView unk_198;
    u8 pad1A8[0x20C - 0x1A8];
    struct MpScoreTableTbl *unk_20C;
} MpMatchStateSource;

typedef struct {
    u8 unk_00;
    u8 pad1[3];
    s32 unk_04;
    s32 unk_08;
    u8 unk_0C;
    u8 unk_0D;
    u8 pad_E[4];
    u8 unk_12[8];
    u8 pad1A[2];
    s32 unk_1C;
    MpMatchEndBroadcastView unk_20;
    MpMatchStateSendView unk_40;
    T8_0066F948 unk_50;
    T8_0066F948 unk_58;
    T8_0066F948 unk_60;
} MpMatchStateOutMsg;


extern struct MpNetworkState mp_network_state;
extern MpMatchStateSource mp_score_table;
extern s32 D_L39_002405BC;
extern void dme_send_app(s32, s32, s32, s32, s32, void *);

/* Sends the current match state, including statistics and the eight team slot states, to peer
   arg0 (-1 for all). */
void mp_match_state_send(s32 peer) {
    MpMatchStateOutMsg msg;
    s32 i;
    msg.unk_0C = mp_score_table.unk_08;
    msg.unk_0D = mp_score_table.unk_0C;
    msg.unk_04 = mp_score_table.unk_00;
    msg.unk_08 = mp_score_table.unk_04;
    msg.unk_1C = -1;
    msg.unk_20 = mp_score_table.unk_18;
    msg.unk_40 = mp_score_table.unk_198;
    msg.unk_50 = mp_score_table.unk_38;
    msg.unk_58 = mp_score_table.unk_48;
    msg.unk_60 = mp_score_table.unk_50;
    mp_network_state.unk_BC = 0;
    for (i = 0; i < 8; i++) {
        msg.unk_12[i] = ((struct MpScoreTableTblArr *)&mp_score_table.unk_20C->arr)[i].unk_00;
    }
    if (mp_network_state.offline == 0) {
        dme_send_app(mp_network_state.reliable | 0x40, mp_network_state.connection, peer, D_L39_002405BC, 0x68, &msg);
    }
}
/* localdecomp:end func_L39_0066F948 */
