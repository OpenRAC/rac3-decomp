#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/render/compute_tfrag_texture_usage.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void tfrag_lights_apply(void *);
extern void tfrag_lights_apply();
extern void compute_tfrag_texture_usage(void);
extern s32 build_tfrag_texture_dma(s32);
/* --- end of declarations from other files --- */

ASM_FUNC("asm/boot_elf/handwritten", func_003D0188);

ASM_FUNC("asm/boot_elf/handwritten", func_003D02F0);

ASM_FUNC("asm/boot_elf/handwritten", func_003D0538);

ASM_FUNC("asm/boot_elf/handwritten", func_003D0C38);

ASM_FUNC("asm/boot_elf/handwritten", func_003D0DC0);
