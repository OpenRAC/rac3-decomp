#include "common.h"
#include "names/boot_elf.h"
#include "names/boot_elf/single/d_001d4bc4.h"
#include "names/variants/boot_elf/text/movie/queue_unseen_transition_cutscene.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void queue_level_change_cutscene();
extern void transition_fixed_packets_append(void);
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
typedef struct { u8 pad[0x22]; u16 f22; } S_16C580c;
extern S_16C580c D_16C580_003BCE00;
extern s32 (*transition_step_callback)();
extern s32 transition_scene_flags;
extern void (*transition_event_callback)(s32);
extern s32 game_mode;
extern s32 level_frame_counter;
extern void moby_update_all();
extern void particle_update_all();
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
extern void sky_draw_begin(void);
extern void sky_draw_shells(void);
extern void do_gif_paging(void);
extern void packet_set_gs_register(s32, unsigned long);
extern s32 depth_buffer_address[];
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
extern u8 level_1_visited;
s32 play_movie_003BD338(s32);
extern s32 level_pending;
typedef struct { u8 pad0[0x7]; s8 f7; } S_001CCFD0_003B7AA0_003B7AA0;
extern S_001CCFD0_003B7AA0_003B7AA0 sound_stream_state[];
typedef struct { u8 p0[0x15C]; s32 f15C; s32 f160; s32 f164; } S_142430_3B7EB0;
typedef struct { u8 p0[7]; u8 f7; } S_1CCFD0_3B7EB0;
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
extern void level_switch_direct(void);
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
extern void gfx_queue_display_copy(s32);
extern void gfx_put_draw_env(void);
extern void queue_clear_packet(s32);
extern void fade_to_black(s32);
extern void level_transition_finish(void);
typedef int u128_3B8168 __attribute__((mode(TI)));
typedef struct { u8 p0[0x38]; s32 idx; u8 p1[0x28]; u8 *tab; } S_3B8168;
extern S_3B8168 moby_display_holder_003BDA00;
extern f32 render_view_fov_tangent[];
typedef struct { u8 p0[0x140]; u128_3B8168 q; u8 p1[0x10]; f32 m[3][4]; } D_3BDA00;
extern u8 view_matrices[];
extern void view_projection_setup();
extern void func_12FF40(f32 *);
extern void func_130088(f32 *, f32 *, f32);
extern void func_130130(f32 *, f32 *, f32);
extern void func_12FFE0(f32 *, f32 *, f32);
extern u8 engine_glow_sprite_position[];
extern s32 engine_glow_sprite_color[];
extern f32 engine_glow_sprite_size[];
extern f32 engine_glow_sprite_camera_offset[];
typedef int u128_3B8440 __attribute__((mode(TI)));
extern s32 engine_glow_sprite_position_003BDCF0[2];
extern f32 engine_glow_pulse_phase;
extern s32 engine_glow_sprite_color_003BDCF0;
extern f32 engine_glow_sprite_size_003BDCF0;
extern f32 engine_glow_sprite_camera_offset_003BDCF0;
extern void moby_point_position(void *, s32, void *);
extern void angle_add(f32, f32);
extern f32 fast_sin(f32);
extern void front_draw_callback_add(void (*)(), s32);
extern void scene_engine_glow_draw(void);
typedef int Q_3B8560 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3B8560;
typedef struct { u8 p0[0xC]; u8 c; } I_3B8560;
typedef struct {
    u8 p0[0x10];
    V4_3B8560 v10;
    u8 p20[0x4];
    I_3B8560 *f24;
    u8 p28[0xA];
    s16 f32;
    u8 p34[0xC];
    u8 f40, f41, f42, f43;
    f32 f44;
    u8 p48[0x19];
    u8 f61, f62;
    u8 p63[0x5];
    u8 *f68;
    u8 p6C[0x3E];
    s16 fAA;
} O_3B8560;
typedef struct { u8 p0[0x38]; s32 f38; u8 p3C[0x8]; s16 n; u8 p46[0x15A]; O_3B8560 *slot[1]; } S_3B8560;
extern S_3B8560 moby_display_holder_003BDE10;
extern void vec_scale(f32 *, void *, f32);
extern void moby_anim_keys();
extern void moby_update_bounds();
extern void scene_moby_add_engine_glow(u8 *);
extern void front_scene_load_set(s32);
extern void screen_sound_play(s32);
extern s32 scene_apply_camera_key(void);
extern void scene_update_mobys(void);
extern s32 scene_finished_count;
extern s32 scene_current_index[];
typedef struct { u8 pad0[0x34]; s32 f34; s32 f38; s32 f3C; s16 f40; } S_003B8700;
extern S_003B8700 moby_display_holder_003BDFB0[];
extern s32 scene_pool_skip_index;
extern s32 scene_pool_count;
extern s32 scene_pool_list[];
extern s8 scene_pool_used[];
extern s8 scene_pool_used_last[];
typedef struct { u8 pad[0x64]; s32 f64; } S_16C580_3B8840;
extern S_16C580_3B8840 D_16C580_003BE0F0;
extern u8 scene_pool_used_003BE0F0[1];
extern s32 scene_pool_list_003BE0F0[2];
extern s32 rand_below(s32);
extern void scene_pool_clear_used(void);
typedef struct { u8 pad[0x64]; s32 f64; s32 f68; } SceneLoadState;
extern SceneLoadState D_16C580;
extern void screen_scene_data_setup(s32);
extern void front_scene_load_set(s32);
extern void screen_scene_data_setup(s32);
extern void front_scene_load_set(s32);
extern void scene_update_mobys(void);
extern void moby_anim_keys();
extern s32 scene_current_index[];
extern s32 scene_frame_count[];
extern s32 scene_finished_count;
extern s32 transition_load_started[];
extern s32 transition_load_progress;
extern s32 D_001DA5C4[];
extern s32 D_001DA5C8[];
extern s32 D_001DA5CC;
extern f32 transition_fade_opacity;
extern f32 transition_fade_opacity;

