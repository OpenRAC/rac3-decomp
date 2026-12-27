#include "common.h"
#include "names/levels/level_24.h"
#include "structs/moby.h"


/* localdecomp:start func_L24_003A85F0 */
/* m2c3 */
void exhibit_fighter_draw_rings(f32);                         /* extern */

/* Draw callback: draws the three rings with a height factor that rises from 1 while the timer is
   up to 90 and falls towards 0 after that. */
void exhibit_fighter_rings_draw(struct Moby *moby) {
    f32 timer;
    f32 height;

    timer = (f32) (moby->state_time);
    if (timer > 90.0f) {
        height = (180.0f - timer) / 180.0f;
    } else {
        height = (timer / 180.0f) + 1.0f;
    }
    exhibit_fighter_draw_rings(height);
}
/* localdecomp:end func_L24_003A85F0 */
