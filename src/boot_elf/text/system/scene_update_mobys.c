#include "common.h"
#include "names/boot_elf.h"
#include "names/boot_elf/single/d_001d4bc4.h"
#include "names/variants/boot_elf/text/system/scene_update_mobys.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 3BB3B8.c's earlier functions (tools/port_from_us.py) */
extern s32 screen_request_code[];
typedef struct {
    char pad_0[0x74];
    s32 field_74;      
    s32 field_78;       
} SaveScreenRequestBlock;
extern SaveScreenRequestBlock save_screen_request_block;
extern s32 screen_request_code[];
extern s8 level_save_picture_ids[1];
typedef struct { u8 pad[0xC]; u8 *buf[4]; } S_3B5CA0;
extern S_3B5CA0 save_screen_request_block_003BB538[];
extern u8 D_002D0040[];
extern void fill_words();
typedef struct { u32 a; u32 b; } BufferPoolSlot;
extern BufferPoolSlot buffer_pool_slots_003BB5A8[1];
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
typedef struct { s32 f0; s32 f4; } LevelTextIds;
extern LevelTextIds message_screen_text_ids[];
extern s32 level_fallback_name_text_id[];
extern char level_name_prefixed_format[];
extern char level_name_plain_format[];
extern s32 text_get();
extern s32 libc_sprintf();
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
extern s32 snd_Pump_003BBC00();
extern s32 snd_queue_command_11(s32, s32, s32, s32, s32, s32, void *, long);
extern void sound_store_result();
extern int transition_sound_bank_count_003BBCA8;
extern int transition_bank_slot_map[];
extern int transition_bank_handles[];
extern s32 snd_queue_command_1b(int, int, int);
extern void func_0013CA20(void);
extern s32 snd_queue_command_06(s32);
extern void func_0013CA28(void);
extern s32 snd_Pump(void);
extern s32 snd_queue_command_08(void);
extern u32 transition_sound_bank_count;
extern s32 transition_sound_unload_handles[];
extern s32 transition_load_started[];
typedef struct { u8 pad0[8]; s32 f8; u8 pad1[0x90]; s32 tbl[1]; } TransitionDataHeader;
extern TransitionDataHeader *transition_data_header_003BC7C0[];
typedef struct { s32 a[1]; } A_3B6F28;
extern s32 transition_bank_slot_map_003BC7C0[2];
extern s32 transition_bank_handles_003BC7C0[2];
extern s32 transition_sound_bank_003BC7C0[2];
typedef struct { u8 pad[0xA4]; u32 fA4; } S_1A30B0_3B6F28;
extern S_1A30B0_3B6F28 sound_slots_base;
extern void sound_bank_load_blocking();
extern void flush_cache_syscall();
extern s32 snd_queue_command_08_short();
typedef struct { u8 p0[0xC]; s32 fC; } P_3B70A8;
extern P_3B70A8 *transition_data_header[];
extern s32 transition_message_block_table[];
extern void flush_cache_syscall();
extern unsigned long texture_queue_upload(s32);
typedef struct { s32 off; s32 sz; } SceneChunkEntry;
typedef struct { u8 pad0[0x68]; s32 f68; s32 f6C; u8 pad70[0x20]; s32 f90[0x44]; } SceneBlockPointers;
typedef struct { u8 pad0[8]; s32 f8; u8 pad1[0x60]; s32 tbl[1]; } SceneSetHeader;
typedef struct { u8 pad0[0xC]; s32 fC; s32 f10; u8 *f14; SceneSetHeader *f18; } PacketBufferHeader;
extern SceneBlockPointers moby_display_holder_003BCA50;
extern PacketBufferHeader packet_buffer_info;
extern s32 packet_buffer_size;
extern void fill_words();
extern void moby_remove(s32 p);
typedef struct { u8 p0[0x44]; s16 n; u8 p1[0x15A]; void *slot[1]; } SceneMobyList;
typedef struct { u8 p0[0xC]; u8 c; u8 p1[0x3B]; s32 q[1]; } I_B7288;
typedef struct { u8 p0[0x24]; I_B7288 *in; } SceneListMoby;
extern SceneMobyList moby_display_holder;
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
extern s32 snd_queue_command_50(s32, s32, s32, s32, s32);
extern void func_13CA28(void);
extern void sound_reset(void);
extern void stream_stop_all(void);
extern s32 snd_queue_command_06_short(s32);
extern s32 snd_queue_command_08_short(void);
extern void memcard_update(void);
extern void save_card_run_state(void);
extern s32 CdSetReadCallback(s32);
extern s32 disc_read_update(s32);
extern void fade_to_black(s32);
extern s32 hud_archive_load_start(void);
extern s32 snd_CheckLoadInProgress(s32);
extern void remove_packet_dma_handlers(void);
extern u8 level_1_visited;
s32 play_movie(s32);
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
extern s32 snd_queue_command_06_short(s32);
extern s32 snd_queue_command_08_short(void);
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
extern s32 autosave_request(s32, s32);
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
extern void transition_fixed_packets_append(void);
extern void gfx_queue_display_copy(s32);
extern void gfx_put_draw_env(void);
extern void queue_clear_packet(s32);
extern void fade_to_black(s32);
extern void level_transition_finish(void);
typedef int u128_3B8168 __attribute__((mode(TI)));
typedef struct { u8 p0[0x38]; s32 idx; u8 p1[0x28]; u8 *tab; } SceneCameraTrackState;
extern SceneCameraTrackState moby_display_holder_003BDA00;
extern f32 render_view_fov_tangent[];
typedef struct { u8 p0[0x140]; u128_3B8168 q; u8 p1[0x10]; f32 m[3][4]; } SceneCamera;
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

