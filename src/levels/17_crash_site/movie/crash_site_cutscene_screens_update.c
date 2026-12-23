#include "common.h"
#include "names/levels/data_17.h"
#include "names/levels/level_17.h"
#include "names/levels/shared.h"
#include "names/variants/levels/17_crash_site/movie/crash_site_cutscene_screens_update.h"

/* localdecomp:start func_L17_003FF1F0 */
typedef struct { u8 p0[0x20]; void *f20; u8 p24[0xC]; s32 f30; } CutsceneScreenEffect;
typedef struct { u8 p0[0x30]; s32 scene_num; s32 scene_frame; } CutsceneScreenSceneView;
typedef struct { u8 p0[0x38]; s32 f38; } CutsceneScreenQuad;
extern f32 cutscene_screen_u_scale;
extern u8 cutscene_screen_quad_buffer;
extern u8 cutscene_screen_noise_full;
extern CutsceneScreenEffect cutscene_screen_effect;
extern CutsceneScreenSceneView playing_scene;
extern CutsceneScreenQuad crash_site_screen_picture_second;
extern u8 crash_site_screen_picture_first[];
extern u32 level_current;
__asm__(".extern D_001D545C_003FF1F0, 16");
extern void cutscene_screen_setup(void *, s32, s32, s32, s32, s32, s32);
/* Per-frame screen effects for level 17: resets the effect records and, in scene 2, passes one
   of two of them to `cutscene_screen_setup` depending on the scene frame. The frame limit is stored
   for 60 Hz and converted to 50 Hz. */
void crash_site_cutscene_screens_update(void) {
    void *effect;
    cutscene_screen_u_scale = 1.0f;
    cutscene_screen_effect.f20 = &cutscene_screen_quad_buffer;
    cutscene_screen_effect.f30 = 1;
    effect = 0;
    cutscene_screen_noise_full = 0;
    if (level_current == 17 && playing_scene.scene_num == 2) {
        effect = &crash_site_screen_picture_second;
        if (playing_scene.scene_frame < (crash_site_screen_picture_second.f38 * 5 + 2) / 6) effect = crash_site_screen_picture_first;
    }
    if (effect != 0) cutscene_screen_setup(effect, 0, 0, 0, 0, 1, 0);
}
/* localdecomp:end func_L17_003FF1F0 */
