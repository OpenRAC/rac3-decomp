#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/movie/run_movie_session.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void run_movie_session(void);
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void vif0_send_chain(u32);
/* --- end of declarations from other files --- */

/* declarations of 3A56A8.c's earlier functions (tools/port_from_us.py) */
extern u8 sound_slots_base[];
#define QZERO(p) __asm__ __volatile__("sq $0,0x0(%0)" : : "r"(p))
extern s32 sound_stop_timeout;
extern u8 D_1A3100[];
extern void func_13CA28(void);
extern s32 snd_Pump(void);
extern s32 snd_queue_command_18(void);
extern s32 sce_gs_sync_v(s32);
extern void sound_records_reset_front(void);
typedef struct { u8 x0; s8 x1; s8 x2; s8 x3; u16 x4; u16 x6; s32 x8; s32 xC; u32 x10; s32 x14; s32 x18; u8 pad[0x60-0x1C]; } S_3A0200;
extern S_3A0200 D_0022D430[];
extern s32 ship_part_mobys[];
extern void moby_remove(s32 p);
typedef struct O2_3A02D8 { u8 pad[8]; void *f8; } O2_3A02D8;
typedef struct { u8 pad[0x30]; u8 f30; u8 pad31; s16 f32; u16 f34; u8 pad36[0x63 - 0x36]; u8 f63; u8 pad64[4]; O2_3A02D8 *f68; } O_3A02D8;
typedef struct { O_3A02D8 *f0; u8 pad[0x40]; } S_16C580_3A02D8;
extern S_16C580_3A02D8 D_0016C580_003A5AF8;
extern u32 ship_config;
extern s16 ship_body_classes[4];
extern s16 ship_single_part_class;
extern s16 ship_first_pair_class;
extern s16 ship_second_pair_class;
extern s16 ship_third_pair_class;
extern O_3A02D8 *moby_spawn_003A5AF8(s32, s32);
extern void ship_parts_remove_front(void);
typedef struct { u8 p0[0x20]; s16 f20; } S_16C580_3A0D58;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3A0D58;
extern S_16C580_3A0D58 D_16C580_003A6578;
extern f32 rand_angle(void);
extern void vec_jitter(f32 *v, f32 r);
typedef struct { u8 pad[0x30]; s32 f30; u8 pad2[0x38]; s32 f6C; } CutsceneReadState;
typedef struct { s32 v[0x53]; } CutsceneChunkSectors;
typedef struct { u8 pad[0x1284]; s32 f1284; u8 pad2[0xB0]; CutsceneChunkSectors e[1]; } CutsceneChunkToc;
extern CutsceneReadState moby_display_holder_003A6C08;
extern CutsceneChunkToc disc_toc;
extern s32 disc_read_start(s32, s32, s32);
extern s32 disc_read_update(s32);
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3A1438;
typedef struct {
    u8 pad[0x10]; V4_3A1438 f10; u8 pad20[0x40 - 0x20]; u8 f40; u8 f41; u8 pad42[2]; f32 f44;
    u8 pad48[0x61 - 0x48]; u8 f61; u8 pad62; u8 f63; u8 pad64[4]; u8 *f68; u8 pad6C[0xAA - 0x6C]; s16 fAA;
} CutsceneActorPose;
typedef struct { u8 pad[0x20]; u8 f20; u8 pad21[0x34 - 0x21]; u16 f34; u8 pad36[0xAA - 0x36]; s16 fAA; u8 padAC[0x100 - 0xAC]; } CutsceneSceneMoby;
typedef struct {
    u8 pad[0x34]; s32 f34; s32 f38; s32 f3C; s16 f40; u8 pad42[2]; s16 f44; u8 pad46[2]; s16 f48;
    u8 pad4A[0x60 - 0x4A]; s8 f60; u8 pad61[0x1A0 - 0x61]; CutsceneActorPose *f1A0[1];
} CutsceneFrameState;
typedef struct { u8 pad[0x1A0]; unsigned long f1A0; } CutscenePadButtons;
typedef struct { u8 pad[0x25C0]; CutsceneActorPose *f25C0; } CutsceneHeroLink;
extern CutsceneFrameState moby_display_holder_003A6C90;
extern CutsceneHeroLink hero_003A6C90;
extern f32 screen_fade_black_003A6C90;
extern s32 game_mode_pending_003A6C90;
extern CutscenePadButtons *hero_pad;
extern s32 D_00142690_003A6C90[];
extern s32 movie_play_flags_003A6C90;
extern s32 level_current;
extern s32 display_is_50hz_003A6C90[];
extern s16 disc_read_state[];
extern CutsceneActorPose *D_001DA008;
extern s32 D_001D4B60_003A6C90;
extern CutsceneSceneMoby *moby_table_start_003A6C90;
extern CutsceneSceneMoby *D_001DA4A4_003A6C90;
extern void front_reset_frame_draw_counts(void);
extern s32 stream_voice_play_preloaded(void);
extern void moby_anim_keys(CutsceneActorPose *);
extern void vec_scale_003A6C90(void *, void *, f32);
extern void update_ship_moby(CutsceneActorPose *, s32);
extern void front_draw_callback2_add(void (*)(), CutsceneActorPose *);
extern void moby_update_bounds(CutsceneActorPose *);
extern s32 func_00381C78(CutsceneActorPose *, s32);
extern s32 func_00381BA0(CutsceneActorPose *);
extern s32 skin_get(void);
extern void lights_update(void);
extern void load_cutscene_chunk(void);
extern s32 read_cutscene_chunk(s32);
extern s32 disc_read_update(s32);
extern void level_frame_count_update(void);
typedef struct { u8 pad[6]; u8 f6; u8 pad7[5]; u8 fC; u8 padD[0x48 - 0xD]; void *f48[1]; } CutsceneActorClass;
typedef struct { u8 pad[0x10]; u8 n; u8 pad11[0xB]; s32 a[1]; } CutsceneAnimSequence;
typedef struct {
    u8 pad[0x24]; CutsceneActorClass *f24; u8 pad28[0x32 - 0x28]; s16 f32; u16 f34; u8 pad36[2];
    long f38; u8 pad40[2]; u8 f42; u8 f43; u8 pad44[0x62 - 0x44]; u8 f62; u8 f63; u8 pad64[4];
    u8 *f68; u8 pad6C[0x98 - 0x6C]; s32 f98; u8 pad9C[0xAA - 0x9C]; s16 fAA;
} CutsceneActorSetup;
typedef struct {
    u8 pad[0x38]; s32 f38; u8 pad3C[4]; s16 f40; u8 pad42[2]; s16 f44; u8 pad46[2]; s16 f48;
    u8 pad4A[0x54 - 0x4A]; CutsceneActorSetup *f54; u8 pad58[0x64 - 0x58]; u8 *f64; u8 *f68; s32 f6C;
    u8 pad70[0x1A0 - 0x70]; CutsceneActorSetup *f1A0[1];
} CutsceneChunkState;
extern CutsceneChunkState moby_display_holder_003A70C8;
extern CutsceneActorSetup *cutscene_class0_moby;
extern void flush_cache_syscall(s32);
extern void wad_decompress(u8 *, u32);
extern CutsceneActorSetup *moby_spawn_003A70C8(s32, s32);
extern s32 cutscene_realtime_ids[2];
typedef struct {
    u8 pad[0x30]; s32 f30; s32 f34; u8 pad38[4]; s32 f3C; u8 pad40[8]; s16 f48; u8 pad4A[2]; s32 f4C;
    u8 pad50[8]; s32 f58; u8 pad5C[0x68 - 0x5C]; s32 f68; s32 f6C; u8 pad70[0x1E0 - 0x70];
} CutsceneLoadState;
typedef struct { u8 pad[8]; s32 f8; s32 fC; u8 pad10[0x14C - 0x10]; } CutsceneTocEntry;
typedef struct { u8 pad[0x1284]; s32 f1284; u8 pad1288[0x1300 - 0x1288]; CutsceneTocEntry r[1]; } CutsceneTocView;
typedef struct { u8 pad[4]; s16 f4; u8 pad6[0x76 - 6]; s16 f76; u8 pad78[0x98 - 0x78]; s16 f98; u8 pad9A[4]; s16 f9E; } CutsceneAudioState;
typedef struct { u8 pad[6]; u8 f6; u8 pad7[9]; } CutsceneOptionsView;
extern CutsceneLoadState moby_display_holder_003A7328;
extern CutsceneTocView disc_toc_003A7328;
extern CutsceneAudioState sound_stream_state_003A7328;
extern CutsceneOptionsView display_is_50hz_003A7328;
extern u32 popup_seen_bits_short[];
extern s32 memory_top_address[];
extern u8 hero_item_slots[];
extern u8 D_001D9960[8];
extern u8 D_001D98A0[8];
extern u8 D_001E2240[];
extern u8 D_001D98E0[8];
extern u8 D_001D9920[8];
extern f32 cutscene_camera_fov_scale;
extern s32 cutscene_camera_pull_back;
extern s32 game_mode;
extern s32 letterbox_active_003A7328;
extern s32 letterbox_height_003A7328;
extern f32 screen_fade_black_003A7328[1];
extern s32 screen_fade_white[1];
extern void fill_words(void *, s32, s32);
extern s32 find_cutscene_slot(s32);
extern void fade_to_black(s32);
extern s32 read_cutscene_chunk(s32);
extern void load_cutscene_chunk(void);
extern void init_cutscene_effect(void);
extern void stream_voice_request(s32, s32);
extern s32 sce_gs_sync_v(s32);
extern s32 stream_voice_play_preloaded(void);
typedef struct { u8 p0[0x24]; s32 f24; u8 p28[0x44]; s32 f6C; u8 p70[6]; u16 f76; u8 p78[0x1C]; s32 f94; u8 p98[6]; u16 f9E; } CutsceneStreamShutdown;
typedef struct { u8 p0[0xC]; u8 bC; u8 pD[0x3B]; s32 f48[1]; } CutsceneActorSequences;
typedef struct { u8 p0[0x24]; CutsceneActorSequences *f24; } CutsceneActorRef;
typedef struct { u8 p0[0x44]; s16 n44; u8 p46[0x15A]; CutsceneActorRef *e[1]; } CutsceneActorList;
typedef struct { u8 p0[0x34]; u16 h34; } S_3A1E48e;
extern CutsceneStreamShutdown sound_stream_state_003A76A0;
extern u8 render_view_state[];
extern CutsceneActorList moby_display_holder_003A76A0;
extern u8 hero_003A76A0[];
extern S_3A1E48e *D_001D9DD8;
extern s32 letterbox_active;
extern s32 letterbox_height;
extern s32 screen_fade_black[1];
extern void fade_to_black(s32);
extern s32 sce_gs_sync_v(s32);
extern s32 snd_Pump_003A76A0(void);
extern void view_projection_setup();
extern void moby_remove(s32 p);
typedef struct { u8 pad[0x44]; s16 h44; u8 pad2[0x15A]; s32 tbl[1]; } CutsceneActorTable;
typedef struct { u8 pad[0x28]; s32 f28; } CutsceneActorLink;
extern CutsceneActorTable moby_display_holder_3A7708;
extern CutsceneActorLink *moby_table_start_3A7708;
extern s32 game_mode;
extern s32 game_mode_pending;
extern s32 draw_layer_flags;
extern s32 frame_counter_total;
extern s32 vu1_loaded_program;
extern void packet_buffer_kick();
extern void packet_buffer_swap();
extern void gfx_queue_second_draw_env();
extern void gfx_queue_display_copy();
extern void gfx_put_draw_env();
extern void memcard_update();
extern void view_matrices_update();
extern void anim_pose_slots_update();
extern void queue_frame_setup();
extern void update_all_pads();
extern s32 update_cutscene();
extern void queue_clear_packet();
extern void draw_frame();
extern void packet_wait_flags();
extern void unload_cutscene();
typedef struct { u8 p0[0x34]; s32 f34; u8 p38[0x14]; s32 f4C; } MoviePlaybackState;
extern MoviePlaybackState moby_display_holder_003A7A18;
extern u8 disc_toc_003A8C70[];
extern u8 popup_seen_bits[];
extern u8 sound_slots_base[];
extern u8 movie_language[];
extern u8 disc_read_spindle_mode;
extern u8 game_vsync_callback[];
extern s32 memory_top_address[];
extern s32 vram_alloc_ptr;
extern s32 vram_alloc_base;
extern s32 game_mode;
extern s32 frame_counter_total;
extern void stream_stop_all(void);
extern s32 movie_table_index(s32);
extern s32 snd_queue_command_50(s32, s32, s32, s32, s32);
extern void fade_to_black(s32);
extern void packet_wait_flags(s32);
extern s32 sce_gs_sync_v(s32);
extern void queue_frame_setup();
extern void fonts_upload_forward(void);
extern void packet_buffer_kick();
extern void packet_buffer_swap();
extern void flush_cache_syscall(s32);
extern void sound_reset(void);
extern s32 snd_CheckLoadInProgress(s32);
extern s32 cd_start_read(s32, s32, s32, void *);
extern void init_movie_buffers(s32, s32, s32, s32);
extern u32 movie_buffer_alloc(s32, u32);
extern s32 movie_play(s32, s32, s32 (*)(s32, s32), s32, s32);
extern s32 WaitGsPathsIdle(s32, s32);
extern s32 sceGsSyncVCallback(u8 *);
extern void packet_buffers_reset(void);
typedef struct { u8 pad[0x20]; void *p20; u8 pad2[0x1C]; s32 p40; } S2_3A2BC0;
typedef struct { u8 pad[0x30]; s32 f30; u8 pad2[0x1C]; S2_3A2BC0 *f50; u8 pad3[0x14C]; s32 f1A0[4]; } B_3A2BC0;
extern B_3A2BC0 moby_display_holder;
extern S2_3A2BC0 cutscene_effect_record[];
extern s32 cutscene_effect_local_points;
extern void *cutscene_effect_local_points_ptr;
extern s32 cutscene_effect_points;
typedef struct { u8 pad[0x48]; s32 f48; s32 f4C; } E_3A2DF8;
extern u8 *particle_pool_slots;
extern f32 particle_alpha_scale;
extern s32 particle_start_velocity[2];
extern u8 *particle_pool_slots;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3A2EE0;
typedef struct {
    V4_3A2EE0 v0; V4_3A2EE0 v10;
    f32 f20; f32 f24; f32 f28; s32 f2C; s32 f30; s32 f34; s32 f38; s32 f3C;
    s32 f40; s32 f44; s32 f48; s32 f4C;
} E_3A2EE0;
extern u8 *particle_pool_slots;
extern s32 colour_lerp(s32, s32, f32);
extern f32 angle_add(f32, f32);
extern f32 rand_range(f32, f32);
extern void vec_scale(f32 *, void *, f32);
extern s32 timer_tick(void *);
typedef struct { u8 pad0[0x24]; f32 f24; f32 f28; u8 pad2C[4]; s32 f30; u8 pad34[4]; s32 f38; s32 f3C; u8 pad40[8]; s32 f48; s32 f4C; } ParticlePoolSlot;
extern ParticlePoolSlot *particle_pool_slots_003A8850;
extern f32 particle_alpha_scale;
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; } E_3A3128;
extern s32 iop_upload_base;
extern s32 iop_upload_capacity;
extern s32 iop_upload_next;
extern s32 iop_upload_count;
extern E_3A3128 D_0022DF20_3A88E8[];
extern s32 sif_set_dma_syscall();
extern u8 movie_id_bases;
extern s32 movie_ring_first_base;
extern s32 movie_ring_first_size;
extern s32 movie_ring_second_base;
extern s32 movie_ring_second_size;
extern s32 movie_ring_offset;
extern void fast_mem_zero(s32, s32);
extern u32 movie_ring_offset_003A8BE8;
extern u32 movie_ring_first_size_003A8BE8;
extern s32 movie_ring_first_base;
extern s32 movie_ring_second_base;
extern s32 movie_table_index(s32);
extern s32 queued_movie_size;
extern u8 popup_seen_bits[];
extern s32 boot_movie_queue[];
extern u8 movie_language[];
extern u8 disc_toc_003A8C70[];
extern void popup_queue_mark_seen(s32 *);
extern void set_queued_movie(s32, s32, s32, s32, s32);
extern u8 sound_slots_base[];
extern s32 queued_movie_sector;
extern s32 queued_movie_size;
extern s32 queued_movie_entry;
extern s32 queued_movie_language;
extern s32 queued_movie_special;
extern s32 movie_resume_music_track;
extern s16 music_primary_track[];
extern s32 snd_queue_command_50();
extern void flush_cache_syscall();
extern void sound_reset();
extern void stream_stop_all();
extern void fade_to_black();
extern s32 func_003A1140();
extern s32 movie_play_flags;
extern void *movie_resume_music_track_003A8E10;
extern u8 sound_slots_base[];
extern void (*movie_done_callback)(s32);
extern s32 D_00227460[];
extern s32 game_mode_pending;
extern s32 movie_done_callback_arg;
extern void fade_to_black(s32);
extern void music_restart_track(void *, s32, s32);
extern void stream_resume(void);
extern void packet_buffers_reset(void);

