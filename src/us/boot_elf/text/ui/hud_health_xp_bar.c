#include "common.h"
#include "names/us/boot_elf.h"
#include "structs/hero.h"

/* localdecomp:start func_U_003E46B0 */

extern struct Hero hero_us;
extern s32 overlay_dialog_state_us[];
extern void func_U_00381C68(s32 *, s32 *, s32 *);
extern s32 gui_element_set_size_by_id(s32, f32, f32);

/* Sets the width of the experience bar from the hero's experience (`hero_xp` / 32) between the
   current and next thresholds. */
s32 hud_health_xp_bar_boot_us(void) {
    s32 bounds[3];
    s32 position;
    f32 denominator;
    f32 numerator;
    f32 fraction;
    position = overlay_dialog_state_us[0] >> 5;
    bounds[0] = hero_us.xp_bar_lo;
    bounds[1] = hero_us.xp_bar_hi;
    if (bounds[0] == 0) {
        bounds[2] = 0;
        func_U_00381C68(bounds, bounds + 1, bounds + 2);
    }
    numerator = (f32)(position - bounds[0]);
    denominator = (f32)(bounds[1] - bounds[0]);
    fraction = denominator <= 0.0f ? 0.0f : numerator / denominator;
    return gui_element_set_size_by_id(0x90007, fraction * 0.1285f, 0.008f);
}
/* localdecomp:end func_U_003E46B0 */
