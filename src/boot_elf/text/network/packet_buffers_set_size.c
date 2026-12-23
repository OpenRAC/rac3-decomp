#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/network/packet_buffers_set_size.h"
#include "vu0.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void packet_buffer_kick(void);
extern void packet_buffer_swap(void);
extern long packet_upload_texture(s32 src, s32 dst, s32 w, s32 h);
extern void packet_set_gs_register(s32, unsigned long);
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void packet_add_texflush_tex0();
extern void packet_add_test_alpha_tex1(void);
extern void packet_add_test_alpha(void);
extern void packet_buffers_reset(void);
extern void packet_buffer_swap();
extern void packet_add_dma_ref(s32, u32);
extern void packet_add_draw_environment(void);
extern void packet_set_scissor(s32, s32, s32, s32);
extern void packet_buffers_set_size(void);
extern void install_packet_dma_handlers(void);
typedef struct { u8 p0[0x10]; s32 f10; } PacketBufferInfo;
extern void packet_buffer_kick();
extern void remove_packet_dma_handlers(void);
extern void remove_packet_dma_handlers();
/* --- end of declarations from other files --- */

/* declarations of 3A56A8.c's earlier functions (tools/port_from_us.py) */
extern u8 sound_slots_base[];
#define QZERO(p) __asm__ __volatile__("sq $0,0x0(%0)" : : "r"(p))
extern s32 sound_stop_timeout;
extern u8 D_1A3100[];
extern void func_13CA28(void);
extern s32 snd_Pump(void);
extern void snd_queue_command_18(void);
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
typedef struct { u8 pad[0x30]; s32 f30; u8 pad2[0x38]; s32 f6C; } S_225780;
typedef struct { s32 v[0x53]; } E_160C40;
typedef struct { u8 pad[0x1284]; s32 f1284; u8 pad2[0xB0]; E_160C40 e[1]; } S_160C40;
extern S_225780 moby_display_holder_003A6C08;
extern S_160C40 disc_toc;
extern s32 disc_read_start(s32, s32, s32);
extern s32 disc_read_update(s32);
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3A1438;
typedef struct {
    u8 pad[0x10]; V4_3A1438 f10; u8 pad20[0x40 - 0x20]; u8 f40; u8 f41; u8 pad42[2]; f32 f44;
    u8 pad48[0x61 - 0x48]; u8 f61; u8 pad62; u8 f63; u8 pad64[4]; u8 *f68; u8 pad6C[0xAA - 0x6C]; s16 fAA;
} O_3A1438;
typedef struct { u8 pad[0x20]; u8 f20; u8 pad21[0x34 - 0x21]; u16 f34; u8 pad36[0xAA - 0x36]; s16 fAA; u8 padAC[0x100 - 0xAC]; } E_3A1438;
typedef struct {
    u8 pad[0x34]; s32 f34; s32 f38; s32 f3C; s16 f40; u8 pad42[2]; s16 f44; u8 pad46[2]; s16 f48;
    u8 pad4A[0x60 - 0x4A]; s8 f60; u8 pad61[0x1A0 - 0x61]; O_3A1438 *f1A0[1];
} S_225780_3A1438;
typedef struct { u8 pad[0x1A0]; unsigned long f1A0; } Pad_3A1438;
typedef struct { u8 pad[0x25C0]; O_3A1438 *f25C0; } S_1A4BE0_3A1438;
extern S_225780_3A1438 moby_display_holder_003A6C90;
extern S_1A4BE0_3A1438 hero_003A6C90;
extern f32 screen_fade_black_003A6C90;
extern s32 game_mode_pending_003A6C90;
extern Pad_3A1438 *hero_pad;
extern s32 D_00142690_003A6C90[];
extern s32 movie_play_flags_003A6C90;
extern s32 level_current_003A6C90;
extern s32 display_is_50hz_003A6C90[];
extern s16 disc_read_state[];
extern O_3A1438 *D_001DA008;
extern s32 D_001D4B60_003A6C90;
extern E_3A1438 *moby_table_start_003A6C90;
extern E_3A1438 *D_001DA4A4_003A6C90;
extern void front_reset_frame_draw_counts(void);
extern s32 stream_voice_play_preloaded(void);
extern void moby_anim_keys(O_3A1438 *);
extern void vec_scale_003A6C90(void *, void *, f32);
extern void update_ship_moby(O_3A1438 *, s32);
extern void front_draw_callback2_add(void (*)(), O_3A1438 *);
extern void moby_update_bounds(O_3A1438 *);
extern void func_00381C78(O_3A1438 *, s32);
extern void func_00381BA0(O_3A1438 *);
extern s32 skin_get(void);
extern void lights_update(void);
extern void load_cutscene_chunk(void);
extern s32 read_cutscene_chunk(s32);
extern s32 disc_read_update(s32);
extern void level_frame_count_update(void);
typedef struct { u8 pad[6]; u8 f6; u8 pad7[5]; u8 fC; u8 padD[0x48 - 0xD]; void *f48[1]; } T_3A1870;
typedef struct { u8 pad[0x10]; u8 n; u8 pad11[0xB]; s32 a[1]; } E_3A1870;
typedef struct {
    u8 pad[0x24]; T_3A1870 *f24; u8 pad28[0x32 - 0x28]; s16 f32; u16 f34; u8 pad36[2];
    long f38; u8 pad40[2]; u8 f42; u8 f43; u8 pad44[0x62 - 0x44]; u8 f62; u8 f63; u8 pad64[4];
    u8 *f68; u8 pad6C[0x98 - 0x6C]; s32 f98; u8 pad9C[0xAA - 0x9C]; s16 fAA;
} O_3A1870;
typedef struct {
    u8 pad[0x38]; s32 f38; u8 pad3C[4]; s16 f40; u8 pad42[2]; s16 f44; u8 pad46[2]; s16 f48;
    u8 pad4A[0x54 - 0x4A]; O_3A1870 *f54; u8 pad58[0x64 - 0x58]; u8 *f64; u8 *f68; s32 f6C;
    u8 pad70[0x1A0 - 0x70]; O_3A1870 *f1A0[1];
} S_225780_3A1870;
extern S_225780_3A1870 moby_display_holder_003A70C8;
extern O_3A1870 *cutscene_class0_moby;
extern void flush_cache_syscall(s32);
extern void wad_decompress(u8 *, u32);
extern O_3A1870 *moby_spawn_003A70C8(s32, s32);
extern s32 cutscene_realtime_ids[2];
typedef struct {
    u8 pad[0x30]; s32 f30; s32 f34; u8 pad38[4]; s32 f3C; u8 pad40[8]; s16 f48; u8 pad4A[2]; s32 f4C;
    u8 pad50[8]; s32 f58; u8 pad5C[0x68 - 0x5C]; s32 f68; s32 f6C; u8 pad70[0x1E0 - 0x70];
} S_225780_3A1AD0;
typedef struct { u8 pad[8]; s32 f8; s32 fC; u8 pad10[0x14C - 0x10]; } R_3A1AD0;
typedef struct { u8 pad[0x1284]; s32 f1284; u8 pad1288[0x1300 - 0x1288]; R_3A1AD0 r[1]; } S_160C40_3A1AD0;
typedef struct { u8 pad[4]; s16 f4; u8 pad6[0x76 - 6]; s16 f76; u8 pad78[0x98 - 0x78]; s16 f98; u8 pad9A[4]; s16 f9E; } S_1CCFD0_3A1AD0;
typedef struct { u8 pad[6]; u8 f6; u8 pad7[9]; } S_143950_3A1AD0;
extern S_225780_3A1AD0 moby_display_holder_003A7328;
extern S_160C40_3A1AD0 disc_toc_003A7328;
extern S_1CCFD0_3A1AD0 sound_stream_state_003A7328;
extern S_143950_3A1AD0 display_is_50hz_003A7328;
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
typedef struct { u8 p0[0x24]; s32 f24; u8 p28[0x44]; s32 f6C; u8 p70[6]; u16 f76; u8 p78[0x1C]; s32 f94; u8 p98[6]; u16 f9E; } S_3A1E48a;
typedef struct { u8 p0[0xC]; u8 bC; u8 pD[0x3B]; s32 f48[1]; } S_3A1E48c;
typedef struct { u8 p0[0x24]; S_3A1E48c *f24; } S_3A1E48d;
typedef struct { u8 p0[0x44]; s16 n44; u8 p46[0x15A]; S_3A1E48d *e[1]; } S_3A1E48b;
typedef struct { u8 p0[0x34]; u16 h34; } S_3A1E48e;
extern S_3A1E48a sound_stream_state_003A76A0;
extern u8 render_view_state[];
extern S_3A1E48b moby_display_holder_003A76A0;
extern u8 hero_003A76A0[];
extern S_3A1E48e *D_001D9DD8;
extern s32 letterbox_active;
extern s32 letterbox_height;
extern s32 screen_fade_black[1];
extern void fade_to_black(s32);
extern s32 sce_gs_sync_v(s32);
extern void snd_Pump_003A76A0(void);
extern void view_projection_setup();
extern void moby_remove(s32 p);
typedef struct { u8 pad[0x44]; s16 h44; u8 pad2[0x15A]; s32 tbl[1]; } S_225780_3A2028;
typedef struct { u8 pad[0x28]; s32 f28; } E_3A2028;
extern S_225780_3A2028 moby_display_holder_3A7708;
extern E_3A2028 *moby_table_start_3A7708;
extern s32 game_mode;
extern s32 game_mode_pending;
extern s32 draw_layer_flags;
extern s32 frame_counter_total;
extern s32 vu1_loaded_program;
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
typedef struct { u8 p0[0x34]; s32 f34; u8 p38[0x14]; s32 f4C; } S_225780_3A21C0;
extern S_225780_3A21C0 moby_display_holder_003A7A18;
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
extern void snd_queue_command_50(s32, s32, s32, s32, s32);
extern void fade_to_black(s32);
extern void packet_wait_flags(s32);
extern s32 sce_gs_sync_v(s32);
extern void queue_frame_setup();
extern void fonts_upload_forward(void);
extern void flush_cache_syscall(s32);
extern void sound_reset(void);
extern long snd_CheckLoadInProgress(s32);
extern s32 cd_start_read(s32, s32, s32, void *);
extern void init_movie_buffers(s32, s32, s32, s32);
extern u32 movie_buffer_alloc(s32, u32);
extern s32 movie_play(s32, s32, s32 (*)(s32, s32), s32, s32);
extern s32 WaitGsPathsIdle(s32, s32);
extern void sceGsSyncVCallback(u8 *);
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
typedef struct { u8 pad0[0x24]; f32 f24; f32 f28; u8 pad2C[4]; s32 f30; u8 pad34[4]; s32 f38; s32 f3C; u8 pad40[8]; s32 f48; s32 f4C; } E_3A3028;
extern E_3A3028 *particle_pool_slots_003A8850;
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
extern void snd_queue_command_50();
extern void flush_cache_syscall();
extern void sound_reset();
extern void stream_stop_all();
extern void fade_to_black();
extern void func_003A1140();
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
extern s32 level_1_requested[];
extern s16 D_0016C5A8[];
extern s32 movie_play_flags;
extern void request_level_change(s32, s32);
extern void spin_delay();

