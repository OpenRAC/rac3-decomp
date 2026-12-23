#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/system/shrub_proc.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void moby_lights_apply(void *);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern u32 light_pieces_gather_shrubs(u32, u32, s32, void *);
extern s32 light_pieces_release_shrubs(s32, s32, s32);
extern s32 build_tie_texture_dma(s32);
void shrub_proc();
/* --- end of declarations from other files --- */

ASM_FUNC("asm/handwritten", func_003DEF90);

ASM_FUNC("asm/handwritten", func_003E0868);

ASM_FUNC("asm/handwritten", func_003E0B10);

ASM_FUNC("asm/handwritten", func_003E10C0);

ASM_FUNC("asm/handwritten", func_003E1238);
