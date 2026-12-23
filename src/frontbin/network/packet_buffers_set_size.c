#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/network/packet_buffers_set_size.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void packet_buffer_swap(void);
extern long packet_upload_texture(s32 src, s32 dst, s32 w, s32 h);
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void packet_buffer_swap();
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
typedef struct {
    u8 pad[0x84];
    s32 f84;
} PacketBufferInfo;
extern void packet_buffers_set_size(void);
extern void install_packet_dma_handlers(void);
extern void packet_set_gs_register(s32, unsigned long);
extern void packet_wait_flags(s32);
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void packet_add_test_alpha_tex1(void);
extern void packet_add_test_alpha(void);
extern void packet_add_texflush_tex0();
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void packet_add_dma_ref(s32, u32);
extern void packet_add_draw_environment(void);
extern void packet_set_scissor(s32, s32, s32, s32);
extern void packet_buffer_kick();
extern void packet_buffers_reset(void);
extern void remove_packet_dma_handlers();


extern u32 level_current;
extern u32 level_packet_buffer_sizes[];
extern s32 packet_buffer_size;
extern s32 packet_limit_reserve;
extern void packet_buffer_update_limits(void);
/* localdecomp:start func_003A9050 */
extern u8 *particle_pool_slots_003A9050;
extern s32 func_0038DFB8_003A9050(s32, s32, f32);
extern f32 func_0038DE98_003A9050(f32, f32);
extern f32 func_003828C0_003A9050(f32, f32);
extern void func_0038D200_003A9050(f32 *, void *, f32);
extern s32 func_0038CEB0_003A9050(void *);
typedef struct { u8 pad0[0x24]; f32 f24; f32 f28; u8 pad2C[4]; s32 f30; u8 pad34[4]; s32 f38; s32 f3C; u8 pad40[8]; s32 f48; s32 f4C; } E_3A3028_003A9050;
extern E_3A3028_003A9050 *particle_pool_slots_003A8850_003A9050;
extern f32 screen_particle_alpha_scale;
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; } E_3A3128_003A9050;
extern s32 iop_upload_base;
extern s32 iop_upload_size;
extern s32 iop_upload_cursor;
extern s32 iop_upload_record_count;
extern E_3A3128_003A9050 iop_upload_records[];
extern s32 sif_set_dma_syscall();
extern u8 movie_id_bases;
extern s32 front_movie_ring_first_base;
extern s32 front_movie_ring_first_size_003A9050;
extern s32 front_movie_ring_second_base;
extern s32 front_movie_ring_second_size;
extern s32 front_movie_ring_offset_003A9050;
extern void func_0038CFA8_003A9050(s32, s32);
extern u32 front_movie_ring_offset_003A8BE8_003A9050;
extern u32 front_movie_ring_first_size_003A8BE8_003A9050;
extern s32 front_movie_ring_first_base;
extern s32 front_movie_ring_second_base;
extern s32 func_003A8B28_003A9050(s32);
extern s32 queued_movie_size;
extern u8 movie_seen_flags[];
extern s32 popup_queue[];
extern u8 current_language[];
extern u8 disc_toc[];
extern void func_00392F98_003A9050(s32 *);
extern void func_003A8D38(s32, s32, s32, s32, s32);
extern u8 sound_slots_base[];
extern s32 queued_movie_sector;
extern s32 queued_movie_size;
extern s32 queued_movie_entry;
extern s32 queued_movie_language;
extern s32 queued_movie_special;
extern s32 front_movie_saved_music_track_003A9050;
extern s16 music_primary_track[];
extern void snd_queue_command_50();
extern void flush_cache_syscall_003A9050();
extern void func_003A5830();
extern void func_003A2028();
extern void func_0038A618();
extern void func_003A1140();
extern s32 movie_play_flags;
extern void *front_movie_saved_music_track_003A8E10;
extern u8 sound_slots_base[];
extern void (*front_movie_done_callback)(s32);
extern s32 D_00227460_003A9050[];
extern s32 game_mode_pending;
extern s32 front_movie_done_callback_arg;
extern void func_0038A618(s32);
extern void func_003A1D30(void *, s32, s32);
extern void func_003A2100(void);
extern s32 level_1_requested[];
extern s16 D_0016C5A8_003A9050[];
extern s32 movie_play_flags;
extern void func_003931D0(s32, s32);
extern void func_0038CF30();

