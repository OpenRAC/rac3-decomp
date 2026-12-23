#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/collision/coll_line.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern s32 coll_line();
extern s32 collision_hit_material(void);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_3BE7F0;
s32 coll_line(V_3BE7F0 *, V_3BE7F0 *, s32, s32, s32);
extern s32 ball_damage(void *, s32, void *, s32, f32);
/* --- end of declarations from other files --- */

ASM_FUNC("asm/handwritten", func_003D3CB0);

ASM_FUNC("asm/handwritten", func_003D4D00);

ASM_FUNC("asm/handwritten", func_003D5630);

LINKER_REMNANT("asm/remnants", func_003D5660);

ASM_FUNC("asm/handwritten", func_003D5668);
