#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/save/draw_save_spinner_and_fade.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern s32 loaded_vu1_program;
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern s32 sce_gs_sync_v(s32);
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern s32 snd_Pump(void);
extern s32 level_switch();
extern void draw_save_spinner_and_fade(void);


typedef struct { u8 p0[0x15C]; s32 f15C; s32 f160; s32 f164; } S_142430_3B7378;
extern S_142430_3B7378 memory_card_state_003BC858;
extern s32 save_icon_frames_left;
extern s32 front_screen_height;
extern s32 frame_counter;
extern f32 screen_fade_strength;
extern void begin_dma_section(s32);
extern void packet_set_gs_register(s32, unsigned long);
extern long fx_tex0(s32);
extern void fx_screen_rect_textured(s32, s32, s32, s32, s32, s32, s32, s32, long, long);
extern void draw_rotated_quad(f32, f32, f32, f32, f32, s32, s32, long);
extern void dma_close_draw_section(void);
extern void fill_screen_rgba(s32, s32, s32, s32);
/* localdecomp:start func_003BC858 */
/* `draw_save_spinner_and_fade` log: the boot_elf twin func_003BCC10's C, callees renamed through the pairs table. */
__asm__(".extern D_001D8CF0, 4");
/* While the game is saving, and for 25 frames after, draws a spinning save icon in the lower
   part of the screen. Then draws the black fade rectangle with strength `screen_fade_strength`. */
void draw_save_spinner_and_fade(void) {
    f32 rotation, y, size;
    if ((memory_card_state_003BC858.f15C == 15 || memory_card_state_003BC858.f15C == 16) ||
        memory_card_state_003BC858.f164 == 15 || save_icon_frames_left != 0) {
        size = 272.0f;
        begin_dma_section(1);
        packet_set_gs_register(0x42, 0x8000000044UL);
        packet_set_gs_register(0x47, 0x3004B);
        fx_screen_rect_textured(0x2C, front_screen_height - 96, 64, 64, 0, 0, 64, 64, 0x80808080UL, fx_tex0(3));
        rotation = (f32)(frame_counter % 55) * -6.2831855f / 55.0f;
        y = (f32)((front_screen_height - 64) << 4);
        draw_rotated_quad(1216.0f, y, size, size, rotation, 64, 64, fx_tex0(4));
        dma_close_draw_section();
        if ((memory_card_state_003BC858.f15C == 15 || memory_card_state_003BC858.f15C == 16) ||
            memory_card_state_003BC858.f164 == 15) {
            save_icon_frames_left = 25;
        } else {
            save_icon_frames_left--;
        }
    }
    packet_set_gs_register(0x42, 0x8000000044UL);
    fill_screen_rgba(0, 0, 0, (s32)(screen_fade_strength * 128.0f));
}
/* localdecomp:end func_003BC858 */

typedef struct { u8 pad[0x22]; u16 f22; } S_16C580c;
extern S_16C580c D_16C580_003BCA48;
extern s32 (*screen_step_callback)();
extern s32 screen_draw_flags;
extern void (*screen_event_callback)(s32);
extern s32 game_mode;
extern s32 level_frame_counter;
extern void moby_update_all();
extern void particle_update_all();
/* localdecomp:start func_003BCA48 */
typedef struct { u8 pad[0x22]; u16 f22; } S_16C580c_003BCA48;
extern S_16C580c_003BCA48 D_16C580_003BCE00;
__asm__(".extern D_001D8CB8_003BCA48, 4");
__asm__(".extern D_001D8CD4_003BCA48, 4");
__asm__(".extern D_001D8CBC_003BCA48, 4");
extern s32 (*screen_step_callback_003BCA48)();
extern s32 screen_draw_flags_003BCA48;
extern void (*screen_event_callback_003BCA48)(s32);
extern s32 game_mode_003BCA48;
extern s32 level_frame_counter_003BCA48;
extern void moby_update_all_003BCA48();
extern void particle_update_all_003BCA48();
/* Runs one frame of a transition screen: the screen's step callback, moby and particle updates
   if the loaded chunk asks for them, and the event callback. Returns the step callback's result. */
