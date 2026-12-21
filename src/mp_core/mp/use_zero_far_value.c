#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00285820 */
extern s16 mp_zero_far_value_cache;
extern s32 mp_current_level;
__asm__(".extern mp_current_level, 16");
extern s32 mp_has_moby_class_entry(s32 a0);

/* mp_use_zero_far_value: Return the cached choice of zero as the far attenuation value. Special
   levels and class 0x106A select it. */
s32 func_00285820(void) {
    if (mp_zero_far_value_cache == 0) {
        s32 level = mp_current_level;
        mp_zero_far_value_cache = (level != 0x1A0A && level != -1 && level != 0x27 && !mp_has_moby_class_entry(0x106A)) ? -1 : 1;
    }
    return mp_zero_far_value_cache == 1;
}
/* localdecomp:end func_00285820 */
