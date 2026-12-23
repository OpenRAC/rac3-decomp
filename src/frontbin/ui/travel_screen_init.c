#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/travel_screen_init.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
/* --- end of declarations from other files --- */

extern s32 travel_screen_exit_choice_003BE448;
extern u8 transition_scene_finished;
extern s32 D_001DA2D8_003BE448;
extern s32 D_001DA2DC_003BE448;
extern s32 travel_screen_exit_scene_first;
extern s32 travel_screen_exit_scene_second;
extern u8 D_001D8D2C_003BE448[8];
extern u8 D_001D8D44_003BE448[8];
extern s32 exhaust_particle_update_slot[];
extern void screen_chunk_load(s32, s32);
extern void screen_sound_banks_load();
extern void scene_pool_set(s32, s32 *, s32);
extern s32 scene_pool_pick_random();
extern void scene_start();
extern void scene_for_each_moby();
/* localdecomp:start func_003BE448 */
__asm__(".extern D_001D8D28_003BE448, 4");
__asm__(".extern D_001D8D40_003BE448, 4");
/* from boot_elf's func_003BE800, with the state at 0x1DA2D0 as one struct */
typedef struct { s32 mode; u8 b4; s32 x8; s32 xC; f32 e0[4] __attribute__((aligned(16))); f32 f0[4]; u8 b30; } TravelSceneState;
extern TravelSceneState travel_screen_exit_choice_003BE448g __attribute__((section(".sdata")));
extern void scene_moby_setup();
extern void exhaust_particle_update();
/* Init callback of a travel scene screen, with two variants selected by the argument. Loads four
   scenes' sounds, puts the last three in the random list, starts one of them, sets up the scene
   mobys and registers the update for exhaust particles. Returns 1. */
s32 travel_screen_init(s32 variant) {
    travel_screen_exit_choice_003BE448g.mode = variant;
    travel_screen_exit_choice_003BE448g.b4 = 0;
    travel_screen_exit_choice_003BE448g.x8 = 0;
    travel_screen_exit_choice_003BE448g.xC = 0;
    travel_screen_exit_choice_003BE448g.b30 = 0;
    screen_chunk_load(0, 0);
    switch (travel_screen_exit_choice_003BE448g.mode) {
    case 0:
        screen_sound_banks_load(4, &travel_screen_exit_scene_first);
        scene_pool_set(3, (s32 *)D_001D8D2C_003BE448, travel_screen_exit_scene_first);
        break;
    case 1:
        screen_sound_banks_load(4, &travel_screen_exit_scene_second);
        scene_pool_set(3, (s32 *)D_001D8D44_003BE448, travel_screen_exit_scene_second);
        break;
    }
    scene_start(scene_pool_pick_random());
    scene_for_each_moby(scene_moby_setup);
    exhaust_particle_update_slot[0] = (s32)exhaust_particle_update;
    return 1;
}
/* localdecomp:end func_003BE448 */
