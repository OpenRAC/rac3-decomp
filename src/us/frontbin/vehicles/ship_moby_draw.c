#include "common.h"
#include "names/us/frontbin.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/vehicles_types.h"
#include "structs/cutscene.h"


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
extern s32 D_U_001D8E60;
extern void ship_screen_moby_setup();
/* localdecomp:start func_U_003BB398 */
/* The flag pair at 0x1DA344: retail reaches both bytes with `lui` (the assembler's
   expansion), so the pair is declared sized (gcc leaves the accesses to the assembler as
   macros) with an `.extern X, 16` hint before its first use (docs/wiki/Matching-Patterns.md). The first byte's store stays a literal address: as a plain symbol gcc counts
   it as one instruction and moves it into the following branch's delay slot, where retail
   (and gcc, for a constant address) keeps the two-instruction `lui $at` store before it. */
typedef struct {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ u8 b[2];
} P_3C08A8;
extern P_3C08A8 D_U_001DA3C0_003C08A8;
__asm__(".extern D_U_001DA3C0_003C08A8, 16");
__asm__(".extern D_U_001DA3B8_003C08A8, 16");
extern s32 D_U_001DA3B8_003C08A8;
extern CutscenePlayback D_U_00225780[];
extern void free_ship_engine_glows();
u8 scene_update(void);
/* Per-frame update of the ship screen: advances the scene, moves on to a random or the closing
   scene when it ends (recreating the particle pool and dropping the glows), sets the fade and
   counts the frame. Returns 1 once a leave request has been taken and the scene playing then has
   ended. */
s32 ship_screen_update_us(s32 a) {
    s32 r = 0;
    s32 arg;
    u8 t;
    s32 v;
    v = scene_update();
    D_U_001DA3C0_003C08A8.b[0] = v;
    if ((v & 0xFF) != 0) {
        screen_mobys_remove();
        if (scene_get_finished_count() == 1) play_queued_cutscene();
        if (scene_get_finished_count() > 0 && level_load_past_step_2() != 0) screen_sound_banks_unload();
        t = D_U_001DA3C0_003C08A8.b[1];
        if (a) { if (t != 0) r = 1; }
        if (t == 0) {
            if (scene_get_finished_count() > 0 && a) {
                arg = D_U_001D8E60;
                D_U_001DA3C0_003C08A8.b[1] = 1;
            } else {
                arg = scene_pool_pick_random();
            }
            scene_switch(arg);
            level_load_words_reset();
            screen_particle_pool_init();
            free_ship_engine_glows();
            scene_for_each_moby(ship_screen_moby_setup);
        }
    }
    screen_fade_update(D_U_00225780[0].frame, D_U_00225780[0].length, 15, 15);
    D_U_001DA3B8_003C08A8 = D_U_001DA3B8_003C08A8 + 1;
    return r;
}
/* localdecomp:end func_U_003BB398 */
