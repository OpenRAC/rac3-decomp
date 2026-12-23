#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/particles/add_pool_particle.h"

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
extern S_3B9A08 moby_display_holder_003BF2B8;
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
extern void func_003BE2F8();
extern void screen_mobys_remove();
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
typedef struct { u8 pad[0x34]; u16 h34; u8 pad2[0x74]; s16 hAA; } S_3B9BE8;
extern s32 D_001D4B60[];
extern u8 skin_get(void);
typedef int Q_3B9C50 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3B9C50;
typedef struct {
    u8 b0, b1, b2, b3;
    s32 w4;
    u8 b8, b9;
    u8 padA[2];
    s32 wC;
    Q_3B9C50 q10;
    V4_3B9C50 v20;
    Q_3B9C50 q30;
} StreakParticle;
typedef struct { u8 pad[4]; u8 b4; } T_3B9C50;
extern f32 streak_tail_scale_min;
extern f32 streak_tail_scale_max;
extern s32 streak_head_color;
extern s32 streak_head_alpha_min;
extern s32 streak_head_alpha_max;
extern s32 streak_tail_color;
extern s32 streak_tail_alpha_min;
extern s32 streak_tail_alpha_max;
extern f32 streak_width;
extern u8 D_001D8E24;
extern u8 D_001D8E28;
extern T_3B9C50 *D_002FD004[];
extern void *part_alloc(s32);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern void vec_set_length(s32, s32, f32);
typedef int Q_3B9DA8 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3B9DA8;
typedef struct {
    u8 pad0[0x10];
    V4_3B9DA8 v10;
    V4_3B9DA8 v20;
    V4_3B9DA8 v30;
} S_3B9DA8;
extern void particle_free(s32);
typedef int Q_3B9E98 __attribute__((mode(TI)));
typedef struct { V4_3B9C50 a; V4_3B9C50 b; } StreakEmitShape;
extern s32 func_003C2F40_003BF748(void *, s32);
extern StreakParticle *spawn_streak_particle(V4_3B9C50 *, V4_3B9C50 *);
extern void rand_direction(V4_3B9C50 *, f32, f32);
extern f32 rand_range(f32, f32);
extern void vec3_lerp(void *, void *, void *, f32);

/* localdecomp:start func_003BF968 */
extern s32 scene_get_current(void);
extern void emit_streaks_over_moby(void *a);
/* Emits the streak particles over a moby unless `scene_get_current` returns 2 or 3. */
void streak_screen_moby_emit(void *moby) {
    if (scene_get_current() == 2) return;
    if (scene_get_current() == 3) return;
    emit_streaks_over_moby(moby);
}
/* localdecomp:end func_003BF968 */

/* US draft of `streak_screen_update` (rac3-uya-decomp func_003BF8C8, commit 13cf5c5), names moved to PAL addresses
   where known. Not carried: differs: did not build, or built to other bytes, in PAL. */


/* localdecomp:start func_003BF9B8 */
/* The flag pair at 0x1DA310: retail reaches the second byte with `lui` (the assembler's
   expansion), so the pair is declared sized (gcc leaves the accesses to the assembler as
   macros) with an `.extern X, 16` hint before its first use (docs/wiki/Matching-Patterns.md). The first byte goes through $gp, as the plain `streak_screen_scene_ended`. */
extern u8 streak_screen_scene_ended_003BF9B8[2];
__asm__(".extern D_001DA310_003BF9B8, 16");
typedef struct { u8 p0[0x34]; s32 w34; u8 p38[8]; s16 h40; u8 p42[0x15E]; s32 w1A0; } ScenePlayback;
extern ScenePlayback moby_display_holder_003BF9B8[];
extern u32 moby_table_start;
extern u32 moby_dynamic_start;
extern u8 streak_screen_scene_ended;
extern s32 streak_screen_exit_scene;
extern void refresh_moby_spatial_bounds_from_basis();
extern void screen_mobys_remove();
extern s32 scene_get_finished_count();
extern s32 level_load_past_step_2();
extern void screen_sound_banks_unload();
extern void play_queued_cutscene();
extern s32 scene_pool_pick_random();
extern void scene_switch();
extern void scene_for_each_moby();
extern void func_003BE2F8();
extern void reset_draw_queues();
extern void front_scene_moby_setup_mode_bits();
extern void screen_fade_update();
extern void streak_screen_moby_emit();
__asm__(".extern D_001DA49C, 16");
__asm__(".extern D_001DA4A0, 16");
/* Per-frame update of a front-end screen that plays background scenes: updates the mobys,
   advances the scene and moves on to a random or the closing scene when it ends, emits streaks
   from the first scene moby and sets the fade. Returns 1 once a leave request has been taken and
   the scene playing then has ended. */