/* localdecomp:start func_003A8EC8 */
typedef struct { s32 f0; u8 pad4[0x5C]; s32 active; u8 flag64; u8 pad65[3]; } MoviePopupQueue;
typedef struct { s32 off; s32 size; } MovieTocExtent;
typedef struct { s32 f0; s32 base; MovieTocExtent e[1]; } MovieDiscToc;
extern MovieDiscToc disc_toc_003A8EC8;
extern MoviePopupQueue boot_movie_queue_003A8EC8;
extern s32 packet_buffer_info[];
extern s32 memory_card_state[];
extern s32 packet_buffer_size;
extern u8 display_is_50hz_003A8EC8[];
typedef struct { unsigned long v; u16 h8; u16 hA; u8 bC; u8 bD; s16 hE; } MovieTextureCacheEntry;
extern MovieTextureCacheEntry texture_cache_entries[];
extern MovieTocExtent *queued_movie_entry_003A8EC8;
extern void popup_queue_flush(s32 *);
extern s32 game_mode_pop(s32, s32);
extern s32 popup_queue_pop(void *, s32 *, s32 *);
extern void tie_draw_state_reset(void);
extern s32 game_mode_push(s32, s32, s32, s32, u8 *);
/* Plays the queued movie and any that should follow it in one session. While the counter at
   `boot_movie_queue` is set it rotates through movies 0x1D or 0x1F, 0x1E and 0 (probably an attract
   loop); otherwise it takes further requests from that object's queue, and leaves when there are
   none. */
