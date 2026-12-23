#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/effects/fx_quad_draw.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void fx_quad_draw(void *, s32, s32);
extern void fx_quad_draw();
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void fx_strip();
/* --- end of declarations from other files --- */

ASM_FUNC("asm/handwritten", func_003D2DA0);

ASM_FUNC("asm/handwritten", func_003D3360);

ASM_FUNC("asm/handwritten", func_003D33DC);

ASM_FUNC("asm/handwritten", func_003D33E0);

ASM_FUNC("asm/handwritten", func_003D3420);

ASM_FUNC("asm/handwritten", func_003D3A24);

ASM_FUNC("asm/handwritten", func_003D3C10);
