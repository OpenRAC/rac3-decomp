#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `breakable_l09_update` in
 * src/levels/09_tyhrranosis/effects/explosion_l09_burst_spawn.c. Constants changed from PAL to
 * NTSC-U: 0.1 -> 0.0833333.
 */
/* localdecomp:start func_L09_003CB0A0 */
extern void moby_set_state(void *, s32, s32);
extern s32 damage_queue_get(void *, s32, s32);
extern void moby_glint_burst_spawn(void *, s32, f32, f32, f32, f32);
extern void moby_remove_us(void *);

/* Steps a moby's state machine: state 1 moves to state 2 when `damage_queue_get` reports a hit and
 * sets byte 0xA8 to 0xFF; state 2 runs `moby_glint_burst_spawn` and `moby_remove`. */
void breakable_l09_update_us(struct Moby *a0) {
    switch (a0->state) {
    case 0:
        break;
    case 1:
        if (damage_queue_get(a0, 0x8010000, 0) != 0) {
            moby_set_state(a0, 2, -1);
        }
        a0->hit = 0xFF;
        break;
    case 2:
        moby_glint_burst_spawn(a0, 0x3C, 0.4f, 10.0f, 10.0f, 0.0833333358f);
        moby_remove_us(a0);
        break;
    }
}
/* localdecomp:end func_L09_003CB0A0 */
