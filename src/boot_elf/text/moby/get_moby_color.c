#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/moby/get_moby_color.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void refresh_moby_spatial_bounds_from_basis(void *);
extern void moby_update_bounds();
extern void refresh_moby_spatial_bounds_from_basis();
extern s32 moby_pvar_alloc();
extern void moby_pvar_free();
extern void update_moby_grids();
extern void moby_anim_advance();
extern void moby_pose_chain();
extern void upload_used_moby_textures();
extern void moby_anim_proc();
extern void *moby_draw_submit(s32, void *, s32, s32);
extern void capture_moby_blend_pose();
extern void get_moby_color(s32, s32 *, s32 *, s32 *);
/* --- end of declarations from other files --- */

ASM_FUNC("asm/boot_elf/handwritten", func_003C7368);

ASM_FUNC("asm/boot_elf/handwritten", func_003C7398);

ASM_FUNC("asm/boot_elf/handwritten", func_003C76C8);

ASM_FUNC("asm/boot_elf/handwritten", func_003C7838);

ASM_FUNC("asm/boot_elf/handwritten", func_003C7908);

ASM_FUNC("asm/boot_elf/handwritten", func_003C7AC8);

ASM_FUNC("asm/boot_elf/handwritten", func_003C7C38);

ASM_FUNC("asm/boot_elf/handwritten", func_003C7C98);

ASM_FUNC("asm/boot_elf/handwritten", func_003C7D10);

ASM_FUNC("asm/boot_elf/handwritten", func_003C7FF0);

ASM_FUNC("asm/boot_elf/handwritten", func_003C8190);

ASM_FUNC("asm/boot_elf/handwritten", func_003C81D8);

ASM_FUNC("asm/boot_elf/handwritten", func_003C8ED0);

ASM_FUNC("asm/boot_elf/handwritten", func_003C9BA8);

ASM_FUNC("asm/boot_elf/handwritten", func_003CA858);

ASM_FUNC("asm/boot_elf/handwritten", func_003CA9C0);

ASM_FUNC("asm/boot_elf/handwritten", func_003CB408);

ASM_FUNC("asm/boot_elf/handwritten", func_003CB6B8);

ASM_FUNC("asm/boot_elf/handwritten", func_003CB798);

ASM_FUNC("asm/boot_elf/handwritten", func_003CD1D8);
