#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/*
 * NTSC-U version of `scene_start_fade_begin` in
 * src/levels/shared/gameplay/scripted_scene_update.c. Constants changed from PAL to NTSC-U: 5 ->
 * 6.
 */
/* localdecomp:start func_L01_004B6C20 */
extern f32 screen_fade_level_us;
__asm__(".extern D_L01_001DF9D0, 16");
extern f32 D_L01_001D6720_004B6C20;
extern void fade_to_black_us(s32);

/* Sets `scene_start_fade_level` (the fade level before a scene starts) to 1.2, past its target,
   and starts a 6-frame fade to black unless the screen is already black. */
void scene_start_fade_begin_us(void) {
    D_L01_001D6720_004B6C20 = 1.2f;
    if (screen_fade_level_us < 1.0f) {
        fade_to_black_us(6);
    }
}
/* localdecomp:end func_L01_004B6C20 */