extern u32 level_current_003A9050;
extern u32 level_packet_buffer_sizes_003A9050[];
extern s32 packet_buffer_size_003A9050;
extern s32 packet_limit_reserve_003A9050;
extern void packet_buffer_update_limits_003A9050(void);

/* Sets the size of each display-list (DMA packet) buffer from a table indexed by `level_current`
   (entry 0 when out of range) and a 0x1E000-byte reserve, then recomputes the buffer limits. */
void packet_buffers_set_size(void) {
    u32 index = level_current_003A9050;

    if (index >= 0x25) {
        index = 0;
    }
    packet_limit_reserve_003A9050 = 0x1E000;
    packet_buffer_size_003A9050 = level_packet_buffer_sizes_003A9050[index];
    packet_buffer_update_limits_003A9050();
}
/* localdecomp:end func_003A9050 */

extern s32 packet_buffer_index;
extern s32 packet_buffers[];
extern s32 packet_buffer_size;
extern s32 packet_limit_reserve;
extern s32 packet_hard_limit_reserve;
extern s32 packet_limit;
extern s32 packet_hard_limit;
extern s32 packet_early_limit;
/* localdecomp:start func_003A90A0 */
/* Retail reaches `packet_limit_reserve`, `packet_hard_limit_reserve`, `packet_buffer_size`, `packet_buffer_index` and
   `packet_hard_limit`/38 through lui/%lo; `packet_limit` through $gp (same as `packet_buffer_swap`). */
__asm__(".extern D_001D5BA4, 16");
__asm__(".extern D_001D5BA8, 16");
__asm__(".extern D_001D9D34, 16");
__asm__(".extern D_001D9D38, 16");
__asm__(".extern D_001DA058, 16");
__asm__(".extern D_001DA05C, 16");

/* Recomputes the limit addresses of the current packet buffer: its end, rounded down to 8 KB,
   less each of the two reserves, plus a third limit 0x2000 bytes below the first. */
void packet_buffer_update_limits(void) {
    u32 end = (packet_buffers[packet_buffer_index] + packet_buffer_size) & 0xFFFFE000;
    s32 soft_limit = end - packet_limit_reserve;
    packet_hard_limit = end - packet_hard_limit_reserve;
    packet_early_limit = soft_limit - 0x2000;
    packet_limit = soft_limit;
}
/* localdecomp:end func_003A90A0 */

extern PacketBufferInfo memory_regions;
extern s32 packet_buffers[];
extern u32 *front_dma_cursor_g;
extern s32 packet_buffer_index_g;
extern void packet_buffer_update_limits(void);
/* localdecomp:start func_003A9108 */
extern PacketBufferInfo memory_regions_003A9108;
extern s32 packet_buffers_003A9108[];
extern u32 *front_dma_cursor_g_003A9108;
extern s32 packet_buffer_index_g_003A9108;
extern void packet_buffer_update_limits_003A9108(void);
/* Resets packet writing to the first of the two buffers: takes both buffer addresses from
   `memory_regions`, points the write pointer at buffer 0 and recomputes the limits. */
void packet_buffers_reset(void) {
    u8 *buffer_info = (u8 *)&memory_regions_003A9108;
    packet_buffers_003A9108[0] = *(s32 *)(buffer_info + 0xC);
    packet_buffers_003A9108[1] = *(s32 *)(buffer_info + 0x10);
    front_dma_cursor_g_003A9108 = *(u32 **)(buffer_info + 0xC);
    packet_buffer_index_g_003A9108 = 0;
    packet_buffer_update_limits_003A9108();
}
/* localdecomp:end func_003A9108 */