void run_movie_session(void)
{
    u8 read_mode[16];
    s32 next_movie, next_flag;
    s32 buffer_a, buffer_b, subtitle_buffer;
    s32 result, quit;
    s32 movie_index;
    u8 *options;

    if (queued_movie_size == 0) {
        popup_queue_flush(boot_movie_queue);
        game_mode_pop(0, 0);
        return;
    }
    buffer_a = packet_buffer_info[3];
    buffer_b = packet_buffer_info[5];
    subtitle_buffer = buffer_b + 0xF8000;
    packet_wait_flags(1);
    vram_alloc_ptr = vram_alloc_base;
    fonts_upload_forward();
    packet_buffer_kick();
    packet_wait_flags(1);
    flush_cache_syscall(0);
    sound_reset();
    stream_stop_all();
    snd_CheckLoadInProgress(0);
    while (memory_card_state[0x15C / 4] >= 3 || memory_card_state[0x164 / 4] >= 0)
        memcard_update();
    next_flag = -1;
    next_movie = 0;
    quit = 0;
    do {
        if (queued_movie_entry_003A8EC8 && queued_movie_entry_003A8EC8->off) {
            read_mode[0] = 100;
            read_mode[1] = disc_read_spindle_mode;
            read_mode[2] = 0;
            snd_CheckLoadInProgress(0);
            cd_start_read(queued_movie_entry_003A8EC8->off + disc_toc_003A8EC8.base, 16, subtitle_buffer, read_mode);
            snd_CheckLoadInProgress(0);
            moby_display_holder_003A7A18.f4C = subtitle_buffer;
        } else {
            moby_display_holder_003A7A18.f4C = 0;
        }
        moby_display_holder_003A7A18.f34 = 0;
        init_movie_buffers(buffer_a, packet_buffer_size << 1, buffer_b, 0xF8000);
        result = movie_play(queued_movie_sector, queued_movie_size, (s32 (*)(s32, s32))movie_buffer_alloc, queued_movie_language, queued_movie_special);
        {
            MoviePopupQueue *queue = &boot_movie_queue_003A8EC8;
            s32 cancelled = result == 1;
            if (cancelled)
                queue->flag64 = 1;
            if (result && !(movie_play_flags & 0x40)) {
                queue->flag64 = 1;
                popup_queue_flush((s32 *)queue);
            }
        }
        if (boot_movie_queue_003A8EC8.f0) {
            options = display_is_50hz_003A8EC8;
            if (++boot_movie_queue_003A8EC8.f0 + options[0xAD] >= 4)
                boot_movie_queue_003A8EC8.f0 = 1;
            if (boot_movie_queue_003A8EC8.f0 == 2) {
                movie_play_flags = 0;
                if (options[0xAD]) {
                    queued_movie_special = 0;
                    movie_index = movie_table_index(0x1D);
                } else {
                    queued_movie_special = 1;
                    movie_index = movie_table_index(0x1F);
                }
            } else if (boot_movie_queue_003A8EC8.f0 == 3) {
                queued_movie_special = 1;
                movie_play_flags = 0;
                movie_index = movie_table_index(0x1E);
            } else {
                queued_movie_special = 0;
                movie_play_flags = 1;
                movie_index = movie_table_index(0);
            }
            queued_movie_entry_003A8EC8 = &disc_toc_003A8EC8.e[movie_index * 2];
            queued_movie_sector = disc_toc_003A8EC8.e[movie_index * 2 + 1].off + disc_toc_003A8EC8.base;
            queued_movie_size = disc_toc_003A8EC8.e[movie_index * 2 + 1].size;
        } else if (boot_movie_queue_003A8EC8.active == 0) {
            quit = 1;
        } else {
            popup_queue_pop(&boot_movie_queue_003A8EC8, &next_movie, &next_flag);
            if (next_flag == 0) {
                queued_movie_special = next_movie == 0x1F;
                movie_index = movie_table_index(next_movie);
                queued_movie_entry_003A8EC8 = &disc_toc_003A8EC8.e[movie_index * 2];
                queued_movie_sector = disc_toc_003A8EC8.e[movie_index * 2 + 1].off + disc_toc_003A8EC8.base;
                queued_movie_size = disc_toc_003A8EC8.e[movie_index * 2 + 1].size;
            } else if (next_flag == 1) {
                quit = 1;
            }
        }
    } while (!quit);
    snd_CheckLoadInProgress(0);
    sceGsSyncVCallback(game_vsync_callback);
    WaitGsPathsIdle(0, 0);
    tie_draw_state_reset();
    texture_cache_entries[2].v = 0;
    packet_buffers_reset();
    if (result == 0 && next_flag == 1)
        game_mode_push(2, 2, next_movie, 0, 0);
    else
        game_mode_pop(0, 0);
}
/* localdecomp:end func_003A8EC8 */

