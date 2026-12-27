#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/mp_hero.h"

/* localdecomp:start func_L39_00628F50 */
/* Stores value (or 5 when value is -1) in the object and returns it. */
s32 hero_anim_exit_loop_mp_us(struct MpHero *object, s32 value) {
    s32 selected = value == -1 ? 5 : value;
    object->queued_frame_request = selected;
    return selected;
}
/* localdecomp:end func_L39_00628F50 */
