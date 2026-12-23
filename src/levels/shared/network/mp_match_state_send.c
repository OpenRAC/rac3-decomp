#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0066F948 */
typedef struct { u8 b[8]; } T8_0066F948;
typedef struct { u8 b[16]; } T16_0066F948;
typedef struct { u8 b[32]; } T32_0066F948;

typedef struct {
    u8 b;
    u8 pad[3];
} MpMatchSlotEntry;

typedef struct {
    u8 pad0[0x88];
    MpMatchSlotEntry f88[8];
} MpMatchSlotSource;

typedef struct {
    s32 f0;
    s32 f4;
    u8 b8;
    u8 pad9[3];
    u8 bC;
    u8 pad_D[3];
    s32 f10;
    u8 pad14[4];
    T32_0066F948 f18;
    T8_0066F948 f38;
    u8 pad40[8];
    T8_0066F948 f48;
    T8_0066F948 f50;
    u8 pad58[0x198 - 0x58];
    T16_0066F948 f198;
    u8 pad1A8[0x20C - 0x1A8];
    MpMatchSlotSource *f20C;
} MpMatchStateSource;

typedef struct {
    u8 b0;
    u8 pad1[3];
    s32 f4;
    s32 f8;
    u8 bC;
    u8 bD;
    u8 pad_E[4];
    u8 b12[8];
    u8 pad1A[2];
    s32 f1C;
    T32_0066F948 f20;
    T16_0066F948 f40;
    T8_0066F948 f50;
    T8_0066F948 f58;
    T8_0066F948 f60;
} MpMatchStateOutMsg;

typedef struct {
    u8 pad0[4];
    s32 w4;
    u8 pad8[0xBC - 8];
    u8 bBC;
    u8 padBD[0x170 - 0xBD];
    s32 w170;
    u8 pad174[0x7D4 - 0x174];
    u8 b7D4;
} MpSendNetState;

extern MpSendNetState mp_network_state;
extern MpMatchStateSource mp_score_table;
extern s32 D_L39_002405BC;
extern void dme_send_app(s32, s32, s32, s32, s32, void *);

/* Sends the current match state, including statistics and the eight team slot states, to peer
   arg0 (-1 for all). */
void mp_match_state_send(s32 peer) {
    MpMatchStateOutMsg msg;
    s32 i;
    msg.bC = mp_score_table.b8;
    msg.bD = mp_score_table.bC;
    msg.f4 = mp_score_table.f0;
    msg.f8 = mp_score_table.f4;
    msg.f1C = -1;
    msg.f20 = mp_score_table.f18;
    msg.f40 = mp_score_table.f198;
    msg.f50 = mp_score_table.f38;
    msg.f58 = mp_score_table.f48;
    msg.f60 = mp_score_table.f50;
    mp_network_state.bBC = 0;
    for (i = 0; i < 8; i++) {
        msg.b12[i] = mp_score_table.f20C->f88[i].b;
    }
    if (mp_network_state.w170 == 0) {
        dme_send_app(mp_network_state.b7D4 | 0x40, mp_network_state.w4, peer, D_L39_002405BC, 0x68, &msg);
    }
}
/* localdecomp:end func_L39_0066F948 */