/* `packet_buffer_swap` (frontbin), PAL retail bytes, compiled with the file's own flags
   (src/frontbin/3A53E8.c: -mvu0-use-vf0-vf2 -O2 -G8 -fopt-stack -mno-check-zero-division).

   Retail reaches `packet_limit_reserve`, `packet_hard_limit_reserve`, `front_dma_cursor`, `packet_buffer_size`, `packet_buffer_index`,
   `packet_hard_limit` and `packet_early_limit` through lui/%lo and `packet_limit` through $gp.  With
   -G8 every one of them is small data, so gcc emits a $gp reference and the
   assembler keeps it.  The size hints below tell the assembler these seven
   are not small data (16 > the -G8 limit), so it expands each $gp reference
   into the lui/%lo form retail has; `packet_limit` keeps no hint and stays on
   $gp, as in retail. */

/* localdecomp:start func_003A9150 */
extern s32 packet_limit_reserve;
extern s32 packet_hard_limit_reserve;
extern s32 packet_limit;
extern s32 packet_hard_limit;
extern s32 packet_early_limit;
extern u8 packet_buffers_003A9150[];
extern s32 front_dma_cursor;
extern s32 packet_buffer_size;
extern s32 packet_buffer_index;

/* Ps2EeAs (retail's assembler) did not know these sizes and used lui/%lo;
   the size hints reproduce that with the file's own assembler. */
__asm__(".extern D_001D5BA4, 16");
__asm__(".extern D_001D5BA8, 16");
__asm__(".extern D_001D9D34, 16");
__asm__(".extern D_001D9D38, 16");
__asm__(".extern D_001DA050, 16");
__asm__(".extern D_001DA058, 16");
__asm__(".extern D_001DA05C, 16");

/* Switches to the other packet buffer: moves the write pointer to its start and recomputes the
   limit addresses. */
void packet_buffer_swap(void) {
    s32 soft_limit;
    s32 other_index;
    s32 base;
    s32 end;

    other_index = 1 - packet_buffer_index;
    base = *(s32 *)(packet_buffers_003A9150 + (other_index * 4));
    end = (base + packet_buffer_size) & 0xFFFFE000;
    packet_buffer_index = other_index;
    soft_limit = end - packet_limit_reserve;
    front_dma_cursor = base;
    packet_hard_limit = end - packet_hard_limit_reserve;
    packet_early_limit = soft_limit - 0x2000;
    packet_limit = soft_limit;
}
/* localdecomp:end func_003A9150 */

extern volatile s32 packet_busy_flags_003A91D0;
extern s32 D_001DA060_g_003A91D0;
extern s32 D_001DA060_003A91D0;
extern s32 packet_buffer_size_003A91D0;
extern s32 packet_buffer_index_003A91D0;
extern s32 packet_buffers_003A91D0[];
extern u32 *front_dma_cursor_003A91D0;
extern s32 *sce_dma_get_chan();
extern void sce_dma_send();
extern void flush_cache_syscall();
extern void tie_draw_state_reset();
extern void packet_buffer_swap();
/* localdecomp:start func_003A91D0 */
__asm__(".extern D_001D8014_003A91D0, 4");
__asm__(".extern D_001DA060_g_003A91D0, 4");
/* DMA busy flags: the DMA interrupt handler `vif1_dma_irq_handler` clears their bits. */
extern volatile s32 packet_busy_flags_003A91D0;
extern s32 D_001DA060_g_003A91D0;
extern s32 D_001DA060_003A91D0;
extern s32 packet_buffer_size_003A91D0;
extern s32 packet_buffer_index_003A91D0;
extern s32 packet_buffers_003A91D0[];
extern u32 *front_dma_cursor_003A91D0;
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
    s32 overflowed;
    s32 peak_used;
    s32 *channel;
    used = (s32)front_dma_cursor_003A91D0 - packet_buffers_003A91D0[packet_buffer_index_003A91D0];
    flags = packet_busy_flags_003A91D0 | 0x1F;
    peak_used = D_001DA060_003A91D0;
    if (used >= peak_used) peak_used = used;
    packet_busy_flags_003A91D0 = flags;
    overflowed = packet_buffer_size_003A91D0 < used;
    D_001DA060_g_003A91D0 = peak_used;
    if (0 == overflowed || packet_buffer_index_003A91D0 == 0) {
        front_dma_cursor_003A91D0[0] = 0x70000000;
        front_dma_cursor_003A91D0[1] = 0;
        front_dma_cursor_003A91D0[2] = 0;
        front_dma_cursor_003A91D0[3] = 0;
        channel = sce_dma_get_chan(1);
        *channel |= 0xC0;
        flush_cache_syscall(0);
        sce_dma_send(channel, packet_buffers_003A91D0[packet_buffer_index_003A91D0]);
        if (overflowed != 0) {
            packet_wait_flags(1);
            packet_buffer_swap();
        }
    } else {
        packet_busy_flags_003A91D0 = 0;
        tie_draw_state_reset();
    }
}
/* localdecomp:end func_003A91D0 */

