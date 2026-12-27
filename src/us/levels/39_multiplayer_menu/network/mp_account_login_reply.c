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
    s32 account_id;
    u8 pad4[0x24];
    s32 location;
    u8 flag;
    u8 pad2D[3];
    u8 login_pending;
    u8 pad31[0x23];
    LoginReplyBlock login_reply;
} LoginReplyAccount;
typedef struct {
    u8 pad0[0x10];
    s32 error;
    s32 first_error;
    u8 pad18[5];
    u8 ignore_replies;
    u8 pad1E[0x12];
    LoginReplyAccount *account;
} LoginReplyLobby;
__asm__(".extern D_L39_0024D860, 16");

/* Applies a received message record to the global state: for several message codes sets a field
 * (and a default) to 1, 0xA, 0xF or 0x10, then copies the record, its value and clears related
 * fields, only when a flag is zero. */
void mp_account_login_reply_us(LoginReplyBlock *arg0) {
    LoginReplyLobby *g = mp_lobby_context_us;
    LoginReplyAccount *t = g->account;
    s32 v;
    s32 i;

    if (g->ignore_replies == 0) {
        switch (arg0->w[6]) {
        case 0:
            i = 1;
            while (--i >= 0) {
            }
            break;
        case -0x3D2:
            g->error = 0xA;
            if (g->first_error == 0) {
                g->first_error = 0xA;
            }
            break;
        case -0x3E6:
            g->error = 0xF;
            if (g->first_error == 0) {
                g->first_error = 0xF;
            }
            break;
        case -0x3E5:
            g->error = 0x10;
            if (g->first_error == 0) {
                g->first_error = 0x10;
            }
            break;
        case -0x3DF:
            g->error = 1;
            if (g->first_error == 0) {
                g->first_error = 1;
            }
            break;
        case -0x3DD:
            g->error = 1;
            if (g->first_error == 0) {
                g->first_error = 1;
            }
            break;
        case -0x3DC:
            g->error = 1;
            if (g->first_error == 0) {
                g->first_error = 1;
            }
            break;
        case -0x3DB:
            g->error = 1;
            if (g->first_error == 0) {
                g->first_error = 1;
            }
            break;
        }
        v = arg0->w[7];
        t->account_id = v;
        mp_network_state_us->account = v;
        t->location = 0;
        mp_network_state_us->city_id = 0;
        t->flag = 0;
        mp_network_state_us->unk_74[0] = 0;
        t->login_reply = *arg0;
        t->login_pending = 0;
    }
}
/* localdecomp:end func_L39_006CAB40 */