/* localdecomp:start func_003BE3C8 */
extern u32 popup_seen_bits[];
extern s32 pending_cutscene_id;
extern s32 transition_source_level();
extern s32 transition_destination_level();
/* Queues a cutscene (probably) for a level change if the change matches and its seen bit is
   still clear. A level of -1 matches any. Returns 1 when it was queued. */
s32 queue_unseen_transition_cutscene(s32 from_level, s32 to_level, u32 cutscene) {
    u32 word;
    if (from_level == -1 || transition_source_level() == from_level) {
        if (to_level == -1 || transition_destination_level() == to_level) {
            word = cutscene >> 2;
            if (!(popup_seen_bits[word] & (1 << (cutscene & 0x1F)))) {
                pending_cutscene_id = cutscene;
                return 1;
            }
        }
    }
    return 0;
}
/* localdecomp:end func_003BE3C8 */

/* `queue_level_change_cutscene`: from the US C of func_003BE388 (rac3-uya-decomp, commit 13cf5c5), matched here with
   this file's flags.

   PAL fix: retail reads the flag byte with `lui $v0` + `lbu $v0, %lo(D_001D558C)($v0)`, i.e. the
   destination register is reused.  Under `@ps2as` that shape is the assembler's expansion of a
   `$gp`-relative access to a *sized* global (see ``save_screen_load_done_front_end`` / `D_001D5571_003B6AA8`), so the
   flag is read through a sized scalar alias of the same address.  As an unsized array gcc emits
   its own split form (`lui $v0` + `lbu $v1, %lo($v0)`), which was the only difference.

   The alias needs `D_001D558C_003BE478 = 0x001D558C;` in
   config/boot_elf/symbol_addrs_resolved.txt when this goes into src/boot_elf/text/3BE3C8.c
   (same shape as `D_001D5571_003B6AA8`).  The file's own `extern u8 D_001D558C[];` stays for
   the other blocks of the file. */

/* localdecomp:start func_003BE478 */
extern s32 queue_unseen_transition_cutscene_003BE478(s32, s32, s32);
extern u8 D_001D558C_003BE478;
/* Queues the cutscene that belongs to the current level change, taking the first matching rule.
   Id 0 queues nothing to play, so those rules only stop the later ones. */
void queue_level_change_cutscene(void) {
    if (queue_unseen_transition_cutscene_003BE478(0x1C, 8, 0)) return;
    if (queue_unseen_transition_cutscene_003BE478(8, 8, 0)) return;
    if (queue_unseen_transition_cutscene_003BE478(8, 0x1B, 0)) return;
    if (queue_unseen_transition_cutscene_003BE478(8, 0x1C, 0)) return;
    if (queue_unseen_transition_cutscene_003BE478(-1, 8, 0x11)) return;
    if (D_001D558C_003BE478 != 0) queue_unseen_transition_cutscene_003BE478(8, -1, 0x12);
}
/* localdecomp:end func_003BE478 */

/* localdecomp:start func_003BE520 */
void play_cutscene(s32);
void play_movie(s32);
extern s32 game_mode;
extern s32 pending_cutscene_id;
typedef struct { u8 pad0[0x7]; s8 f7; } S_001CCFD0_003B8C70_003B8C70;
extern S_001CCFD0_003B8C70_003B8C70 sound_stream_state_003BE520[];

/* Runs the pending cutscene, if any (ids 17 and 18 are handled), then returns to game mode 6 and
   clears the request. */
void play_queued_cutscene(void) {
    if (pending_cutscene_id != 0) {
        sound_stream_state_003BE520->f7 = 0;
        switch (pending_cutscene_id) {                       /* irregular */
        case 17:
            play_cutscene(0x11);
            break;
        case 18:
            play_movie(0x12);
            break;
        }
        sound_stream_state_003BE520->f7 = 1;
        game_mode = 6;
        pending_cutscene_id = 0;
    }
}
/* localdecomp:end func_003BE520 */

