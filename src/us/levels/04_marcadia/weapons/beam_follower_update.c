#include "common.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"
#include "pvars/marcadia.h"
#include "structs/moby.h"

/* NTSC-U version of `sparking_breakable_update`. Constants changed from PAL to NTSC-U: 8 -> 10. */
extern void moby_set_state(void *, s32, s32);

/* localdecomp:start func_L04_00365EF0 */
extern void sparking_breakable_destroy_us(void *);
extern void sparking_breakable_throw_sparks_us(void *);
extern s32 damage_queue_get(void *, s32, s32);
extern s32 text_fit_scale_forward_us(void *);

/* Steps a four-state moby: sets a counter of 10 and state 1, waits on `damage_queue_get` to reach
 * state 2, runs `sparking_breakable_destroy_us` into state 3, then calls `sparking_breakable_throw_sparks_us` once `text_fit_scale_forward_us`
 * reports done; always sets byte 0xA8 to 0xFF. */
void sparking_breakable_update_marcadia_us(struct Moby *a0) {
    struct SparkingBreakableVars *p = a0->pvar;

    switch (a0->state) {
    case 0:
        p->timer = 10;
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
        if (text_fit_scale_forward_us(p) != 0) {
            sparking_breakable_throw_sparks_us(a0);
        }
        break;
    }
    a0->hit = 0xFF;
}
/* localdecomp:end func_L04_00365EF0 */
