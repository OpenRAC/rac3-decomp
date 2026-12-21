#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_request_first_level */
extern s32 mp_first_level_save_enabled[];
extern s16 D_001FC368[];
extern s32 D_00240468;
extern void mp_request_level(s32, s32);
/* mp_request_first_level: Set the return and save flags and request a change to level 1. */
void mp_request_first_level(void) {
    D_00240468 = 1;
    D_001FC368[0] = 1;
    mp_first_level_save_enabled[0] = 1;
    mp_request_level(1, 1);
}
/* localdecomp:end mp_request_first_level */
TEXT_PADDING(2);
