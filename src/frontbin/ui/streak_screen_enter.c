#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/streak_screen_enter.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3BEE98.c's earlier functions */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern s32 scene_pool_pick_random();
extern void scene_for_each_moby();

extern u8 streak_screen_scene_ended;
extern u8 streak_screen_leaving;
extern s32 streak_screen_exit_scene;
extern s32 streak_screen_scene_pool;
extern void *particle_update_table;
extern void screen_chunk_load(s32, s32);
extern void screen_sound_banks_load();
extern void scene_pool_set(s32, s32 *, s32);
extern s32 scene_pool_pick_random(void);
extern void scene_start(s32);
extern void update_streak_particle();
extern void front_scene_moby_setup_mode_bits();
extern void scene_for_each_moby(void *);
extern void transition_fixed_packets_set_enabled(s32);
/* localdecomp:start func_003BF058 */
extern void *particle_update_table_003BF058[];
extern u8 streak_screen_scene_ended_003BF058[2];
__asm__(".extern D_001DA310_003BF058, 16");
__asm__(".extern D_001D8DF4, 16");
/* Enters a front-end screen: loads its four scenes (the first is the closing one, the other
   three are picked at random), starts one and installs the streak particle update. Returns 1. */
s32 streak_screen_enter(void) {
    streak_screen_scene_ended_003BF058[0] = 0;
    streak_screen_scene_ended_003BF058[1] = 0;
    screen_chunk_load(0, 0);
    screen_sound_banks_load(4, &streak_screen_exit_scene);
    scene_pool_set(3, &streak_screen_scene_pool, streak_screen_exit_scene);
    scene_start(scene_pool_pick_random());
    particle_update_table_003BF058[0] = update_streak_particle;
    scene_for_each_moby(front_scene_moby_setup_mode_bits);
    transition_fixed_packets_set_enabled(1);
    return 1;
}
/* localdecomp:end func_003BF058 */
