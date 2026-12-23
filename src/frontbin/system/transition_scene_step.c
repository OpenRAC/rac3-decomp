#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/system/transition_scene_step.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);


extern u8 transition_scene_finished[];
extern u8 D_001DA300[];
extern s32 depth_blur_requested[];
u8 scene_update(void);
/* localdecomp:start func_003BEE98 */
/* Step callback of a transition screen: advances the scene and remembers whether it finished.
   Returns 1 only if it has finished, the argument is nonzero (probably the load is done) and the
   flag at D_001DA300 is set. */
s32 transition_scene_step(s32 load_done) {
    s32 can_leave = 0;
    if ((transition_scene_finished[0] = scene_update()) != 0 && load_done) {
        can_leave = D_001DA300[0] != 0;
    }
    depth_blur_requested[0] = 1;
    return can_leave;
}
/* localdecomp:end func_003BEE98 */
