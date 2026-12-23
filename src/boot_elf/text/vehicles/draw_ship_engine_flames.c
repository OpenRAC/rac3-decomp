#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/vehicles/draw_ship_engine_flames.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
typedef int u128_t __attribute__((mode(TI)));
extern void front_draw_callback_add(void (*)(), s32);
extern void ship_moby_update();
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
typedef struct { u8 pad[0x10]; Q_3BA5B8 q10; u8 pad20[0x12]; s16 h32; } B_3BA5B8;
typedef struct {
    B_3BA5B8 *b;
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
typedef struct { O_3BA748 *obj; s32 f4; u8 p8[5]; u8 b0D; u8 pE[2]; V_3BA748 v10; } B_3BA748;
typedef struct { u8 p0[4]; s32 f4; u8 b8; u8 p9; s16 h0A; f32 fC; V_3BA748 v10; B_3BA748 b; } P_3BA748;
extern s32 timer_tick_short();
extern void particle_free(s32);
extern void moby_joint_matrix(u8 *, s32, u8 *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern u8 *ship_engine_glows_003C0118[2];
extern u8 ship_glow_offsets[];
typedef struct { u8 p[0x1C]; f32 f1C; } ShipEngineState;
extern u8 ship_engine_state[8];
extern f32 ship_flame_set_strength;
extern s32 ship_glow_color;
extern f32 ship_glow_size;
extern f32 D_001D8E70;
extern u8 *spawn_attached_glow_particle(u8 *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern s32 ship_engine_glows[];
extern void particle_free(s32);
typedef int Q_3BA9A0 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3BA9A0;
typedef struct { f32 x, y; } V2_3BA9A0;
typedef struct { f32 v[3]; } V3_3BA9A0;
typedef struct { u8 pad[8]; u8 b8; } O_3BA9A0;
extern s32 ship_exhaust_cycle_frames;
extern s32 ship_exhaust_puff_count;
extern s32 ship_exhaust_jet_vector;
extern s32 ship_exhaust_color_start;
extern s32 ship_exhaust_color_end;
extern s32 ship_exhaust_quad_corners;
extern f32 ship_exhaust_puff_growth;
extern s32 ship_exhaust_quad_uvs;
extern f32 ship_exhaust_haze_shift;
extern f32 ship_exhaust_haze_shift_max;
extern s32 ship_exhaust_haze_color_start;
extern s32 ship_exhaust_haze_color_end;
extern s32 ship_exhaust_haze_uv_offsets;
extern s32 D_001D8F00_003C0268;
extern V4_3BA9A0 ship_exhaust_nozzle_offsets[];
extern O_3BA9A0 *ship_engine_state_003C0268;
extern V2_3BA9A0 D_001DA390_003C0268;
extern s32 D_001DA348_003C0268;
extern s32 D_001DA378_003C0268;
extern V4_3BA9A0 overlay_camera_matrix[];
extern V4_3BA9A0 camera_eye_position[];
extern s32 level_frame_counter;
extern f32 ship_distance_fade;
extern void moby_joint_matrix();
extern void packet_set_gs_register(s32, unsigned long);
extern void fx_strip_vu1_setup(void);
extern s32 rand_below();
extern void vec4_transform();
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_scale(f32 *, void *, f32);
extern s32 colour_lerp(s32, s32, f32);
extern void copy_memory_aligned();
extern long fx_tex0(s32);
extern void fx_strip();
extern f32 vec_distance(void *, void *);

typedef int Q_3BAE98 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3BAE98;
extern f32 ship_flame_full_strength;
extern f32 ship_flame_min_strength;
extern s32 ship_flame_scroll_period;
extern s32 ship_flame_offsets;
extern s32 ship_flame_layer_count;
extern s32 ship_flame_cycle_frames;
extern f32 ship_flame_inner_length_start;
extern f32 ship_flame_inner_length_end;
extern f32 ship_flame_inner_width_start;
extern f32 ship_flame_inner_width_end;
extern f32 ship_flame_outer_length_start;
extern f32 ship_flame_outer_length_end;
extern f32 ship_flame_outer_width_start;
extern f32 ship_flame_outer_width_end;
extern s32 ship_flame_color_start;
extern s32 ship_flame_color_end;
extern s32 ship_flame_texture;
extern f32 ship_flame_strength;
extern s32 level_frame_counter;
extern void moby_joint_matrix();
extern void packet_set_gs_register(s32, unsigned long);
extern void fx_strip_vu1_setup(void);
extern void vec4_transform();
extern s32 colour_lerp(s32, s32, f32);
extern void vec_scale(f32 *, void *, f32);
extern void fx_ring_fan(void *, s32, s32, s32, s32, f32);
/* localdecomp:start func_003C0760 */
/* from the NTSC decomp's func_003C0658 (the US draft in nonmatching/boot_elf/) */
#include "vu0.h"
__asm__(".extern D_001D8E60, 4");
__asm__(".extern D_001D8FC8, 4");
__asm__(".extern D_001D8F94, 4");
__asm__(".extern D_001D8E80, 4");
__asm__(".extern D_001D8F9C, 4");
__asm__(".extern D_001D8F98, 4");
__asm__(".extern D_001D8FA0, 4");
__asm__(".extern D_001D8FA4, 4");
__asm__(".extern D_001D8FA8, 4");
__asm__(".extern D_001D8FAC, 4");
__asm__(".extern D_001D8FB8, 4");
__asm__(".extern D_001D8FBC, 4");
__asm__(".extern D_001D8FC0, 4");
__asm__(".extern D_001D8FC4, 4");
__asm__(".extern D_001D8FB0, 4");
__asm__(".extern D_001D8FB4, 4");
__asm__(".extern D_001D8F90, 4");
extern s32 ship_screen_frame_count;
extern f32 ship_flame_strength;
extern s32 level_frame_counter;
extern void moby_joint_matrix();
extern void packet_set_gs_register(s32, unsigned long);
extern void fx_strip_vu1_setup(void);
extern void vec4_transform();
extern s32 colour_lerp(s32, s32, f32);
extern void vec_scale(f32 *, void *, f32);
extern void fx_ring_fan(void *, s32, s32, s32, s32, f32);
/* When the flame strength is above a threshold, draws the animated flames at four points of a
   moby: layered textured shapes whose length, width, color and alpha change as they travel. The
   two points with odd index run half a cycle out of step. */
void draw_ship_engine_flames(void *moby) {
    V4_3BAE98 m0[3];
    V4_3BAE98 nozzle_pos;
    V4_3BAE98 m40[3];
    V4_3BAE98 m70;
    V4_3BAE98 moby_matrix[4];
    f32 strength, scroll, age, side_scale, length_scale;
    s32 i, j, n, color, alpha, lo;
    u8 odd;
    strength = ship_flame_strength / (ship_flame_full_strength * 0.020000001f);
    if (ship_flame_min_strength < strength) {
        moby_joint_matrix(moby, 0, moby_matrix);
        strength = 1.0f;
        scroll = (f32)(level_frame_counter % ship_flame_scroll_period) / (f32)ship_flame_scroll_period;
        packet_set_gs_register(8, 0);
        packet_set_gs_register(0x14, 0xFF9000000260UL);
        packet_set_gs_register(0x47, 0x533F1);
        fx_strip_vu1_setup();
        for (i = 0; i < 4; i++) {
            m0[0] = moby_matrix[1];
            m0[1] = moby_matrix[2];
            m0[2] = moby_matrix[0];
            vec4_transform(&nozzle_pos, (V4_3BAE98 *)&ship_flame_offsets + i, moby_matrix);
            for (j = 0; j < ship_flame_layer_count; j++) {
                n = ship_flame_cycle_frames;
                age = (f32)((ship_screen_frame_count + n / ship_flame_layer_count * j) % n) / (f32)n;
                odd = i & 1;
                if (odd) {
                    age += 0.5f;
                    if (1.0f < age) age -= 1.0f;
                }
                age = age * age;
                if (i < 2) {
                    length_scale = (ship_flame_inner_length_end - ship_flame_inner_length_start) * age * strength + ship_flame_inner_length_start;
                    side_scale = (ship_flame_inner_width_end - ship_flame_inner_width_start) * age + ship_flame_inner_width_start;
                } else {
                    length_scale = (ship_flame_outer_length_end - ship_flame_outer_length_start) * age * strength + ship_flame_outer_length_start;
                    side_scale = (ship_flame_outer_width_end - ship_flame_outer_width_start) * age + ship_flame_outer_width_start;
                }
                color = colour_lerp(ship_flame_color_start, ship_flame_color_end, age);
                lo = color & 0xFFFFFF;
                alpha = (s32)((f32)((u32)(color & 0xFF000000) >> 24) * strength);
                color = lo | (alpha << 24);
                vec_scale((f32 *)&m40[0], &m0[0], side_scale);
                vec_scale((f32 *)&m40[1], &m0[1], side_scale);
                vec_scale((f32 *)&m40[2], &m0[2], length_scale);
                vec_sub_ab(&m70, &nozzle_pos, &m40[2]);
                fx_ring_fan(m40, ship_flame_texture, color, 4, 1, scroll + age + (f32)(i & 1) * 0.5f);
            }
        }
        packet_set_gs_register(0x47, 0x5360B);
    }
}
/* localdecomp:end func_003C0760 */

/* localdecomp:start func_003C0AD8 */
#include "vu0.h"
extern f32 ship_distance_fade;
extern u8 ship_distance_fade_on;
extern s32 ship_exhaust_particle_offsets;
__asm__(".extern D_001D8E40, 4");
/* Update function of the class 0x1E01 moby: queues its effect drawing, computes a fade for when
   it is far from the camera relative to its size, and spawns two exhaust particles. */
void ship_moby_update(u8 *moby) {
    extern void ship_moby_draw(void);
    extern void front_draw_callback_add(void (*)(), s32);
    extern void moby_joint_matrix(u8 *, s32, u8 *);
    extern f32 vec_length(void *);
    extern f32 rand_range(f32, f32);
    extern void vec4_transform();
    extern void spawn_exhaust_particle(void *, void *, void *);
    vu0_v4 matrix[4], to_camera, exhaust_position, exhaust_velocity;
    vu0_v4 *exhaust_offsets;
    vu0_v4 *velocity, *position;
    f32 scale, relative_distance;
    s32 i;
    front_draw_callback_add(ship_moby_draw,(s32)moby);
    moby_joint_matrix(moby,0,(u8 *)matrix);
    ship_distance_fade_on=0;
    *(f32 *)(&ship_distance_fade_on+4)=1.0f;
    scale=vec_length(matrix);
    vec_sub_ab(&to_camera,moby+0x10,camera_eye_position);
    relative_distance=vec_length(&to_camera)/scale;
    /* The fade goes from 1 at a ratio of 20 down to 0 at 60. */
    if(relative_distance>20.0f) {
        ship_distance_fade_on=1;
        *(f32 *)(&ship_distance_fade_on+4)=1.0f-(relative_distance-20.0f)/40.0f;
        if(*(f32 *)(&ship_distance_fade_on+4)<0.0f) *(f32 *)(&ship_distance_fade_on+4)=0.0f;
    }
    velocity=&exhaust_velocity;
    position=&exhaust_position;
    exhaust_offsets=(vu0_v4 *)&ship_exhaust_particle_offsets;
    for(i=1;i>=0;i--) {
        vec4_transform(position,exhaust_offsets++,matrix);
        exhaust_velocity.x=0;
        exhaust_velocity.y=0;
        exhaust_velocity.z=rand_range(0.007f,0.015f);
        spawn_exhaust_particle(moby,position,velocity);
    }
}
/* localdecomp:end func_003C0AD8 */