s32 screen_step_frame(s32 load_ready) {
    s32 result;
    game_mode_003BCA48 = 6;
    D_16C580_003BCE00.f22++;
    result = screen_step_callback_003BCA48(load_ready);
    if (screen_draw_flags_003BCA48 & 4) { moby_update_all_003BCA48(); }
    if (screen_draw_flags_003BCA48 & 0x10) { particle_update_all_003BCA48(); }
    if (screen_event_callback_003BCA48 != 0) { screen_event_callback_003BCA48(load_ready); }
    level_frame_counter_003BCA48++;
    return result;
}
/* localdecomp:end func_003BCA48 */

extern s32 glow_draw_requested;
extern s32 depth_blur_requested;
extern s32 front_early_draw_callback_count;
extern s32 front_draw_callback_count;
extern s32 front_draw_callback2_count;
extern s32 front_vram_layout[];
extern u8 D_00100AE0[];
extern u8 tfrag_work_buffer[];
extern void packet_set_gs_register(s32, unsigned long);
extern void view_projection_setup();
extern void view_matrices_update();
extern void tfrag_draw();
extern void packet_add_irq_tag(s32);
extern void packet_add_test_alpha_tex1();
extern void begin_dma_section(s32);
extern void front_early_draw_callbacks_run();
extern void dma_close_draw_section();
extern void packet_add_test_alpha();
extern void moby_draw_all();
extern void front_draw_callbacks_run();
extern void flush_cache_syscall(s32);
extern void particle_draw_all();
extern void vif0_send_chain();
extern void packet_wait_flags(s32);
extern void tfrag_lights_apply();
extern void patch_tfrag_gifs();
extern void patch_moby_gifs();
extern void front_draw_callbacks2_run();
extern void fog_apply(s32);
extern void glow_draw_blur(s32);
extern void glow_draw_composite();
extern void depth_blur_draw(s32);
/* localdecomp:start func_003BCAF8 */
__asm__(".extern D_001D8CD4, 4");
extern s32 glow_draw_requested;
extern s32 depth_blur_requested;
extern s32 front_early_draw_callback_count;
extern s32 front_draw_callback_count;
extern s32 front_draw_callback2_count;
extern s32 front_vram_layout[];
extern u8 D_00100AE0[];
extern u8 tfrag_work_buffer[];
extern void packet_set_gs_register(s32, unsigned long);
extern void screen_draw_sky();
extern void view_projection_setup();
extern void view_matrices_update();
extern void tfrag_draw();
extern void packet_add_irq_tag(s32);
extern void packet_add_test_alpha_tex1();
extern void begin_dma_section(s32);
extern void front_early_draw_callbacks_run();
extern void dma_close_draw_section();
extern void packet_add_test_alpha();
extern void moby_draw_all();
extern void front_draw_callbacks_run();
extern void flush_cache_syscall(s32);
extern void particle_draw_all();
extern void vif0_send_chain();
extern void packet_wait_flags(s32);
extern void tfrag_lights_apply();
extern void patch_tfrag_gifs();
extern void patch_moby_gifs();
extern void front_draw_callbacks2_run();
extern void fog_apply(s32);
extern void glow_draw_blur(s32);
extern void glow_draw_composite();
extern void depth_blur_draw(s32);
/* Default render callback of a transition screen: draws the parts of the loaded chunk selected
   by the flags in `screen_draw_flags`, with the pending effects and overlays. */