/* localdecomp:start func_003A92F0 */
__asm__(".extern D_001D8014, 4");
extern s32 packet_busy_flags;
extern void spin_delay(s32);
/* Waits, spinning in short delays, until none of the bits in mask remain set in the packet
   transfer flags (`packet_busy_flags`). */
void packet_wait_flags(s32 mask) {
    while (packet_busy_flags & mask) {
        spin_delay(0x400);
    }
}
/* localdecomp:end func_003A92F0 */

extern u32 *front_dma_cursor_003A9338;
/* localdecomp:start func_003A9338 */
extern u32 *front_dma_cursor_003A9338_003A9338;
/* Appends a DMA ref tag to the packet, so that qwords quadwords are read from data. */
void packet_add_dma_ref(s32 data, u32 qwords) {
    front_dma_cursor_003A9338_003A9338[0] = qwords | 0x30000000;
    front_dma_cursor_003A9338_003A9338[1] = data;
    front_dma_cursor_003A9338_003A9338[2] = 0;
    front_dma_cursor_003A9338_003A9338[3] = 0;
    front_dma_cursor_003A9338_003A9338 += 4;
}
/* localdecomp:end func_003A9338 */

LINKER_REMNANT("asm/remnants", func_003A9388);

/* PAL candidate for `packet_add_vu_unpack`.
 *
 * Retail reaches the packet pointer global two different ways in this one
 * function: the reads (and the last write) are the split lui/lw form, while the
 * write in the jal delay slot is a $gp relative store.  That is the documented
 * "mixed access in one function" shape: the assembler expands a $gp access of a
 * symbol it knows is not small data into lui/lw, and keeps $gp in a branch
 * delay slot where it cannot expand.
 *
 * So the reads use an alias of the global whose size the assembler is told
 * (16, not small data), and the delay slot store uses the file's own sized
 * declaration, which stays $gp relative. */

/* localdecomp:start func_003A9390 */
extern u32 *front_dma_cursor_003A9390;
extern void copy_qwords(u32 *, s32, s32);
extern u32 *front_dma_cursor_003A9390_x;
__asm__(".extern D_001DA050_003A9390_x, 16");
/* Appends a VIF unpack to the packet that loads qwords quadwords (four 32-bit values each) to VU
   address vu_address, with the data copied in after it. */
void packet_add_vu_unpack(u32 vu_address, s32 data, u32 qwords) {
    front_dma_cursor_003A9390_x[0] = qwords | 0x10000000;
    front_dma_cursor_003A9390_x[1] = 0;
    front_dma_cursor_003A9390_x[2] = 0x1000404;
    front_dma_cursor_003A9390_x[3] = vu_address | (qwords << 16) | 0x6C000000;
    front_dma_cursor_003A9390 = (u32 *)((u8 *)front_dma_cursor_003A9390_x + 0x10);
    copy_qwords(front_dma_cursor_003A9390, data, qwords << 4);
    front_dma_cursor_003A9390_x = (u32 *)((u8 *)front_dma_cursor_003A9390_x + (qwords << 4));
}
/* localdecomp:end func_003A9390 */

LINKER_REMNANT("asm/remnants", func_003A9438);