s32 streak_screen_update(s32 leave_requested) {
    u32 moby;
    s32 done;
    u8 leaving;
    ScenePlayback *scene;
    done = 0;
    for (moby = moby_table_start; moby < moby_dynamic_start; moby += 0x100) {
        refresh_moby_spatial_bounds_from_basis(moby);
    }
    streak_screen_scene_ended = scene_update();
    if (streak_screen_scene_ended != 0) {
        screen_mobys_remove();
        if (scene_get_finished_count() == 1) {
            play_queued_cutscene();
        }
        if (scene_get_finished_count() > 0 && level_load_past_step_2() != 0) {
            screen_sound_banks_unload();
        }
        leaving = streak_screen_scene_ended_003BF9B8[1];
        if (leave_requested != 0) { if (leaving != 0) done = 1; }
        if (leaving == 0) {
            s32 next_scene;
            if (scene_get_finished_count() > 0 && leave_requested != 0) {
                next_scene = streak_screen_exit_scene;
                streak_screen_scene_ended_003BF9B8[1] = 1;
            } else {
                next_scene = scene_pool_pick_random();
            }
            scene_switch(next_scene);
            scene_for_each_moby(front_scene_moby_setup_mode_bits);
            func_003BE2F8();
            reset_draw_queues();
        }
    }
    scene = moby_display_holder_003BF9B8;
    if (scene->w1A0 != 0) streak_screen_moby_emit(scene->w1A0);
    screen_fade_update(scene->w34, scene->h40, 12, 12);
    return done;
}
/* localdecomp:end func_003BF9B8 */

/* localdecomp:start func_003BFB30 */
extern void func_003BE2F8();
extern void screen_mobys_remove();
 
/* Leaves a front-end screen: resets the state cleared by func_003BE2F8 and removes the scene's
   mobys. */
void streak_screen_exit(void) {
    func_003BE2F8();
    screen_mobys_remove();
}
/* localdecomp:end func_003BFB30 */

extern f32 ship_distance_fade;
extern s32 ship_screen_frame_count;
extern u8 ship_distance_fade_on;
extern u8 ship_screen_end_flags[2];
extern s32 ship_screen_exit_scene;
extern u8 ship_screen_scene_pool[];
extern void *glow_particle_update_slot[];
extern void screen_chunk_load(s32, s32);
extern void screen_sound_banks_load();
extern s32 scene_pool_pick_random(void);
extern void scene_start(s32);
extern void scene_for_each_moby(void *);
extern void ship_screen_moby_setup();
extern void update_attached_glow_particle();
/* localdecomp:start func_003BFB58 */
__asm__(".extern D_001DA340, 16");
__asm__(".extern D_001DA338, 16");
__asm__(".extern D_001DA33C, 16");
__asm__(".extern D_001DA344, 16");
extern f32 ship_distance_fade;
extern s32 ship_screen_frame_count;
extern u8 ship_distance_fade_on;
extern u8 ship_screen_end_flags[2];
extern s32 ship_screen_exit_scene;
extern u8 ship_screen_scene_pool[];
extern void *glow_particle_update_slot[];
/* Enters the front-end screen with the engine-powered ship: resets its counters, loads its
   scenes, creates the particle pool and installs the glow particle update. Returns 1. */
