#include "common.h"
#include "names/us/levels/level_17.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L17_003B3678 (src/levels/17_crash_site/L17_003B3678.c) */
/* localdecomp:start func_L17_003B1B98 */
typedef struct { s32 f0; s32 f4; } S_3678_D;
typedef struct { u8 p0[0x20]; u8 b20; u8 p21[0x47]; S_3678_D *f68; u8 p6C[0x50]; u8 bBC; } S_3678_O;
extern u8 hero_position_us[];
extern void inactive_controller_start(void *);
extern s32 func_0037E0F0(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void crash_site_break_apart(void *);

/* Steps a small state machine: state 0 calls `inactive_controller_start`; state 1 waits for point_in_cuboid,
 * then either calls `crash_site_break_apart` or goes to moby state 2 with a countdown; state 2 counts down
 * and calls `crash_site_break_apart`. */
void breakable_l17_cuboid_update_us(S_3678_O *a0) {
    S_3678_D *d = a0->f68;
    switch (a0->b20) {
    case 0:
        inactive_controller_start(a0);
        break;
    case 1:
        if (func_0037E0F0(hero_position_us, d->f0, 0) == 0) return;
        if (d->f4 <= 0) {
            crash_site_break_apart(a0);
        } else {
            moby_set_state(a0, 2, -1);
            a0->bBC = d->f4;
        }
        break;
    case 2:
        a0->bBC--;
        if (a0->bBC == 0) crash_site_break_apart(a0);
        break;
    }
}
/* localdecomp:end func_L17_003B1B98 */