/* localdecomp:start func_003A9408 */
extern u32 level_current;
extern u32 packet_buffer_size_by_level[];
extern s32 packet_buffer_size;
extern s32 packet_soft_reserve;
extern void packet_buffer_update_limits(void);

/* Sets the size of each display-list (DMA packet) buffer from a table indexed by `level_current`
   (entry 0 when out of range) and a 0x1E000-byte reserve, then recomputes the buffer limits. */
void packet_buffers_set_size(void) {
    u32 index = level_current;

    if (index >= 0x25) {
        index = 0;
    }
    packet_soft_reserve = 0x1E000;
    packet_buffer_size = packet_buffer_size_by_level[index];
    packet_buffer_update_limits();
}
/* localdecomp:end func_003A9408 */

/* localdecomp:start func_003A9458 */
extern s32 packet_buffer_index;
extern s32 packet_buffer_addresses[];
extern s32 packet_buffer_size;
extern s32 packet_soft_reserve;
extern s32 packet_hard_reserve;
extern s32 packet_soft_limit;
extern s32 packet_hard_limit;
extern s32 packet_early_limit;
/* Recomputes the limit addresses of the current packet buffer: its end, rounded down to 8 KB,
   less each of the two reserves, plus a third limit 0x2000 bytes below the first. */
