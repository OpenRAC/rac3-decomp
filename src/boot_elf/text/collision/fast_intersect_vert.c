#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/collision/fast_intersect_vert.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void shadow_project_outline(f32 *, f32 *);
extern void shadow_volume_draw_sides(s32, s32);
extern s32 shadow_volume_transform_clip(s32, s32);
extern void shadow_volume_transform(s32, s32);
extern void shadow_volume_draw_sides_clipped(s32, s32);
extern void shadow_volume_draw_near_cap(s32);
/* --- end of declarations from other files --- */

ASM_FUNC("asm/boot_elf/handwritten", func_003D21A8);

ASM_FUNC("asm/boot_elf/handwritten", func_003D21AC);

ASM_FUNC("asm/boot_elf/handwritten", func_003D21E0);

ASM_FUNC("asm/boot_elf/handwritten", func_003D2278);

ASM_FUNC("asm/boot_elf/handwritten", func_003D2468);

ASM_FUNC("asm/boot_elf/handwritten", func_003D2620);

ASM_FUNC("asm/boot_elf/handwritten", func_003D2630);

ASM_FUNC("asm/boot_elf/handwritten", func_003D26EC);

ASM_FUNC("asm/boot_elf/handwritten", func_003D2738);

ASM_FUNC("asm/boot_elf/handwritten", func_003D2860);

ASM_FUNC("asm/boot_elf/handwritten", func_003D28D8);

ASM_FUNC("asm/boot_elf/handwritten", func_003D2ABC);

ASM_FUNC("asm/boot_elf/handwritten", func_003D2B78);

ASM_FUNC("asm/boot_elf/handwritten", func_003D2D98);

ASM_FUNC("asm/boot_elf/handwritten", func_003D2DD0);

ASM_FUNC("asm/boot_elf/handwritten", func_003D2E38);

ASM_FUNC("asm/boot_elf/handwritten", func_003D2E70);

ASM_FUNC("asm/boot_elf/handwritten", func_003D2EC0);
