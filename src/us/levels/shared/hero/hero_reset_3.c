#include "common.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L01_004DD470 */
extern u8 hero_footstep_sound_set_us[];
extern void hero_footstep_sound(s32, s32, s32, s32);
extern void hero_queue_sound(s32, s32, s32);

/* Calls `hero_footstep_sound` with the byte at `hero_footstep_sound_set_us`, 0, 1 and 0x32, then calls
 * `hero_queue_sound`(0x1B, 7, 0). */
void hero_footstep_with_delayed_entry_us(void) {
    hero_footstep_sound(hero_footstep_sound_set_us[0], 0, 1, 0x32);
    hero_queue_sound(0x1B, 7, 0);
}
/* localdecomp:end func_L01_004DD470 */
