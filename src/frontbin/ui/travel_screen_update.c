#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/travel_screen_update.h"
#include "structs/ui_types.h"
#include "structs/cutscene.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3BEE98.c's earlier functions */

extern u8 transition_scene_finished;
extern s32 travel_screen_exit_choice;
extern s32 travel_screen_exit_scene_first;
extern s32 travel_screen_exit_scene_second;
extern CutscenePlayback cutscene_playback;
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
/* localdecomp:start func_003BEF00 */
__asm__(".extern D_001D8D40, 4");
extern void scene_moby_setup();
/* Per-frame update of a front-end screen that plays background scenes: advances the current
   scene and, when it ends, removes its mobys and starts a random next one, or the closing scene
   chosen by `travel_screen_exit_choice` if the caller asked to leave. Then sets the screen fade, 12 frames at
   each end of the scene. */
void travel_screen_update(s32 leave_requested) {
    s32 next_scene;
    if (transition_scene_finished != 0) {
        screen_mobys_remove();
        if (scene_get_finished_count() == 1) {
            play_queued_cutscene();
        }
        if (scene_get_finished_count() > 0 && level_load_past_step_2() != 0) {
            screen_sound_banks_unload();
        }
        if ((&transition_scene_finished)[0x2C] == 0) {
            next_scene = 0;
            if (scene_get_finished_count() > 0 && leave_requested != 0) {
                switch (travel_screen_exit_choice) {
                case 0:
                    next_scene = travel_screen_exit_scene_first;
                    break;
                case 1:
                    next_scene = travel_screen_exit_scene_second;
                    break;
                }
                (&transition_scene_finished)[0x2C] = 1;
            } else {
                next_scene = scene_pool_pick_random();
            }
            scene_switch(next_scene);
            scene_for_each_moby(scene_moby_setup);
            level_load_words_reset();
            reset_draw_queues();
        }
    }
    screen_fade_update(cutscene_playback.frame, cutscene_playback.length, 0xC, 0xC);
}
/* localdecomp:end func_003BEF00 */
