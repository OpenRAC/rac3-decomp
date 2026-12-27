#include "common.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/globals_network.h"

/* localdecomp:start func_L40_00433F50 */
typedef struct {
    s32 f58;
    s32 f5C;
    s32 pad;
} Slot;

typedef struct {
    u8 pad00[0x10];
    s32 unk_10;
    s32 unk_14;
    u8 pad18[0x30 - 0x18];
    s32 unk_30[8];
    u8 unk_50[8];
    Slot slot[8];
} Rec;



extern struct MpNetworkState mp_network_state_us;
extern struct MpPlayerTable *mp_player_table_us;
__asm__(".extern D_L40_002494B0, 32");
extern void *mp_memset_us(void *, s32, s32);
extern void check_send_report(void *);
extern s32 check_entry_resolve(void *);
extern void check_send_answer(void *, u8, s32);

/* Checks the current multiplayer slot: when its pending-vote record is set, compares the other
 * players' replies, calls `check_send_report` on agreement or after a 30000 timeout and clears the
 * record; then runs `check_send_answer` on each of the 8 slots whose check passes. */
void mp_vote_replies_check_us(struct Moby *ctx) {
    Rec *rec = ctx->pvar;
    u8 mask[8];
    s32 idx;
    s32 key;
    s32 ok;
    s32 same;
    s32 flag;
    s32 i;
    struct MpPlayerTable *o;

    idx = mp_network_state_us.client;
    if (rec->unk_10 != 0) {
        key = 0;
        ok = 1;
        same = 1;
        flag = 0;
        if (rec->slot[idx].f5C == 0) {
            key = rec->slot[idx].f58;
            mp_memset_us(mask, 0, 8);
            for (i = 0; i < 8; i++) {
                o = (&mp_player_table_us)[i];
                if (o != 0) {
                    if (o->unk_2558 != 0) {
                        mask[*(s32 *)o->unk_2558] = 1;
                    }
                }
            }
        } else {
            ok = 0;
        }
        if (ok) {
            for (i = 0; i < 8; i++) {
                if (mask[i] != 0) {
                    if (rec->unk_50[i] == 0) {
                        ok = 0;
                        break;
                    }
                    if (rec->unk_30[i] != key) {
                        same = 0;
                    }
                }
            }
            if (ok) {
                flag = 1;
                if (same == 0) {
                    check_send_report(ctx);
                }
            } else if (rec->unk_14 > 0 && rec->unk_14 + 30000 < mp_network_state_us.time) {
                check_send_report(ctx);
                flag = 1;
            }
        }
        if (flag) {
            rec->unk_10 = 0;
            rec->unk_14 = 0;
            mp_memset_us(&rec->slot[idx], 0, 12);
        }
    }
    for (i = 0; i < 8; i++) {
        if (rec->slot[i].f5C != 0) {
            if (check_entry_resolve(&rec->slot[i]) != 0) {
                check_send_answer(ctx, i, rec->slot[i].f58);
            }
        }
    }
}
/* localdecomp:end func_L40_00433F50 */