/* localdecomp:start func_003A9308 */
extern s32 level_1_requested[];
extern s16 D_0016C5A8[];
extern s32 movie_play_flags;
extern void request_level_change(s32, s32);
/* Sets the flags `movie_play_flags`, D_0016C5A8 and `level_1_requested` to 1 and requests a change to level 1. */
void request_level_1(void) {
    movie_play_flags = 1;
    D_0016C5A8[0] = 1;
    level_1_requested[0] = 1;
    request_level_change(1, 1);
}
/* localdecomp:end func_003A9308 */
TEXT_PADDING(2);

/* localdecomp:start func_003A9348 */
extern void spin_delay();
/* Sends the DMA source chain at address a on the VIF0 channel: waits for the channel to be idle,
   starts the transfer and waits for it to finish. */
void vif0_send_chain(u32 chain_addr) {
    while (*(volatile u32 *)0x10008000 & 0x100) {
        spin_delay(0x10);
    }
    *(volatile u32 *)0x10008020 = 0;
    *(volatile u32 *)0x10008030 = chain_addr & 0xFFFFFFF;
    *(volatile u32 *)0x10008000 = 0x145;
    while (*(volatile u32 *)0x10008000 & 0x100) {
        spin_delay(0x10);
    }
}
/* localdecomp:end func_003A9348 */
