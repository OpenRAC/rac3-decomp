#include "common.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L01_003B1788 */
extern void challenge_round_init(u8 *, u8 *);
extern s32 func_00388398(void *);
extern s32 challenge_round_succeeded(u8 *, u8 *);
extern void challenge_advance_round(u8 *, u8 *);
extern s32 challenge_round_failed(u8 *, u8 *);
extern void challenge_fail(u8 *, u8 *);
extern void challenge_hud_update(u8 *, u8 *);

/* Steps a moby's state machine: runs the init helper in state 0, sets a draw flag in state 1, and
 * in state 2 ticks a timer and picks between two follow-up actions or the default update. */
void challenge_round_update(u8 *a0) {
    u8 *st = *(u8 **)(a0 + 0x68);

    if (a0[0x20] == 0) {
        challenge_round_init(a0, st);
    }
    switch (a0[0x20]) {
    case 1:
        *(u16 *)(a0 + 0x34) |= 2;
        break;
    case 2:
        if (func_00388398(st + 0x2C) != 0) {
            *(s32 *)(st + 0x2C) = 6;
            if (challenge_round_succeeded(a0, st) != 0) {
                challenge_advance_round(a0, st);
                return;
            }
            if (challenge_round_failed(a0, st) != 0) {
                challenge_fail(a0, st);
                return;
            }
        }
        challenge_hud_update(a0, st);
        break;
    }
}
/* localdecomp:end func_L01_003B1788 */
