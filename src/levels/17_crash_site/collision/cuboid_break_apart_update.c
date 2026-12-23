#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_17.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L17_003B3678 */
typedef struct { s32 cuboid; s32 delay_frames; } S_3678_D;
typedef struct { u8 p0[0x20]; u8 state; u8 p21[0x47]; S_3678_D *pvars; u8 p6C[0x50]; u8 delay_ticks; } S_3678_O;
extern u8 hero_position[];
extern void inactive_controller_start(void *);
extern s32 point_in_cuboid(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void crash_site_break_apart(void *);
/* Update of a moby that breaks apart when the hero enters the cuboid in its pvars, at once or
   after the delay stored there (in 60 Hz frames). */
void cuboid_break_apart_update(S_3678_O *moby) {
    S_3678_D *pvars = moby->pvars;
    switch (moby->state) {
    case 0:
        inactive_controller_start(moby);
        break;
    case 1:
        if (point_in_cuboid(hero_position, pvars->cuboid, 0) == 0) return;
        if (pvars->delay_frames <= 0) {
            crash_site_break_apart(moby);
        } else {
            moby_set_state(moby, 2, -1);
            moby->delay_ticks = (pvars->delay_frames * 5 + 2) / 6;
        }
        break;
    case 2:
        moby->delay_ticks--;
        if (moby->delay_ticks == 0) crash_site_break_apart(moby);
        break;
    }
}
/* localdecomp:end func_L17_003B3678 */
