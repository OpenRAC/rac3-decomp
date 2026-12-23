#include "common.h"
#include "names/boot_elf.h"
#include "names/boot_elf/single/d_001d4bc4.h"
#include "names/variants/boot_elf/text/render/transition_draw_overlay.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 sce_gs_sync_v(s32);
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern s32 snd_Pump_short(void);
extern s32 level_switch(void);
extern s32 level_switch();
/* --- end of declarations from other files --- */

/* declarations of 3BB3B8.c's earlier functions (tools/port_from_us.py) */
extern s32 screen_request_code[];
typedef struct {
    char pad_0[0x74];
    s32 field_74;      
    s32 field_78;       
} TargetStruct_0037BA20;
extern TargetStruct_0037BA20 save_screen_request_block;
extern s32 screen_request_code[];
extern s8 level_save_picture_ids[1];
typedef struct { u8 pad[0xC]; u8 *buf[4]; } S_3B5CA0;
extern S_3B5CA0 save_screen_request_block_003BB538[];
extern u8 D_002D0040[];
extern void fill_words();
typedef struct { u32 a; u32 b; } E_3B5D10;
extern E_3B5D10 buffer_pool_slots_003BB5A8[1];
extern u8 front_end_active;
extern u8 buffer_pool_memory[];
extern void *buffer_pool_slots[];
extern u32 buffer_pool_slot_flags[];
extern s32 buffer_pool_size(s32);
extern void fill_words();
typedef struct { s32 id; s32 fl; } E_3B5F88;
typedef struct { u8 pad[4]; s16 f4; } S_3B5F88;
extern E_3B5F88 buffer_pool_slots_003BB820[1];
extern s32 buffer_pool_slot_flags_003BB820[2];
extern s32 buffer_pool_slot_flags_003B5F88b[2];
extern S_3B5F88 sound_stream_state_003BB820[];
extern void disc_read_cancel();
extern s32 buffer_pool_slots_003BB8E8[];
extern s32 buffer_pool_slot_flags_003BB8E8[];
extern f32 highlight_pulse_value;
extern s32 colour_lerp(f32, s32, s32);
extern s32 gui_element_set_colour_by_id(s32, s32);
extern f32 highlight_pulse_speed;
extern f32 highlight_pulse_value;
typedef struct { s32 f0; s32 f4; } E_3B61A0;
extern E_3B61A0 message_screen_text_ids[];
extern s32 level_fallback_name_text_id[];
extern char level_name_prefixed_format[];
extern char level_name_plain_format[];
extern s32 text_get();
extern void libc_sprintf();
extern u8 D_001D8CB0;
extern s32 transition_destination_level_id;
extern s32 transition_source_level_id;
extern void func_13BC30(s32, void *, unsigned long);
extern void callback_store_result();
extern void flush_cache_syscall();
extern s32 transition_sound_bank_count_003BBC00;
extern s32 transition_sound_bank_003BBC00[1];
extern s32 transition_bank_slot_map_003BBC00[1];
extern s32 transition_bank_handles_003BBC00[1];
extern void func_13CA20();
extern void func_13CA28();
extern void snd_Pump_003BBC00();
extern void snd_queue_command_11(s32, s32, s32, s32, s32, s32, void *, long);
extern void sound_store_result();
extern int transition_sound_bank_count_003BBCA8;
extern int transition_bank_slot_map[];
extern int transition_bank_handles[];
extern void snd_queue_command_1b(int, int, int);
extern void func_0013CA20(void);
extern void snd_queue_command_06(s32);
extern void func_0013CA28(void);
extern s32 snd_Pump(void);
extern void snd_queue_command_08(void);
extern u32 transition_sound_bank_count;
extern s32 transition_sound_unload_handles[];
extern s32 transition_load_started[];
typedef struct { u8 pad0[8]; s32 f8; u8 pad1[0x90]; s32 tbl[1]; } B_3B6F28;
extern B_3B6F28 *transition_data_header_003BC7C0[];
typedef struct { s32 a[1]; } A_3B6F28;
extern s32 transition_bank_slot_map_003BC7C0[2];
extern s32 transition_bank_handles_003BC7C0[2];
extern s32 transition_sound_bank_003BC7C0[2];
typedef struct { u8 pad[0xA4]; u32 fA4; } S_1A30B0_3B6F28;
extern S_1A30B0_3B6F28 sound_slots_base;
extern void sound_bank_load_blocking();
extern void flush_cache_syscall();
extern void snd_queue_command_08_short();
typedef struct { u8 p0[0xC]; s32 fC; } P_3B70A8;
extern P_3B70A8 *transition_data_header[];
extern s32 transition_message_block_table[];
extern void flush_cache_syscall();
extern unsigned long texture_queue_upload(s32);
typedef struct { s32 off; s32 sz; } E_3B71B8;
typedef struct { u8 pad0[0x68]; s32 f68; s32 f6C; u8 pad70[0x20]; s32 f90[0x44]; } S_225780_3B71B8;
typedef struct { u8 pad0[8]; s32 f8; u8 pad1[0x60]; s32 tbl[1]; } H_3B71B8;
typedef struct { u8 pad0[0xC]; s32 fC; s32 f10; u8 *f14; H_3B71B8 *f18; } S_227600_3B71B8;
extern S_225780_3B71B8 moby_display_holder_003BCA50;
extern S_227600_3B71B8 packet_buffer_info;
extern s32 packet_buffer_size;
extern void fill_words();
extern void moby_remove(s32 p);
typedef struct { u8 p0[0x44]; s16 n; u8 p1[0x15A]; void *slot[1]; } S_B7288;
typedef struct { u8 p0[0xC]; u8 c; u8 p1[0x3B]; s32 q[1]; } I_B7288;
typedef struct { u8 p0[0x24]; I_B7288 *in; } O_B7288;
extern S_B7288 moby_display_holder;
extern void view_matrices_update(void);
extern void anim_pose_slots_update(void);
extern void queue_frame_setup(void);
extern void draw_save_spinner_and_fade(void);
extern void gfx_queue_fs_aa_resolve(void);
extern s32 vu1_loaded_program;
extern void (*transition_render_callback)(void);

