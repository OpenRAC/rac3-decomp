#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_configure_video_mode */
extern s32 mp_player_settings[];
extern s32 mp_video_mode_flag;
extern void func_00133100(void);
extern void sce_gs_reset_graph(s32, s32, s32, s32);
/* mp_configure_video_mode: Reset the graphics system and select PAL, NTSC or progressive
   output. PAL startup disables the progressive option. */
void mp_configure_video_mode(void) {
    func_00133100();
    if (mp_player_settings[0]) mp_video_mode_flag = 0;
    if (mp_video_mode_flag) sce_gs_reset_graph(0, 0, 0x50, 1);
    else sce_gs_reset_graph(0, 1, mp_player_settings[0] ? 3 : 2, 0);
}
/* localdecomp:end mp_configure_video_mode */
