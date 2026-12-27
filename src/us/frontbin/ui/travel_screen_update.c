#include "common.h"
#include "names/us/frontbin.h"

/*
 * NTSC-U version of `travel_screen_update` in src/frontbin/ui/travel_screen_update.c: (frontbin):
 * 12 -> 15; 12 -> 15.
 */
#include "common.h"
#include "structs/ui_types.h"
#include "structs/cutscene.h"


extern u8 D_U_001DA354_003BEF00;
extern s32 D_U_001DA350;
extern s32 D_U_001D8D58;
extern s32 D_U_001D8D70;
extern CutscenePlayback D_U_00225780_003BEF00;
extern void screen_mobys_remove();
extern s32 scene_get_finished_count();
extern s32 level_load_past_step_2();
extern void play_queued_cutscene();
extern void screen_sound_banks_unload();
extern s32 scene_pool_pick_random();
extern void scene_switch();
extern void scene_for_each_moby();
extern void level_load_words_reset();
extern void reset_draw_queues();
extern void screen_fade_update();
/* localdecomp:start func_U_003B9A08 */
__asm__(".extern D_U_001D8D70, 4");
extern void scene_moby_setup();
/* Per-frame update of a front-end screen that plays background scenes: advances the current scene
   and, when it ends, removes its mobys and starts a random next one, or the closing scene chosen
   by `travel_screen_exit_choice` if the caller asked to leave. Then sets the screen fade, 15
   frames at each end of the scene. */
void travel_screen_update(s32 a0) {
    s32 v;
    if (D_U_001DA354_003BEF00 != 0) {
        screen_mobys_remove();
        if (scene_get_finished_count() == 1) {
            play_queued_cutscene();
        }
        if (scene_get_finished_count() > 0 && level_load_past_step_2() != 0) {
            screen_sound_banks_unload();
        }
        if ((&D_U_001DA354_003BEF00)[0x2C] == 0) {
            v = 0;
            if (scene_get_finished_count() > 0 && a0 != 0) {
                switch (D_U_001DA350) {
                case 0:
                    v = D_U_001D8D58;
                    break;
                case 1:
                    v = D_U_001D8D70;
                    break;
                }
                (&D_U_001DA354_003BEF00)[0x2C] = 1;
            } else {
                v = scene_pool_pick_random();
            }
            scene_switch(v);
            scene_for_each_moby(scene_moby_setup);
            level_load_words_reset();
            reset_draw_queues();
        }
    }
    screen_fade_update(D_U_00225780_003BEF00.frame, D_U_00225780_003BEF00.length, 0xF, 0xF);
}
/* localdecomp:end func_U_003B9A08 */
