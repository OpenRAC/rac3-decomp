#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/front_scene_moby_setup_mode_bits.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3BEE98.c's earlier functions */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void front_scene_moby_setup_mode_bits();

typedef struct { u8 pad[0x34]; u16 mode_bits; u8 pad2[0x74]; s16 class_id; } SceneArmorMoby;
extern s32 D_001D4B60[];
extern u8 skin_get(void);
/* localdecomp:start func_003BF0E0 */
/* Sets up one moby of a newly started scene: sets mode bit 2, and also bit 1 on class 0x50A when
   the current armor is number 4 or a skin is worn. */
void front_scene_moby_setup_mode_bits(SceneArmorMoby *moby) {
    if (moby->class_id == 0x50A) {
        if (D_001D4B60[0] == 4 || ((s32 (*)(void))skin_get)() > 0) {
            moby->mode_bits |= 1;
        }
    }
    moby->mode_bits |= 2;
}
/* localdecomp:end func_003BF0E0 */
