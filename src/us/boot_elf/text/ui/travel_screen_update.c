#include "common.h"
#include "names/us/boot_elf.h"

/* NTSC-U version of `travel_screen_update`: (boot_elf): 12 -> 15; 12 -> 15. */
#include "common.h"
#include "vu0.h"
#include "structs/system_types.h"
#include "structs/moby.h"
#include "structs/ui_types.h"
#include "structs/cutscene.h"


extern s32 scene_pool_pick_random();
extern void scene_for_each_moby();
extern void scene_moby_setup();
u8 scene_advance_frame_us(void);
extern u8 D_U_001DA354_003BF2B8;
extern s32 travel_screen_exit_choice_us;
extern s32 travel_screen_exit_scene_first_us;
extern s32 travel_screen_exit_scene_second_us;
extern CutscenePlayback D_U_00225780_003BF2B8;
extern void screen_mobys_remove();
extern s32 scene_get_finished_count();
extern s32 level_load_past_step_2();
extern void play_queued_cutscene();
extern void screen_sound_banks_unload();
extern void scene_switch();
extern void level_load_words_reset();
extern void reset_draw_queues();
extern void screen_fade_update();
/* localdecomp:start func_U_003BF1C8 */
__asm__(".extern D_U_001DA354_003BF2B8, 16");
__asm__(".extern D_U_001DA37C_003BF2B8, 16");
extern TravelScreenExitFlag D_U_001DA37C_003BF2B8;
/* Per-frame update of a front-end screen that plays background scenes: advances the current scene
   and, when it ends, removes its mobys and starts a random next one, or the closing scene chosen
   by `travel_screen_exit_choice` if the caller asked to leave. Then sets the screen fade, 15
   frames at each end of the scene. */
void travel_screen_update_us(s32 a0) {
    s32 v;
    if (D_U_001DA354_003BF2B8 != 0) {
        screen_mobys_remove();
        if (scene_get_finished_count() == 1) {
            play_queued_cutscene();
        }
        if (scene_get_finished_count() > 0 && level_load_past_step_2() != 0) {
            screen_sound_banks_unload();
        }
        if (D_U_001DA37C_003BF2B8.unk_04 == 0) {
            v = 0;
            if (scene_get_finished_count() > 0 && a0 != 0) {
                switch (travel_screen_exit_choice_us) {
                case 0:
                    v = travel_screen_exit_scene_first_us;
                    break;
                case 1:
                    v = travel_screen_exit_scene_second_us;
                    break;
                }
                D_U_001DA37C_003BF2B8.unk_04 = 1;
            } else {
                v = scene_pool_pick_random();
            }
            scene_switch(v);
            scene_for_each_moby(scene_moby_setup);
            level_load_words_reset();
            reset_draw_queues();
        }
    }
    {
        struct Moby *g = &D_U_00225780_003BF2B8;
        screen_fade_update(*(s32 *)&g->mode_flags, *(s16 *)&g->prev_key, 0xF, 0xF);
    }
}
/* localdecomp:end func_U_003BF1C8 */
