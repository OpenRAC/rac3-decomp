#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/set_screen_message.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
typedef int u128_t __attribute__((mode(TI)));
extern void message_screen_preset_clear(void);
extern void set_screen_message(s32);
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
extern void packet_set_gs_register(s32, unsigned long);
extern void fx_strip_vu1_setup(void);
extern void vec4_transform();
extern s32 colour_lerp(s32, s32, f32);
extern void vec_scale(f32 *, void *, f32);
extern void fx_ring_fan(void *, s32, s32, s32, s32, f32);
extern s32 ship_screen_frame_count_003C0C60;
typedef struct { u8 p0[0x34]; s32 f34; u8 p38[8]; s16 f40; } T_3BB398;
extern T_3BB398 moby_display_holder[];
extern void screen_mobys_remove();
extern void play_queued_cutscene();
extern void screen_sound_banks_unload();
extern void scene_switch();
extern void func_003BE2F8();
extern void free_ship_engine_glows();
extern s32 scene_get_finished_count();
extern s32 level_load_past_step_2();
u8 scene_update(void);
extern void draw_particles();
extern s32 ship_screen_scene_has_exhaust(void);
extern void draw_ship_engine_exhaust(void *);
extern void draw_ship_engine_flames(void *);
extern void func_003BE2F8();
extern void screen_mobys_remove();
extern void free_ship_engine_glows();
typedef struct { u8 pad[0x40]; s32 w40; s32 w44; } TimedMessageScreen;
extern TimedMessageScreen timed_message_screen[];
extern void screen_chunk_load(s32, s32);
extern s32 text_get(s32);
extern s32 func_11BB58(void *, s32, s32);
extern void screen_fade_set(f32);
extern s32 timer_tick();
extern s32 level_load_past_step_2();
extern void screen_sound_banks_unload();
extern s32 screen_width;
extern u8 timed_message_screen_003C0FF8[];
extern void begin_dma_section();
extern void font_draw_centered_scaled(s32, s32, unsigned long, u8 *, s32, f32);
extern void dma_close_draw_section();

/* localdecomp:start func_003C1058 */
extern void init_particle_pool(void *);
extern u8 screen_particle_pool[];
 
/* Initializes the particle pool at `screen_particle_pool`. */
void message_screen_particle_pool_init(void) {
    init_particle_pool(screen_particle_pool);
}
/* localdecomp:end func_003C1058 */

/* localdecomp:start func_003C1078 */
extern u8 screen_message_preset;
/* Clears the flag set by `set_screen_message`, so the message screen picks its own text again. */
void message_screen_preset_clear(void) {
    screen_message_preset = 0;
}
/* localdecomp:end func_003C1078 */

/* localdecomp:start func_003C1080 */
extern s32 message_screen_text[];
extern s32 func_11BB58(void *, s32, s32);
extern u8 screen_message_preset;
/* Sets the text of the message screen in advance and flags it so that entering the screen keeps
   it. */
void set_screen_message(s32 text) {
    screen_message_preset = 1;
    func_11BB58(message_screen_text, text, 0x40);
}
/* localdecomp:end func_003C1080 */

/* localdecomp:start func_003C10B0 */
typedef struct { s32 f0; u8 p4[0x4C]; u8 f50; u8 f51; } S_BB7E8;
typedef struct { s32 a; s32 b; } P_BB7E8;
typedef struct { u8 p[0x68]; s32 f68; } T_BB7E8;
extern S_BB7E8 scene_caption_state[];
extern T_BB7E8 packet_buffer_info[];
extern P_BB7E8 message_screen_text_ids[];
extern s32 D_0037FA60[];
extern s32 level_fallback_name_text_id[];
extern s32 message_screen_exit_scene;
extern u8 message_screen_scene_pool[];
extern s32 ship_part_mobys[];
extern s32 moby_display_holder_003C10B0[];
extern s32 transition_destination_level();
extern void screen_data_chunk_decompress();
extern void create_ship_parts();
extern void message_screen_moby_setup();
/* Enters the message screen: unless a text was set in advance, picks one from a table according
   to the code from `transition_destination_level`; loads the screen's scenes and the data for that code, and
   starts a random scene. Returns 1. */
s32 message_screen_enter(void) {
    s32 reason, message_id, data_addr, data_size;
    s32 *p;
    u8 *message;
    s32 t;
    S_BB7E8 *screen;
    screen = scene_caption_state;
    screen->f50 = 0;
    screen->f51 = 0;
    reason = transition_destination_level();
    if (screen_message_preset) {
        screen_message_preset = 0;
    } else {
        message = (u8 *)screen + 0x10;
        if ((u32)(reason - 1) < 2 || reason == 4 || reason == 8 || reason == 0x1B || reason == 0x1C || reason == 9 || reason == 0x1D
            || reason == 5 || reason == 0xD || reason == 0x17 || reason == 0xA || reason == 0x12 || reason == 0xE) {
            if (reason > 0) message_id = message_screen_text_ids[reason % 60].b;
            else message_id = level_fallback_name_text_id[0];
        } else {
            if (reason > 0) message_id = message_screen_text_ids[reason % 60].a;
            else message_id = D_0037FA60[0];
        }
        func_11BB58(message, text_get(message_id), 0x40);
    }
    screen_chunk_load(1, 0);
    screen_sound_banks_load(5, &message_screen_exit_scene);
    scene_pool_set(4, (s32 *)message_screen_scene_pool, message_screen_exit_scene);
    data_addr = packet_buffer_info[0].f68;
    screen_data_chunk_decompress(reason, &data_size, data_addr);
    scene_caption_state[0].f0 = data_addr;
    data_addr = data_addr + data_size;
    packet_buffer_info[0].f68 = data_addr;
    scene_start(scene_pool_pick_random());
    scene_for_each_moby(message_screen_moby_setup);
    { s32 i = 0; while (ship_part_mobys[i]) { ship_part_mobys[i] = 0; i++; } }
    create_ship_parts(moby_display_holder_003C10B0[0x15]);
    message_screen_particle_pool_init();
    return 1;
}
/* localdecomp:end func_003C10B0 */

/* localdecomp:start func_003C12B8 */
extern void message_screen_moby_update();
/* Sets up one moby of a newly started scene: class 0x1E03 gets mode bit 1 and an update function
   and class 0xD54 gets none; both have mode bit 2 cleared and all other mobys have it set. */
void message_screen_moby_setup(u8 *moby) {
    s32 keep = 0;
    switch (*(s16 *)(moby + 0xAA)) {
    case 0x1E03:
        *(u16 *)(moby + 0x34) |= 1;
        *(void **)(moby + 0x64) = message_screen_moby_update;
        keep = 1;
        break;
    case 0xD54:
        *(void **)(moby + 0x64) = 0;
        keep = 1;
        break;
    }
    if (keep) *(u16 *)(moby + 0x34) &= ~2;
    else *(u16 *)(moby + 0x34) |= 2;
}
/* localdecomp:end func_003C12B8 */
