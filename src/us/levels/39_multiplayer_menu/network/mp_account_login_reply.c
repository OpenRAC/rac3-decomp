#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_network.h"

extern void *mp_lobby_context_us;

/* localdecomp:start func_L39_006CAB40 */
extern struct MpNetworkState mp_network_state_us[];
typedef struct {
    /* 0x00 */ s32 w[0x31];
} LoginReplyBlock;
typedef struct {
    s32 unk_00;
    u8 pad4[0x24];
    s32 unk_28;
    u8 unk_2C;
    u8 pad2D[3];
    u8 unk_30;
    u8 pad31[0x23];
    LoginReplyBlock unk_54;
} LoginReplyAccount;
typedef struct {
    u8 pad0[0x10];
    s32 unk_10;
    s32 unk_14;
    u8 pad18[5];
    u8 unk_1D;
    u8 pad1E[0x12];
    LoginReplyAccount *unk_30;
} LoginReplyLobby;
__asm__(".extern D_L39_0024D860, 16");

/* Applies a received message record to the global state: for several message codes sets a field
 * (and a default) to 1, 0xA, 0xF or 0x10, then copies the record, its value and clears related
 * fields, only when a flag is zero. */
void mp_account_login_reply_us(LoginReplyBlock *arg0) {
    LoginReplyLobby *g = mp_lobby_context_us;
    LoginReplyAccount *t = g->unk_30;
    s32 v;
    s32 i;

    if (g->unk_1D == 0) {
        switch (arg0->w[6]) {
        case 0:
            i = 1;
            while (--i >= 0) {
            }
            break;
        case -0x3D2:
            g->unk_10 = 0xA;
            if (g->unk_14 == 0) {
                g->unk_14 = 0xA;
            }
            break;
        case -0x3E6:
            g->unk_10 = 0xF;
            if (g->unk_14 == 0) {
                g->unk_14 = 0xF;
            }
            break;
        case -0x3E5:
            g->unk_10 = 0x10;
            if (g->unk_14 == 0) {
                g->unk_14 = 0x10;
            }
            break;
        case -0x3DF:
            g->unk_10 = 1;
            if (g->unk_14 == 0) {
                g->unk_14 = 1;
            }
            break;
        case -0x3DD:
            g->unk_10 = 1;
            if (g->unk_14 == 0) {
                g->unk_14 = 1;
            }
            break;
        case -0x3DC:
            g->unk_10 = 1;
            if (g->unk_14 == 0) {
                g->unk_14 = 1;
            }
            break;
        case -0x3DB:
            g->unk_10 = 1;
            if (g->unk_14 == 0) {
                g->unk_14 = 1;
            }
            break;
        }
        v = arg0->w[7];
        t->unk_00 = v;
        mp_network_state_us->account = v;
        t->unk_28 = 0;
        mp_network_state_us->city_id = 0;
        t->unk_2C = 0;
        mp_network_state_us->unk_74[0] = 0;
        t->unk_54 = *arg0;
        t->unk_30 = 0;
    }
}
/* localdecomp:end func_L39_006CAB40 */
