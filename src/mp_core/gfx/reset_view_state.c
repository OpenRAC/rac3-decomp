#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_reset_view_state */
extern u8 D_00241B04, D_00241B10, D_00241B20;
extern s32 mp_view_fog_multiplier;
/* Stored through `lui $at` in retail, as in func_00385EF0: declared sized, then with a section
   attribute that keeps gcc's `.extern` size hint out of the assembly. */
extern s32 mp_pre_draw_count, D_002441D0, D_002441D4, mp_post_draw_count, D_002441D8, D_002441E0;
extern s32 D_0024419C, D_002441A0, mp_visibility_fallback_mode, D_00244050, D_00244054, D_00244030;
__asm__(".extern D_00241B04, 1");
__asm__(".extern D_00241B10, 1");
__asm__(".extern D_00241B20, 1");
__asm__(".extern mp_pre_draw_count, 16");
__asm__(".extern D_002441D0, 16");
__asm__(".extern D_002441D4, 16");
__asm__(".extern mp_post_draw_count, 16");
__asm__(".extern D_002441D8, 16");
__asm__(".extern D_002441E0, 16");
__asm__(".extern D_0024419C, 16");
__asm__(".extern D_002441A0, 16");
__asm__(".extern mp_visibility_fallback_mode, 16");
__asm__(".extern D_00244050, 16");
__asm__(".extern D_00244054, 16");
__asm__(".extern D_00244030, 16");
/* mp_reset_view_state: Clear the per-view counters and overrides, including the visibility
   fallback mode, before rendering a new scene. */
void mp_reset_view_state(void) {
    mp_pre_draw_count = 0;
    D_002441D0 = 0;
    D_002441D4 = 0;
    mp_post_draw_count = 0;
    D_002441D8 = 0;
    D_002441E0 = 0;
    D_0024419C = 0;
    D_002441A0 = 0;
    D_00241B04 = 0;
    D_00241B10 = 0;
    D_00241B20 = 0;
    mp_visibility_fallback_mode = 0;
    D_00244050 = 0;
    D_00244054 = 0;
    D_00244030 = 0;
    mp_view_fog_multiplier = 0;
}
/* localdecomp:end mp_reset_view_state */
