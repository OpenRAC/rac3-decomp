#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/hero_types.h"


extern struct Hero hero_us;
/* localdecomp:start func_L01_004EADD0 */
extern s32 level_current_us;
extern f32 hero_walk_speed_factor_us;
extern void hero_stick_move(f32 max_speed, s32 mode);

/*
 * Calls hero_stick_move, then rescales the hero's move speed field (offset 0x1B0) from a constant
 * when positive, with a slow-down in level 0x15 and when the move state is 0x75.
 */
void hero_walk_target_us(void) {
    struct Hero *h;
    hero_stick_move(1.0f, 0);
    h = &hero_us;
    if (0.0f < h->speed_target) {
        h->speed_target = hero_walk_speed_factor_us * 0.0166666675f * h->stick_mag;
    }
    if (level_current_us == 0x15 && h->walk_slow_flag != 0) {
        h->speed_target *= 0.85f;
    }
    h = &hero_us;
    if (h->state == 0x75) {
        h->speed_target *= 0.8f;
        if (h->speed_target < 0.0416666679f) {
            h->speed_target = 0.0416666679f;
        }
    }
}
/* localdecomp:end func_L01_004EADD0 */