void screen_render_default(void) {
    glow_draw_requested = 0;
    view_projection_setup();
    view_matrices_update();
    if (screen_draw_flags & 1) screen_draw_sky();
    if (screen_draw_flags & 2) {
        tfrag_draw();
        packet_add_irq_tag(0x2010000);
    }
    if (front_early_draw_callback_count) {
        packet_add_test_alpha_tex1();
        begin_dma_section(1);
        front_early_draw_callbacks_run();
        dma_close_draw_section();
        packet_add_test_alpha();
    }
    if (screen_draw_flags & 0xC) {
        moby_draw_all();
        packet_add_irq_tag(0x2080000);
    }
    begin_dma_section(1);
    if (front_draw_callback_count) front_draw_callbacks_run();
    packet_add_test_alpha_tex1();
    packet_set_gs_register(8, 5);
    packet_set_gs_register(0x47, 0x53001);
    flush_cache_syscall(0);
    particle_draw_all();
    loaded_vu1_program = 9;
    packet_set_gs_register(0x47, 0x5360B);
    vif0_send_chain(D_00100AE0);
    flush_cache_syscall(0);
    if (screen_draw_flags & 2) {
        packet_wait_flags(2);
        tfrag_lights_apply(tfrag_work_buffer);
        patch_tfrag_gifs();
    }
    if (screen_draw_flags & 0xC) {
        packet_wait_flags(0x10);
        patch_moby_gifs();
    }
    dma_close_draw_section();
    if (front_draw_callback2_count) {
        begin_dma_section(1);
        packet_set_gs_register(0x4E, (front_vram_layout[2] >> 13) | 0x31000000 | 0x100000000UL);
        packet_add_test_alpha_tex1();
        front_draw_callbacks2_run();
        packet_set_gs_register(0x4E, 0x31000000 | (front_vram_layout[2] >> 13));
        dma_close_draw_section();
    }
    fog_apply(0);
    if (glow_draw_requested) {
        glow_draw_blur(0);
        glow_draw_composite();
    }
    if (depth_blur_requested) {
        depth_blur_draw(0);
        depth_blur_requested = 0;
    }
}
/* localdecomp:end func_003BCAF8 */

/* localdecomp:start func_003BCD50 */
extern void sky_draw_begin(void);
extern void sky_draw_shells(void);
extern void do_gif_paging(void);
extern void packet_set_gs_register(s32, unsigned long);
extern s32 front_depth_buffer_address[];
/* Draws the part of the loaded chunk enabled by flag bit 0 (probably the sky), then sets the GS
   depth test and Z buffer registers. */
void screen_draw_sky(void) {
    sky_draw_begin();
    sky_draw_shells();
    do_gif_paging();
    packet_set_gs_register(0x47, 0x5360B);
    packet_set_gs_register(0x4E, (front_depth_buffer_address[0] >> 13) | 0x1000000);
}
/* localdecomp:end func_003BCD50 */

typedef struct { u8 p0[0x18]; s16 f18; u8 p1A[0x142]; s32 f15C; s32 f160; s32 f164; u8 p168[0x14]; s32 f17C; } MemcardState;
typedef struct { u8 p0[7]; u8 f7; u8 p8[8]; } S_1CCFD0_3B78C8;
typedef struct { u8 p0[0x10]; u32 f10; } S_2276C0_3B78C8;
typedef struct { u8 p0[0x90]; s32 f90[6]; } S_1A30B0_3B78C8;
extern s32 game_mode;
extern s32 sound_def_table;
extern s32 overlay_message_flags;
extern s32 level_current;
extern s32 level_requested;
extern u8 front_occlusion_mask[];
extern S_2276C0_3B78C8 D_00227640;
extern S_1A30B0_3B78C8 sound_slots_base;
extern MemcardState memory_card_state;
extern S_1CCFD0_3B78C8 stream_state_short;
extern void fill_words();
extern void anim_pose_slots_clear();
extern void flush_cache_syscall();
extern void snd_queue_command_50(s32, s32, s32, s32, s32);
extern void func_13CA28(void);
extern void sound_reset(void);
extern void stream_stop_all(void);
extern void snd_queue_command_06(s32);
extern void snd_queue_command_08(void);
extern void memcard_update(void);
extern void save_card_run_state(void);
extern s32 CdSetReadCallback(s32);
extern void disc_read_update(s32);
extern void fade_to_black(s32);
extern void hud_archive_load_start(void);
extern void snd_CheckLoadInProgress(s32);
extern void remove_packet_dma_handlers(void);
/* localdecomp:start func_003BCDA8 */
/* `level_switch_direct` (PAL, boot_elf). Based on the US draft of rac3-uya-decomp func_003BD088,
   commit 13cf5c5, names moved to PAL addresses where known. Matches with the source
   file's own flags; the only PAL difference from the US draft was the argument of
   `fade_to_black_003BCDA8` (5 here, 6 in the US). */


