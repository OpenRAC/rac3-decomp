#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_17.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L17_003B1B98 */
typedef struct {
    /* 0x00 */ s32 cuboid_index;
    /* 0x04 */ s32 timer;
} S_3678_D;
extern u8 hero_position_us[];
extern void inactive_controller_start(void *);
extern s32 point_in_cuboid_us(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void crash_site_break_apart(void *);

/* Steps a small state machine: state 0 calls `inactive_controller_start`; state 1 waits for point_in_cuboid,
 * then either calls `crash_site_break_apart` or goes to moby state 2 with a countdown; state 2 counts down
 * and calls `crash_site_break_apart`. */
void breakable_l17_cuboid_update_us(struct Moby *a0) {
    S_3678_D *d = a0->pvar;
    switch (a0->state) {
    case 0:
        inactive_controller_start(a0);
        break;
    case 1:
        if (point_in_cuboid_us(hero_position_us, d->cuboid_index, 0) == 0) return;
        if (d->timer <= 0) {
            crash_site_break_apart(a0);
        } else {
            moby_set_state(a0, 2, -1);
            a0->class_byte = d->timer;
        }
        break;
    case 2:
        a0->class_byte--;
        if (a0->class_byte == 0) crash_site_break_apart(a0);
        break;
    }
}
/* localdecomp:end func_L17_003B1B98 */
