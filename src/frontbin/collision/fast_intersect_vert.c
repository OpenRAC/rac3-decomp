#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/collision/fast_intersect_vert.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void shadow_project_outline(f32 *, f32 *);
extern void shadow_volume_draw_sides(s32, s32);
extern s32 shadow_volume_transform_clip(s32, s32);
extern void shadow_volume_transform(s32, s32);
extern void shadow_volume_draw_sides_clipped(s32, s32);
extern void shadow_volume_draw_near_cap(s32);
/* --- end of declarations from other files --- */

ASM_FUNC("asm/handwritten", func_003D1DF0);

ASM_FUNC("asm/handwritten", func_003D1DF4);

ASM_FUNC("asm/handwritten", func_003D1E28);

ASM_FUNC("asm/handwritten", func_003D1EC0);

ASM_FUNC("asm/handwritten", func_003D20B0);

ASM_FUNC("asm/handwritten", func_003D2268);

ASM_FUNC("asm/handwritten", func_003D2278);

ASM_FUNC("asm/handwritten", func_003D2334);

ASM_FUNC("asm/handwritten", func_003D2380);

ASM_FUNC("asm/handwritten", func_003D24A8);

ASM_FUNC("asm/handwritten", func_003D2520);

ASM_FUNC("asm/handwritten", func_003D2704);

ASM_FUNC("asm/handwritten", func_003D27C0);

ASM_FUNC("asm/handwritten", func_003D29E0);

ASM_FUNC("asm/handwritten", func_003D2A18);

ASM_FUNC("asm/handwritten", func_003D2A80);

ASM_FUNC("asm/handwritten", func_003D2AB8);

ASM_FUNC("asm/handwritten", func_003D2B04);

ASM_FUNC("asm/handwritten", func_003D2B08);