typedef struct { u8 p0[0x18]; s16 f18; u8 p1A[0x142]; s32 f15C; s32 f160; s32 f164; u8 p168[0x14]; s32 f17C; } S_142430_3B78C8_003BCDA8;
typedef struct { u8 p0[7]; u8 f7; u8 p8[8]; } S_1CCFD0_3B78C8_003BCDA8;
typedef struct { u8 p0[0x10]; u32 f10; } S_2276C0_3B78C8_003BCDA8;
typedef struct { u8 p0[0x90]; s32 f90[6]; } S_1A30B0_3B78C8_003BCDA8;
extern s32 game_mode_003BCDA8;
extern s32 sound_def_table_003BCDA8;
extern s32 overlay_message_flags_003BCDA8;
extern s32 level_current_003BCDA8;
extern s32 level_requested_003BCDA8;
extern u8 front_occlusion_mask_003BCDA8[];
extern S_2276C0_3B78C8_003BCDA8 D_00227640_003BCDA8;
extern S_1A30B0_3B78C8_003BCDA8 sound_slots_base_003BCDA8;
extern S_142430_3B78C8_003BCDA8 memory_card_state_003BCDA8;
extern S_1CCFD0_3B78C8_003BCDA8 stream_state_003BCDA8;
extern void fill_words_003BCDA8();
extern void anim_pose_slots_clear_003BCDA8();
extern void flush_cache_syscall_003BCDA8();
extern void snd_queue_command_50_003BCDA8(s32, s32, s32, s32, s32);
extern void func_13CA28_003BCDA8(void);
extern void sound_reset_003BCDA8(void);
extern void stream_stop_all_003BCDA8(void);
extern void snd_queue_command_06_003BCDA8(s32);
extern void snd_queue_command_08_003BCDA8(void);
extern void memcard_update_003BCDA8(void);
extern void save_card_run_state_003BCDA8(void);
extern s32 CdSetReadCallback_003BCDA8(s32);
extern void disc_read_update_003BCDA8(s32);
extern void fade_to_black_003BCDA8(s32);
extern void hud_archive_load_start_003BCDA8(void);
extern void snd_CheckLoadInProgress_003BCDA8(s32);
extern void remove_packet_dma_handlers_003BCDA8(void);
/* Tears down the current level and loads the next one (`level_requested`) from disc without a
   transition screen: stops and unloads sounds, waits for card and disc work, fades to black and
   reads the level chunk. */
void level_switch_direct(void) {
    s32 i;
    fill_words_003BCDA8(front_occlusion_mask_003BCDA8, -1, 0x80);
    D_00227640_003BCDA8.f10 |= 0x80000000;
    game_mode_003BCDA8 = 6;
    anim_pose_slots_clear_003BCDA8();
    flush_cache_syscall_003BCDA8(0);
    snd_queue_command_50_003BCDA8(2, 0, 0, 0, 0);
    func_13CA28_003BCDA8();
    snd_Pump();
    sound_reset_003BCDA8();
    stream_stop_all_003BCDA8();
    stream_state_003BCDA8.f7 = 1;
    for (i = 0; i < 6; i++) {
        if (sound_slots_base_003BCDA8.f90[i] != 0) {
            snd_queue_command_06_003BCDA8(sound_slots_base_003BCDA8.f90[i]);
            snd_queue_command_08_003BCDA8();
            sound_def_table_003BCDA8 = 0;
            sound_slots_base_003BCDA8.f90[i] = 0;
        }
    }
    while (memory_card_state_003BCDA8.f15C >= 3 || memory_card_state_003BCDA8.f164 >= 0) {
        memcard_update_003BCDA8();
        save_card_run_state_003BCDA8();
    }
    if (memory_card_state_003BCDA8.f17C != 0) memory_card_state_003BCDA8.f17C = 0;
    if (memory_card_state_003BCDA8.f18 >= 0) memory_card_state_003BCDA8.f18 = -1;
    overlay_message_flags_003BCDA8 &= ~0x200;
    CdSetReadCallback_003BCDA8(0);
    stream_state_003BCDA8.f7 = 0;
    disc_read_update_003BCDA8(1);
    do {} while (((s32 (*)(void))snd_Pump)());
    stream_state_003BCDA8.f7 = 1;
    fade_to_black_003BCDA8(5);
    level_current_003BCDA8 = level_requested_003BCDA8;
    hud_archive_load_start_003BCDA8();
    snd_CheckLoadInProgress_003BCDA8(0);
    stream_state_003BCDA8.f7 = 0;
    remove_packet_dma_handlers_003BCDA8();
}
/* localdecomp:end func_003BCDA8 */