s32 ship_screen_enter(void) {
    extern void screen_chunk_load(s32, s32);
    extern void screen_sound_banks_load();
    extern void scene_pool_set(s32, s32 *, s32);
    extern s32 scene_pool_pick_random(void);
    extern void scene_start(s32);
    extern void scene_for_each_moby(void *);
    extern void ship_screen_moby_setup();
    extern void screen_particle_pool_init(void);
    extern void update_attached_glow_particle();
    ship_distance_fade = 1.0f;
    ship_screen_frame_count = 0;
    ship_distance_fade_on = 0;
    ship_screen_end_flags[0] = 0;
    ship_screen_end_flags[1] = 0;
    screen_chunk_load(0, 0);
    screen_sound_banks_load(4, &ship_screen_exit_scene);
    scene_pool_set(3, (s32 *)ship_screen_scene_pool, ship_screen_exit_scene);
    scene_start(scene_pool_pick_random());
    scene_for_each_moby(ship_screen_moby_setup);
    screen_particle_pool_init();
    glow_particle_update_slot[0] = update_attached_glow_particle;
    return 1;
}
/* localdecomp:end func_003BFB58 */

/* localdecomp:start func_003BFC00 */
extern s32 scene_current_index[];
/* Returns whether the value at `scene_current_index` is 1. */
s32 ship_screen_scene_has_exhaust(void) {
    return scene_current_index[0] == 1;
}
/* localdecomp:end func_003BFC00 */

/* US draft of `ship_screen_moby_setup` (rac3-uya-decomp func_003BFB28, commit 13cf5c5), names moved to PAL addresses
   where known. The US draft's func_003C09D0 is `ship_moby_update` in PAL (the callback stored at p->x64). */


/* localdecomp:start func_003BFC18 */
typedef struct { u8 pad[0x34]; u16 mode_bits; u8 pad2[0x2E]; void *update; u8 pad3[0x42]; s16 class_id; } ShipSceneMoby;
extern void ship_moby_update();
extern void spawn_ship_engine_glows(ShipSceneMoby *p);
/* Sets up one moby of a newly started scene: class 0x1E01 (probably a ship) gets its update
   function and engine glows and has mode bit 2 cleared; every other moby has it set. */
void ship_screen_moby_setup(ShipSceneMoby *moby) {
    s32 keep = 0;
    if (moby->class_id == 0x1E01) {
        moby->update = ship_moby_update;
        spawn_ship_engine_glows(moby);
        keep = 1;
    }
    if (keep) moby->mode_bits &= ~2;
    else moby->mode_bits |= 2;
}
/* localdecomp:end func_003BFC18 */

/* localdecomp:start func_003BFC78 */
extern void init_particle_pool(void *);
extern u8 screen_particle_pool[];
 
/* Initializes the particle pool at `screen_particle_pool`. */
void screen_particle_pool_init(void) {
    init_particle_pool(screen_particle_pool);
}
/* localdecomp:end func_003BFC78 */

/* localdecomp:start func_003BFC98 */
extern u8 *particle_pool_slots[];
/* Copies a particle template into the first free slot of the particle pool (350 slots of 0x50
   bytes) and tags it with its owner. Does nothing if there is no pool or no free slot. */
void add_pool_particle(s32 owner, u8 *source) {
    u8 *particle;
    s32 i;
    if (particle_pool_slots[0] == 0) return;
    particle = particle_pool_slots[0];
    i = 0;
    do {
        i++;
        if (*(s32 *)(particle + 0x48) == 0) {
            *(s32 *)(particle + 0x38) = *(s32 *)(source + 0x38);
            *(s32 *)(particle + 0x3C) = *(s32 *)(source + 0x3C);
            *(s32 *)(particle + 0x30) = *(s32 *)(source + 0x30);
            *(s32 *)(particle + 0x44) = *(s32 *)(source + 0x44);
            *(f32 *)(particle + 0x24) = *(f32 *)(source + 0x24);
            *(f32 *)(particle + 0x20) = *(f32 *)(source + 0x20);
            *(f32 *)(particle + 0x28) = *(f32 *)(source + 0x28);
            *(s32 *)(particle + 0x34) = *(s32 *)(source + 0x34);
            *(s32 *)(particle + 0x2C) = *(s32 *)(source + 0x2C);
            *(s32 *)(particle + 0x40) = *(s32 *)(source + 0x40);
            *(s32 *)(particle + 0x4C) = *(s32 *)(source + 0x4C);
            *(u128_t *)(particle + 0) = *(u128_t *)(source + 0);
            *(u128_t *)(particle + 0x10) = *(u128_t *)(source + 0x10);
            *(s32 *)(particle + 0x48) = owner;
            return;
        }
        particle += 0x50;
    } while (i < 0x15E);
}
/* localdecomp:end func_003BFC98 */
