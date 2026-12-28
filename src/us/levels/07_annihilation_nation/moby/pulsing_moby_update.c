#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"

/*
 * NTSC-U version of `pulsing_moby_update`. Constants changed from PAL to NTSC-U: 0.0942478 ->
 * 0.0785398.
 */
/* localdecomp:start func_L07_003D1040 */
void moby_init_disabled(void *arg0);
extern void moby_colour_pulse(void *, void *, s32, s32, f32);

/* Calls `moby_init_disabled` while the moby is in state 0, then runs `moby_colour_pulse` on the moby's
 * sub-struct with two fixed constants and a step of 0.0785 (4.5 degrees). */
void pulsing_moby_update_us(struct Moby *moby) {
    struct VarsRecord *p = moby->pvar;

    if (moby->state == 0) {
        moby_init_disabled(moby);
    }
    moby_colour_pulse(moby, p->unk_08, 0x7FC81414, 0x7FC81460, DEG_TO_RAD(4.5f));
}
/* localdecomp:end func_L07_003D1040 */
