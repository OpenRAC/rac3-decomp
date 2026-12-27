#include "common.h"
#include "names/boot_elf.h"
#include "vu0.h"
#include "structs/moby_types.h"
#include "structs/system_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3BE710.c's earlier functions (tools/port_from_us.py) */

/* localdecomp:start func_003BF250 */
extern u8 front_end_scene_finished[];
extern u8 front_end_closing_scene_started[];
extern s32 depth_blur_requested[];
u8 scene_update(void);
/* Step callback of a transition screen: advances the scene and remembers whether it finished.
   Returns 1 only if it has finished, the argument is nonzero (probably the load is done) and the
   flag at `front_end_closing_scene_started` is set. */
s32 transition_scene_step(s32 load_done) {
    s32 can_leave = 0;
    if ((front_end_scene_finished[0] = scene_update()) != 0 && load_done) {
        can_leave = front_end_closing_scene_started[0] != 0;
    }
    depth_blur_requested[0] = 1;
    return can_leave;
}
/* localdecomp:end func_003BF250 */