extern u8 level_1_visited;
s32 play_movie(s32);
extern s32 level_requested;
typedef struct { u8 pad0[0x7]; s8 f7; } S_001CCFD0_003B7AA0_003B7AA0;
extern S_001CCFD0_003B7AA0_003B7AA0 stream_state[];
/* localdecomp:start func_003BCF80 */
extern u8 level_1_visited_003BCF80;
s32 play_movie(s32);                         /* extern */
extern s32 level_requested_003BCF80;
typedef struct { u8 pad0[0x7]; s8 f7; } S_001CCFD0_003B7AA0_003B7AA0_003BCF80;
extern S_001CCFD0_003B7AA0_003B7AA0_003BCF80 stream_state_003BCF80[];

/* When going to level 1 with `level_1_visited` clear, calls `play_movie` with 1 to 5 in turn until one
   returns nonzero, and with 6 if none does (probably the intro sequences, stopping when
   skipped). */
void level_play_intro_movies(void) {
    if (level_requested_003BCF80 == 1) {
        if (level_1_visited_003BCF80 == 0) {
            stream_state_003BCF80->f7 = 0;
            if ((play_movie(1) == 0) && (play_movie(2) == 0) && (play_movie(3) == 0) && (play_movie(4) == 0) && (play_movie(5) == 0)) {
                play_movie(6);
            }
            stream_state_003BCF80->f7 = 1;
        }
    }
}
/* localdecomp:end func_003BCF80 */

/* localdecomp:start func_003BD030 */
/* `level_load`: scene/mode switch, the frontbin twin of boot_elf func_003BD3E8. */
#include "vu0.h"
typedef struct { s16 from, to; s32 row, arg0, arg1; } TransitionRule;
typedef struct {
    s32 value;
    void (*init)(s32, s32);
    s32 (*step)();
    void (*event)(s32);
    void (*render)(void);
    void (*finish)(void);
} TransitionScreenCallbacks;
typedef struct {
    u8 pad0[0x20]; s16 mode; s16 index;
    u8 pad24[8]; s16 zero; s16 value;
    u8 pad30[0x34]; s32 slot;
} ScreenState;
typedef struct {
    u8 p0[0x228]; f32 f228; f32 f22C; u8 p230[8]; f32 f238; f32 f23C;
    u8 p240[0x10]; s32 f250; s32 f254; s32 f258;
} TransitionViewFog;
extern u8 front_occlusion_mask[];
extern S_2276C0_3B78C8 D_00227640;
extern s32 game_mode;
extern S_001CCFD0_003B7AA0_003B7AA0 stream_state[];
extern S_1A30B0_3B78C8 sound_slots_base;
extern s32 sound_def_table;
extern s32 level_current;
extern s32 level_requested;
extern ScreenState D_16C580;
extern s32 pending_cutscene_id;
extern s32 level_transition_origin, level_transition_destination;
extern TransitionRule transition_rules[];
extern s32 screen_init_arg0, screen_init_arg1;
extern TransitionScreenCallbacks transition_screens[];
extern void (*screen_init_callback)(s32, s32);
extern s32 (*screen_step_callback)();
extern void (*screen_event_callback)(s32);
extern void (*screen_render_callback)(void);
extern void (*screen_finish_callback)(void);
extern TransitionViewFog front_render_view;
extern u8 fog_color_r, fog_color_g, fog_color_b;
extern f32 fog_near_distance, fog_far_distance, fog_near_intensity, fog_far_intensity;
extern vu0_v4 D_00222650;
extern s32 transition_load_started;
extern s32 transition_load_progress;
extern u8 front_end_image_buffer[];
extern void fill_words();
extern void anim_pose_slots_clear(void);
extern void flush_cache_syscall(s32);
extern void snd_queue_command_50(s32, s32, s32, s32, s32);
extern void func_13CA28(void);
extern s32 snd_Pump(void);
extern void sound_reset(void);
extern void stream_stop_all(void);
extern void snd_queue_command_06(s32);
extern void snd_queue_command_08(void);
extern void screen_render_default(void);
extern void gfx_set_fill_color(s32, s32, s32);
extern void func_13D310(s32, u8 *);
extern void queue_level_change_cutscene();
extern void level_play_intro_movies(void);
__asm__(".extern D_001D8CE8, 4");
__asm__(".extern D_001D8CEC, 4");
__asm__(".extern D_001D8CC8, 4");
__asm__(".extern D_001D8CCC, 4");
__asm__(".extern D_001D8CB4, 4");
__asm__(".extern D_001D8CB8, 4");
__asm__(".extern D_001D8CBC, 4");
__asm__(".extern D_001D8CC0, 4");
__asm__(".extern D_001D8CC4, 4");
__asm__(".extern D_001D9C4C, 16");
/* Starts a level transition: stops and unloads the current level's sounds, picks the transition
   rule for the levels left and entered, installs that rule's screen callbacks, resets the
   display settings and runs the screen's init. Returns 1. */