extern u32 *front_dma_cursor_003A9440;
/* localdecomp:start func_003A9440 */
/* Appends a packet that writes value to the GS register numbered reg. */
void packet_set_gs_register(s32 reg, unsigned long value)
{
    *(u32 *)(front_dma_cursor + 0) = 0x10000002u;
    *(u32 *)(front_dma_cursor + 4) = 0;
    *(u32 *)(front_dma_cursor + 8) = 0;
    *(u32 *)(front_dma_cursor + 12) = 0x50000002u;
    *(u32 *)(front_dma_cursor + 16) = 0x8001u;
    *(u32 *)(front_dma_cursor + 20) = 0x10000000u;
    *(u32 *)(front_dma_cursor + 24) = 0x0eu;
    *(u32 *)(front_dma_cursor + 28) = 0;
    *(unsigned long *)(front_dma_cursor + 32) = value;
    *(u32 *)(front_dma_cursor + 40) = reg;
    *(u32 *)(front_dma_cursor + 44) = 0;
    front_dma_cursor += 48;
}
/* localdecomp:end func_003A9440 */

LINKER_REMNANT("asm/remnants", func_003A94F8);

/* PAL candidate for `packet_set_scissor` (US draft func_003A3FB0).

   Retail reaches the global pointer `front_dma_cursor` through `lui`/`lw` for every
   load of the pointer - the address is re-materialised in the register each
   load goes into - but through `$gp` for the store that writes the advanced
   pointer back.  One symbol cannot be reached both ways, so the loads use
   their own name and the store uses the sized one, exactly like the matched
   `dma_link_texture_side_chain` in this repository does for the same global (0x1DA050). */

/* localdecomp:start func_003A9500 */
typedef struct { u8 pad[0x150]; s16 w; s16 h; } ScissorScreenSize;
extern ScissorScreenSize front_display_settings;
extern u32 *front_dma_cursor_003A9500;
extern u32 *front_dma_cursor_003A9500_lui;
__asm__(".extern D_001DA050_003A9500_lui, 16");
/* Appends a packet that sets the GS scissor rectangle to x0..x1, y0..y1, clamped to the screen
   size. */
void packet_set_scissor(s32 x0, s32 x1, s32 y0, s32 y1) {
    s32 max_x = front_display_settings.w - 1;
    s32 max_y = front_display_settings.h - 1;
    if (x0 < 0) x0 = 0;
    if (y0 < 0) y0 = 0;
    if (max_x < x1) x1 = max_x;
    if (max_y < y1) y1 = max_y;
    front_dma_cursor_003A9500_lui[0] = 0x10000002;
    front_dma_cursor_003A9500_lui[1] = 0;
    front_dma_cursor_003A9500_lui[2] = 0;
    front_dma_cursor_003A9500_lui[3] = 0x50000002;
    front_dma_cursor_003A9500_lui[4] = 0x8001;
    front_dma_cursor_003A9500_lui[5] = 0x10000000;
    front_dma_cursor_003A9500_lui[6] = 0xE;
    front_dma_cursor_003A9500_lui[7] = 0;
    *(unsigned long *)(front_dma_cursor_003A9500_lui + 8) = (unsigned long)x0 | ((unsigned long)x1 << 16) | ((unsigned long)y0 << 32) | ((unsigned long)y1 << 48);
    front_dma_cursor_003A9500_lui[10] = 0x40;
    front_dma_cursor_003A9500_lui[11] = 0;
    front_dma_cursor_003A9500 = front_dma_cursor_003A9500_lui + 12;
}
/* localdecomp:end func_003A9500 */

extern u32 *front_dma_cursor_g;
extern u8 gif_packet_texflush_tex0[];
/* localdecomp:start func_003A9618 */
extern u32 *front_dma_cursor_g_003A9618;
extern u8 gif_packet_texflush_tex0_003A9618[];
/* Appends a reference to the prepared 3-quadword GIF packet `gif_packet_texflush_tex0` (probably a preset of GS
   register state). */
void packet_add_texflush_tex0(void) {
    front_dma_cursor_g_003A9618[0] = 0x30000003;
    front_dma_cursor_g_003A9618[1] = (u32)gif_packet_texflush_tex0_003A9618;
    front_dma_cursor_g_003A9618[2] = 0;
    front_dma_cursor_g_003A9618[3] = 0x50000003;
    front_dma_cursor_g_003A9618 += 4;
}
/* localdecomp:end func_003A9618 */

