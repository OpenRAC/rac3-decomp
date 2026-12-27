#include "common.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"

/* declared by functions of L40_00434048.c, which this file was cut from */
extern s32 rand_below_mp(s32);
extern s32 mp_network_state[];

/* localdecomp:start func_L40_004349A0 */
extern s32 check_event0_pending(s32 a0);
extern void check_send_request(struct Moby *a0);

/*
 * A think that fires a random event, one console at a time: the shared time is cut into 10000 ms
 * slices, one per client (up to 8); in its own slice, during the first 5000 ms, when none is
 * running (pVar +0x10), at least 45000 ms have passed since the last (+4) and a 1 in 250 draw
 * hits, it runs `check_send_request` (unless `check_event0_pending` says no). Only in state 1.
 * @param moby the moby
 * @param skip non-zero to do nothing
 * @return 0.
 */
s32 timed_spawn_think(struct Moby *moby, s32 skip) {
    struct CheckSendRequestVars *vars = moby->pvar;
    s32 n;
    s32 client_count;
    s32 sent_time;
    s32 r;
    s32 q;
    s32 rem;

    if (skip == 0) {
        n = moby->state;
        if (n != 0) {
            if (n != 1) {
                return 0;
            }
            client_count = mp_network_state[0x12C / 4];
            if (client_count > 8) {
                client_count = 8;
            }
            if (client_count < 1) {
                client_count = 1;
            }
            sent_time = mp_network_state[0x128 / 4];
            r = sent_time % (client_count * 10000);
            q = r / 10000;
            rem = r - q * 10000;
            if (q > 7) {
                q = 7;
            }
            if (q < 0) {
                q = 0;
            }
            if (q == mp_network_state[2]) {
                if (rem >= 5000) {
                    return 0;
                }
                if (vars->unk_10 != 0) {
                    return 0;
                }
                if (vars->unk_04 + 45000 >= sent_time) {
                    return 0;
                }
                if (rand_below_mp(250) != 1) {
                    return 0;
                }
                if (check_event0_pending((s32)moby) != 0) {
                    return 0;
                }
                check_send_request(moby);
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L40_004349A0 */
