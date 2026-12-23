#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/travel_screen_update.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
typedef int u128_t __attribute__((mode(TI)));
/* --- end of declarations from other files --- */

/* declarations of 3BE710.c's earlier functions (tools/port_from_us.py) */
extern s32 travel_screen_exit_choice_003BE800;
extern u8 front_end_scene_finished_003BE800;
extern s32 D_001DA2D8_003BE800;
extern s32 D_001DA2DC_003BE800;
extern s32 travel_screen_exit_scene_first_003BE800;
extern s32 travel_screen_exit_scene_second_003BE800;
extern u8 D_001D8D2C_003BE800[8];
extern u8 D_001D8D44_003BE800[8];
extern s32 exhaust_particle_update_slot[];
extern void screen_chunk_load(s32, s32);
extern void screen_sound_banks_load();
extern void scene_pool_set(s32, s32 *, s32);
extern s32 scene_pool_pick_random();
extern void scene_start();
extern void scene_for_each_moby();
extern void scene_moby_setup();
extern void exhaust_particle_update();
extern s32 scene_moby_update_idle();
extern void scene_ship_update();
typedef int Q_3B9098 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3B9098;
typedef struct { f32 f0, f4, f8, fC, f10; u8 b14, b15; } Sub_3B9098;
typedef struct {
    u8 pad0[4];
    s32 w4;
    u8 b8;
    u8 pad9;
    u8 hA[2];
    f32 fC;
    V4_3B9098 v10;
    Sub_3B9098 s20;
} ExhaustParticle;
extern s32 timer_tick_short(void *);
extern void particle_free(s32);
typedef int u128_3B9160 __attribute__((mode(TI)));
typedef struct {
    f32 x, y, z, fC, f10;
    u8 b14, b15;
    u8 pad16[6];
    void *f1C;
} Q_3B9160;
typedef struct {
    u8 b0, b1, b2, b3;
    s32 x4;
    u8 b8, b9;
    s16 hA;
    f32 fC;
    u128_3B9160 v10;
    Q_3B9160 q;
} P_3B9160;
extern void *part_alloc(s32);
extern s32 rand_below(s32);
extern u8 *exhaust_particle_texture_list[];
extern void exhaust_particle_update();
typedef struct { f32 f0, f4, f8, fC, f10; u8 b14, b15; u8 pad16[6]; void *f1C; } ExhaustParticleMotion;
typedef struct {
    u8 b0, b1, b2, b3;
    s32 w4;
    u8 b8, b9;
    u16 hA;
    f32 fC;
    Q_3B9160 q10;
    ExhaustParticleMotion s20;
} S_3B9160;
typedef int Q_3B92B8 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3B92B8;
extern void vec_set_length(s32, s32, f32);
extern void vec3_cross(void *, void *, void *);
extern f32 vec_length(void *);
extern void vec3_scale_in_place(void *, void *, f32);
extern f32 fast_cos(f32);
extern s32 rand_below();
extern f32 rand_range(f32, f32);
extern S_3B9160 *exhaust_particle_spawn(Q_3B9160 *, f32 *, s32, s32, s32, s32, s32, f32, f32, f32);
extern void scene_ship_draw_flares();
extern void front_draw_callback2_add();
extern void scene_ship_emit_exhaust(void *);
typedef struct { u8 b[8]; } V8_3B98B8;
typedef struct { u128_t q[4]; } M4_3B98B8;
extern V8_3B98B8 scene_ship_flare_joints[];
extern M4_3B98B8 scene_ship_flare_corners[];
extern u8 scene_ship_flare_uvs;
extern s32 frame_blur_request_flags;
extern void moby_get_joint_matrices();
extern void fx_quad_build();
extern void fx_quad_draw();
extern u8 front_end_scene_finished[];
extern u8 front_end_closing_scene_started[];
extern s32 depth_blur_requested[];
u8 scene_update(void);

