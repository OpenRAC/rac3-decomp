#include "common.h"
#include "version.h"
#include "names/boot_elf.h"
#include "names/boot_elf/single/d_001d4bc4.h"
#include "names/variants/boot_elf/text/render/transition_draw_overlay.h"
#include "structs/globals_save.h"
#include "structs/globals_system.h"
#include "structs/globals_ui.h"
#include "structs/moby.h"
#include "structs/render_types.h"
#include "structs/collision_types.h"
#include "structs/system_types.h"
#include "structs/ui_types.h"
#include "structs/globals_render.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 sce_gs_sync_v(s32);
extern s32 snd_Pump(void);
extern s32 level_switch(void);
/* --- end of declarations from other files --- */

/* declarations of 3BB3B8.c's earlier functions (tools/port_from_us.py) */
extern void fill_words();
extern u8 front_end_active;
extern s32 transition_destination_level_id;
extern s32 transition_source_level_id;
extern void flush_cache_syscall();
extern void func_13CA28();
extern void snd_queue_command_08();
extern void view_matrices_update(void);
extern void draw_save_spinner_and_fade(void);
extern s32 vu1_loaded_program;
extern void (*transition_render_callback)(void);

extern struct MemoryCardState memory_card_state_003BCC10;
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
    if ((memory_card_state_003BCC10.state == 15 || memory_card_state_003BCC10.state == 16) ||
        memory_card_state_003BCC10.timer == 15 || save_spinner_frames != 0) {
        size = 272.0f;
        begin_dma_section(1);
        packet_set_gs_register(0x42, 0x8000000044UL);
        packet_set_gs_register(0x47, 0x3004B);
        fx_screen_rect_textured(0x2C, screen_height - 96, 64, 64, 0, 0, 64, 64, 0x80808080UL, fx_tex0(3));
        rotation = (f32)(frame_counter_total % 55) * -6.2831855f / 55.0f;
        y = (f32)((screen_height - 64) << 4);
        draw_rotated_quad(1216.0f, y, size, size, rotation, 64, 64, fx_tex0(4));
        dma_close_draw_section();
        if ((memory_card_state_003BCC10.state == 15 || memory_card_state_003BCC10.state == 16) ||
            memory_card_state_003BCC10.timer == 15) {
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
extern DrawSaveSpinnerAndFadeView D_16C580_003BCE00;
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
    D_16C580_003BCE00.counter++;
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
extern void screen_draw_sky();
extern void view_projection_setup();
extern void view_matrices_update();
extern void tfrag_draw();
extern void packet_add_irq_tag(s32);
extern void packet_add_test_alpha_tex1();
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

/* The argument of `fade_to_black` is 6 in NTSC-U. */


/* localdecomp:start func_003BD160 */
typedef struct {
    /* 0x00 */ u8 unk_00[0x90];
    /* 0x90 */ s32 unk_90[6];
} S_1A30B0_3B78C8;
extern s32 sound_def_table;
extern s32 save_screen_flags;
extern s32 level_current;
extern s32 level_pending;
extern u8 occlusion_mask[];
extern TransitionDrawOverlayView D_00227640;
extern S_1A30B0_3B78C8 sound_slots_base;
extern struct MemoryCardState memory_card_state;
extern LevelSwitchDirectView sound_stream_state_short;
extern void anim_pose_slots_clear();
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
/* Shuts the current scene down when there is no next level: stops and unloads the sound banks,
   waits for the memory card to go idle, and reloads the data at the top of memory through
   `hud_archive_load_start`. */
void level_switch_direct(void) {
    s32 slot;
    fill_words(occlusion_mask, -1, 0x80);
    D_00227640.unk_10 |= 0x80000000;
    game_mode = 6;
    anim_pose_slots_clear();
    flush_cache_syscall(0);
    snd_queue_command_50(2, 0, 0, 0, 0);
    func_13CA28();
    snd_Pump();
    sound_reset();
    stream_stop_all();
    sound_stream_state_short.unk_07 = 1;
    for (slot = 0; slot < 6; slot++) {
        if (sound_slots_base.unk_90[slot] != 0) {
            snd_queue_command_06(sound_slots_base.unk_90[slot]);
            snd_queue_command_08();
            sound_def_table = 0;
            sound_slots_base.unk_90[slot] = 0;
        }
    }
    while (memory_card_state.state >= 3 || memory_card_state.timer >= 0) {
        memcard_update();
        save_card_run_state();
    }
    if (memory_card_state.unk_17C != 0) memory_card_state.unk_17C = 0;
    if (memory_card_state.save_slot >= 0) memory_card_state.save_slot = -1;
    save_screen_flags &= ~0x200;
    CdSetReadCallback(0);
    sound_stream_state_short.unk_07 = 0;
    disc_read_update(1);
    do {} while (((s32 (*)(void))snd_Pump)());
    sound_stream_state_short.unk_07 = 1;
    fade_to_black(5);
    level_current = level_pending;
    hud_archive_load_start();
    snd_CheckLoadInProgress(0);
    sound_stream_state_short.unk_07 = 0;
    remove_packet_dma_handlers();
}
/* localdecomp:end func_003BD160 */

/* localdecomp:start func_003BD338 */
extern u8 level_1_visited;
s32 play_movie(s32);                         /* extern */
extern QueueUnseenTransitionCutsceneView sound_stream_state[];

/* On entering level 1, unless `level_1_visited` is set, calls `play_movie` with 1 to 6 in turn until
   one returns nonzero, probably to play an opening scene. */
void level_play_intro_movies(void) {
    if (level_pending == 1) {
        if (level_1_visited == 0) {
            sound_stream_state->unk_07 = 0;
            if ((play_movie(1) == 0) && (play_movie(2) == 0) && (play_movie(3) == 0) && (play_movie(4) == 0) && (play_movie(5) == 0)) {
                play_movie(6);
            }
            sound_stream_state->unk_07 = 1;
        }
    }
}
/* localdecomp:end func_003BD338 */

/* localdecomp:start func_003BD3E8 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ s16 from;
    /* 0x02 */ s16 to;
    /* 0x04 */ s32 row;
    /* 0x08 */ s32 arg0;
    /* 0x0C */ s32 arg1;
} LevelTransitionRule;
extern TransitionDrawOverlayState D_16C580;
extern s32 pending_cutscene_id;
extern s32 transition_source_level_id, transition_destination_level_id;
extern LevelTransitionRule level_transition_rules[];
extern s32 transition_first_arg, transition_second_arg;
extern LevelTransitionCallbacks level_transition_types[];
extern void (*transition_init_callback)(s32, s32);
extern void (*transition_finish_callback)(void);
extern struct RenderViewState render_view_state;
extern u8 fog_color_r, fog_color_g, fog_color_b;
extern f32 fog_near_distance, fog_far_distance, fog_near_intensity, fog_far_intensity;
extern vu0_v4 D_00222650;
extern s32 transition_load_started;
extern s32 transition_load_progress;
extern u8 level_toc_buffer[];
extern void anim_pose_slots_clear(void);
extern void screen_render_default(void);
extern void gfx_set_fill_color(s32, s32, s32);
extern void load_level_toc(s32, u8 *);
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
/*
 * Starts a level transition: stops and unloads sound, picks the transition type for the (from, to)
 * level pair from the rule table, installs its callbacks, resets fog and view defaults, loads the
 * destination's table of contents and calls the type's init callback. Returns 1.
 */
s32 level_load(void) {
    LevelTransitionRule *rule;
    LevelTransitionCallbacks *callbacks;
    struct RenderViewState *view;
    s32 slot, from, to, type;

    fill_words(occlusion_mask, -1, 0x80);
    game_mode = 6;
    D_00227640.unk_10 |= 0x80000000;
    anim_pose_slots_clear();
    flush_cache_syscall(0);
    snd_queue_command_50(2, 0, 0, 0, 0);
    func_13CA28();
    snd_Pump();
    sound_reset();
    stream_stop_all();
    sound_stream_state[0].unk_07 = 1;
    for (slot = 0; slot < 6; slot++) {
        if (sound_slots_base.unk_90[slot] != 0) {
            snd_queue_command_06(sound_slots_base.unk_90[slot]);
            snd_queue_command_08();
            sound_def_table = 0;
            sound_slots_base.unk_90[slot] = 0;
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
    view->unk_258 = 16;
    view->unk_250 = 0;
    view->unk_254 = 0;
    view->fog_near_dist = 0;
    view->fog_far_dist = 524288.0f;
    view->fog_near_int = 255.0f;
    view->fog_far_int = 128.0f;
    {
        s32 value = callbacks->value;
        D_16C580.value = value;
    }
    fog_color_r = view->unk_250;
    fog_color_g = view->unk_254;
    fog_color_b = view->unk_258;
    fog_near_distance = view->fog_near_dist;
    fog_far_distance = view->fog_far_dist;
    fog_near_intensity = view->fog_near_int;
    fog_far_intensity = view->fog_far_int;
    gfx_set_fill_color(0, 0, 0);
    D_00227640.unk_10 |= 0x80000000;
    qzero(&D_00222650);
    D_00222650.z = -1.0f;
    transition_load_started = 1;
    level_current = level_pending;
    transition_load_progress = 0;
    load_level_toc(level_pending, level_toc_buffer);
    queue_level_change_cutscene();
    level_play_intro_movies();
    if (transition_init_callback) transition_init_callback(transition_first_arg, transition_second_arg);
    return 1;
}
/* localdecomp:end func_003BD3E8 */

/* localdecomp:start func_003BD748 */
typedef struct {
    /* 0x00 */ u8 unk_00[7];
    /* 0x07 */ u8 suspended;
} S_1CCFD0_3B7EB0;
__asm__(".extern D_001D8CD1, 1");
__asm__(".extern D_001DA1F0, 4");
__asm__(".extern D_001D8CC4, 4");
extern u8 transition_loader_done;
extern s32 transition_sound_bank;
extern struct MemoryCardState memory_card_state_003BD748;
extern S_1CCFD0_3B7EB0 sound_stream_state_003BD748;
extern s32 transition_load_step(void);
extern void reset_draw_queues(void);
/* Ends a level transition: waits for loading and the memory card to finish, unloads the first
   sound bank, removes the interrupt handlers and calls the transition's finish callback. */
void level_transition_finish(void) {
    s32 loaded;
    *(s32 *)CORE_ADDRESS(0x1D4B4C) = 0;
    if (transition_loader_done == 0) {
        do {
            flush_cache_syscall(0);
            sce_gs_sync_v(0);
            memcard_update();
            save_card_run_state();
            loaded = transition_loader_done = transition_load_step() != 0;
        } while (loaded == 0);
    }
    while (memory_card_state_003BD748.state != 2 || memory_card_state_003BD748.timer >= 0) {
        flush_cache_syscall(0);
        sce_gs_sync_v(0);
        memcard_update();
        save_card_run_state();
    }
    if (transition_sound_bank != 0) snd_queue_command_06(transition_sound_bank);
    do {} while (snd_Pump());
    snd_queue_command_08();
    CdSetReadCallback(0);
    ((s32 (*)(s32))snd_CheckLoadInProgress)(0);
    ((s32 (*)(s32))snd_CheckLoadInProgress)(0);
    { S_1CCFD0_3B7EB0 *c = &sound_stream_state_003BD748; c->suspended = 0; }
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
extern u8 transition_assets_ready;
extern s32 occlusion_update_mode;
extern u8 transition_alt_copy;
extern void autosave_request(s32, s32);
extern void level_switch_direct_003BD870(void);
extern s32 level_load(void);
extern void update_all_pads(void);
extern s32 screen_step_frame(s32);
extern void occlusion_update(void);
extern void screen_render_frame(void);
extern void packet_buffer_kick(void);
extern void packet_buffer_swap(void);
extern void gfx_queue_second_draw_env(void);
extern void transition_fixed_packets_append(void);
extern void gfx_queue_display_copy(s32);
extern void gfx_put_draw_env(void);
extern void queue_clear_packet(s32);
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
