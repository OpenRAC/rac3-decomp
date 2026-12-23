#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L31_00427608 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x80];
    f32 pos[4];
} HeroInFrontPositionView;

extern HeroInFrontPositionView hero;
extern f32 moby_bearing_to_point(u8 *, f32 *, s32);

/* Returns 1 if the hero is within r of the moby in x and h in z and on the side it faces
   (bearing below 90 degrees). */
s32 hero_in_front_within(u8 *moby, f32 x_range, f32 z_range) {
    if (fabs_asm(hero.pos[0] - *(f32 *)(moby + 0x10)) < x_range
        && moby_bearing_to_point(moby, hero.pos, 0) < 1.5707964f
        && fabs_asm(hero.pos[2] - *(f32 *)(moby + 0x18)) < z_range) {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L31_00427608 */

LINKER_REMNANT("asm/levels", func_L31_004276B0);