void packet_buffer_update_limits(void) {
    u32 end = (packet_buffer_addresses[packet_buffer_index] + packet_buffer_size) & 0xFFFFE000;
    s32 soft_limit = end - packet_soft_reserve;
    packet_hard_limit = end - packet_hard_reserve;
    packet_early_limit = soft_limit - 0x2000;
    packet_soft_limit = soft_limit;
}
/* localdecomp:end func_003A9458 */

/* localdecomp:start func_003A94C0 */
extern PacketBufferInfo packet_buffer_info;
extern s32 packet_buffer_addresses[];
extern u32 *packet_write_ptr_g;
extern s32 packet_buffer_index_g;
extern void packet_buffer_update_limits(void);
/* Resets packet writing to the first of the two buffers: takes both buffer addresses from
   `packet_buffer_info`, points the write pointer at buffer 0 and recomputes the limits. */
void packet_buffers_reset(void) {
    u8 *buffer_info = (u8 *)&packet_buffer_info;
    packet_buffer_addresses[0] = *(s32 *)(buffer_info + 0xC);
    packet_buffer_addresses[1] = *(s32 *)(buffer_info + 0x10);
    packet_write_ptr_g = *(u32 **)(buffer_info + 0xC);
    packet_buffer_index_g = 0;
    packet_buffer_update_limits();
}
/* localdecomp:end func_003A94C0 */

