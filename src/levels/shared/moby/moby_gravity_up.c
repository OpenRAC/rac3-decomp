#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/moby/moby_gravity_up.h"
#include "structs/moby.h"

/* localdecomp:start func_L01_00451290 */
extern void gravity_direction(void *);
 
/* Gives the level's up vector at the moby's position; the output and direction flag are passed
   straight on to `gravity_direction`. */
void moby_gravity_up(struct Moby *moby) {
    gravity_direction(&moby->position);
}
/* localdecomp:end func_L01_00451290 */

/* localdecomp:start func_L01_004512B0 */
#include "vu0.h"
extern s32 level_custom_gravity;
__asm__(".extern D_L01_001D673C_004512B0, 16");
extern void gravity_direction_004512B0(void *, void *, s32);

/* Gives in b the level's up vector at point a: (0, 0, 1, 0) on ordinary levels, otherwise the
   result of `gravity_direction`. */
void level_up_at(void *point, void *out) {
    vu0_q q;

    if (level_custom_gravity == 0) {
        __asm__("vmr32.xyzw %0, $vf0" : "=j"(q));
        __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)out) : "j"(q));
    } else {
        gravity_direction_004512B0(point, out, 1);
    }
}
/* localdecomp:end func_L01_004512B0 */

/* localdecomp:start func_L01_004512E8 */
extern void level_up_at_004512E8(void *);
 
/* level_up_at for the moby's position. */
void moby_level_up(struct Moby *moby) {
    level_up_at_004512E8(&moby->position);
}
/* localdecomp:end func_L01_004512E8 */
