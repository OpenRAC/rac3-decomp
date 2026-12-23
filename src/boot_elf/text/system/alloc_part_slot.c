#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/system/alloc_part_slot.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void particle_draw_all(void);
extern void particle_update_all();
extern void particle_draw_all();
extern void particle_free(s32);
extern void *part_alloc(s32);
/* --- end of declarations from other files --- */

ASM_FUNC("asm/boot_elf/handwritten", func_003CD4C0);

ASM_FUNC("asm/boot_elf/handwritten", func_003CD4C8);

ASM_FUNC("asm/boot_elf/handwritten", func_003CD608);

ASM_FUNC("asm/boot_elf/handwritten", func_003CD708);

ASM_FUNC("asm/boot_elf/handwritten", func_003CD790);

ASM_FUNC("asm/boot_elf/handwritten", func_003CE3B8);