/* localdecomp:start func_003A9508 */
extern s32 packet_soft_reserve;
extern s32 packet_hard_reserve;
extern s32 packet_soft_limit;
extern s32 packet_hard_limit;
extern s32 packet_early_limit;
extern u8 packet_buffer_addresses_003A9508[];
extern s32 packet_write_ptr;
extern s32 packet_buffer_size;
extern s32 packet_buffer_index;

/* Switches to the other packet buffer: moves the write pointer to its start and recomputes the
   limit addresses. */
void packet_buffer_swap(void) {
    s32 soft_limit;
    s32 other_index;
    s32 base;
    s32 end;

    other_index = 1 - packet_buffer_index;
    base = *(s32 *)(packet_buffer_addresses_003A9508 + (other_index * 4));
    end = (base + packet_buffer_size) & 0xFFFFE000;
    packet_buffer_index = other_index;
    soft_limit = end - packet_soft_reserve;
    packet_write_ptr = base;
    packet_hard_limit = end - packet_hard_reserve;
    packet_early_limit = soft_limit - 0x2000;
    packet_soft_limit = soft_limit;
}
/* localdecomp:end func_003A9508 */

/* localdecomp:start func_003A9588 */
__asm__(".extern D_001D8014_003A9588, 4");
__asm__(".extern D_001DA060_g_003A3C80, 4");
extern s32 packet_transfer_flags;
extern s32 D_001DA060_g_003A3C80;
extern s32 D_001DA060_003A9588;
extern s32 packet_buffer_size_003A9588;
extern s32 packet_buffer_index_003A9588;
extern s32 packet_buffer_addresses_003A9588[];
extern u32 *packet_write_ptr_003A9588;
extern s32 *sce_dma_get_chan();
extern void sce_dma_send();
extern void flush_cache_syscall();
extern void tie_draw_state_reset();
extern void packet_buffer_swap();
extern void packet_wait_flags(s32);
/* Closes the current packet buffer with an end tag and starts sending it as a DMA chain on
   channel 1, tracking the largest size used. When the buffer overflowed it also waits and swaps
   buffers, except that an overflowing second buffer is dropped instead of sent. */
void packet_buffer_kick(void) {
    s32 used;
    s32 flags;
    s32 peak_used;
    s32 overflowed;
    s32 *channel;
    used = (s32)packet_write_ptr_003A9588 - packet_buffer_addresses_003A9588[packet_buffer_index_003A9588];
    flags = packet_transfer_flags | 0x1F;
    peak_used = D_001DA060_003A9588;
    if (used >= peak_used) peak_used = used;
    packet_transfer_flags = flags;
    overflowed = packet_buffer_size_003A9588 < used;
    D_001DA060_g_003A3C80 = peak_used;
    if (overflowed == 0 || packet_buffer_index_003A9588 == 0) {
        packet_write_ptr_003A9588[0] = 0x70000000;
        packet_write_ptr_003A9588[1] = 0;
        packet_write_ptr_003A9588[2] = 0;
        packet_write_ptr_003A9588[3] = 0;
        channel = sce_dma_get_chan(1);
        *channel |= 0xC0;
        flush_cache_syscall(0);
        sce_dma_send(channel, packet_buffer_addresses_003A9588[packet_buffer_index_003A9588]);
        if (overflowed != 0) {
            packet_wait_flags(1);
            packet_buffer_swap();
        }
    } else {
        *(volatile s32 *)&packet_transfer_flags = 0;
        tie_draw_state_reset();
    }
}
/* localdecomp:end func_003A9588 */

