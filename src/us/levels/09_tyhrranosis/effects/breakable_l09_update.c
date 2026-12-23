#include "common.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L09_003CCB50 (src/levels/09_tyhrranosis/L09_003CBEC0.c): 0.1 -> 0.0833333 */
/* localdecomp:start func_L09_003CB0A0 */
extern void moby_set_state(void *, s32, s32);
extern s32 damage_queue_get(void *, s32, s32);
extern void moby_glint_burst_spawn(void *, s32, f32, f32, f32, f32);
extern void func_003C2880(void *);

/* Steps a moby's state machine: state 1 moves to state 2 when `damage_queue_get` reports a hit and
 * sets byte 0xA8 to 0xFF; state 2 runs `moby_glint_burst_spawn` and func_003C2880. */
void breakable_l09_update_us(u8 *a0) {
    switch (a0[0x20]) {
    case 0:
        break;
    case 1:
        if (damage_queue_get(a0, 0x8010000, 0) != 0) {
            moby_set_state(a0, 2, -1);
        }
        a0[0xA8] = 0xFF;
        break;
    case 2:
        moby_glint_burst_spawn(a0, 0x3C, 0.4f, 10.0f, 10.0f, 0.0833333358f);
        func_003C2880(a0);
        break;
    }
}
/* localdecomp:end func_L09_003CB0A0 */
