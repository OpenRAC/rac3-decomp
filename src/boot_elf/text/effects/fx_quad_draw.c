#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/effects/fx_quad_draw.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void fx_quad_draw();
extern void fx_quad_draw(void *, s32, s32);
extern void fx_strip();
/* --- end of declarations from other files --- */

ASM_FUNC("asm/boot_elf/handwritten", func_003D3158);

ASM_FUNC("asm/boot_elf/handwritten", func_003D3718);

ASM_FUNC("asm/boot_elf/handwritten", func_003D3794);

ASM_FUNC("asm/boot_elf/handwritten", func_003D3798);

ASM_FUNC("asm/boot_elf/handwritten", func_003D37D8);

ASM_FUNC("asm/boot_elf/handwritten", func_003D3DDC);

ASM_FUNC("asm/boot_elf/handwritten", func_003D3FC8);
