#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void mp_apply_display_environment(void);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_apply_display_environment */
extern void mp_sce_gs_put_disp_env(s32);
extern s32 mp_video_environment[];

/* mp_apply_display_environment: Install the active display environment directly during video or
   loading screen setup. */
void mp_apply_display_environment(void) {
    mp_sce_gs_put_disp_env(mp_video_environment[0]);
}
/* localdecomp:end mp_apply_display_environment */
