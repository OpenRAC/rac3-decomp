#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/system/alloc_part_slot.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void particle_draw_all(void);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void particle_update_all();
extern void particle_draw_all();
extern void particle_free(s32);
extern void *part_alloc(s32);
/* --- end of declarations from other files --- */

ASM_FUNC("asm/handwritten", func_003CD108);

ASM_FUNC("asm/handwritten", func_003CD110);

ASM_FUNC("asm/handwritten", func_003CD250);

ASM_FUNC("asm/handwritten", func_003CD350);

ASM_FUNC("asm/handwritten", func_003CD3D8);

ASM_FUNC("asm/handwritten", func_003CE000);