typedef struct { u8 p0[0x15C]; s32 f15C; s32 f160; s32 f164; } S_142430_3B7378;
extern S_142430_3B7378 memory_card_state_003BCC10;
extern s32 save_spinner_frames;
extern s32 screen_height;
extern s32 frame_counter_total;
extern f32 transition_fade_opacity;
extern void begin_dma_section(s32);
extern void packet_set_gs_register(s32, unsigned long);
extern long fx_tex0(s32);
extern void fx_screen_rect_textured(s32, s32, s32, s32, s32, s32, s32, s32, long, long);
extern void draw_rotated_quad(f32, f32, f32, f32, f32, s32, s32, long);
extern void dma_close_draw_section(void);
extern void fill_screen_rgba(s32, s32, s32, s32);
/* localdecomp:start func_003BCC10 */
__asm__(".extern D_001D8CF0, 4");
/* Draws the screen overlay: a spinning icon while the memory card is busy (state 15 or 16) and
   for 25 frames after, then a black fade of strength `transition_fade_opacity`. */
void draw_save_spinner_and_fade(void) {
    f32 rotation, y, size;
    if ((memory_card_state_003BCC10.f15C == 15 || memory_card_state_003BCC10.f15C == 16) ||
        memory_card_state_003BCC10.f164 == 15 || save_spinner_frames != 0) {
        size = 272.0f;
        begin_dma_section(1);
        packet_set_gs_register(0x42, 0x8000000044UL);
        packet_set_gs_register(0x47, 0x3004B);
        fx_screen_rect_textured(0x2C, screen_height - 96, 64, 64, 0, 0, 64, 64, 0x80808080UL, fx_tex0(3));
        rotation = (f32)(frame_counter_total % 55) * -6.2831855f / 55.0f;
        y = (f32)((screen_height - 64) << 4);
        draw_rotated_quad(1216.0f, y, size, size, rotation, 64, 64, fx_tex0(4));
        dma_close_draw_section();
        if ((memory_card_state_003BCC10.f15C == 15 || memory_card_state_003BCC10.f15C == 16) ||
            memory_card_state_003BCC10.f164 == 15) {
            save_spinner_frames = 25;
        } else {
            save_spinner_frames--;
        }
    }
    packet_set_gs_register(0x42, 0x8000000044UL);
    fill_screen_rgba(0, 0, 0, (s32)(transition_fade_opacity * 128.0f));
}
/* localdecomp:end func_003BCC10 */

