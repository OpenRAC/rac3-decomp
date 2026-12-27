#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void mp_apply_display_environment(void);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_apply_display_environment */
extern void mp_sce_gs_put_disp_env(s32);
extern s32 mp_video_environment[];

/* Install the active display environment directly during video or loading screen setup. */
void mp_apply_display_environment(void) {
    mp_sce_gs_put_disp_env(mp_video_environment[0]);
}
/* localdecomp:end mp_apply_display_environment */