s32 level_load(void) {
    TransitionRule *rule;
    TransitionScreenCallbacks *callbacks;
    TransitionViewFog *display;
    s32 i, origin, destination, screen_index;

    fill_words(front_occlusion_mask, -1, 0x80);
    game_mode = 6;
    D_00227640.f10 |= 0x80000000;
    anim_pose_slots_clear();
    flush_cache_syscall(0);
    snd_queue_command_50(2, 0, 0, 0, 0);
    func_13CA28();
    snd_Pump();
    sound_reset();
    stream_stop_all();
    stream_state[0].f7 = 1;
    for (i = 0; i < 6; i++) {
        if (sound_slots_base.f90[i] != 0) {
            snd_queue_command_06(sound_slots_base.f90[i]);
            snd_queue_command_08();
            sound_def_table = 0;
            sound_slots_base.f90[i] = 0;
        }
    }
    origin = level_current;
    destination = level_requested;
    D_16C580.mode = 2;
    D_16C580.value = -1;
    D_16C580.index = -1;
    D_16C580.zero = 0;
    D_16C580.slot = -1;
    pending_cutscene_id = 0;
    level_transition_origin = origin;
    level_transition_destination = destination;
    rule = transition_rules;
    i = 0;
    do {
        if (rule->from == -1 && rule->to == destination) break;
        if (rule->from == origin && (rule->to == -1 || rule->to == destination)) break;
        i++;
        rule++;
    } while (i < 51);
    screen_index = 8;
    screen_init_arg1 = 0;
    screen_init_arg0 = 0;
    if (i < 51) {
        screen_init_arg1 = rule->arg1;
        screen_init_arg0 = rule->arg0;
        screen_index = rule->row;
    }
    callbacks = &transition_screens[screen_index];
    screen_render_callback = screen_render_default;
    screen_init_callback = 0;
    screen_step_callback = 0;
    screen_event_callback = 0;
    screen_finish_callback = 0;
    if (callbacks->init) screen_init_callback = callbacks->init;
    if (callbacks->step) screen_step_callback = callbacks->step;
    if (callbacks->event) screen_event_callback = callbacks->event;
    if (callbacks->render) screen_render_callback = callbacks->render;
    if (callbacks->finish) screen_finish_callback = callbacks->finish;
    display = &front_render_view;
    display->f258 = 16;
    display->f250 = 0;
    display->f254 = 0;
    display->f228 = 0;
    display->f22C = 524288.0f;
    display->f238 = 255.0f;
    display->f23C = 128.0f;
    {
        s32 value = callbacks->value;
        D_16C580.value = value;
    }
    fog_color_r = display->f250;
    fog_color_g = display->f254;
    fog_color_b = display->f258;
    fog_near_distance = display->f228;
    fog_far_distance = display->f22C;
    fog_near_intensity = display->f238;
    fog_far_intensity = display->f23C;
    gfx_set_fill_color(0, 0, 0);
    D_00227640.f10 |= 0x80000000;
    qzero(&D_00222650);
    D_00222650.z = -1.0f;
    transition_load_started = 1;
    level_current = level_requested;
    transition_load_progress = 0;
    func_13D310(level_requested, front_end_image_buffer);
    queue_level_change_cutscene();
    level_play_intro_movies();
    if (screen_init_callback) screen_init_callback(screen_init_arg0, screen_init_arg1);
    return 1;
}
/* localdecomp:end func_003BD030 */

