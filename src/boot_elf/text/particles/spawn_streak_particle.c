#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/particles/spawn_streak_particle.h"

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

/* localdecomp:start func_003BF500 */
typedef int Q_3B9C50 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3B9C50;
typedef struct {
    u8 b0, b1, b2, b3;
    s32 color;
    u8 b8, b9;
    u8 padA[2];
    s32 color2;
    Q_3B9C50 q10;
    V4_3B9C50 v20;
    Q_3B9C50 q30;
} StreakParticle;
typedef struct { u8 pad[4]; u8 b4; } T_3B9C50;
__asm__(".extern D_001D8E00, 4");
__asm__(".extern D_001D8E04, 4");
__asm__(".extern D_001D8E08, 4");
__asm__(".extern D_001D8E0C, 4");
__asm__(".extern D_001D8E10, 4");
__asm__(".extern D_001D8E14, 4");
__asm__(".extern D_001D8E18, 4");
__asm__(".extern D_001D8E1C, 4");
__asm__(".extern D_001D8E20, 4");
__asm__(".extern D_001D8E24, 1");
__asm__(".extern D_001D8E28, 1");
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
/* Spawns a streak particle at a position, moving with the given velocity; its second end is
   offset along the velocity by a random factor, and it is removed once it climbs 5 units above
   where it started. Returns the particle, or 0 if none is free. */
StreakParticle *spawn_streak_particle(V4_3B9C50 *position, V4_3B9C50 *velocity) {
    StreakParticle *particle = part_alloc(0);
    V4_3B9C50 tail_offset, w, t;
    f32 tail_scale, width, ceiling_height;
    s32 alpha, alpha2;
    Q_3B9C50 x, y;
    if (particle == 0) return 0;
    width = streak_width;
    tail_scale = rand_range(streak_tail_scale_min, streak_tail_scale_max);
    alpha = rand_int(streak_head_alpha_min, streak_head_alpha_max);
    alpha2 = rand_int(streak_tail_alpha_min, streak_tail_alpha_max);
    *(Q_3B9C50 *)&tail_offset = *(Q_3B9C50 *)velocity;
    vec_set_length((s32)&tail_offset, (s32)&tail_offset, tail_scale);
    particle->color = streak_head_color | (alpha << 24);
    particle->color2 = streak_tail_color | (alpha2 << 24);
    particle->b9 = 0x64;
    particle->b3 = D_001D8E28;
    particle->b1 = D_001D8E24;
    particle->b2 = D_002FD004[0]->b4;
    particle->q10 = *(Q_3B9C50 *)position;
    __asm__("lqc2 %0, %1" : "=j"(y) : "m"(tail_offset));
    __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*position));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
    __asm__("sqc2 %1, %0" : "=m"(t) : "j"(x));
    w = t;
    particle->v20 = w;
    *(f32 *)((u8 *)particle + 0x1C) = width;
    particle->v20.w = 1.0f;
    ceiling_height = position->z + 5.0f;
    particle->q30 = *(Q_3B9C50 *)velocity;
    *(f32 *)((u8 *)particle + 0x3C) = ceiling_height;
    return particle;
}
/* localdecomp:end func_003BF500 */