extern u32 *front_dma_cursor_g;
extern u8 gif_packet_test_alpha[];
/* localdecomp:start func_003A9678 */
extern u32 *front_dma_cursor_g_003A9678;
extern u8 gif_packet_test_alpha_003A9678[];
/* Appends a reference to the prepared 3-quadword GIF packet `gif_packet_test_alpha` (probably a preset of GS
   register state). */
void packet_add_test_alpha(void) {
    front_dma_cursor_g_003A9678[0] = 0x30000003;
    front_dma_cursor_g_003A9678[1] = (u32)gif_packet_test_alpha_003A9678;
    front_dma_cursor_g_003A9678[2] = 0;
    front_dma_cursor_g_003A9678[3] = 0x50000003;
    front_dma_cursor_g_003A9678 += 4;
}
/* localdecomp:end func_003A9678 */

extern u32 *front_dma_cursor_g;
extern u8 gif_packet_test_alpha_tex1[];
/* localdecomp:start func_003A96D8 */
/* `packet_add_test_alpha_tex1`: PAL frontbin. Retail reads `front_dma_cursor` through lui/%lo (not $gp) and
   writes it back through $gp in the jr delay slot: the reads use a per-function alias
   declared sized 16 for the assembler, the final store uses the file's sized global. */
__asm__(".extern D_001DA050_003A96D8, 16");
extern u32 *front_dma_cursor_003A96D8;

/* Appends a reference to the prepared 4-quadword GIF packet `gif_packet_test_alpha_tex1` (probably a preset of GS
   register state). */
void packet_add_test_alpha_tex1(void) {
    front_dma_cursor_003A96D8[0] = 0x30000004;
    front_dma_cursor_003A96D8[1] = (u32)gif_packet_test_alpha_tex1;
    front_dma_cursor_003A96D8[2] = 0;
    front_dma_cursor_003A96D8[3] = 0x50000004;
    front_dma_cursor_g = front_dma_cursor_003A96D8 + 4;
}
/* localdecomp:end func_003A96D8 */

LINKER_REMNANT("asm/remnants", func_003A9738);

extern u32 *front_dma_cursor_003A9740;
extern u8 draw_env_packet[];
extern u8 scissor_packet[];
extern void copy_memory_aligned();
/* localdecomp:start func_003A9740 */
__asm__(".extern D_001DA050_003A9740, 16");
extern u32 *front_dma_cursor_003A9740;
extern u8 draw_env_packet[];
extern u8 scissor_packet[];
extern void copy_memory_aligned();
/* Appends a reference to the prepared 9-quadword GIF packet `draw_env_packet`, then an inline
   3-quadword GIF packet copied from `scissor_packet`. */
void packet_add_draw_environment(void) {
    front_dma_cursor_003A9740[0] = 0x30000009;
    front_dma_cursor_003A9740[1] = (u32)draw_env_packet;
    front_dma_cursor_003A9740[2] = 0;
    front_dma_cursor_003A9740[3] = 0x50000009;
    front_dma_cursor_003A9740 += 4;
    front_dma_cursor_003A9740[0] = 0x10000003;
    front_dma_cursor_003A9740[1] = 0;
    front_dma_cursor_003A9740[2] = 0;
    front_dma_cursor_003A9740[3] = 0x50000003;
    front_dma_cursor_g = front_dma_cursor_003A9740 + 4;
    copy_memory_aligned(front_dma_cursor_003A9740 + 4, scissor_packet, 0x30);
    front_dma_cursor_003A9740 = (u32 *)((u8 *)front_dma_cursor_003A9740 + 0x30);
}
/* localdecomp:end func_003A9740 */

LINKER_REMNANT("asm/remnants", func_003A9820);

