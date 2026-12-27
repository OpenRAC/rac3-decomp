#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"


/* localdecomp:start func_L01_003020C0 */
extern void offset_down_gravity(void *, void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern u8 hero_pickup_point[];
/* Returns 1 when nothing blocks the line from just below the moby to the hero point at
   `hero_pickup_point`. */
s32 nanotech_hero_line_clear(struct Moby *moby) {
    vu0_q from;
    from = *(vu0_q *)&moby->position;
    offset_down_gravity(&moby->position, &from, &from, -0.5f);
    return coll_line(&from, hero_pickup_point, 18, 0, 0) == 0;
}
/* localdecomp:end func_L01_003020C0 */
