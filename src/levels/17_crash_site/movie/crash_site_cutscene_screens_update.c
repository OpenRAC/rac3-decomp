#include "common.h"
#include "names/levels/data_17.h"
#include "names/levels/level_17.h"
#include "names/levels/shared.h"
#include "names/variants/levels/17_crash_site/movie/crash_site_cutscene_screens_update.h"
#include "structs/globals_movie.h"
#include "structs/movie_types.h"
#include "structs/cutscene.h"

/* localdecomp:start func_L17_003FF1F0 */
typedef struct {
    /* 0x00 */ u8 unk_00[0x38];
    /* 0x38 */ s32 unk_38;
} CrashSiteCutsceneScreensUpdateCutsceneScreenQuad;
extern f32 cutscene_screen_u_scale;
extern u8 cutscene_screen_quad_buffer;
extern u8 cutscene_screen_noise_full;
extern CutsceneScreen cutscene_screen_effect;
extern CutscenePlayback playing_scene;
extern CrashSiteCutsceneScreensUpdateCutsceneScreenQuad crash_site_screen_picture_second;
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
    cutscene_screen_effect.corners = &cutscene_screen_quad_buffer;
    cutscene_screen_effect.has_glint = 1;
    effect = 0;
    cutscene_screen_noise_full = 0;
    if (level_current == 17 && playing_scene.slot == 2) {
        effect = &crash_site_screen_picture_second;
        if (playing_scene.frame < (crash_site_screen_picture_second.unk_38 * 5 + 2) / 6) effect = crash_site_screen_picture_first;
    }
    if (effect != 0) cutscene_screen_setup(effect, 0, 0, 0, 0, 1, 0);
}
/* localdecomp:end func_L17_003FF1F0 */
