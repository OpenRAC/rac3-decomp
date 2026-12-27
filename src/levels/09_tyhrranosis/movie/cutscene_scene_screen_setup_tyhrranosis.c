#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_09.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"
#include "structs/globals_movie.h"
#include "structs/cutscene.h"

/* localdecomp:start func_L09_0043CEF8 */
extern f32 D_L09_001D6B44;
extern u8 cutscene_screen_quad_buffer;
extern u8 D_L09_001D6AA5;
extern CutsceneScreen cutscene_screen_effect;
extern u8 cutscene_screen_data_scene0_early_tyhrranosis[];
extern u8 cutscene_screen_data_scene0_late_tyhrranosis[];
extern u8 cutscene_screen_data_scene1_tyhrranosis[];
extern CutscenePlayback playing_scene_record_tyhrranosis;
extern s32 level_current;
__asm__(".extern D_001D545C, 16");
extern void cutscene_screen_setup(void *, s32, s32, s32, s32, s32, s32);

/* Resets some cutscene-related settings and, on level 9, passes `cutscene_screen_setup` one of three
   data blocks chosen by the cutscene's scene number and frame. */
void cutscene_scene_screen_setup_tyhrranosis(void) {
    u8 *block;
    D_L09_001D6B44 = 1.0f;
    cutscene_screen_effect.corners = &cutscene_screen_quad_buffer;
    cutscene_screen_effect.has_glint = 1;
    block = 0;
    D_L09_001D6AA5 = 0;
    if (level_current == 9) {
        switch (playing_scene_record_tyhrranosis.slot) {
        case 0:
            if (playing_scene_record_tyhrranosis.frame < 0xCC) {
                block = cutscene_screen_data_scene0_early_tyhrranosis;
            } else {
                block = cutscene_screen_data_scene0_late_tyhrranosis;
            }
            break;
        case 1:
            block = cutscene_screen_data_scene1_tyhrranosis;
            break;
        }
    }
    if (block != 0) cutscene_screen_setup(block, 0, 0, 0, 0, 1, 0);
}
/* localdecomp:end func_L09_0043CEF8 */
