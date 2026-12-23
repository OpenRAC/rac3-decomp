#include "common.h"
#include "names/levels/data_01.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/01_veldin/gameplay/veldin_cutscene_screens_update.h"

/* localdecomp:start func_L01_00423A10 */
typedef struct { u8 p0[0x20]; void *f20; u8 p24[0xC]; s32 f30; } CutsceneScreenEffect;
extern f32 cutscene_screen_u_scale;
extern u8 cutscene_screen_quad_buffer;
extern u8 cutscene_screen_noise_full;
extern CutsceneScreenEffect cutscene_screen_effect;
extern u8 veldin_screen_scene3[];
extern u8 veldin_screen_scene4[];
extern s32 cutscene_playing_id[];
extern u32 level_current;
__asm__(".extern D_001D545C_00423A10, 16");
extern void cutscene_screen_setup(void *, s32, s32, s32, s32, s32, s32);
/* Resets the screen effect settings and, on level 1 in scene mode 3 or 4, sets up that mode's
   screen effect. */
void veldin_cutscene_screens_update(void) {
    u8 *screen;
    cutscene_screen_u_scale = 1.0f;
    cutscene_screen_effect.f20 = &cutscene_screen_quad_buffer;
    cutscene_screen_effect.f30 = 1;
    screen = 0;
    cutscene_screen_noise_full = 0;
    if (level_current == 1) {
        switch (cutscene_playing_id[0]) {
        case 3:
            screen = veldin_screen_scene3;
            break;
        case 4:
            screen = veldin_screen_scene4;
            break;
        }
    }
    if (screen != 0) cutscene_screen_setup(screen, 0, 0, 0, 0, 1, 0);
}
/* localdecomp:end func_L01_00423A10 */
