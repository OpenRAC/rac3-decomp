#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/system/timer_tick.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void fill_words(void *, s32, s32);
extern s32 timer_tick_short(void *);
void copy_qwords(void *, void *, s32);
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern s32 timer_tick(void *);
extern void copy_qwords();
extern void fill_words();
extern void zero_qwords();
extern void or_qwords();
extern void copy_memory_aligned();
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
/* --- end of declarations from other files --- */

ASM_FUNC("asm/handwritten", func_0038CA08);

ASM_FUNC("asm/handwritten", func_0038CA18);

ASM_FUNC("asm/handwritten", func_0038CA40);

ASM_FUNC("asm/handwritten", func_0038CA50);

ASM_FUNC("asm/handwritten", func_0038CA78);

ASM_FUNC("asm/handwritten", func_0038CA88);

ASM_FUNC("asm/handwritten", func_0038CAB0);

ASM_FUNC("asm/handwritten", func_0038CAC0);

ASM_FUNC("asm/handwritten", func_0038CAD0);

ASM_FUNC("asm/handwritten", func_0038CB00);

ASM_FUNC("asm/handwritten", func_0038CB30);

ASM_FUNC("asm/handwritten", func_0038CB50);

ASM_FUNC("asm/handwritten", func_0038CB78);

ASM_FUNC("asm/handwritten", func_0038CBA0);

ASM_FUNC("asm/handwritten", func_0038CBC8);

ASM_FUNC("asm/handwritten", func_0038CC88);

ASM_FUNC("asm/handwritten", func_0038CD28);

ASM_FUNC("asm/handwritten", func_0038CD50);

ASM_FUNC("asm/handwritten", func_0038CD80);
