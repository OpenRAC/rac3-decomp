#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

typedef struct {
    u8 pad0[0x228];
    s32 zero228;
    f32 scaled22C;
    u8 pad230[8];
    f32 max238;
    f32 hundred23C;
    u8 pad240[0x10];
    s32 value250;
    s32 value254;
    s32 value258;
} FogFlashView;

/* localdecomp:start func_L01_0034B8A8 */
extern FogFlashView fog_flash_view_settings_us;
extern void func_L01_003FFAC8(void);

/* Stores a 30-frame timer and the given angle into the object, then sets a block of global effect
 * parameters (scaled angle, 255 and 100 limits, 255 values) and calls func_L01_003FFAC8. */
void blast_fog_flash_start(u8 *object, f32 angle) {
    f32 scaled;
    *(s32 *)(object + 0x4C) = 30;
    *(f32 *)(object + 0x48) = angle;
    scaled = angle * 1024.0f * 0.4f;


    fog_flash_view_settings_us.max238 = 255.0f;
    fog_flash_view_settings_us.scaled22C = scaled;
    fog_flash_view_settings_us.hundred23C = 100.0f;
    fog_flash_view_settings_us.zero228 = 0;
    fog_flash_view_settings_us.value250 = 255;
    fog_flash_view_settings_us.value254 = 255;
    fog_flash_view_settings_us.value258 = 255;
    func_L01_003FFAC8();
}
/* localdecomp:end func_L01_0034B8A8 */
