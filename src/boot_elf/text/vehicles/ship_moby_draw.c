#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/vehicles/ship_moby_draw.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vu0.h"
#include "structs/globals_vehicles.h"
#include "structs/hero.h"
#include "structs/particles_types.h"
#include "structs/effects_types.h"
#include "structs/moby_types.h"
#include "structs/ui_types.h"
#include "structs/cutscene.h"
#include "structs/vehicles_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3BE710.c's earlier functions (tools/port_from_us.py) */
extern void screen_chunk_load(s32, s32);
extern s32 scene_pool_pick_random();
extern void scene_for_each_moby();
u8 scene_update(void);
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
extern s32 ship_screen_exit_scene;
extern void screen_particle_pool_init(void);
extern void ship_screen_moby_setup();


/* localdecomp:start func_003C0C60 */
/* The flag pair at 0x1DA344: retail reaches both bytes with `lui` (the assembler's
   expansion), so the pair is declared sized (gcc leaves the accesses to the assembler as
   macros) with an `.extern X, 16` hint before its first use (docs/wiki/Matching-Patterns.md). The first byte's store stays a literal address: as a plain symbol gcc counts
   it as one instruction and moves it into the following branch's delay slot, where retail
   (and gcc, for a constant address) keeps the two-instruction `lui $at` store before it. */
extern u8 ship_screen_end_flags[2];
__asm__(".extern D_001DA344_003C0C60, 16");
__asm__(".extern D_001DA338_003C0C60, 16");
extern s32 ship_screen_frame_count;
extern CutscenePlayback cutscene_playback[];
extern void free_ship_engine_glows();
u8 scene_update(void);
/* Per-frame update of the ship screen: advances the scene, moves on to a random or the closing
   scene when it ends (recreating the particle pool and dropping the glows), sets the fade and
   counts the frame. Returns 1 once a leave request has been taken and the scene playing then has
   ended. */
s32 ship_screen_update(s32 leave_requested) {
    s32 done = 0;
    s32 next_scene;
    u8 leaving;
    s32 scene_ended;
    scene_ended = scene_update();
    *(u8 *)0x1DA344 = scene_ended;
    if ((scene_ended & 0xFF) != 0) {
        screen_mobys_remove();
        if (scene_get_finished_count() == 1) play_queued_cutscene();
        if (scene_get_finished_count() > 0 && level_load_past_step_2() != 0) screen_sound_banks_unload();
        leaving = ship_screen_end_flags[1];
        if (leave_requested) { if (leaving != 0) done = 1; }
        if (leaving == 0) {
            if (scene_get_finished_count() > 0 && leave_requested) {
                next_scene = ship_screen_exit_scene;
                ship_screen_end_flags[1] = 1;
            } else {
                next_scene = scene_pool_pick_random();
            }
            scene_switch(next_scene);
            level_load_words_reset();
            screen_particle_pool_init();
            free_ship_engine_glows();
            scene_for_each_moby(ship_screen_moby_setup);
        }
    }
    screen_fade_update(cutscene_playback[0].frame, cutscene_playback[0].length, 12, 12);
    ship_screen_frame_count = ship_screen_frame_count + 1;
    return done;
}
/* localdecomp:end func_003C0C60 */

/* localdecomp:start func_003C0DA0 */
extern void draw_particles();
extern s32 ship_screen_scene_has_exhaust(void);
extern void draw_ship_engine_exhaust(void *);
extern void draw_ship_engine_flames(void *);
/* Draw callback of the ship moby: draws its particles, its engine exhaust when `ship_screen_scene_has_exhaust` is
   true, and its flames. */
void ship_moby_draw(void *moby) {
    draw_particles(moby);
    if (ship_screen_scene_has_exhaust()) draw_ship_engine_exhaust(moby);
    draw_ship_engine_flames(moby);
}
/* localdecomp:end func_003C0DA0 */

/* localdecomp:start func_003C0DE8 */
 
/* Leaves the ship screen: resets the state cleared by `level_load_words_reset`, removes the scene's mobys,
   frees the engine glows and reinitializes the particle pool. */
void ship_screen_exit(void) {
    level_load_words_reset();
    screen_mobys_remove();
    free_ship_engine_glows();
    screen_particle_pool_init();
}
/* localdecomp:end func_003C0DE8 */


/* localdecomp:start func_003C0E20 */
extern ShipMobyDrawTimedMessageScreen timed_message_screen[];
extern s32 text_get(s32); extern s32 str_copy_n(void *, s32, s32);
extern void screen_fade_set(f32);
/* Enters a text message screen: copies message 0x14D7 into the screen's buffer, starts a
   150-frame timer in the first state and blacks the screen. Returns 1. */
s32 timed_message_screen_enter(void) {
    screen_chunk_load(0, 0);
    str_copy_n(timed_message_screen, text_get(0x14D7), 0x40);
    timed_message_screen[0].timer = 0x96;
    timed_message_screen[0].state = 0;
    screen_fade_set(1.0f);
    return 1;
}
/* localdecomp:end func_003C0E20 */
