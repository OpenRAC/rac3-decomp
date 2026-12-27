#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"

/* localdecomp:start func_L01_0050DB10 */
extern struct Hero hero_us;
extern void hero_change_state_us(s32, s32);

/* Changes the hero's state to 0 when its f170 value is under 0.045 or its mode is 0x69, otherwise
 * to state 3, via hero_change_state. */
void hero_state_stop_or_run_us(void) {
    struct Hero *state = &hero_us;
    if (state->speed_own_a < 0.045000001f) {
        hero_change_state_us(0, 1);
    } else if (state->state == 0x69) {
        hero_change_state_us(0, 1);
    } else {
        hero_change_state_us(3, 1);
    }
}
/* localdecomp:end func_L01_0050DB10 */
