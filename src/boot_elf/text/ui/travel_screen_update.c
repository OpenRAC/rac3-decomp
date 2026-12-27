#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/travel_screen_update.h"
#include "vu0.h"
#include "structs/cutscene.h"
#include "structs/moby.h"
#include "structs/moby_types.h"
#include "structs/particles_types.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3BE710.c's earlier functions (tools/port_from_us.py) */
extern void screen_chunk_load(s32, s32);
extern void screen_sound_banks_load();
extern void scene_pool_set(s32, s32 *, s32);
extern s32 scene_pool_pick_random();
extern void scene_start();
extern void scene_for_each_moby();
extern void scene_moby_setup();
u8 scene_update(void);

extern u8 front_end_scene_finished;
extern s32 travel_screen_exit_choice;
extern s32 travel_screen_exit_scene_first;
extern s32 travel_screen_exit_scene_second;
extern CutscenePlayback cutscene_playback;
extern void screen_mobys_remove();
extern s32 scene_get_finished_count();
extern s32 level_load_past_step_2();
extern void play_queued_cutscene();
extern void screen_sound_banks_unload();
extern void scene_switch();
extern void level_load_words_reset();
extern void reset_draw_queues();
extern void screen_fade_update();
/* localdecomp:start func_003BF2B8 */
__asm__(".extern D_001DA2D4_003BF2B8, 16");
__asm__(".extern D_001DA2FC_003BF2B8, 16");
extern TravelScreenExitFlag D_001DA2FC_003BF2B8;
/* Per-frame update of a front-end screen that plays background scenes: advances the current
   scene and, when it ends, removes its mobys and starts a random next one, or the closing scene
   chosen by `travel_screen_exit_choice` if the caller asked to leave. Then sets the screen fade, 12 frames at
   each end of the scene. */
void travel_screen_update(s32 leave_requested) {
    s32 next_scene;
    if (front_end_scene_finished != 0) {
        screen_mobys_remove();
        if (scene_get_finished_count() == 1) {
            play_queued_cutscene();
        }
        if (scene_get_finished_count() > 0 && level_load_past_step_2() != 0) {
            screen_sound_banks_unload();
        }
        if (D_001DA2FC_003BF2B8.unk_04 == 0) {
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
                D_001DA2FC_003BF2B8.unk_04 = 1;
            } else {
                next_scene = scene_pool_pick_random();
            }
            scene_switch(next_scene);
            scene_for_each_moby(scene_moby_setup);
            level_load_words_reset();
            reset_draw_queues();
        }
    }
    {
        struct Moby *g = &cutscene_playback;
        screen_fade_update(*(s32 *)&g->mode_flags, *(s16 *)&g->prev_key, 0xC, 0xC);
    }
}
/* localdecomp:end func_003BF2B8 */

/* localdecomp:start func_003BF3E8 */
 
/* Leaves a front-end screen: resets the state cleared by `level_load_words_reset` and removes the scene's
   mobys. */
void front_screen_scene_leave(void) {
    level_load_words_reset();
    screen_mobys_remove();
}
/* localdecomp:end func_003BF3E8 */

/* localdecomp:start func_003BF410 */
extern u8 streak_screen_scene_ended;
extern u8 streak_screen_leaving;
extern s32 streak_screen_exit_scene;
extern s32 streak_screen_scene_pool;
extern void *particle_update_table[];
extern s32 scene_pool_pick_random(void);
extern void scene_start(s32);
extern void update_streak_particle();
extern void front_scene_moby_setup_mode_bits();
extern void scene_for_each_moby(void *);
extern void transition_fixed_packets_set_enabled(s32);
__asm__(".extern D_001DA310, 16");
__asm__(".extern D_001DA311, 16");
__asm__(".extern D_001D8DF4, 16");
/* Enters a front-end screen: loads its four scenes (the first is the closing one, the other
   three are picked at random), starts one and installs the streak particle update. Returns 1. */
/*
 * Inline-asm form (same as the frontbin twin at 0x3B9B60): retail sets $a0 before the two byte
 * stores and $a1 in the jal delay slot; no plain-C form found keeps $a1 after the stores (sched1
 * issues both argument moves first). The $a0/$a1 pins and the empty memory barrier reproduce it.
 */
s32 streak_screen_enter(void) {
    register s32 first __asm__("$4") = 0;
    streak_screen_scene_ended = 0;
    streak_screen_leaving = 0;
    __asm__ volatile("" : : : "memory");
    {
        register s32 second __asm__("$5") = 0;
        screen_chunk_load(first, second);
    }
    screen_sound_banks_load(4, &streak_screen_exit_scene);
    scene_pool_set(3, &streak_screen_scene_pool, streak_screen_exit_scene);
    scene_start(scene_pool_pick_random());
    particle_update_table[0] = update_streak_particle;
    scene_for_each_moby(front_scene_moby_setup_mode_bits);
    transition_fixed_packets_set_enabled(1);
    return 1;
}
/* localdecomp:end func_003BF410 */
