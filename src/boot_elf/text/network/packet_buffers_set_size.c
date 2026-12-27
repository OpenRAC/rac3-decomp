#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/network/packet_buffers_set_size.h"
#include "structs/hero.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/boot_elf_records.h"
#include "structs/globals_movie.h"
#include "structs/globals_render.h"
#include "structs/globals_save.h"
#include "structs/globals_system.h"
#include "structs/globals_ui.h"
#include "structs/movie_types.h"
#include "structs/network_types.h"
#include "structs/render_types.h"
#include "structs/stream.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void packet_buffer_kick(void);
extern void packet_buffer_swap(void);
extern long packet_upload_texture(s32 src, s32 dst, s32 w, s32 h);
extern void packet_set_gs_register(s32, unsigned long);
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
extern void packet_buffer_kick();
extern void remove_packet_dma_handlers(void);
/* --- end of declarations from other files --- */


/* declarations of 3A56A8.c's earlier functions (tools/port_from_us.py) */
#define QZERO(p) __asm__ __volatile__("sq $0,0x0(%0)" : : "r"(p))
typedef struct { u8 pad[0x1A0]; unsigned long unk_1A0; } Pad;
extern void flush_cache_syscall(s32);
extern void packet_wait_flags();
extern void packet_wait_flags(s32);
extern void flush_cache_syscall();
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
extern struct PacketBufferInfo packet_buffer_info;
extern u32 *packet_write_ptr_g;
extern s32 packet_buffer_index_g;
/* Resets packet writing to the first of the two buffers: takes both buffer addresses from
   `packet_buffer_info`, points the write pointer at buffer 0 and recomputes the limits. */
void packet_buffers_reset(void) {
    struct PacketBuffersResetBufferInfo *buffer_info = &packet_buffer_info;
    packet_buffer_addresses[0] = buffer_info->unk_0C;
    packet_buffer_addresses[1] = buffer_info->unk_10;
    packet_write_ptr_g = buffer_info->unk_0C;
    packet_buffer_index_g = 0;
    packet_buffer_update_limits();
}
/* localdecomp:end func_003A94C0 */

/* localdecomp:start func_003A9508 */
extern u8 packet_buffer_addresses_003A9508[];
extern s32 packet_write_ptr;

/* Switches to the other packet buffer: moves the write pointer to its start and recomputes the
   limit addresses. */
void packet_buffer_swap(void) {
    s32 soft_limit;
    s32 other_index;
    s32 base;
    s32 end;

    other_index = 1 - packet_buffer_index;
    base = ((s32 *)packet_buffer_addresses_003A9508)[other_index];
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
extern void tie_draw_state_reset();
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
/*
 * PAL: retail reaches the flag word through $gp (lw $2, -0x489C($gp)), which Ps2EeAs only does for
 * a symbol it already knows is small.
 */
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
    *(unsigned long *)&packet_write_ptr_003A97F8[8] = value;
    packet_write_ptr_003A97F8[10] = reg;
    packet_write_ptr_003A97F8[11] = 0;
    packet_write_ptr_003A97F8 += 12;
}
/* localdecomp:end func_003A97F8 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003A98B0);

/* localdecomp:start func_003A98B8 */
extern struct ScreenState screen_state;
extern u32 *packet_write_ptr_003A98B8;
/* Appends a packet that sets the GS scissor rectangle to x0..x1, y0..y1, clamped to the screen
   size. */
void packet_set_scissor(s32 x0, s32 x1, s32 y0, s32 y1) {
    s32 max_x = screen_state.width - 1;
    s32 max_y = screen_state.height - 1;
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
    *(unsigned long *)&packet_write_ptr_003A98B8[8] = (unsigned long)x0 | ((unsigned long)x1 << 16) | ((unsigned long)y0 << 32) | ((unsigned long)y1 << 48);
    packet_write_ptr_003A98B8[10] = 0x40;
    packet_write_ptr_003A98B8[11] = 0;
    packet_write_ptr_003A98B8 += 12;
}
/* localdecomp:end func_003A98B8 */

/* localdecomp:start func_003A99D0 */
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

typedef struct {
    /* 0x00 */ u8 pad_00[0x60];
    /* 0x60 */ s32 unk_60;
} PacketBuffersSetSizeTag;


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
        *(s32 *)&((DmaTag *)packet_write_ptr)->a = 0x10000006;
        *(s32 *)&((DmaTag *)packet_write_ptr)->b = 0;
        *(s32 *)&((DmaTag *)packet_write_ptr)->c = 0;
        *(s32 *)&((DmaTag *)packet_write_ptr)->d = 0x50000006;
        bytes_left -= strip_bytes;
        packet_write_ptr = packet_write_ptr + 0x10;
        sceGsSetDefLoadImage(packet_write_ptr, (dst + offset) >> 8, w >> 6, 0, 0, 0, w, 0x20);
        tag = packet_write_ptr;
        packet_write_ptr = tag + 0x60;
        *(s32 *)&((PacketBuffersSetSizeTag *)tag)->unk_60 = (strip_bytes >> 4) | 0x30000000;
        *(s32 *)&((DmaTag *)packet_write_ptr)->b = src + offset;
        *(s32 *)&((DmaTag *)packet_write_ptr)->c = 0;
        *(s32 *)&((DmaTag *)packet_write_ptr)->d = (strip_bytes >> 4) | 0x50000000;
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
