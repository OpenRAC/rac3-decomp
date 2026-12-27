#include "common.h"
#include "names/us/boot_elf.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/particles_types.h"
#include "structs/cutscene.h"

/* NTSC-U version of `streak_screen_update`: (boot_elf): 12 -> 15; 12 -> 15. */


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
extern void reset_draw_queues();
extern void screen_fade_update();
extern u8 D_U_001DA390;
extern s32 streak_screen_exit_scene_us;
extern s32 scene_pool_pick_random(void);
extern void front_scene_moby_setup_mode_bits();
extern void scene_for_each_moby(void *);
/* localdecomp:start func_U_003BF8C8 */
/*
 * The flag pair at 0x1DA310: retail reaches the second byte with `lui` (the assembler's
 * expansion), so the pair is declared sized (gcc leaves the accesses to the assembler as macros)
 * with an `.extern X, 16` hint before its first use (docs/wiki/Matching-Patterns.md).
 */
extern u8 D_U_001DA390_003BF9B8[2];
__asm__(".extern D_U_001DA390_003BF9B8, 16");
extern CutscenePlayback D_U_00225780_003BF9B8[];
extern u32 D_U_001DA51C;
extern u32 D_U_001DA520;
extern void refresh_moby_spatial_bounds_from_basis();
extern void streak_screen_moby_emit();
__asm__(".extern D_U_001DA51C, 16");
__asm__(".extern D_U_001DA520, 16");
/*
 * Per-frame update of a front-end screen that plays background scenes: updates the mobys, advances
 * the scene and moves on to a random or the closing scene when it ends, emits streaks from the
 * first scene moby and sets the fade. Returns 1 once a leave request has been taken and the scene
 * playing then has ended. The first byte goes through $gp, as the plain D_U_001DA390.
 */
s32 streak_screen_update_us(s32 a) {
    u32 p;
    s32 r;
    u8 t;
    CutscenePlayback *g;
    r = 0;
    for (p = D_U_001DA51C; p < D_U_001DA520; p += 0x100) {
        refresh_moby_spatial_bounds_from_basis(p);
    }
    D_U_001DA390 = scene_advance_frame_us();
    if (D_U_001DA390 != 0) {
        screen_mobys_remove();
        if (scene_get_finished_count() == 1) {
            play_queued_cutscene();
        }
        if (scene_get_finished_count() > 0 && level_load_past_step_2() != 0) {
            screen_sound_banks_unload();
        }
        t = D_U_001DA390_003BF9B8[1];
        if (a != 0) { if (t != 0) r = 1; }
        if (t == 0) {
            s32 v4;
            if (scene_get_finished_count() > 0 && a != 0) {
                v4 = streak_screen_exit_scene_us;
                D_U_001DA390_003BF9B8[1] = 1;
            } else {
                v4 = scene_pool_pick_random();
            }
            scene_switch(v4);
            scene_for_each_moby(front_scene_moby_setup_mode_bits);
            level_load_words_reset();
            reset_draw_queues();
        }
    }
    g = D_U_00225780_003BF9B8;
    if (g->actors[0] != 0) streak_screen_moby_emit(g->actors[0]);
    screen_fade_update(g->frame, g->length, 15, 15);
    return r;
}
/* localdecomp:end func_U_003BF8C8 */