/* localdecomp:start func_003A96A8 */
/* PAL: retail reaches the flag word through $gp (lw $2, -0x489C($gp)), which Ps2EeAs
   only does for a symbol it already knows is small. `packet_transfer_flags` is the same
   address (0x1D8014) and carries the .extern size hint earlier in this file. */
extern s32 packet_transfer_flags;
extern void spin_delay(s32);
/* Waits, spinning in short delays, until none of the bits in `mask` remain set in the packet
   transfer flags (`packet_transfer_flags`). */
void packet_wait_flags(s32 mask) {
    while (packet_transfer_flags & mask) {
        spin_delay(0x400);
    }
}
/* localdecomp:end func_003A96A8 */

/* localdecomp:start func_003A96F0 */
extern u32 *packet_write_ptr_003A96F0;
/* Appends a DMA ref tag to the packet, so that `qwords` quadwords are read from `data`. */
void packet_add_dma_ref(s32 data, u32 qwords) {
    packet_write_ptr_003A96F0[0] = qwords | 0x30000000;
    packet_write_ptr_003A96F0[1] = data;
    packet_write_ptr_003A96F0[2] = 0;
    packet_write_ptr_003A96F0[3] = 0;
    packet_write_ptr_003A96F0 += 4;
}
/* localdecomp:end func_003A96F0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003A9740);

/* localdecomp:start func_003A9748 */
extern u32 *packet_write_ptr_003A9748;
extern void copy_qwords(u32 *, s32, s32);
/* Appends a VIF unpack to the packet that loads `qwords` quadwords (four 32-bit values each) to
   VU address `vu_address`, with the data at `data` copied in after it. */
void packet_add_vu_unpack(u32 vu_address, s32 data, u32 qwords) {
    packet_write_ptr_003A9748[0] = qwords | 0x10000000;
    packet_write_ptr_003A9748[1] = 0;
    packet_write_ptr_003A9748[2] = 0x1000404;
    packet_write_ptr_003A9748[3] = vu_address | (qwords << 16) | 0x6C000000;
    packet_write_ptr_003A9748 += 4;
    copy_qwords(packet_write_ptr_003A9748, data, qwords << 4);
    packet_write_ptr_003A9748 = (u32 *)((u8 *)packet_write_ptr_003A9748 + (qwords << 4));
}
/* localdecomp:end func_003A9748 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003A97F0);

/* localdecomp:start func_003A97F8 */
extern u32 *packet_write_ptr_003A97F8;
/* Appends a packet that writes `value` to the GS register numbered `reg`. */
void packet_set_gs_register(s32 reg, unsigned long value) {
    packet_write_ptr_003A97F8[0] = 0x10000002;
    packet_write_ptr_003A97F8[1] = 0;
    packet_write_ptr_003A97F8[2] = 0;
    packet_write_ptr_003A97F8[3] = 0x50000002;
    packet_write_ptr_003A97F8[4] = 0x8001;
    packet_write_ptr_003A97F8[5] = 0x10000000;
    packet_write_ptr_003A97F8[6] = 0xE;
    packet_write_ptr_003A97F8[7] = 0;
    *(unsigned long *)(packet_write_ptr_003A97F8 + 8) = value;
    packet_write_ptr_003A97F8[10] = reg;
    packet_write_ptr_003A97F8[11] = 0;
    packet_write_ptr_003A97F8 += 12;
}
/* localdecomp:end func_003A97F8 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003A98B0);

/* localdecomp:start func_003A98B8 */
typedef struct { u8 pad[0x150]; s16 w; s16 h; } ScissorScreenSize;
extern ScissorScreenSize screen_state;
extern u32 *packet_write_ptr_003A98B8;
/* Appends a packet that sets the GS scissor rectangle to x0..x1, y0..y1, clamped to the screen
   size. */
