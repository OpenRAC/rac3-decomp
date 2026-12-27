#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/globals_network.h"
#include "structs/network_types.h"

/* localdecomp:start func_L39_0066E300 */

typedef struct {
    s32 unk_00;
    s32 unk_04;
    u8 pad8[4];
    u8 unk_0C;
    u8 pad_D[3];
    s32 unk_10;
    u8 pad14[4];
    MpMatchEndBroadcastView unk_18;
    MpKillFeedAddView unk_38;
    u8 pad40[8];
    MpKillFeedAddView unk_48;
    MpKillFeedAddView unk_50;
    u8 pad58[0x198 - 0x58];
    MpMatchStateSendView unk_198;
    u8 pad1A8[0x210 - 0x1A8];
    struct { u8 pad0[8]; u16 h8; u16 hA; u16 hC; } *unk_210;
} G_00670C50;


extern struct MpNetworkState mp_network_state_us;
extern G_00670C50 D_L39_00352A40_0066E300;
extern s32 D_L39_0024073C;
extern void dme_send_app_us(s32, s32, s32, s32, s32, void *);
extern void mp_match_finish_us(s32);

/* When the global network state `mp_network_state_us` is active, packs a 0x68-byte message from the session
 * data (position fields, counters, three small byte blocks and two shorts from the linked struct),
 * sends it with `dme_send_app_us` if not blocked, then calls `mp_match_finish_us`. */
void mp_match_end_broadcast_us(s32 reason) {
    MpMatchEndMessage s;
    if (mp_network_state_us.host != 0) {
        s.unk_0C = 0x82;
        s.unk_0D = D_L39_00352A40_0066E300.unk_0C;
        s.unk_04 = D_L39_00352A40_0066E300.unk_00;
        s.unk_08 = D_L39_00352A40_0066E300.unk_04;
        s.reason = reason;
        s.unk_1C = D_L39_00352A40_0066E300.unk_10;
        s.unk_10 = D_L39_00352A40_0066E300.unk_210->hC;
        s.unk_0E = D_L39_00352A40_0066E300.unk_210->h8;
        s.unk_20 = D_L39_00352A40_0066E300.unk_18;
        s.unk_40 = D_L39_00352A40_0066E300.unk_198;
        s.unk_50 = D_L39_00352A40_0066E300.unk_38;
        s.unk_58 = D_L39_00352A40_0066E300.unk_48;
        s.unk_60 = D_L39_00352A40_0066E300.unk_50;
        if (mp_network_state_us.offline == 0) {
            dme_send_app_us(mp_network_state_us.reliable | 0x40, mp_network_state_us.connection, -1, D_L39_0024073C, 0x68, &s);
        }
        mp_match_finish_us(reason);
    }
}
/* localdecomp:end func_L39_0066E300 */
