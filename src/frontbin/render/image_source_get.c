#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/render/image_source_get.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3B3750.c's earlier functions */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern s32 *image_source_get();

extern s32 D_001DA12C;
extern s32 D_001DA120;
extern u8 *D_001DA124[];
extern u8 D_001D88B8[];
/* localdecomp:start func_003B4380 */
/* Returns the single image source with the vtable D_001D88B8, setting it up on first use. */
s32 *image_source_get(void) {
    if (D_001DA12C == 0) {
        D_001DA124[0] = D_001D88B8;
        D_001DA120 = 1;
        D_001DA12C = 1;
    }
    return &D_001DA120;
}
/* localdecomp:end func_003B4380 */
