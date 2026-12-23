#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/vehicles/ship_moby_draw.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void screen_particle_pool_init(void);
extern void ship_moby_draw(void *);
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern s32 scene_pool_pick_random();
extern void scene_for_each_moby();
extern void screen_fade_update();
extern s32 scene_pool_pick_random(void);
extern void scene_for_each_moby(void *);
extern s32 ship_screen_exit_scene;
extern void ship_screen_moby_setup();


/* US draft of `ship_screen_update` (rac3-uya-decomp func_003BB398, commit 13cf5c5), names moved to PAL addresses
   where known. Not carried: differs: did not build, or built to other bytes, in PAL. */


/* localdecomp:start func_003C08A8 */
/* The flag pair at 0x1DA344: retail reaches both bytes with `lui` (the assembler's
   expansion), so the pair is declared sized (gcc leaves the accesses to the assembler as
   macros) with an `.extern X, 16` hint before its first use (docs/wiki/Matching-Patterns.md). The first byte's store stays a literal address: as a plain symbol gcc counts
   it as one instruction and moves it into the following branch's delay slot, where retail
   (and gcc, for a constant address) keeps the two-instruction `lui $at` store before it. */
extern u8 ship_screen_end_flags[2];
__asm__(".extern D_001DA344_003C08A8, 16");
__asm__(".extern D_001DA338_003C08A8, 16");
extern s32 ship_screen_frame_count;
typedef struct { u8 p0[0x34]; s32 f34; u8 p38[8]; s16 f40; } SceneFrameState;
extern SceneFrameState moby_display_holder[];
extern void screen_mobys_remove();
extern void play_queued_cutscene();
extern void screen_sound_banks_unload();
extern void scene_switch();
extern void func_003BDF40();
extern void free_ship_engine_glows();
extern s32 scene_get_finished_count();
extern s32 level_load_past_step_2();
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
            func_003BDF40();
            screen_particle_pool_init();
            free_ship_engine_glows();
            scene_for_each_moby(ship_screen_moby_setup);
        }
    }
    screen_fade_update(moby_display_holder[0].f34, moby_display_holder[0].f40, 12, 12);
    ship_screen_frame_count = ship_screen_frame_count + 1;
    return done;
}
/* localdecomp:end func_003C08A8 */

/* localdecomp:start func_003C09E8 */
extern void draw_particles();
extern s32 ship_screen_scene_has_exhaust(void);
extern void draw_ship_engine_exhaust(void *);
extern void draw_ship_engine_flames(void *);
/* Draw callback of the ship moby: draws its particles, its engine exhaust while the current
   scene is number 1, and its engine flames. */
void ship_moby_draw(void *moby) {
    draw_particles(moby);
    if (ship_screen_scene_has_exhaust()) draw_ship_engine_exhaust(moby);
    draw_ship_engine_flames(moby);
}
/* localdecomp:end func_003C09E8 */

/* localdecomp:start func_003C0A30 */
extern void func_003BDF40();
extern void screen_mobys_remove();
extern void free_ship_engine_glows();
 
/* Leaves the ship screen: resets the state cleared by func_003BDF40, removes the scene's mobys,
   frees the engine glows and reinitializes the particle pool. */
void ship_screen_exit(void) {
    func_003BDF40();
    screen_mobys_remove();
    free_ship_engine_glows();
    screen_particle_pool_init();
}
/* localdecomp:end func_003C0A30 */

/* US draft of `timed_message_screen_enter` (rac3-uya-decomp func_003BB558, commit 13cf5c5), names moved to PAL addresses
   where known. Not carried: differs: did not build, or built to other bytes, in PAL. */


/* localdecomp:start func_003C0A68 */
typedef struct { u8 pad[0x40]; s32 w40; s32 w44; } TimedMessageScreen;
extern TimedMessageScreen timed_message_screen[];
extern void screen_chunk_load(s32, s32);
extern s32 text_get(s32); extern s32 func_11BB58(void *, s32, s32);
extern void screen_fade_set(f32);
/* Enters a text message screen: copies message 0x14D7 into the screen's buffer, starts a
   150-frame timer in the first state and blacks the screen. Returns 1. */
s32 timed_message_screen_enter(void) {
    screen_chunk_load(0, 0);
    func_11BB58(timed_message_screen, text_get(0x14D7), 0x40);
    timed_message_screen[0].w40 = 0x96;
    timed_message_screen[0].w44 = 0;
    screen_fade_set(1.0f);
    return 1;
}
/* localdecomp:end func_003C0A68 */
