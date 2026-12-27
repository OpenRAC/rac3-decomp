#include "common.h"
#include "names/us/boot_elf.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/boot_elf_records.h"
#include "structs/cutscene.h"

/* NTSC-U version of `message_screen_scene_advance`: (boot_elf): 6 -> 7; 6 -> 7. */


extern s32 scene_pool_pick_random();
extern void scene_for_each_moby();
u8 scene_advance_frame_us(void);
extern void screen_mobys_remove();
extern s32 scene_get_finished_count();
extern s32 level_load_past_step_2();
extern void play_queued_cutscene();
extern void screen_sound_banks_unload();
extern void scene_switch();
extern void level_load_words_reset();
extern void screen_fade_update();
extern s32 scene_pool_pick_random(void);
extern void scene_for_each_moby(void *);
u8 scene_advance_frame_us(void);
extern void message_screen_moby_setup();
/* localdecomp:start func_U_003C1408 */
extern s32 D_U_001D9060_003C1510;
extern u8 D_U_002D2088_003C1510[];
extern CutscenePlayback D_U_00225780_003C1510[];
extern void message_screen_particle_pool_init();
__asm__(".extern D_U_001D9060_003C1510, 4");
/* Handles the end of a scene on the message screen: removes the mobys and starts a random next
   scene, or the closing one if asked to leave. Then sets the fade, 7 frames at each end; while
   leaving, the scene does not fade out early. */
void message_screen_scene_advance_us(s32 a0) {
    s32 v4;
    s32 v5;
    struct MessageScreenSceneAdvanceScene *g;
    if (D_U_002D2088_003C1510[0x50] != 0) {
        screen_mobys_remove();
        if (scene_get_finished_count() == 1) {
            play_queued_cutscene();
        }
        if (scene_get_finished_count() > 0 && level_load_past_step_2() != 0) {
            screen_sound_banks_unload();
        }
        if (D_U_002D2088_003C1510[0x51] == 0) {
            if (scene_get_finished_count() > 0 && a0 != 0) {
                v4 = D_U_001D9060_003C1510;
                D_U_002D2088_003C1510[0x51] = 1;
            } else {
                v4 = scene_pool_pick_random();
            }
            scene_switch(v4);
            scene_for_each_moby(message_screen_moby_setup);
            level_load_words_reset();
            message_screen_particle_pool_init();
        }
    }
    g = D_U_00225780_003C1510;
    v5 = g->length;
    if (D_U_002D2088_003C1510[0x51] != 0) {
        if (g->frame >= 0x1F) v5 += 0x1E;
    }
    screen_fade_update(g->frame, v5, 7, 7);
}
/* localdecomp:end func_U_003C1408 */
