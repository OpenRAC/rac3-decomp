#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0066F948 (src/levels/shared/L39_0066F948.c) */
/* localdecomp:start func_L39_0066CFF8 */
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

extern MpSendNetState mp_network_state_us;
extern MpMatchStateSource D_L39_00352A40;
extern s32 D_L39_0024073C;
extern void func_0014AD08(s32, s32, s32, s32, s32, void *);

/* Fills a 0x68-byte record from fields of the global settings (D_L39_00352A40) and the 8 bytes of
 * its table, and sends it with func_0014AD08 when the global at w170 is 0. */
void mp_match_state_send_us(s32 arg0) {
    MpMatchStateOutMsg s;
    s32 i;
    s.bC = D_L39_00352A40.b8;
    s.bD = D_L39_00352A40.bC;
    s.f4 = D_L39_00352A40.f0;
    s.f8 = D_L39_00352A40.f4;
    s.f1C = -1;
    s.f20 = D_L39_00352A40.f18;
    s.f40 = D_L39_00352A40.f198;
    s.f50 = D_L39_00352A40.f38;
    s.f58 = D_L39_00352A40.f48;
    s.f60 = D_L39_00352A40.f50;
    mp_network_state_us.bBC = 0;
    for (i = 0; i < 8; i++) {
        s.b12[i] = D_L39_00352A40.f20C->f88[i].b;
    }
    if (mp_network_state_us.w170 == 0) {
        func_0014AD08(mp_network_state_us.b7D4 | 0x40, mp_network_state_us.w4, arg0, D_L39_0024073C, 0x68, &s);
    }
}
/* localdecomp:end func_L39_0066CFF8 */