extern u8 transition_alt_copy;
/* localdecomp:start func_003BE5B0 */
/* Sets whether the transition screen's renderer also sends the fixed packets of `transition_fixed_packets_append`. */
void transition_fixed_packets_set_enabled(s32 enabled) {
    transition_alt_copy = enabled;
}
/* localdecomp:end func_003BE5B0 */

/* localdecomp:start func_003BE5B8 */
__asm__(".extern D_001D8D00, 4");
extern u32 *packet_write_ptr;
extern u8 gfx_display_copy_packet[];
extern u8 gfx_display_copy_trailer[];
extern s32 transition_copy_preamble;
/* Appends three DMA reference tags to the display list, each sending a prebuilt block straight
   to the GS path: 2 quadwords from `transition_copy_preamble`, 0x29 from `gfx_display_copy_packet` and 3 from `gfx_display_copy_trailer`. */
void transition_fixed_packets_append(void) {
    packet_write_ptr[0] = 0x30000002;
    packet_write_ptr[1] = (u32)&transition_copy_preamble;
    packet_write_ptr[2] = 0;
    packet_write_ptr[3] = 0x50000002;
    packet_write_ptr += 4;
    packet_write_ptr[0] = 0x30000029;
    packet_write_ptr[1] = (u32)gfx_display_copy_packet;
    packet_write_ptr[2] = 0;
    packet_write_ptr[3] = 0x50000029;
    packet_write_ptr += 4;
    packet_write_ptr[0] = 0x30000003;
    packet_write_ptr[1] = (u32)gfx_display_copy_trailer;
    packet_write_ptr[2] = 0;
    packet_write_ptr[3] = 0x50000003;
    packet_write_ptr += 4;
}
/* localdecomp:end func_003BE5B8 */

extern u8 transition_loader_done;
/* localdecomp:start func_003BE6B8 */
/* Returns the flag that is set once the background level load has completed. */
u8 level_load_is_done(void) {
    return transition_loader_done;
}
/* localdecomp:end func_003BE6B8 */

/* localdecomp:start func_003BE6C0 */
extern u32 moby_table_start;
extern u32 moby_dynamic_start;
/* Calls a function on every moby in the main moby array, then on every moby of the current
   scene. */
void scene_for_each_moby(void (*callback_fn)(u32)) {
    u32 moby;
    s32 i;
    for (moby = moby_table_start; moby != moby_dynamic_start; moby += 0x100) {
        callback_fn(moby);
    }
    for (i = 0; i < moby_display_holder.n; i++) {
        if (moby_display_holder.slot[i] != 0) {
            ((void (*)(void *))callback_fn)(moby_display_holder.slot[i]);
        }
    }
}
/* localdecomp:end func_003BE6C0 */

/* Candidate for `timed_screen_init` (boot_elf, PAL retail).
 *
 * Retail accesses the global at 0x001DA2C0 with the assembler's macro form
 * (`lui $at, %hi(...)` + `sw ..., %lo(...)($at)`), which under @ps2as is what a
 * *sized scalar* global gets.  The file's shared declaration is an unsized
 * array, which gcc splits itself (`lui $v1` + `sw ..., off($v1)`), so the
 * store uses the second name of the same address (the one retail's own
 * assembly uses for boot_elf) declared here as a scalar.
 */

/* localdecomp:start func_003BE770 */
extern void screen_chunk_load(s32, s32);
extern void fade_to_black(s32);
extern s32 D_1DA2C0;
/* Init callback of a timed screen: resets the level state and starts a 250-frame timer. Returns
   1. */
s32 timed_screen_init(void) {
    screen_chunk_load(0, 0);
    fade_to_black(5);
    D_1DA2C0 = 250;
    return 1;
}
/* localdecomp:end func_003BE770 */

/* US draft of `timed_screen_update` (rac3-uya-decomp `level_load_is_done`, commit 13cf5c5), names moved to PAL addresses
   where known. Not carried: differs: did not build, or built to other bytes, in PAL. */


/* localdecomp:start func_003BE7A8 */
extern s16 D_0016C5A2[];
extern s32 timer_tick(s32 *);
void screen_fade_update(s16, s32, s32, s32);
extern u8 D_001DA2C0_003BE7A8;

/* Step callback of the timed screen: counts the timer down and fades in and out over 12 frames.
   Returns 1 when the timer has run out. */
s32 timed_screen_update(void) {
    s32 done;

    done = timer_tick(&D_001DA2C0_003BE7A8) != 0;
    screen_fade_update(D_0016C5A2[0], 0xFA, 0xC, 0xC);
    return done;
}
/* localdecomp:end func_003BE7A8 */

/* localdecomp:start func_003BE7F8 */
/* Does nothing. */
s32 func_003BE7F8(void) {
}
/* localdecomp:end func_003BE7F8 */
