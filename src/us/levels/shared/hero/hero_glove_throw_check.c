#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"

/* localdecomp:start func_L01_00500F98 */
extern struct Hero hero_us;
extern void hero_fire_stop(void);
extern void hero_change_state_us(s32, s32);

/*
 * Returns 1 and starts the glove throw when the hero is in state 0, 2 or 3 with its flag set, a
 * count below 6 and a float under 0.7: stops firing, sets a field to 2 and changes to hero state
 * 0x22. Else returns 0.
 */
s32 hero_glove_throw_check_us(void) {
    struct Hero *state = &hero_us;
    s32 mode = state->state;
    if (mode != 2 && mode != 3 && mode != 0) {
        return 0;
    }
    if (state->firing == 0) {
        return 0;
    }
    if (*(s32 *)&state->firing_count >= 6) {
        return 0;
    }
    if (state->stick_mag < 0.7f) {
        if (state->hold_type != 0) {
            return 0;
        }
        hero_fire_stop();
        state->fire_layers_fade = 2;
        hero_change_state_us(0x22, 1);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_00500F98 */
