#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/globals_network.h"

/* localdecomp:start func_L40_00434AB8 */
typedef struct {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
} CheckPendingRequest;

typedef struct {
    u8 pad0[0x10];
    s32 unk_10;
    s32 unk_14;
    u8 pad18[0x18];
    s32 unk_30[8];
    u8 unk_50[8];
    CheckPendingRequest e[8];
} CheckMobyVars;


extern struct MpNetworkState mp_network_state;
extern u8 *mp_player_table[8] __attribute__((section(".sdata")));
extern void mp_memset(void *, s32, s32);
extern void check_send_report(struct Moby *);
extern s32 check_entry_resolve(CheckPendingRequest *);
extern void check_send_answer(struct Moby *, s32, s32);

/*
 * Per-frame work of the consistency check. When a round is open (pVar +0x10) it waits for every
 * connected player's answer; if they all agree the round ends, if they differ it sends a report
 * (check_send_report), and after 30000 ms without all answers it reports too. It also tries to
 * resolve each pending entry and answers it (check_send_answer). Consistency check between
 * consoles (the consoles ask each other for the value at a random place in the game data and
 * compare the answers; it reads like a tamper check).
 * @param m the check moby.
 */
void check_update(struct Moby *moby) {
    CheckMobyVars *rec = moby->pvar;
    s32 my_slot = mp_network_state.client;
    s32 i;
    u8 present[8];

    if (rec->unk_10 != 0) {
        s32 key = 0;
        s32 all = 1;
        s32 same = 1;
        s32 done = 0;
        if (rec->e[my_slot].unk_04 == 0) {
            key = rec->e[my_slot].unk_00;
            mp_memset(present, 0, 8);
            for (i = 0; i < 8; i++) {
                struct MpPlayerTableRecord *p = mp_player_table[i];
                if (p != 0) {
                    s32 *q = p->unk_2558;
                    if (q != 0) {
                        present[*q] = 1;
                    }
                }
            }
        } else {
            all = 0;
        }
        if (all) {
            for (i = 0; i < 8; i++) {
                if (present[i]) {
                    if (rec->unk_50[i] == 0) {
                        all = 0;
                        break;
                    }
                    if (rec->unk_30[i] != key) {
                        same = 0;
                    }
                }
            }
            if (all) {
                done = 1;
                if (!same) {
                    check_send_report(moby);
                }
            } else if (rec->unk_14 > 0 && rec->unk_14 + 30000 < mp_network_state.time) {
                check_send_report(moby);
                done = 1;
            }
        }
        if (done) {
            rec->unk_10 = 0;
            rec->unk_14 = 0;
            mp_memset(&rec->e[my_slot], 0, 12);
        }
    }
    for (i = 0; i < 8; i++) {
        if (rec->e[i].unk_04 != 0) {
            if (check_entry_resolve(&rec->e[i])) {
                check_send_answer(moby, i & 0xFF, rec->e[i].unk_00);
            }
        }
    }
}
/* localdecomp:end func_L40_00434AB8 */

/* localdecomp:start func_L40_00434CD0 */
extern s32 D_001A5E40[];
extern s32 consistency_check_config[];
extern void moby_remove(struct Moby *);
extern u8 *moby_make_guber(struct Moby *, s32, s32);
extern void moby_set_state(void *, s32, s32);

/*
 * Moby update of the check object: in state 0 it removes itself unless online play is on
 * (D_001A5E40 is 0 and `consistency_check_config`[0] is not), otherwise it becomes a guber and
 * goes to state 1.
 * @param m the moby.
 */
void check_moby_update(struct Moby *moby) {
    struct CheckMobyVars *pvar = moby->pvar;
    if (moby->state == 0) {
        if (D_001A5E40[0] != 0 || consistency_check_config[0] == 0) {
            moby_remove(moby);
        } else {
            moby_make_guber(moby, -1, 1);
            moby->update_dist = 0x10;
            pvar->unk_1E = 0xA0;
            pvar->unk_1C = -3;
            moby_set_state(moby, 1, -1);
        }
    }
}
/* localdecomp:end func_L40_00434CD0 */
