#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L30_003434E8 */
extern f32 vec_distance(void *, void *);
extern void approach_eased(f32 *, void *, f32, f32, f32, f32);
extern void platform_set_fraction(u8 *, f32);

/* Eases the platform along its track: turns its current point into a fraction between the start
   and end points, moves that towards 1 or 0 according to the pvars flag at +0x194, clamps it and
   applies it. */
void platform_slide_step(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 fraction;
    f32 goal;
    s32 to_end;
    f32 a;

    a = vec_distance(pvars + 0x130, pvars + 0x140);
    a = a / vec_distance(pvars + 0x140, pvars + 0x150);
    to_end = *(s32 *)(pvars + 0x194);
    fraction = a;
    goal = 0.0f;
    if (to_end) {
        goal = 1.0f;
    }
    approach_eased(&fraction, pvars + 0x164, goal, *(f32 *)(pvars + 0x170), *(f32 *)(pvars + 0x174), *(f32 *)(pvars + 0x178));
    if (fraction > 1.0f) {
        fraction = 1.0f;
    } else if (fraction < 0.0f) {
        fraction = 0.0f;
    }
    platform_set_fraction(moby, fraction);
}
/* localdecomp:end func_L30_003434E8 */

/* localdecomp:start func_L30_003435C0 */
extern u8 hero_position[];

extern f32 vec_distance(void *, void *);
extern void platform_slide_step(u8 *);

/* Moves the platform towards whichever end of its track is nearer the hero. When the pvars byte
   at +0x1B7 is set, the stored direction flag is restored afterwards. */
void platform_follow_hero(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 104);
    int saved;
    f32 start_dist;
    if (pvars[439]) {
        saved = *(int *)(pvars + 404);
    }
    start_dist = vec_distance(hero_position, pvars + 320);
    *(int *)(pvars + 404) = vec_distance(hero_position, pvars + 336) < start_dist;
    platform_slide_step(moby);
    if (pvars[439]) {
        *(int *)(pvars + 404) = saved;
    }
}
/* localdecomp:end func_L30_003435C0 */
