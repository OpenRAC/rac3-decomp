#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/effects/update_attached_glow_particle.h"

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
extern s32 scene_get_current(void);
extern void emit_streaks_over_moby(void *a);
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
extern void func_003BE2F8();
extern void screen_mobys_remove();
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
extern void screen_particle_pool_init(void);
extern void ship_screen_moby_setup();
extern void update_attached_glow_particle();
extern s32 scene_current_index[];
typedef struct { u8 pad[0x34]; u16 h34; u8 pad2[0x2E]; void *x64; u8 pad3[0x42]; s16 hAA; } ShipSceneMoby;
extern void spawn_ship_engine_glows(ShipSceneMoby *p);
extern void init_particle_pool(void *);
extern u8 screen_particle_pool[];
extern u8 *particle_pool_slots[];
typedef int Q_3BA5B8 __attribute__((mode(TI)));
typedef struct { u8 pad[0x10]; Q_3BA5B8 q10; u8 pad20[0x12]; s16 h32; } GlowParticleMoby;
typedef struct {
    GlowParticleMoby *b;
    s32 w4;
    f32 f8;
    u8 bC, bD, bE, bF;
    union { Q_3BA5B8 q; f32 f[4]; } q10;
} Sub_3BA5B8;
typedef struct {
    u8 b0, b1, b2, b3;
    s32 w4;
    u8 b8, b9;
    u16 hA;
    f32 fC;
    Q_3BA5B8 q10;
    Sub_3BA5B8 s20;
} AttachedGlowParticle;
extern void *part_alloc(s32);
extern s32 rand_below();
extern u8 *D_002FCFFC[];
extern void vec_rotate_by_matrix(void *, void *, void *);

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_3BA748;
typedef int Q_3BA748 __attribute__((mode(TI)));
typedef struct { s8 p0[0x20]; s8 b20; } O_3BA748;
typedef struct { O_3BA748 *moby; s32 joint; u8 p8[5]; u8 spin_speed; u8 pE[2]; V_3BA748 v10; } B_3BA748;
typedef struct { u8 p0[4]; s32 color; u8 b8; u8 p9; s16 lifetime; f32 size; V_3BA748 v10; B_3BA748 b; } P_3BA748;
extern s32 timer_tick_short();
extern void particle_free(s32);
extern void moby_joint_matrix(u8 *, s32, u8 *);
extern void vec_rotate_by_matrix(void *, void *, void *);
/* localdecomp:start func_003C0010 */
#include "vu0.h"
typedef struct { u8 on; u8 pad[3]; f32 f; } ShipDistanceFade;
extern ShipDistanceFade ship_distance_fade_on_003C0010;
/* Updates a glow particle: keeps it on its moby's joint (or at its stored position), scales its
   size and turns it each frame. Frees it when its lifetime runs out or the moby is gone, and
   applies the distance fade to its alpha when that is on. */
void update_attached_glow_particle(P_3BA748 *particle) {
    Q_3BA748 matrix[4];
    B_3BA748 *attach = (B_3BA748 *)((u8 *)particle + 0x20);
    if (particle->lifetime >= 0 && timer_tick_short(&particle->lifetime)) {
        particle_free((s32)particle);
        return;
    }
    if (attach->moby && attach->moby->b20 < 0) {
        particle_free((s32)particle);
        return;
    }
    if (attach->moby) {
        moby_joint_matrix((u8 *)attach->moby, attach->joint, (u8 *)matrix);
        vec_rotate_by_matrix(&particle->v10, &attach->v10, matrix);
        vec_add_ab(&particle->v10, &particle->v10, &matrix[3]);
        particle->v10.w = 0.0f;
    } else {
        *(Q_3BA748 *)&particle->v10 = *(Q_3BA748 *)&attach->v10;
    }
    if (ship_distance_fade_on_003C0010.on) {
        particle->color = (particle->color & 0xFFFFFF) | ((s32)(ship_distance_fade_on_003C0010.f * 128.0f) << 24);
    }
    particle->size *= *(f32 *)((u8 *)attach + 0x1C);
    particle->b8 += attach->spin_speed;
}
/* localdecomp:end func_003C0010 */

/* US draft of `spawn_ship_engine_glows` (rac3-uya-decomp `update_attached_glow_particle`, commit 13cf5c5), names moved to PAL addresses
   where known. Not carried: differs: did not build, or built to other bytes, in PAL. */


/* localdecomp:start func_003C0118 */
__asm__(".extern D_001D8E64, 4");
__asm__(".extern D_001D8E68, 4");
__asm__(".extern D_001D8E6C, 4");
__asm__(".extern D_001D8E70, 4");
extern u8 *ship_engine_glows[2];
extern u8 ship_glow_offsets[];
typedef struct { u8 p[0x1C]; f32 f1C; } ShipEngineState;
extern u8 ship_engine_state[8];
extern f32 ship_flame_set_strength;
extern s32 ship_glow_color;
extern f32 ship_glow_size;
extern f32 D_001D8E70;
extern u8 *spawn_attached_glow_particle(u8 *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
/* Creates any missing engine glow particles of a moby, one at each of the six nozzle offsets at
   `ship_glow_offsets`, and sets the flame strength used by the flame drawing. */
void spawn_ship_engine_glows(ShipSceneMoby *moby) {
    s32 i;
    u8 **glow = ship_engine_glows;
    u8 *nozzle = ship_glow_offsets;
    u8 *particle;
    for (i = 5; i >= 0; i--) {
        if (*glow == 0) {
            particle = spawn_attached_glow_particle(nozzle, (s32)moby, ship_glow_color, 0, 0, -1, 0, -1, 0, 0, ship_glow_size * 210000.0f, D_001D8E70, 1.0f);
            *glow = particle;
            if (particle != 0) particle[3] = 0x44;
        }
        nozzle += 0x10;
        glow++;
    }
    { ShipEngineState *q = (ShipEngineState *)ship_engine_state; q->f1C = ship_flame_set_strength * 0.020000002f; }
}
/* localdecomp:end func_003C0118 */
