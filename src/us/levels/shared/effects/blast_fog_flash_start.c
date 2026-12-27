#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_effects.h"
#include "structs/globals_ui.h"


/* localdecomp:start func_L01_0034B8A8 */
extern struct FogFlashViewSettings fog_flash_view_settings_us;
extern void func_L01_003FFAC8(void);

/* Stores a 30-frame timer and the given angle into the object, then sets a block of global effect
 * parameters (scaled angle, 255 and 100 limits, 255 values) and calls func_L01_003FFAC8. */
void blast_fog_flash_start_us(struct BlastFogFlashVars *object, f32 angle) {
    f32 scaled;
    object->timer_4C = 30;
    object->camera_distance = angle;
    scaled = angle * 1024.0f * 0.4f;


    fog_flash_view_settings_us.max238 = 255.0f;
    fog_flash_view_settings_us.scaled22_c = scaled;
    fog_flash_view_settings_us.hundred23_c = 100.0f;
    fog_flash_view_settings_us.zero228 = 0;
    fog_flash_view_settings_us.value250 = 255;
    fog_flash_view_settings_us.value254 = 255;
    fog_flash_view_settings_us.value258 = 255;
    func_L01_003FFAC8();
}
/* localdecomp:end func_L01_0034B8A8 */