/* localdecomp:start func_003BCE00 */
typedef struct { u8 pad[0x22]; u16 f22; } S_16C580c;
extern S_16C580c D_16C580_003BCE00;
__asm__(".extern D_001D8CB8, 4");
__asm__(".extern D_001D8CD4, 4");
__asm__(".extern D_001D8CBC, 4");
extern s32 (*transition_step_callback)();
extern s32 transition_scene_flags;
extern void (*transition_event_callback)(s32);
extern s32 game_mode;
extern s32 level_frame_counter;
extern void moby_update_all();
extern void particle_update_all();
/* Runs one frame of the transition: calls its step callback with a, updates animated objects as
   the scene flags ask, calls its event callback and counts the frame. Returns the step
   callback's result. */
s32 screen_step_frame(s32 load_done) {
    s32 done;
    game_mode = 6;
    D_16C580_003BCE00.f22++;
    done = transition_step_callback(load_done);
    if (transition_scene_flags & 4) { moby_update_all(); }
    if (transition_scene_flags & 0x10) { particle_update_all(); }
    if (transition_event_callback != 0) { transition_event_callback(load_done); }
    level_frame_counter++;
    return done;
}
/* localdecomp:end func_003BCE00 */

/* localdecomp:start func_003BCEB0 */
__asm__(".extern D_001D8CD4, 4");
extern s32 frame_blur_request_flags;
extern s32 depth_blur_requested;
extern s32 draw_callback_early_count;
extern s32 moby_draw_callback_count;
extern s32 moby_effect_callback_count;
extern s32 gs_buffer_addresses[];
extern u8 D_00100AE0[];
extern u8 tfrag_visible_list[];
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
/* The default render callback: draws the transition scene's parts as its flags (`transition_scene_flags`)
   select, plus the optional extra passes. */
void screen_render_default(void) {
    frame_blur_request_flags = 0;
    view_projection_setup();
    view_matrices_update();
    if (transition_scene_flags & 1) screen_draw_sky();
    if (transition_scene_flags & 2) {
        tfrag_draw();
        packet_add_irq_tag(0x2010000);
    }
    if (draw_callback_early_count) {
        packet_add_test_alpha_tex1();
        begin_dma_section(1);
        front_early_draw_callbacks_run();
        dma_close_draw_section();
        packet_add_test_alpha();
    }
    if (transition_scene_flags & 0xC) {
        moby_draw_all();
        packet_add_irq_tag(0x2080000);
    }
    begin_dma_section(1);
    if (moby_draw_callback_count) front_draw_callbacks_run();
    packet_add_test_alpha_tex1();
    packet_set_gs_register(8, 5);
    packet_set_gs_register(0x47, 0x53001);
    flush_cache_syscall(0);
    particle_draw_all();
    *(volatile s32 *)&vu1_loaded_program = 9;
    packet_set_gs_register(0x47, 0x5360B);
    vif0_send_chain(D_00100AE0);
    flush_cache_syscall(0);
    if (transition_scene_flags & 2) {
        packet_wait_flags(2);
        tfrag_lights_apply(tfrag_visible_list);
        patch_tfrag_gifs();
    }
    if (transition_scene_flags & 0xC) {
        packet_wait_flags(0x10);
        patch_moby_gifs();
    }
    dma_close_draw_section();
    if (moby_effect_callback_count) {
        begin_dma_section(1);
        packet_set_gs_register(0x4E, (gs_buffer_addresses[2] >> 13) | 0x31000000 | 0x100000000UL);
        packet_add_test_alpha_tex1();
        front_draw_callbacks2_run();
        packet_set_gs_register(0x4E, 0x31000000 | (gs_buffer_addresses[2] >> 13));
        dma_close_draw_section();
    }
    fog_apply(0);
    if (frame_blur_request_flags) {
        glow_draw_blur(0);
        glow_draw_composite();
    }
    if (depth_blur_requested) {
        depth_blur_draw(0);
        depth_blur_requested = 0;
    }
}
/* localdecomp:end func_003BCEB0 */

