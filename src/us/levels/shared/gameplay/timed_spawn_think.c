#include "common.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"

extern s32 rand_below_mp_us(s32);
extern s32 mp_network_state_us[];

/* localdecomp:start func_L40_00433E38 */
extern s32 check_event0_pending(s32 a0);
extern void check_send_request_us(struct Moby *a0);

/* Called with mode 0 on a moby in state 1: derives a slot from the global clock and checks it
 * matches `mp_network_state_us`[2], then after several cooldown checks and a one in 250 random chance, starts
 * `check_send_request_us` on it. Always returns 0. */
s32 timed_spawn_think_us(struct Moby *a0, s32 a1) {
    struct CheckSendRequestVars *p = a0->pvar;
    s32 n;
    s32 lim;
    s32 t;
    s32 r;
    s32 q;
    s32 rem;

    if (a1 == 0) {
        n = a0->state;
        if (n != 0) {
            if (n != 1) {
                return 0;
            }
            lim = mp_network_state_us[0x12C / 4];
            if (lim > 8) {
                lim = 8;
            }
            if (lim < 1) {
                lim = 1;
            }
            t = mp_network_state_us[0x128 / 4];
            r = t % (lim * 10000);
            q = r / 10000;
            rem = r - q * 10000;
            if (q > 7) {
                q = 7;
            }
            if (q < 0) {
                q = 0;
            }
            if (q == mp_network_state_us[2]) {
                if (rem >= 5000) {
                    return 0;
                }
                if (p->unk_10 != 0) {
                    return 0;
                }
                if (p->unk_04 + 45000 >= t) {
                    return 0;
                }
                if (rand_below_mp_us(250) != 1) {
                    return 0;
                }
                if (check_event0_pending((s32)a0) != 0) {
                    return 0;
                }
                check_send_request_us(a0);
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L40_00433E38 */
