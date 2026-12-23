#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/render/compute_tfrag_texture_usage.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void tfrag_lights_apply(void *);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void tfrag_lights_apply();
extern void compute_tfrag_texture_usage(void);
extern s32 build_tfrag_texture_dma(s32);
/* --- end of declarations from other files --- */

ASM_FUNC("asm/handwritten", func_003CFDD0);

ASM_FUNC("asm/handwritten", func_003CFF38);

ASM_FUNC("asm/handwritten", func_003D0180);

ASM_FUNC("asm/handwritten", func_003D0880);

ASM_FUNC("asm/handwritten", func_003D0A08);
