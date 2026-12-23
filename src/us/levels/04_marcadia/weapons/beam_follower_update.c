#include "common.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L04_00367068 (src/levels/04_marcadia/L04_00366800.c): 8 -> 10 */
extern void moby_set_state(void *, s32, s32);

/* localdecomp:start func_L04_00365EF0 */
extern void sparking_breakable_destroy_us(void *);
extern void sparking_breakable_throw_sparks_us(void *);
extern void moby_set_state(void *, s32, s32);
extern s32 damage_queue_get(void *, s32, s32);
extern s32 func_0038CAD0(void *);

/* Steps a four-state moby: sets a counter of 10 and state 1, waits on `damage_queue_get` to reach
 * state 2, runs `sparking_breakable_destroy_us` into state 3, then calls `sparking_breakable_throw_sparks_us` once func_0038CAD0
 * reports done; always sets byte 0xA8 to 0xFF. */
void sparking_breakable_update_marcadia_us(u8 *a0) {
    u8 *p = *(u8 **)(a0 + 0x68);

    switch (a0[0x20]) {
    case 0:
        *(s32 *)p = 10;
        moby_set_state(a0, 1, -1);
        break;
    case 1:
        if (damage_queue_get(a0, -1, 0) != 0) {
            moby_set_state(a0, 2, -1);
        }
        break;
    case 2:
        sparking_breakable_destroy_us(a0);
        moby_set_state(a0, 3, -1);
        break;
    case 3:
        if (func_0038CAD0(p) != 0) {
            sparking_breakable_throw_sparks_us(a0);
        }
        break;
    }
    *(u8 *)(a0 + 0xA8) = 0xFF;
}
/* localdecomp:end func_L04_00365EF0 */