extern void sceGsSetDefLoadImage(s32, s16, s16, s16, s16, s16, s16, s16);
/* localdecomp:start func_003A9830 */
#include "vu0.h"
/* Appends the packets that upload a 32-bit w by h image from src to GS memory at dst, in strips
   of 32 lines, and returns the matching TEX0 register value (without CLUT settings). */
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
        *(s32 *)(front_dma_cursor + 0) = 0x10000006;
        *(s32 *)(front_dma_cursor + 4) = 0;
        *(s32 *)(front_dma_cursor + 8) = 0;
        *(s32 *)(front_dma_cursor + 0xC) = 0x50000006;
        bytes_left -= strip_bytes;
        front_dma_cursor = front_dma_cursor + 0x10;
        sceGsSetDefLoadImage(front_dma_cursor, (dst + offset) >> 8, w >> 6, 0, 0, 0, w, 0x20);
        tag = front_dma_cursor;
        front_dma_cursor = tag + 0x60;
        *(s32 *)(tag + 0x60) = (strip_bytes >> 4) | 0x30000000;
        *(s32 *)(front_dma_cursor + 4) = src + offset;
        *(s32 *)(front_dma_cursor + 8) = 0;
        *(s32 *)(front_dma_cursor + 0xC) = (strip_bytes >> 4) | 0x50000000;
        offset += strip_bytes;
        front_dma_cursor = front_dma_cursor + 0x10;
    }
    return (dst >> 8) | ((long)(w >> 6) << 14) | ((long)log2_width << 26) | ((long)log2_height << 30) | (0x8000UL << 19);
}
/* localdecomp:end func_003A9830 */

/* Candidate for `install_packet_dma_handlers` (PAL frontbin).
   Retail reaches `vif1_dma_handler_id`/`dmac_bus_error_handler_id` with lui/lo (not $gp): the compiler emits a
   plain `lw $2,sym` for a small-data scalar and the assembler turns that into the
   $gp form because the symbol's size (4) says it is small data.  Declaring the size
   as 16 before the first use tells the assembler the symbol is not small data, so
   it expands the macro to lui + access, the way retail has it. */

/* localdecomp:start func_003A9A40 */
__asm__(".extern D_001DA068, 16");
__asm__(".extern D_001DA06C, 16");
extern s32 vif1_dma_handler_id;
extern s32 dmac_bus_error_handler_id;
extern void vif1_dma_irq_handler();
extern void dmac_bus_error_handler();
extern s32 add_dmac_handler_syscall();
extern void unmask_dma_interrupt_boot();
/* If not yet installed, enables the channel 1 bit in the DMAC status register and installs two
   interrupt handlers (causes 1 and 15, probably DMAC), then enables cause 1. */
void install_packet_dma_handlers(void) {
    if (vif1_dma_handler_id == 0 && dmac_bus_error_handler_id == 0) {
        volatile u32 *dmac_status = (volatile u32 *)0x1000E010;
        if ((*dmac_status & 0x20000) == 0) {
            *(u32 *)0x1000E010 = 0x20000;
        }
        vif1_dma_handler_id = add_dmac_handler_syscall(1, vif1_dma_irq_handler, 0);
        dmac_bus_error_handler_id = add_dmac_handler_syscall(0xF, dmac_bus_error_handler, 0);
        unmask_dma_interrupt_boot(1);
    }
}
/* localdecomp:end func_003A9A40 */

extern s32 vif1_dma_handler_id;
extern s32 dmac_bus_error_handler_id;
extern void remove_dmac_handler_syscall(s32, s32);
extern void mask_dma_interrupt_boot(s32);
/* localdecomp:start func_003A9AD0 */
/* Undoes the handler installation: toggles off the channel 1 bit of the DMAC status register,
   removes both interrupt handlers and clears their ids. Same code as boot_elf's func_003A9E88. */
void remove_packet_dma_handlers(void) {
    if (*(volatile u32 *)0x1000E010 & 0x20000) {
        *(volatile u32 *)0x1000E010 = 0x20000;
    }
    remove_dmac_handler_syscall(1, vif1_dma_handler_id);
    remove_dmac_handler_syscall(15, dmac_bus_error_handler_id);
    mask_dma_interrupt_boot(1);
    vif1_dma_handler_id = 0;
    dmac_bus_error_handler_id = 0;
}
/* localdecomp:end func_003A9AD0 */

ASM_FUNC("asm/handwritten", func_003A9B40);

ASM_FUNC("asm/handwritten", func_003A9C40);
