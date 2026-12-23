#include "common.h"
#include "names/levels/data_13.h"
#include "names/levels/level_13.h"
#include "names/levels/shared.h"
#include "names/variants/levels/13_holostar_studios_ratchet/weapons/holostar_scene_screen_setup.h"

/* localdecomp:start func_L13_004050E0 */
typedef struct { u8 p0[0x20]; void *f20; u8 p24[0xC]; s32 f30; } HolostarScreenEffect;
extern f32 cutscene_screen_u_scale;
extern u8 cutscene_screen_quad_buffer;
extern u8 cutscene_screen_noise_full;
extern HolostarScreenEffect cutscene_screen_effect;
extern u8 holostar_screen_scene2[];
extern s32 D_L13_001E64B0_004050E0[];
extern u32 level_current;
__asm__(".extern D_001D545C_004050E0, 16");
extern void cutscene_screen_setup(void *, s32, s32, s32, s32, s32, s32);
/* Resets the screen effect settings and, on level 13 in scene mode 2, sets up that mode's screen
   effect. */
void holostar_scene_screen_setup(void) {
    u8 *screen;
    cutscene_screen_u_scale = 1.0f;
    cutscene_screen_effect.f20 = &cutscene_screen_quad_buffer;
    cutscene_screen_effect.f30 = 1;
    screen = 0;
    cutscene_screen_noise_full = 0;
    if (level_current == 13 && D_L13_001E64B0_004050E0[0] == 2) {
        cutscene_screen_u_scale = -1.0f;
        screen = holostar_screen_scene2;
    }
    if (screen != 0) cutscene_screen_setup(screen, 0, 0, 0, 0, 1, 0);
}
/* localdecomp:end func_L13_004050E0 */
