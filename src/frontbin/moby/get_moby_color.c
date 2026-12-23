#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/moby/get_moby_color.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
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

ASM_FUNC("asm/handwritten", func_003C6FB0);

ASM_FUNC("asm/handwritten", func_003C6FE0);

ASM_FUNC("asm/handwritten", func_003C7310);

ASM_FUNC("asm/handwritten", func_003C7480);

ASM_FUNC("asm/handwritten", func_003C7550);

ASM_FUNC("asm/handwritten", func_003C7710);

ASM_FUNC("asm/handwritten", func_003C7880);

ASM_FUNC("asm/handwritten", func_003C78E0);

ASM_FUNC("asm/handwritten", func_003C7958);

ASM_FUNC("asm/handwritten", func_003C7C38);

ASM_FUNC("asm/handwritten", func_003C7DD8);

ASM_FUNC("asm/handwritten", func_003C7E20);

ASM_FUNC("asm/handwritten", func_003C8B18);

ASM_FUNC("asm/handwritten", func_003C97F0);

ASM_FUNC("asm/handwritten", func_003CA4A0);

ASM_FUNC("asm/handwritten", func_003CA608);

ASM_FUNC("asm/handwritten", func_003CB050);

ASM_FUNC("asm/handwritten", func_003CB300);

ASM_FUNC("asm/handwritten", func_003CB3E0);

ASM_FUNC("asm/handwritten", func_003CCE20);