extern u8 front_end_scene_finished_003BF2B8;
extern volatile u8 front_end_closing_scene_started_003BF2B8;
extern s32 travel_screen_exit_choice;
extern s32 travel_screen_exit_scene_first;
extern s32 travel_screen_exit_scene_second;
typedef struct { u8 p0[0x34]; s32 f34; u8 p38[8]; s16 h40; } S_3B9A08;
extern S_3B9A08 moby_display_holder;
extern void screen_mobys_remove();
extern s32 scene_get_finished_count();
extern s32 level_load_past_step_2();
extern void play_queued_cutscene();
extern void screen_sound_banks_unload();
extern s32 scene_pool_pick_random();
extern void scene_switch();
extern void scene_for_each_moby();
extern void func_003BE2F8();
extern void reset_draw_queues();
extern void scene_moby_setup();
extern void screen_fade_update();
/* localdecomp:start func_003BF2B8 */
__asm__(".extern D_001DA2D4_003BF2B8, 16");
typedef struct { u8 pad[4]; u8 b4; } TravelScreenExitFlag;
__asm__(".extern D_001DA2FC_003BF2B8, 16");
extern TravelScreenExitFlag D_001DA2FC_003BF2B8;
extern void screen_mobys_remove();
extern s32 scene_get_finished_count();
extern s32 level_load_past_step_2();
extern void play_queued_cutscene();
extern void screen_sound_banks_unload();
extern s32 scene_pool_pick_random();
extern void scene_switch();
extern void scene_for_each_moby();
extern void func_003BE2F8();
extern void reset_draw_queues();
extern void scene_moby_setup();
extern void screen_fade_update();
/* Per-frame update of a front-end screen that plays background scenes: advances the current
   scene and, when it ends, removes its mobys and starts a random next one, or the closing scene
   chosen by `travel_screen_exit_choice` if the caller asked to leave. Then sets the screen fade, 12 frames at
   each end of the scene. */
void travel_screen_update(s32 leave_requested) {
    s32 next_scene;
    if (front_end_scene_finished_003BF2B8 != 0) {
        screen_mobys_remove();
        if (scene_get_finished_count() == 1) {
            play_queued_cutscene();
        }
        if (scene_get_finished_count() > 0 && level_load_past_step_2() != 0) {
            screen_sound_banks_unload();
        }
        if (D_001DA2FC_003BF2B8.b4 == 0) {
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
                D_001DA2FC_003BF2B8.b4 = 1;
            } else {
                next_scene = scene_pool_pick_random();
            }
            scene_switch(next_scene);
            scene_for_each_moby(scene_moby_setup);
            func_003BE2F8();
            reset_draw_queues();
        }
    }
    {
        S_3B9A08 *g = &moby_display_holder;
        screen_fade_update(g->f34, g->h40, 0xC, 0xC);
    }
}
/* localdecomp:end func_003BF2B8 */

/* localdecomp:start func_003BF3E8 */
extern void func_003BE2F8();
extern void screen_mobys_remove();
 
/* Leaves a front-end screen: resets the state cleared by func_003BE2F8 and removes the scene's
   mobys. */
void front_screen_scene_leave(void) {
    func_003BE2F8();
    screen_mobys_remove();
}
/* localdecomp:end func_003BF3E8 */

/* localdecomp:start func_003BF410 */
extern u8 streak_screen_scene_ended;
extern u8 streak_screen_leaving;
extern s32 streak_screen_exit_scene;
extern s32 streak_screen_scene_pool;
extern void *particle_update_table[];
extern void screen_chunk_load(s32, s32);
extern void screen_sound_banks_load();
extern void scene_pool_set(s32, s32 *, s32);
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
/* Inline-asm form (same as the frontbin twin at 0x3B9B60): retail sets $a0 before the two byte stores and
 * $a1 in the jal delay slot; no plain-C form found keeps $a1 after the stores (sched1 issues both argument
 * moves first). The $a0/$a1 pins and the empty memory barrier reproduce it. Mode S (frontbin's N-mode
 * constant-address workaround is not needed here). */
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
