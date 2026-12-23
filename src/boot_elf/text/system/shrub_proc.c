#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/system/shrub_proc.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void moby_lights_apply(void *);
extern u32 light_pieces_gather_shrubs(u32, u32, s32, void *);
extern s32 light_pieces_release_shrubs(s32, s32, s32);
extern s32 build_tie_texture_dma(s32);
void shrub_proc();
/* --- end of declarations from other files --- */

ASM_FUNC("asm/boot_elf/handwritten", func_003DF348);

ASM_FUNC("asm/boot_elf/handwritten", func_003E0C20);

ASM_FUNC("asm/boot_elf/handwritten", func_003E0EC8);

ASM_FUNC("asm/boot_elf/handwritten", func_003E1478);

ASM_FUNC("asm/boot_elf/handwritten", func_003E15F0);
