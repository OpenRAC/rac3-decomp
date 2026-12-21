#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_sync_pipeline */
#include "cpu.h"
/* mp_sync_pipeline: Issue the processor synchronization barrier before continuing execution. */
void mp_sync_pipeline(void) {
    CpuSyncP();
}
/* localdecomp:end mp_sync_pipeline */

ASM_FUNC("asm/mp_core/handwritten", func_0028C120);
ASM_FUNC("asm/mp_core/handwritten", func_0028C148);
ASM_FUNC("asm/mp_core/handwritten", func_0028C188);

/* localdecomp:start mp_mode_hook_stub */
/* mp_mode_hook_stub: Return immediately when called during the front-end mode setup. */
void mp_mode_hook_stub(void) {
}
/* localdecomp:end mp_mode_hook_stub */

/* localdecomp:start mp_apply_mode_change */
extern s32 mp_current_mode;
extern s32 mp_pending_mode;
extern s32 mp_previous_mode;
extern s32 mp_mode_delay;
extern s32 mp_pending_card_action;
extern s32 mp_pending_movie_id;
extern u8 *mp_mode_completion;
extern f32 mp_view_fov[];
extern void mp_finish_movie_playback(void);
extern void mp_set_camera_fov(s32, s32, s32, f32, f32, f32, f32);
extern void mp_rebuild_projection(void);
extern void mp_select_movie(s32);
extern void mp_start_card_mode(s32);
/* mp_apply_mode_change: Count down any transition delay, leave the old mode and enter the
   requested one. Signal completion and clear the pending request. */
void mp_apply_mode_change(void) {
    s32 currentMode = mp_current_mode;
    s32 delay;
    u8 *completion;
    s32 nextMode;
    mp_previous_mode = currentMode;
    /* A pending mode of -2 means there is no request. */
    if (mp_pending_mode == -2) return;
    delay = mp_mode_delay;
    if (delay > 0) {
        mp_mode_delay = delay - 1;
        return;
    }
    switch (currentMode) {
    case 1:
        mp_finish_movie_playback();
        mp_view_fov[0] = 0.62f;
        mp_set_camera_fov(0, 0, 3, 1.1100293f, 0.005f, 0.2f, 0.0f);
        mp_rebuild_projection();
        break;
    case 0:
    case 2:
    case 4:
    case 18:
        break;
    }
    switch (mp_pending_mode) {
    case 1:
        mp_select_movie(mp_pending_movie_id);
        completion = mp_mode_completion;
        break;
    case 18:
        mp_start_card_mode(mp_pending_card_action);
    case 0:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    default:
        completion = mp_mode_completion;
        break;
    }
    if (completion) *completion = 1;
    nextMode = mp_pending_mode;
    mp_pending_mode = -2;
    mp_current_mode = nextMode;
    mp_mode_completion = 0;
}
/* localdecomp:end mp_apply_mode_change */
LINKER_REMNANT("asm/mp_core/remnants", func_0028C310);
