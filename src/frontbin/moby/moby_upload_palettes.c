#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/moby/moby_upload_palettes.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_003C33C8 */
typedef struct { u8 pB_[0xB]; u8 bB; u8 pC[0x14]; s32 f20; } T_3BDEA8;
typedef struct { u8 p0[0x24]; T_3BDEA8 *f24; } O_3BDEA8;
extern u8 *moby_palette_queue_end;
extern u8 moby_palette_queue[];
extern u8 moby_palette_upload_template[];
extern u8 gif_packet_texflush_tex0[];
extern void copy_qwords();
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern int front_dma_cursor;
typedef struct { u8 pB_[0xB]; u8 bB; u8 pC[0x14]; s32 f20; } MobyPaletteClass;
typedef struct { u8 p0[0x24]; MobyPaletteClass *f24; } MobyPaletteOwner;
extern u8 *moby_palette_queue_end;
extern u8 moby_palette_queue[];
extern u8 moby_palette_upload_template[];
extern u8 gif_packet_texflush_tex0[];
extern void copy_qwords();
extern void copy_qwords(u32 *, s32, s32);

/* For each 8-byte entry queued between `moby_palette_queue` and `moby_palette_queue_end` (a DMA packet to patch, and a
   moby with a palette number in its low 4 bits), builds uploads of that alternate palette for
   each of the moby class's textures and splices them into the DMA chain at the packet. Probably
   the color variants of mobys. */
void moby_upload_palettes(void) {
    u32 *skip_tag;
    u8 *entry;
    if (moby_palette_queue_end == moby_palette_queue) return;
    skip_tag = (u32 *)front_dma_cursor;
    front_dma_cursor = (int)(skip_tag + 4);
    for (entry = moby_palette_queue; entry < moby_palette_queue_end; entry += 8) {
        u32 *tag = *(u32 **)entry;
        u32 b = *(u32 *)(entry + 4);
        MobyPaletteOwner *moby;
        MobyPaletteClass *moby_class;
        s32 palettes_per_texture, texture_count, palette;
        s32 palette_data;
        s32 i;
        tag[0] = 0x20000000;
        palette = b & 0xF;
        moby = (MobyPaletteOwner *)(b & ~0xF);
        tag[1] = front_dma_cursor;
        tag[3] = 0x11000000;
        moby_class = moby->f24;
        texture_count = moby_class->bB >> 4;
        palettes_per_texture = moby_class->bB & 0xF;
        palette_data = moby_class->f20 - ((palettes_per_texture * texture_count) << 10) - 0x10;
        for (i = 0; i < texture_count; i++) {
            s16 h = ((s16 *)palette_data)[i];
            copy_qwords(front_dma_cursor, moby_palette_upload_template, 0x70);
            ((s16 *)front_dma_cursor)[0x12] = h;
            ((u32 *)front_dma_cursor)[0x19] = palette_data + (palette << 10) + 0x10 + ((i * palettes_per_texture) << 10);
            front_dma_cursor = front_dma_cursor + 0x70;
        }
        ((u32 *)front_dma_cursor)[0] = 0x30000003;
        ((u32 *)front_dma_cursor)[1] = (u32)gif_packet_texflush_tex0;
        ((u32 *)front_dma_cursor)[2] = 0;
        ((u32 *)front_dma_cursor)[3] = 0x50000003;
        front_dma_cursor = front_dma_cursor + 0x10;
        ((u32 *)front_dma_cursor)[0] = 0x20000000;
        ((u32 *)front_dma_cursor)[1] = (u32)(tag + 4);
        ((u32 *)front_dma_cursor)[2] = 0;
        ((u32 *)front_dma_cursor)[3] = 0;
        front_dma_cursor = front_dma_cursor + 0x10;
    }
    skip_tag[0] = 0x20000000;
    skip_tag[1] = front_dma_cursor;
    skip_tag[2] = 0;
    skip_tag[3] = 0;
}
/* localdecomp:end func_003C33C8 */

/* `moby_anim_proc_run`: from the US C of func_003BE0D0 (rac3-uya-decomp, commit 13cf5c5), matched here with
   this file's flags. */

/* Retail reaches the word at 0x001D9D30 through lui/lw in the destination register, not $gp: the
   assembler's expansion, through an alias declared sized with an `.extern X, 16` hint (docs/wiki/Matching-Patterns.md: gcc leaves the access to the assembler as one macro, which the hint makes it expand with lui, as SN's single-pass Ps2EeAs did). */


/* localdecomp:start func_003C35F0 */
extern s32 packet_limit;
__asm__(".extern D_001D9D30_003C35F0, 16");
extern u8 moby_anim_scratch_init[];
extern s32 packet_early_limit;
extern void flush_cache_syscall(s32);
extern void copy_qwords(u32 *, s32, s32);
extern void moby_anim_proc();
/* Flushes the cache, copies 0x800 bytes from `moby_anim_scratch_init` to the scratchpad at 0x70003800, then
   runs the moby animation processor on `packet_limit` and `packet_early_limit`. */
void moby_anim_proc_run(void) {
    flush_cache_syscall(0);
    copy_qwords((u32 *)0x70003800, (s32)moby_anim_scratch_init, 0x800);
    moby_anim_proc(packet_limit, packet_early_limit);
}
/* localdecomp:end func_003C35F0 */
