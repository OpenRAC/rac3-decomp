#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/system/timer_tick.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void fill_words(void *, s32, s32);
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern s32 timer_tick_short(void *);
void copy_qwords(void *, void *, s32);
extern s32 timer_tick(void *);
extern void copy_qwords();
extern void fill_words();
extern void zero_qwords();
extern void or_qwords();
extern void copy_memory_aligned();
/* --- end of declarations from other files --- */

ASM_FUNC("asm/boot_elf/handwritten", func_0038CDE8);

ASM_FUNC("asm/boot_elf/handwritten", func_0038CDF8);

ASM_FUNC("asm/boot_elf/handwritten", func_0038CE20);

ASM_FUNC("asm/boot_elf/handwritten", func_0038CE30);

ASM_FUNC("asm/boot_elf/handwritten", func_0038CE58);

ASM_FUNC("asm/boot_elf/handwritten", func_0038CE68);

ASM_FUNC("asm/boot_elf/handwritten", func_0038CE90);

ASM_FUNC("asm/boot_elf/handwritten", func_0038CEA0);

ASM_FUNC("asm/boot_elf/handwritten", func_0038CEB0);

ASM_FUNC("asm/boot_elf/handwritten", func_0038CEE0);

ASM_FUNC("asm/boot_elf/handwritten", func_0038CF10);

ASM_FUNC("asm/boot_elf/handwritten", func_0038CF30);

ASM_FUNC("asm/boot_elf/handwritten", func_0038CF58);

ASM_FUNC("asm/boot_elf/handwritten", func_0038CF80);

ASM_FUNC("asm/boot_elf/handwritten", func_0038CFA8);

ASM_FUNC("asm/boot_elf/handwritten", func_0038D068);

ASM_FUNC("asm/boot_elf/handwritten", func_0038D108);

ASM_FUNC("asm/boot_elf/handwritten", func_0038D130);

ASM_FUNC("asm/boot_elf/handwritten", func_0038D160);
