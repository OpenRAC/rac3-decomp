#include "common.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L03_0039D380 (src/levels/03_starship_phoenix/L03_0039C888.c): 8 -> 10 */
extern s32 func_00382468();
extern void func_003C3A10();
extern void moby_set_state();
extern void phoenix_follower_idle_start_us();
extern void phoenix_follower_idle_start_us(void *, void *);
extern void func_003C3A10();
extern void moby_set_state();

/* localdecomp:start func_L03_0039BC20 */
#include "vu0.h"
typedef struct { u8 pad0[0x43]; u8 b43; } PhoenixFollowerIdleMoby;
typedef struct { u8 pad0[0x58]; s32 f58; u8 pad5C[0x74]; vu0_v4 vD0; } PhoenixFollowerIdlePvars;

/* Sets the moby's animation to 7 when func_00382468(2) is nonzero, else to 0 (only if different),
 * clears a field, zeroes a vector in the other object, then calls moby_set_state with state 1. */
void phoenix_follower_idle_start_us(void *arg, void *b) {
    PhoenixFollowerIdleMoby *a = arg;
    PhoenixFollowerIdlePvars *p = b;
    if (func_00382468(2) != 0) {
        if (a->b43 != 7) {
            func_003C3A10(a, 7, 0, 10);
        }
    } else if (a->b43 != 0) {
        func_003C3A10(a, 0, 0, 10);
    }
    p->f58 = 0;
    qzero(&p->vD0);
    moby_set_state(a, 1, -1);
}
/* localdecomp:end func_L03_0039BC20 */