extern void sky_draw_begin(void);
extern void sky_draw_shells(void);
extern void do_gif_paging(void);
extern void packet_set_gs_register(s32, unsigned long);
extern s32 depth_buffer_address[];
/* localdecomp:start func_003BD108 */
/* Calls three scene drawing functions, then sets two GS registers; used when scene flag bit 0 is
   set. */
void screen_draw_sky(void) {
    sky_draw_begin();
    sky_draw_shells();
    do_gif_paging();
    packet_set_gs_register(0x47, 0x5360B);
    packet_set_gs_register(0x4E, (depth_buffer_address[0] >> 13) | 0x1000000);
}
/* localdecomp:end func_003BD108 */

/* `level_switch_direct` (PAL, boot_elf). Based on the US draft of rac3-uya-decomp func_003BD088,
   commit 13cf5c5, names moved to PAL addresses where known. Matches with the source
   file's own flags; the only PAL difference from the US draft was the argument of
   `fade_to_black` (5 here, 6 in the US). */


/* localdecomp:start func_003BD160 */
typedef struct { u8 p0[0x18]; s16 f18; u8 p1A[0x142]; s32 f15C; s32 f160; s32 f164; u8 p168[0x14]; s32 f17C; } MemcardState;
typedef struct { u8 p0[7]; u8 f7; u8 p8[8]; } S_1CCFD0_3B78C8;
typedef struct { u8 p0[0x10]; u32 f10; } S_2276C0_3B78C8;
typedef struct { u8 p0[0x90]; s32 f90[6]; } S_1A30B0_3B78C8;
extern s32 game_mode;
extern s32 sound_def_table;
extern s32 save_screen_flags;
extern s32 level_current;
extern s32 level_pending;
extern u8 occlusion_mask[];
extern S_2276C0_3B78C8 D_00227640;
extern S_1A30B0_3B78C8 sound_slots_base_short;
extern MemcardState memory_card_state;
extern S_1CCFD0_3B78C8 sound_stream_state_short;
extern void fill_words();
extern void anim_pose_slots_clear();
extern void flush_cache_syscall();
extern void snd_queue_command_50(s32, s32, s32, s32, s32);
extern void func_13CA28(void);
extern void sound_reset(void);
extern void stream_stop_all(void);
extern void snd_queue_command_06_short(s32);
extern void snd_queue_command_08_short(void);
extern void memcard_update(void);
extern void save_card_run_state(void);
extern s32 CdSetReadCallback(s32);
extern void disc_read_update(s32);
extern void fade_to_black(s32);
extern void hud_archive_load_start(void);
extern void snd_CheckLoadInProgress(s32);
extern void remove_packet_dma_handlers(void);
/* Shuts the current scene down when there is no next level: stops and unloads the sound banks,
   waits for the memory card to go idle, and reloads the data at the top of memory through
   `hud_archive_load_start`. */
void level_switch_direct(void) {
    s32 slot;
    fill_words(occlusion_mask, -1, 0x80);
    D_00227640.f10 |= 0x80000000;
    game_mode = 6;
    anim_pose_slots_clear();
    flush_cache_syscall(0);
    snd_queue_command_50(2, 0, 0, 0, 0);
    func_13CA28();
    snd_Pump_short();
    sound_reset();
    stream_stop_all();
    sound_stream_state_short.f7 = 1;
    for (slot = 0; slot < 6; slot++) {
        if (sound_slots_base_short.f90[slot] != 0) {
            snd_queue_command_06_short(sound_slots_base_short.f90[slot]);
            snd_queue_command_08_short();
            sound_def_table = 0;
            sound_slots_base_short.f90[slot] = 0;
        }
    }
    while (memory_card_state.f15C >= 3 || memory_card_state.f164 >= 0) {
        memcard_update();
        save_card_run_state();
    }
    if (memory_card_state.f17C != 0) memory_card_state.f17C = 0;
    if (memory_card_state.f18 >= 0) memory_card_state.f18 = -1;
    save_screen_flags &= ~0x200;
    CdSetReadCallback(0);
    sound_stream_state_short.f7 = 0;
    disc_read_update(1);
    do {} while (((s32 (*)(void))snd_Pump_short)());
    sound_stream_state_short.f7 = 1;
    fade_to_black(5);
    level_current = level_pending;
    hud_archive_load_start();
    snd_CheckLoadInProgress(0);
    sound_stream_state_short.f7 = 0;
    remove_packet_dma_handlers();
}
/* localdecomp:end func_003BD160 */