/* localdecomp:start func_003BDE10 */
/* PROVISIONAL, VU0 j-constraint form. */
typedef int Q_3B8560 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3B8560;
typedef struct { u8 p0[0xC]; u8 c; } SceneMobyClass;
typedef struct {
    u8 p0[0x10];
    V4_3B8560 v10;
    u8 p20[0x4];
    SceneMobyClass *f24;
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
} SceneMoby;
typedef struct { u8 p0[0x38]; s32 f38; u8 p3C[0x8]; s16 n; u8 p46[0x15A]; SceneMoby *slot[1]; } SceneMobyBlock;
extern SceneMobyBlock moby_display_holder_003BDE10;
extern void vec_scale(f32 *, void *, f32);
extern void moby_anim_keys();
extern void moby_update_bounds();
extern void scene_moby_add_engine_glow(u8 *);
/* Poses every moby in the scene for the current scene frame. Positions come from a per-moby key
   list in its pvars at half the frame rate, blending halfway on odd frames; the animation frames
   are set to match, and mobys of certain classes also get the engine glow. */
void scene_update_mobys(void) {
    s32 i;
    for (i = 0; i < moby_display_holder_003BDE10.n; i++) {
        V4_3B8560 a, b;
        Q_3B8560 x, y, r;
        SceneMoby *moby = moby_display_holder_003BDE10.slot[i];
        s32 frame = moby_display_holder_003BDE10.f38;
        s32 key = frame >> 1;
        u8 *keys = moby->f68;
        s32 class_id;
        moby->f44 = (f32)(frame & 1) * 0.5f;
        vec_scale(&a.x, keys + key * 16, 1.0f - moby->f44);
        vec_scale(&b.x, keys + (key + 1) * 16, moby->f44);
        __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*(Q_3B8560 *)&a));
        __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*(Q_3B8560 *)&b));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(r) : "j"(x), "j"(y));
        __asm__("sqc2 %1, %0" : "=m"(moby->v10) : "j"(r));
        moby->f42 = moby->f24->c - 1;
        moby->f43 = moby->f24->c - 1;
        moby->f40 = key;
        moby->f41 = key + 1;
        moby_anim_keys(moby);
        moby->f62 = 0xFF;
        moby->f61 = 0xFF;
        moby->f32 = 0x1FF;
        moby_update_bounds(moby);
        moby->f42 = moby->f24->c - 1;
        moby->f43 = moby->f24->c - 1;
        class_id = moby->fAA;
        if (class_id == 10 || class_id == 0x19C9 || class_id == 0x1159 || class_id == 0x57 || class_id == 0x259 || class_id == 0x1F6B) {
            scene_moby_add_engine_glow((u8 *)moby);
        }
    }
}
/* localdecomp:end func_003BDE10 */

/* US draft of `scene_update` (rac3-uya-decomp func_003BDEC0, commit 13cf5c5), names moved to PAL addresses
   where known. Not carried: differs: did not build, or built to other bytes, in PAL. */


/* localdecomp:start func_003BDFB0 */
extern void front_scene_load_set(s32);
extern void screen_sound_play(s32);
extern s32 scene_apply_camera_key(void);
extern void scene_update_mobys(void);
extern s32 scene_finished_count;
extern s32 scene_current_index[];
typedef struct { u8 pad0[0x34]; s32 f34; s32 f38; s32 f3C; s16 f40; } SceneFrameState;
extern SceneFrameState moby_display_holder_003BDFB0[];
/* Advances the current scene by one frame, starting its sound on the first frame and updating
   the camera and mobys. Returns 1, and counts the scene as finished, once the frame counter has
   passed the scene's length; from frame 0x50 it also loads the next set through `front_scene_load_set`
   every frame. */
s32 scene_update(void) {
    SceneFrameState *scene = moby_display_holder_003BDFB0;
    s32 frame;
    s32 next_set;
    s32 finished;

    finished = 0;
        scene->f38 = scene->f38 + 1;
        frame = scene->f34 + 1;
        scene->f34 = frame;
    if (frame == 1) {
        screen_sound_play(scene_current_index[0]);
    }
    if (scene->f40 >= scene->f34) {
        if (scene->f38 >= 0x50) {
            next_set = scene->f3C + 1;
            scene->f3C = next_set;
            front_scene_load_set(next_set);
        }
        scene_apply_camera_key();
        scene_update_mobys();
    } else {
        finished = 1;
        scene_finished_count = scene_finished_count + 1;
    }
    return finished;
}
/* localdecomp:end func_003BDFB0 */
