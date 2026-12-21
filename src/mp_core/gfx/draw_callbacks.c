#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start mp_run_pre_draw_callbacks */
extern s32 mp_pre_draw_count_0027EB28;
extern void (*mp_pre_draw_callbacks[])(s32);
extern s32 mp_pre_draw_args[];
/* mp_run_pre_draw_callbacks: Invoke the first list of view callbacks in order, passing each its
   saved argument. */
void mp_run_pre_draw_callbacks(void) {
    s32 index;
    for (index = 0; index < mp_pre_draw_count_0027EB28; index++) mp_pre_draw_callbacks[index](mp_pre_draw_args[index]);
}
/* localdecomp:end mp_run_pre_draw_callbacks */

/* localdecomp:start mp_run_post_draw_callbacks */
extern s32 mp_post_draw_count_0027EBA0;
extern void (*mp_post_draw_callbacks[])(s32);
extern s32 mp_post_draw_args[];
/* mp_run_post_draw_callbacks: Invoke the second list of view callbacks with their saved
   arguments after drawing. */
void mp_run_post_draw_callbacks(void) {
    s32 index;
    for (index = 0; index < mp_post_draw_count_0027EBA0; index++) mp_post_draw_callbacks[index](mp_post_draw_args[index]);
}
/* localdecomp:end mp_run_post_draw_callbacks */