typedef struct { u8 p0[0x15C]; s32 f15C; s32 f160; s32 f164; } S_142430_3B7EB0;
typedef struct { u8 p0[7]; u8 f7; } S_1CCFD0_3B7EB0;
extern u8 screen_load_done;
extern s32 D_001DA1F0;
extern void (*screen_finish_callback)(void);
extern S_142430_3B7EB0 memory_card_state_003BD390;
extern S_1CCFD0_3B7EB0 stream_state_003BD390;
extern void flush_cache_syscall();
extern void memcard_update(void);
extern void save_card_run_state(void);
extern s32 transition_load_step(void);
extern void snd_queue_command_06(s32);
extern void snd_queue_command_08(void);
extern void remove_packet_dma_handlers(void);
extern void reset_draw_queues(void);
/* localdecomp:start func_003BD390 */
__asm__(".extern D_001D8CD1, 1");
__asm__(".extern D_001DA1F0, 4");
__asm__(".extern D_001D8CC4, 4");
extern s32 transition_load_progress;
/* Ends a transition screen: waits for the level load and the save screen to finish, stops the
   sounds, and runs the screen's finish callback. */
void level_transition_finish(void) {
    s32 done;
    (&transition_load_progress)[1] = 0;
    if (screen_load_done == 0) {
        do {
            flush_cache_syscall(0);
            sce_gs_sync_v(0);
            memcard_update();
            save_card_run_state();
            done = screen_load_done = transition_load_step() != 0;
        } while (done == 0);
    }
    while (memory_card_state_003BD390.f15C != 2 || memory_card_state_003BD390.f164 >= 0) {
        flush_cache_syscall(0);
        sce_gs_sync_v(0);
        memcard_update();
        save_card_run_state();
    }
    if (D_001DA1F0 != 0) snd_queue_command_06(D_001DA1F0);
    do {} while (snd_Pump());
    snd_queue_command_08();
    CdSetReadCallback(0);
    ((s32 (*)(s32))snd_CheckLoadInProgress)(0);
    ((s32 (*)(s32))snd_CheckLoadInProgress)(0);
    { S_1CCFD0_3B7EB0 *c = &stream_state_003BD390; c->f7 = 0; }
    remove_packet_dma_handlers();
    if (screen_finish_callback != 0) screen_finish_callback();
    reset_draw_queues();
}
/* localdecomp:end func_003BD390 */

