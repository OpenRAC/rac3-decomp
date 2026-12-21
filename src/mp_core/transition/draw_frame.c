#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_draw_transition_frame */
extern void mp_build_view_matrices(void);
extern void mp_emit_draw_environment(void);
extern void mp_draw_transition_fade(void);
extern void mp_queue_view_copy(void);
extern s32 D_002442D8;
extern void (*mp_transition_draw_callback)(void);
/* mp_draw_transition_frame: Set up the view, call the current transition's draw hook and apply
   the fade before queuing the display copy. */
void mp_draw_transition_frame(void) {
    mp_build_view_matrices();
    mp_emit_draw_environment();
    D_002442D8 = -1;
    if (mp_transition_draw_callback != 0) {
        mp_transition_draw_callback();
    }
    mp_draw_transition_fade();
    mp_queue_view_copy();
}
/* localdecomp:end mp_draw_transition_frame */
