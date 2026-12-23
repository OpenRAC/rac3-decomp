#include "common.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_00637AA0 */
extern void hero_footstep_sound_mp(void *, s32, s32, s32, s32);
extern void hero_queue_sound_mp(void *, s32, s32, s32);

/* Calls `hero_footstep_sound_mp` on the object with its byte at +0x37B, 0, 1 and 50, then
 * `hero_queue_sound_mp` with 28, 7, 0. */
void hero_landing_sound_mp(u8 *object) {
    hero_footstep_sound_mp(object, object[0x37B], 0, 1, 50);
    hero_queue_sound_mp(object, 28, 7, 0);
}
/* localdecomp:end func_L39_00637AA0 */