/* localdecomp:start func_003BD338 */
extern u8 level_1_visited;
s32 play_movie(s32);                         /* extern */
extern s32 level_pending;
typedef struct { u8 pad0[0x7]; s8 f7; } S_001CCFD0_003B7AA0_003B7AA0;
extern S_001CCFD0_003B7AA0_003B7AA0 sound_stream_state[];

/* On entering level 1, unless `level_1_visited` is set, calls `play_movie` with 1 to 6 in turn until
   one returns nonzero, probably to play an opening scene. */
void level_play_intro_movies(void) {
    if (level_pending == 1) {
        if (level_1_visited == 0) {
            sound_stream_state->f7 = 0;
            if ((play_movie(1) == 0) && (play_movie(2) == 0) && (play_movie(3) == 0) && (play_movie(4) == 0) && (play_movie(5) == 0)) {
                play_movie(6);
            }
            sound_stream_state->f7 = 1;
        }
    }
}
/* localdecomp:end func_003BD338 */

/* localdecomp:start func_003BD3E8 */
/* `level_load`: scene/mode switch, the boot_elf twin of frontbin func_003BD030.
   `transition_load_started_003BD3E8`: the file declares `transition_load_started` as an array (s32 []), which gives
   13 differences here; the scalar needs its own name. */
#include "vu0.h"
typedef struct { s16 from, to; s32 row, arg0, arg1; } LevelTransitionRule;
typedef struct {
    s32 value;
    void (*init)(s32, s32);
    s32 (*step)();
    void (*event)(s32);
    void (*render)(void);
    void (*finish)(void);
} LevelTransitionCallbacks;
typedef struct {
    u8 pad0[0x20]; s16 mode; s16 index;
    u8 pad24[8]; s16 zero; s16 value;
    u8 pad30[0x34]; s32 slot;
} State_003BD3E8;
typedef struct {
    u8 p0[0x228]; f32 f228; f32 f22C; u8 p230[8]; f32 f238; f32 f23C;
    u8 p240[0x10]; s32 f250; s32 f254; s32 f258;
} RenderViewState;
extern u8 occlusion_mask[];
extern S_2276C0_3B78C8 D_00227640;
extern s32 game_mode;
extern S_001CCFD0_003B7AA0_003B7AA0 sound_stream_state[];
extern S_1A30B0_3B78C8 sound_slots_base_short;
extern s32 sound_def_table;
extern s32 level_current;
extern s32 level_pending;
extern State_003BD3E8 D_16C580;
extern s32 pending_cutscene_id;
extern s32 transition_source_level_id, transition_destination_level_id;
extern LevelTransitionRule level_transition_rules[];
extern s32 transition_first_arg, transition_second_arg;
extern LevelTransitionCallbacks level_transition_types[];
extern void (*transition_init_callback)(s32, s32);
extern s32 (*transition_step_callback)();
extern void (*transition_event_callback)(s32);
extern void (*transition_render_callback)(void);
extern void (*transition_finish_callback)(void);
extern RenderViewState render_view_state;
extern u8 fog_color_r, fog_color_g, fog_color_b;
extern f32 fog_near_distance, fog_far_distance, fog_near_intensity, fog_far_intensity;
extern vu0_v4 D_00222650;
extern s32 transition_load_started_003BD3E8;
extern s32 transition_load_progress;
extern u8 level_toc_buffer[];
extern void fill_words();
extern void anim_pose_slots_clear(void);
extern void flush_cache_syscall(s32);
extern void snd_queue_command_50(s32, s32, s32, s32, s32);
extern void func_13CA28(void);
extern s32 snd_Pump_short(void);
extern void sound_reset(void);
extern void stream_stop_all(void);
extern void snd_queue_command_06_short(s32);
extern void snd_queue_command_08_short(void);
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
/* Starts a level transition: stops and unloads sound, picks the transition type for the (from,
   to) level pair from the rule table, installs its callbacks, resets fog and view defaults,
   loads the destination's table of contents and calls the type's init callback. Returns 1. */