void packet_set_scissor(s32 x0, s32 x1, s32 y0, s32 y1) {
    s32 max_x = screen_state.w - 1;
    s32 max_y = screen_state.h - 1;
    if (x0 < 0) x0 = 0;
    if (y0 < 0) y0 = 0;
    if (max_x < x1) x1 = max_x;
    if (max_y < y1) y1 = max_y;
    packet_write_ptr_003A98B8[0] = 0x10000002;
    packet_write_ptr_003A98B8[1] = 0;
    packet_write_ptr_003A98B8[2] = 0;
    packet_write_ptr_003A98B8[3] = 0x50000002;
    packet_write_ptr_003A98B8[4] = 0x8001;
    packet_write_ptr_003A98B8[5] = 0x10000000;
    packet_write_ptr_003A98B8[6] = 0xE;
    packet_write_ptr_003A98B8[7] = 0;
    *(unsigned long *)(packet_write_ptr_003A98B8 + 8) = (unsigned long)x0 | ((unsigned long)x1 << 16) | ((unsigned long)y0 << 32) | ((unsigned long)y1 << 48);
    packet_write_ptr_003A98B8[10] = 0x40;
    packet_write_ptr_003A98B8[11] = 0;
    packet_write_ptr_003A98B8 += 12;
}
/* localdecomp:end func_003A98B8 */

/* localdecomp:start func_003A99D0 */
extern u32 *packet_write_ptr_g;
extern u8 gs_preset_gif_packet[];
/* Appends a reference to the prepared 3-quadword GIF packet `gs_preset_gif_packet` (probably a preset of GS
   register state). */
void packet_add_texflush_tex0(void) {
    packet_write_ptr_g[0] = 0x30000003;
    packet_write_ptr_g[1] = (u32)gs_preset_gif_packet;
    packet_write_ptr_g[2] = 0;
    packet_write_ptr_g[3] = 0x50000003;
    packet_write_ptr_g += 4;
}
/* localdecomp:end func_003A99D0 */

/* localdecomp:start func_003A9A30 */
extern u32 *packet_write_ptr_g;
extern u8 gfx_display_copy_trailer[];
/* Appends a reference to the prepared 3-quadword GIF packet `gfx_display_copy_trailer` (probably a preset of GS
   register state). */
void packet_add_test_alpha(void) {
    packet_write_ptr_g[0] = 0x30000003;
    packet_write_ptr_g[1] = (u32)gfx_display_copy_trailer;
    packet_write_ptr_g[2] = 0;
    packet_write_ptr_g[3] = 0x50000003;
    packet_write_ptr_g += 4;
}
/* localdecomp:end func_003A9A30 */

/* localdecomp:start func_003A9A90 */
extern u32 *packet_write_ptr_g;
extern u8 gs_preset_gif_packet_4qw[];
/* Appends a reference to the prepared 4-quadword GIF packet `gs_preset_gif_packet_4qw` (probably a preset of GS
   register state). */
void packet_add_test_alpha_tex1(void) {
    packet_write_ptr_g[0] = 0x30000004;
    packet_write_ptr_g[1] = (u32)gs_preset_gif_packet_4qw;
    packet_write_ptr_g[2] = 0;
    packet_write_ptr_g[3] = 0x50000004;
    packet_write_ptr_g += 4;
}
/* localdecomp:end func_003A9A90 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003A9AF0);

/* localdecomp:start func_003A9AF8 */
extern u32 *packet_write_ptr_003A9AF8;
extern u8 draw_env_packet[];
extern u8 gs_scissor_regs[];
extern void copy_memory_aligned();
/* Appends a reference to the 9-quadword GIF packet `draw_env_packet`, followed by an inline copy of the
   3 quadwords at `gs_scissor_regs`. */
void packet_add_draw_environment(void) {
    packet_write_ptr_003A9AF8[0] = 0x30000009;
    packet_write_ptr_003A9AF8[1] = (u32)draw_env_packet;
    packet_write_ptr_003A9AF8[2] = 0;
    packet_write_ptr_003A9AF8[3] = 0x50000009;
    packet_write_ptr_003A9AF8 += 4;
    packet_write_ptr_003A9AF8[0] = 0x10000003;
    packet_write_ptr_003A9AF8[1] = 0;
    packet_write_ptr_003A9AF8[2] = 0;
    packet_write_ptr_003A9AF8[3] = 0x50000003;
    packet_write_ptr_003A9AF8 += 4;
    copy_memory_aligned(packet_write_ptr_003A9AF8, gs_scissor_regs, 0x30);
    packet_write_ptr_003A9AF8 = (u32 *)((u8 *)packet_write_ptr_003A9AF8 + 0x30);
}
/* localdecomp:end func_003A9AF8 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003A9BD8);

/* localdecomp:start func_003A9BE8 */
extern void sceGsSetDefLoadImage(s32, s16, s16, s16, s16, s16, s16, s16);
/* Appends the packets that upload a 32-bit w by h image from `src` to GS memory at `dst`, in
   strips of 32 lines, and returns the matching TEX0 register value (without CLUT settings). */
