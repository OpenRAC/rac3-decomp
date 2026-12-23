#include "common.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L01_0050DB10 */
extern u8 hero_us[];
extern void hero_change_state_us(s32, s32);

/* Changes the hero's state to 0 when its f170 value is under 0.045 or its mode is 0x69, otherwise
 * to state 3, via hero_change_state. */
void hero_state_stop_or_run_us(void) {
    u8 *state = hero_us;
    if (*(f32 *)(state + 0x170) < 0.045000001f) {
        hero_change_state_us(0, 1);
    } else if (*(s32 *)(state + 0x25C4) == 0x69) {
        hero_change_state_us(0, 1);
    } else {
        hero_change_state_us(3, 1);
    }
}
/* localdecomp:end func_L01_0050DB10 */