s32 level_load(void) {
    LevelTransitionRule *rule;
    LevelTransitionCallbacks *callbacks;
    RenderViewState *view;
    s32 slot, from, to, type;

    fill_words(occlusion_mask, -1, 0x80);
    game_mode = 6;
    D_00227640.f10 |= 0x80000000;
    anim_pose_slots_clear();
    flush_cache_syscall(0);
    snd_queue_command_50(2, 0, 0, 0, 0);
    func_13CA28();
    snd_Pump_short();
    sound_reset();
    stream_stop_all();
    sound_stream_state[0].f7 = 1;
    for (slot = 0; slot < 6; slot++) {
        if (sound_slots_base_short.f90[slot] != 0) {
            snd_queue_command_06_short(sound_slots_base_short.f90[slot]);
            snd_queue_command_08_short();
            sound_def_table = 0;
            sound_slots_base_short.f90[slot] = 0;
        }
    }
    from = level_current;
    to = level_pending;
    D_16C580.mode = 2;
    D_16C580.value = -1;
    D_16C580.index = -1;
    D_16C580.zero = 0;
    D_16C580.slot = -1;
    pending_cutscene_id = 0;
    transition_source_level_id = from;
    transition_destination_level_id = to;
    rule = level_transition_rules;
    slot = 0;
    do {
        if (rule->from == -1 && rule->to == to) break;
        if (rule->from == from && (rule->to == -1 || rule->to == to)) break;
        slot++;
        rule++;
    } while (slot < 51);
    type = 8;
    transition_second_arg = 0;
    transition_first_arg = 0;
    if (slot < 51) {
        transition_second_arg = rule->arg1;
        transition_first_arg = rule->arg0;
        type = rule->row;
    }
    callbacks = &level_transition_types[type];
    transition_render_callback = screen_render_default;
    transition_init_callback = 0;
    transition_step_callback = 0;
    transition_event_callback = 0;
    transition_finish_callback = 0;
    if (callbacks->init) transition_init_callback = callbacks->init;
    if (callbacks->step) transition_step_callback = callbacks->step;
    if (callbacks->event) transition_event_callback = callbacks->event;
    if (callbacks->render) transition_render_callback = callbacks->render;
    if (callbacks->finish) transition_finish_callback = callbacks->finish;
    view = &render_view_state;
    view->f258 = 16;
    view->f250 = 0;
    view->f254 = 0;
    view->f228 = 0;
    view->f22C = 524288.0f;
    view->f238 = 255.0f;
    view->f23C = 128.0f;
    {
        s32 value = callbacks->value;
        D_16C580.value = value;
    }
    fog_color_r = view->f250;
    fog_color_g = view->f254;
    fog_color_b = view->f258;
    fog_near_distance = view->f228;
    fog_far_distance = view->f22C;
    fog_near_intensity = view->f238;
    fog_far_intensity = view->f23C;
    gfx_set_fill_color(0, 0, 0);
    D_00227640.f10 |= 0x80000000;
    qzero(&D_00222650);
    D_00222650.z = -1.0f;
    transition_load_started_003BD3E8 = 1;
    level_current = level_pending;
    transition_load_progress = 0;
    func_13D310(level_pending, level_toc_buffer);
    queue_level_change_cutscene();
    level_play_intro_movies();
    if (transition_init_callback) transition_init_callback(transition_first_arg, transition_second_arg);
    return 1;
}
/* localdecomp:end func_003BD3E8 */

/* localdecomp:start func_003BD748 */
typedef struct { u8 p0[0x15C]; s32 f15C; s32 f160; s32 f164; } S_142430_3B7EB0;
typedef struct { u8 p0[7]; u8 f7; } S_1CCFD0_3B7EB0;
__asm__(".extern D_001D8CD1, 1");
__asm__(".extern D_001DA1F0, 4");
__asm__(".extern D_001D8CC4, 4");
extern u8 transition_loader_done;
extern s32 transition_sound_bank;
extern void (*transition_finish_callback)(void);
extern S_142430_3B7EB0 memory_card_state_003BD748;
extern S_1CCFD0_3B7EB0 sound_stream_state_003BD748;
extern void flush_cache_syscall();
extern void memcard_update(void);
extern void save_card_run_state(void);
extern s32 transition_load_step(void);
extern void snd_queue_command_06_short(s32);
extern void snd_queue_command_08_short(void);
extern void remove_packet_dma_handlers(void);
extern void reset_draw_queues(void);
/* Ends a level transition: waits for loading and the memory card to finish, unloads the first
   sound bank, removes the interrupt handlers and calls the transition's finish callback. */