extern u8 front_end_active;
extern s32 level_requested;
extern u8 screen_load_ready;
extern u8 screen_load_done;
extern s32 front_occlusion_mode;
extern s32 frame_counter;
extern s32 pending_cutscene_id;
extern s32 transition_load_progress;
extern u8 transition_alt_copy;
extern f32 screen_fade_strength;
extern void autosave_request(s32, s32);
extern void level_switch_direct(void);
extern s32 level_load(void);
extern void reset_draw_queues(void);
extern void update_all_pads(void);
extern s32 screen_step_frame(s32);
extern void occlusion_update(void);
extern void memcard_update(void);
extern void save_card_run_state(void);
extern void packet_wait_flags(s32);
extern s32 transition_load_step(void);
extern void packet_buffer_kick(void);
extern void packet_buffer_swap(void);
extern void gfx_queue_second_draw_env(void);
extern void transition_fixed_packets_append(void);
extern void gfx_queue_display_copy(s32);
extern void gfx_put_draw_env(void);
extern void queue_clear_packet(s32);
extern void fade_to_black(s32);
extern void level_transition_finish(void);
/* localdecomp:start func_003BD4B8 */
__asm__(".extern D_001D8CD0_003BD4B8, 1");
__asm__(".extern D_001D8CD1_003BD4B8, 1");
__asm__(".extern D_001D9D54_003BD4B8, 4");
__asm__(".extern D_001D8CF4_003BD4B8, 1");
__asm__(".extern D_001D8CF0_003BD4B8, 4");
extern u8 front_end_active_003BD4B8;
extern s32 level_requested_003BD4B8;
extern u8 screen_load_ready_003BD4B8;
extern u8 screen_load_done_003BD4B8;
extern s32 front_occlusion_mode_003BD4B8;
extern s32 frame_counter_003BD4B8;
extern s32 pending_cutscene_id_003BD4B8;
extern s32 transition_load_progress_003BD4B8;
extern u8 transition_alt_copy_003BD4B8;
extern f32 screen_fade_strength_003BD4B8;
extern void autosave_request_003BD4B8(s32, s32);
extern void level_switch_direct_003BD4B8(void);
extern void level_load_003BD4B8(void);
extern void reset_draw_queues_003BD4B8(void);
extern void update_all_pads_003BD4B8(void);
extern s32 screen_step_frame_003BD4B8(s32);
extern void occlusion_update_003BD4B8(void);
extern void screen_render_frame(void);
extern void memcard_update_003BD4B8(void);
extern void save_card_run_state_003BD4B8(void);
extern void packet_wait_flags_003BD4B8(s32);
extern s32 transition_load_step_003BD4B8(void);
extern void packet_buffer_kick_003BD4B8(void);
extern void packet_buffer_swap_003BD4B8(void);
extern void gfx_queue_second_draw_env_003BD4B8(void);
extern void transition_fixed_packets_append_003BD4B8(void);
extern void gfx_queue_display_copy_003BD4B8(s32);
extern void gfx_put_draw_env_003BD4B8(void);
extern void queue_clear_packet_003BD4B8(s32);
extern void fade_to_black_003BD4B8(s32);
extern void level_transition_finish_003BD4B8(void);
/* Switches to level `level_requested`: runs the transition screen frame by frame until its step
   callback reports it is done, then finishes it. A negative level number skips the screen.
   Returns 1. */
s32 level_switch(void) {
    s32 finished;
    if (front_end_active_003BD4B8 == 0) autosave_request_003BD4B8(0, level_requested_003BD4B8);
    if (level_requested_003BD4B8 < 0) {
        level_switch_direct_003BD4B8();
        return 1;
    }
    finished = 0;
    level_load_003BD4B8();
    screen_load_ready_003BD4B8 = 0;
    screen_load_done_003BD4B8 = 0;
    for (;;) {
        packet_buffer_kick_003BD4B8();
        packet_buffer_swap_003BD4B8();
        gfx_queue_second_draw_env_003BD4B8();
        if (transition_alt_copy_003BD4B8 != 0) transition_fixed_packets_append_003BD4B8();
        else gfx_queue_display_copy_003BD4B8(1);
        gfx_put_draw_env_003BD4B8();
        queue_clear_packet_003BD4B8(0);
        if (finished != 0) break;
        reset_draw_queues_003BD4B8();
        update_all_pads_003BD4B8();
        finished = screen_step_frame_003BD4B8(screen_load_ready_003BD4B8);
        front_occlusion_mode_003BD4B8 = 0;
        occlusion_update_003BD4B8();
        screen_render_frame();
        memcard_update_003BD4B8();
        save_card_run_state_003BD4B8();
        packet_wait_flags_003BD4B8(1);
        sce_gs_sync_v(0);
        frame_counter_003BD4B8++;
        if (pending_cutscene_id_003BD4B8 == 0) screen_load_done_003BD4B8 = transition_load_step_003BD4B8() != 0;
        screen_load_ready_003BD4B8 = transition_load_progress_003BD4B8 >= 2;
    }
    packet_wait_flags_003BD4B8(1);
    sce_gs_sync_v(0);
    if (screen_fade_strength_003BD4B8 > 0.0f) fade_to_black_003BD4B8(2);
    level_transition_finish_003BD4B8();
    return 1;
}
/* localdecomp:end func_003BD4B8 */
