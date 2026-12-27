#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/globals_network.h"
#include "structs/network_types.h"

/* localdecomp:start func_L39_0066CFF8 */
typedef struct {
    /* 0x00 */ u8 b[8];
} T8_0066F948;

typedef struct {
    u8 b;
    u8 pad[3];
} MpMatchSlotEntry;

typedef struct {
    u8 pad0[0x88];
    MpMatchSlotEntry unk_88[8];
} MpMatchSlotSource;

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
    MpMatchSlotSource *unk_20C;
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


extern struct MpNetworkState mp_network_state_us;
extern MpMatchStateSource D_L39_00352A40;
extern s32 D_L39_0024073C;
extern void dme_send_app_us(s32, s32, s32, s32, s32, void *);

/* Fills a 0x68-byte record from fields of the global settings (D_L39_00352A40) and the 8 bytes of
 * its table, and sends it with `dme_send_app_us` when the global at w170 is 0. */
void mp_match_state_send_us(s32 arg0) {
    MpMatchStateOutMsg s;
    s32 i;
    s.unk_0C = D_L39_00352A40.unk_08;
    s.unk_0D = D_L39_00352A40.unk_0C;
    s.unk_04 = D_L39_00352A40.unk_00;
    s.unk_08 = D_L39_00352A40.unk_04;
    s.unk_1C = -1;
    s.unk_20 = D_L39_00352A40.unk_18;
    s.unk_40 = D_L39_00352A40.unk_198;
    s.unk_50 = D_L39_00352A40.unk_38;
    s.unk_58 = D_L39_00352A40.unk_48;
    s.unk_60 = D_L39_00352A40.unk_50;
    mp_network_state_us.unk_BC = 0;
    for (i = 0; i < 8; i++) {
        s.unk_12[i] = D_L39_00352A40.unk_20C->unk_88[i].b;
    }
    if (mp_network_state_us.offline == 0) {
        dme_send_app_us(mp_network_state_us.reliable | 0x40, mp_network_state_us.connection, arg0, D_L39_0024073C, 0x68, &s);
    }
}
/* localdecomp:end func_L39_0066CFF8 */
