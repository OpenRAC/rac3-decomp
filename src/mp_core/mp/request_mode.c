#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_request_mode */
extern s32 mp_pending_mode;
__asm__(".extern mp_pending_mode, 16");
extern u8 mp_mode_block_table[] __attribute__((section(".sdata")));
extern s32 mp_mode_stack[8] __attribute__((section(".sdata")));
__asm__(".extern mp_mode_stack, 32");
extern s32 mp_current_mode;
__asm__(".extern mp_current_mode, 16");
extern s32 mp_pending_card_action;
extern s32 mp_pending_movie_id;
extern s32 mp_mode_stack_depth;
extern s32 mp_mode_completion;

/* mp_request_mode: Queue mode, its two entry arguments and an optional completion byte. Return
   0 on success, -1 if busy, -2 on push overflow or -3 for a blocked mode. */
s32 mp_request_mode(s32 mode, s32 push, s32 dialogArg, s32 viewArg, s8 *completion) {
    s32 result;
    s32 blocked;

    if (completion != 0) {
        *completion = 0;
    }
    result = (mp_pending_mode == -2) ? 0 : -1;
    if (push == 1 && mp_mode_stack_depth >= 8) {
        result = -2;
    }
    blocked = (mode >= 0) ? mp_mode_block_table[mode] : 0;
    if (blocked != 0) {
        result = -3;
    }
    if (result == 0) {
        mp_pending_mode = mode;
        mp_pending_card_action = dialogArg;
        mp_pending_movie_id = viewArg;
        mp_mode_completion = (s32)completion;
        if (push == 1) {
            mp_mode_stack[mp_mode_stack_depth++] = mp_current_mode;
        }
    }
    return result;
}
/* localdecomp:end mp_request_mode */

/* localdecomp:start mp_pop_mode */
__asm__(".extern mp_pending_mode, 16");
__asm__(".extern mp_mode_stack, 32");
extern s32 mp_pending_mode;
__asm__(".extern mp_pending_mode, 16");
extern s32 mp_mode_stack[8] __attribute__((section(".sdata")));
__asm__(".extern mp_mode_stack, 32");
extern s32 mp_pending_card_action;
extern s32 mp_pending_movie_id;
extern s32 mp_mode_stack_depth;
extern s32 mp_mode_completion;

/* mp_pop_mode: Request the previous mode with the supplied entry arguments. Return 1 if busy or
   the stack is empty, otherwise 0. */
s32 mp_pop_mode(s32 dialogArg, s32 viewArg) {
    s32 failed;

    if (mp_pending_mode != -2) {
        failed = 1;
    } else {
        failed = 0;
    }
    if (mp_mode_stack_depth == 0) {
        failed = 1;
    }
    if (failed == 0) {
        mp_pending_card_action = dialogArg;
        mp_pending_movie_id = viewArg;
        mp_pending_mode = mp_mode_stack[--mp_mode_stack_depth];
        mp_mode_completion = 0;
    }
    return failed;
}
/* localdecomp:end mp_pop_mode */

LINKER_REMNANT("asm/mp_core/remnants", func_0028C438);