typedef int Q_3B9DA8 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3B9DA8;
typedef struct {
    u8 pad0[0x10];
    V4_3B9DA8 v10;
    V4_3B9DA8 v20;
    V4_3B9DA8 v30;
} S_3B9DA8;
extern void particle_free(s32);
/* localdecomp:start func_003BF658 */
typedef int Q_003BF658 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003BF658;
typedef struct {
    u8 pad0[0x10];
    V4_003BF658 v10;
    V4_003BF658 v20;
    V4_003BF658 v30;
} S_003BF658;
extern void particle_free(s32);
/* from frontbin's func_003BF2A0, its twin (config/frontend_pairs.tsv) */
void update_streak_particle(S_003BF658 *particle) {
    V4_003BF658 *velocity = &particle->v30;
    f32 ceiling_height = velocity->w;
    V4_003BF658 step;
    Q_003BF658 a20, a10, b1, b2, r1, r2;
    if (ceiling_height < particle->v10.z || particle->v10.x < 0.0f || particle->v10.y < 0.0f || 1024.0f < particle->v10.x || 1024.0f < particle->v10.y) {
        particle_free((s32)particle);
        return;
    }
    /* Both ends of the streak move by the velocity (its w, the ceiling height, is cleared for
       the add); gravity then lowers the velocity. */
    step = *velocity;
    step.w = 0.0f;
    __asm__("lqc2 %0, %1" : "=j"(a20) : "m"(particle->v20));
    __asm__("lqc2 %0, %1" : "=j"(b1) : "m"(step));
    __asm__("lqc2 %0, %1" : "=j"(b2) : "m"(step));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(r1) : "j"(a20), "j"(b2));
    __asm__("sqc2 %1, %0" : "=m"(particle->v20) : "j"(r1));
    __asm__("lqc2 %0, %1" : "=j"(a10) : "m"(particle->v10));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(r2) : "j"(a10), "j"(b1));
    __asm__("sqc2 %1, %0" : "=m"(particle->v10) : "j"(r2));
    velocity->z -= 0.00392f;
    velocity->w = ceiling_height;
}
/* localdecomp:end func_003BF658 */

/* localdecomp:start func_003BF748 */
typedef int Q_3B9E98 __attribute__((mode(TI)));
typedef struct { V4_3B9C50 a; V4_3B9C50 b; } StreakEmitShape;
extern s32 func_003C2F40_003BF748(void *, s32);
extern StreakParticle *spawn_streak_particle(V4_3B9C50 *, V4_3B9C50 *);
extern void rand_direction(V4_3B9C50 *, f32, f32);
extern f32 rand_range(f32, f32);
extern void vec3_lerp(void *, void *, void *, f32);
/* Emits rising streak particles over a moby: four at points of particular collision shapes that
   it first nudges in place, then one at a random point inside each sphere or capsule of the
   moby. */
void emit_streaks_over_moby(void *moby) {
    V4_3B9C50 velocity;
    V4_3B9C50 point;
    V4_3B9C50 jitter;
    Q_3B9E98 x, y;
    StreakEmitShape *shape;
    s32 shape_count;
    s32 i;
    shape = (StreakEmitShape *)0x70000000;
    shape_count = func_003C2F40_003BF748(moby, 0);
    *(Q_3B9E98 *)&velocity = 0;
    velocity.z = 0.2f;
    *(f32 *)((u8 *)shape + 0x1D4) += 1.32f;
    *(f32 *)((u8 *)shape + 0x204) += -1.32f;
    spawn_streak_particle((V4_3B9C50 *)0x700001D0, &velocity);
    spawn_streak_particle((V4_3B9C50 *)0x70000200, &velocity);
    *(f32 *)((u8 *)shape + 0x180) += -0.2f;
    *(f32 *)((u8 *)shape + 0x188) += -0.15f;
    *(f32 *)((u8 *)shape + 0x120) += -0.2f;
    *(f32 *)((u8 *)shape + 0x128) += -0.15f;
    spawn_streak_particle((V4_3B9C50 *)0x70000180, &velocity);
    spawn_streak_particle((V4_3B9C50 *)0x70000120, &velocity);
    for (i = 0; i < shape_count; i++, shape++) {
        /* A zero here marks a sphere (center and radius); otherwise the entry is a capsule from
           a to b. */
        if (shape->b.w == 0.0f) {
            *(Q_3B9E98 *)&point = *(Q_3B9E98 *)&shape->a;
            point.w = 1.0f;
            rand_direction(&jitter, 0.0f, shape->a.w);
            __asm__("lqc2 %0, %1" : "=j"(x) : "m"(point));
            __asm__("lqc2 %0, %1" : "=j"(y) : "m"(jitter));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
            __asm__("sqc2 %1, %0" : "=m"(point) : "j"(x));
        } else {
            vec3_lerp(&point, &shape->a, &shape->b, rand_range(0.0f, 0.9f));
            point.x += rand_range(-shape->a.w * 0.4f, shape->a.w * 0.4f);
            point.y += rand_range(-shape->a.w * 0.4f, shape->a.w * 0.4f);
            point.w = 1.0f;
        }
        spawn_streak_particle(&point, &velocity);
    }
}
/* localdecomp:end func_003BF748 */
