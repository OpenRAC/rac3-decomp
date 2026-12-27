#include "common.h"
#include "names/levels/data_16.h"
#include "names/levels/level_16.h"
#include "names/levels/shared.h"
#include "names/variants/levels/16_kerwan/movie/kerwan_cutscene_screen_update.h"
#include "structs/globals_movie.h"
#include "structs/cutscene.h"

typedef struct {
    /* 0x00 */ u8 unk_00[0x44];
    /* 0x44 */ s32 unk_44;
} S_L16_00433760_b;

/* localdecomp:start func_L16_00433760 */
extern f32 cutscene_screen_u_scale;
extern u8 cutscene_screen_quad_buffer;
extern u8 cutscene_screen_noise_full;
extern CutsceneScreen cutscene_screen_effect;
extern u8 cutscene_screen_quad_kerwan[];
extern s32 D_L16_001E6EF0[];
extern CutscenePlayback playing_scene_record_kerwan;
extern u32 level_current;
__asm__(".extern D_001D545C_00433760, 16");
extern s32 D_001A5E80[];
extern void cutscene_screen_setup(void *, s32, s32, s32, s32, s32, s32);
/* Sets up level 16's opening state: resets a few globals and, on level 16, starts
   `cutscene_screen_setup` on a data block and copies a saved value into its record. */
void kerwan_cutscene_screen_update(void) {
    u8 *data;
    cutscene_screen_u_scale = 1.0f;
    cutscene_screen_effect.corners = &cutscene_screen_quad_buffer;
    cutscene_screen_effect.has_glint = 1;
    data = 0;
    cutscene_screen_noise_full = 0;
    if (level_current == 16 && D_L16_001E6EF0[0] == 0) {
        data = cutscene_screen_quad_kerwan;
    }
    if (data != 0) cutscene_screen_setup(data, 0, 0, 0, 0, 1, 0);
    if (level_current == 16 && playing_scene_record_kerwan.slot == 0 && playing_scene_record_kerwan.screen != 0) {
        if (D_001A5E80[0] != 0) ((S_L16_00433760_b *)playing_scene_record_kerwan.screen)->unk_44 = D_001A5E80[0];
    }
}
/* localdecomp:end func_L16_00433760 */
