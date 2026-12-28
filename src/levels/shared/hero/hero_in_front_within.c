#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"

/* localdecomp:start func_L31_00427608 */
#include "vu0.h"

extern struct Hero hero;
extern f32 moby_bearing_to_point(struct Moby *, f32 *, s32);

/* Returns 1 if the hero is within r of the moby in x and h in z and on the side it faces
   (bearing below 90 degrees). */
s32 hero_in_front_within(struct Moby *moby, f32 x_range, f32 z_range) {
    if (fabs_asm(hero.pos.x - moby->position.x) < x_range
        && moby_bearing_to_point(moby, &hero.pos.x, 0) < DEG_TO_RAD(90.0f)
        && fabs_asm(hero.pos.z - moby->position.z) < z_range) {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L31_00427608 */

LINKER_REMNANT("asm/levels", func_L31_004276B0);