void level_transition_finish(void) {
    s32 loaded;
    *(s32 *)0x1D4B4C = 0;
    if (transition_loader_done == 0) {
        do {
            flush_cache_syscall(0);
            sce_gs_sync_v(0);
            memcard_update();
            save_card_run_state();
            loaded = transition_loader_done = transition_load_step() != 0;
        } while (loaded == 0);
    }
    while (memory_card_state_003BD748.f15C != 2 || memory_card_state_003BD748.f164 >= 0) {
        flush_cache_syscall(0);
        sce_gs_sync_v(0);
        memcard_update();
        save_card_run_state();
    }
    if (transition_sound_bank != 0) snd_queue_command_06_short(transition_sound_bank);
    do {} while (snd_Pump_short());
    snd_queue_command_08_short();
    CdSetReadCallback(0);
    ((s32 (*)(s32))snd_CheckLoadInProgress)(0);
    ((s32 (*)(s32))snd_CheckLoadInProgress)(0);
    { S_1CCFD0_3B7EB0 *c = &sound_stream_state_003BD748; c->f7 = 0; }
    remove_packet_dma_handlers();
    if (transition_finish_callback != 0) transition_finish_callback();
    reset_draw_queues();
}
/* localdecomp:end func_003BD748 */

/* localdecomp:start func_003BD870 */
__asm__(".extern D_001D8CD0, 1");
__asm__(".extern D_001D8CD1, 1");
__asm__(".extern D_001D9D54, 4");
__asm__(".extern D_001D8CF4, 1");
__asm__(".extern D_001D8CF0, 4");
extern u8 front_end_active;
extern s32 level_pending;
extern u8 transition_assets_ready;
extern u8 transition_loader_done;
extern s32 occlusion_update_mode;
extern s32 frame_counter_total;
extern s32 pending_cutscene_id;
extern s32 transition_load_progress;
extern u8 transition_alt_copy;
extern f32 transition_fade_opacity;
extern void autosave_request(s32, s32);
extern void level_switch_direct_003BD870(void);
extern s32 level_load(void);
extern void reset_draw_queues(void);
extern void update_all_pads(void);
extern s32 screen_step_frame(s32);
extern void occlusion_update(void);
extern void screen_render_frame(void);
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
/* Runs a whole level transition: begins it, then draws and updates frame by frame until the step
   callback reports done, fades out and ends it. If the destination level is negative it only
   shuts down. Returns 1. */
s32 level_switch(void) {
    s32 done;
    if (front_end_active == 0) autosave_request(0, level_pending);
    if (level_pending < 0) {
        level_switch_direct_003BD870();
        return 1;
    }
    done = 0;
    level_load();
    transition_assets_ready = 0;
    transition_loader_done = 0;
    for (;;) {
        packet_buffer_kick();
        packet_buffer_swap();
        gfx_queue_second_draw_env();
        if (transition_alt_copy != 0) transition_fixed_packets_append();
        else gfx_queue_display_copy(1);
        gfx_put_draw_env();
        queue_clear_packet(0);
        if (done != 0) break;
        reset_draw_queues();
        update_all_pads();
        done = screen_step_frame(transition_assets_ready);
        occlusion_update_mode = 0;
        occlusion_update();
        screen_render_frame();
        memcard_update();
        save_card_run_state();
        packet_wait_flags(1);
        sce_gs_sync_v(0);
        frame_counter_total++;
        if (pending_cutscene_id == 0) transition_loader_done = transition_load_step() != 0;
        transition_assets_ready = transition_load_progress >= 2;
    }
    packet_wait_flags(1);
    sce_gs_sync_v(0);
    if (transition_fade_opacity > 0.0f) fade_to_black(2);
    level_transition_finish();
    return 1;
}
/* localdecomp:end func_003BD870 */