long packet_upload_texture(s32 src, s32 dst, s32 w, s32 h) {
    s32 log2_width, log2_height, width_zeros, height_zeros, last_byte;
    s32 bytes_left, strip_bytes, offset;
    s32 tag;
    width_zeros = plzcw_asm(w);
    log2_width = 0x1E - width_zeros;
    if (w & (w - 1)) log2_width++;
    strip_bytes = w << 7;
    height_zeros = plzcw_asm(h);
    log2_height = 0x1E - height_zeros;
    if (h & (h - 1)) log2_height++;
    bytes_left = w * (h << 2);
    last_byte = bytes_left - 1;
    bytes_left = (last_byte + strip_bytes) & -strip_bytes;
    offset = 0;
    while (bytes_left > 0) {
        *(s32 *)(packet_write_ptr + 0) = 0x10000006;
        *(s32 *)(packet_write_ptr + 4) = 0;
        *(s32 *)(packet_write_ptr + 8) = 0;
        *(s32 *)(packet_write_ptr + 0xC) = 0x50000006;
        bytes_left -= strip_bytes;
        packet_write_ptr = packet_write_ptr + 0x10;
        sceGsSetDefLoadImage(packet_write_ptr, (dst + offset) >> 8, w >> 6, 0, 0, 0, w, 0x20);
        tag = packet_write_ptr;
        packet_write_ptr = tag + 0x60;
        *(s32 *)(tag + 0x60) = (strip_bytes >> 4) | 0x30000000;
        *(s32 *)(packet_write_ptr + 4) = src + offset;
        *(s32 *)(packet_write_ptr + 8) = 0;
        *(s32 *)(packet_write_ptr + 0xC) = (strip_bytes >> 4) | 0x50000000;
        offset += strip_bytes;
        packet_write_ptr = packet_write_ptr + 0x10;
    }
    return (dst >> 8) | ((long)(w >> 6) << 14) | ((long)log2_width << 26) | ((long)log2_height << 30) | (0x8000UL << 19);
}
/* localdecomp:end func_003A9BE8 */

/* localdecomp:start func_003A9DF8 */
extern s32 packet_dma_handler_id;
extern s32 packet_dma_handler_id_alt;
extern void vif1_dma_irq_handler();
extern void dmac_bus_error_handler();
extern s32 add_dmac_handler_syscall();
extern void unmask_dma_interrupt_boot();
/* If not yet installed, enables the channel 1 bit in the DMAC status register and installs two
   interrupt handlers (causes 1 and 15, probably DMAC), then enables cause 1. */
void install_packet_dma_handlers(void) {
    if (packet_dma_handler_id == 0 && packet_dma_handler_id_alt == 0) {
        volatile u32 *dmac_status = (volatile u32 *)0x1000E010;
        if ((*dmac_status & 0x20000) == 0) {
            *(u32 *)0x1000E010 = 0x20000;
        }
        packet_dma_handler_id = add_dmac_handler_syscall(1, vif1_dma_irq_handler, 0);
        packet_dma_handler_id_alt = add_dmac_handler_syscall(0xF, dmac_bus_error_handler, 0);
        unmask_dma_interrupt_boot(1);
    }
}
/* localdecomp:end func_003A9DF8 */

/* localdecomp:start func_003A9E88 */
extern s32 packet_dma_handler_id;
extern s32 packet_dma_handler_id_alt;
extern void remove_dmac_handler_syscall(s32, s32);
extern void mask_dma_interrupt_boot(s32);
/* Undoes the handler installation: toggles off the channel 1 bit of the DMAC status register,
   removes both interrupt handlers and clears their ids. */
void remove_packet_dma_handlers(void) {
    if (*(volatile u32 *)0x1000E010 & 0x20000) {
        *(volatile u32 *)0x1000E010 = 0x20000;
    }
    remove_dmac_handler_syscall(1, packet_dma_handler_id);
    remove_dmac_handler_syscall(15, packet_dma_handler_id_alt);
    mask_dma_interrupt_boot(1);
    packet_dma_handler_id = 0;
    packet_dma_handler_id_alt = 0;
}
/* localdecomp:end func_003A9E88 */
