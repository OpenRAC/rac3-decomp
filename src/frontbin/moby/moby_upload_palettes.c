#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/moby/moby_upload_palettes.h"
#include "structs/frontbin_records.h"
#include "structs/moby.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_003C33C8 */
extern u8 *moby_palette_queue_end;
extern u8 moby_palette_queue[];
extern u8 moby_palette_upload_template[];
extern u8 gif_packet_texflush_tex0[];
extern void copy_qwords();
extern int front_dma_cursor;
typedef struct {
    /* 0x00 */ u8 pB_[0xB];
    /* 0x0B */ u8 unk_0B;
    /* 0x0C */ u8 unk_0C[0x14];
    /* 0x20 */ s32 unk_20;
} MobyPaletteClass;
extern void copy_qwords(u32 *, s32, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ u32 unk_04;
} MobyUploadPalettesEntryView;


/* For each 8-byte entry queued between `moby_palette_queue` and `moby_palette_queue_end` (a DMA packet to patch, and a
   moby with a palette number in its low 4 bits), builds uploads of that alternate palette for
   each of the moby class's textures and splices them into the DMA chain at the packet. Probably
   the color variants of mobys. */
void moby_upload_palettes(void) {
    struct MobyUploadPalettesSkipTag *skip_tag;
    u8 *entry;
    if (moby_palette_queue_end == moby_palette_queue) return;
    skip_tag = (struct MobyUploadPalettesSkipTag *)front_dma_cursor;
    front_dma_cursor = (int)(skip_tag->unk_10);
    for (entry = moby_palette_queue; entry < moby_palette_queue_end; entry += 8) {
        struct MobyUploadPalettesTag *tag = *(u32 **)entry;
        u32 b = ((MobyUploadPalettesEntryView *)entry)->unk_04;
        struct Moby *moby;
        MobyPaletteClass *moby_class;
        s32 palettes_per_texture, texture_count, palette;
        s32 palette_data;
        s32 i;
        ((u32 *)tag)[0] = 0x20000000;
        palette = b & 0xF;
        moby = (struct Moby *)(b & ~0xF);
        tag->packet_write = front_dma_cursor;
        tag->unk_0C = 0x11000000;
        moby_class = moby->pclass;
        texture_count = moby_class->unk_0B >> 4;
        palettes_per_texture = moby_class->unk_0B & 0xF;
        palette_data = moby_class->unk_20 - ((palettes_per_texture * texture_count) << 10) - 0x10;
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
        ((u32 *)front_dma_cursor)[1] = (u32)(tag->unk_10);
        ((u32 *)front_dma_cursor)[2] = 0;
        ((u32 *)front_dma_cursor)[3] = 0;
        front_dma_cursor = front_dma_cursor + 0x10;
    }
    ((u32 *)skip_tag)[0] = 0x20000000;
    skip_tag->packet_write = front_dma_cursor;
    skip_tag->unk_08 = 0;
    skip_tag->unk_0C = 0;
}
/* localdecomp:end func_003C33C8 */

/* From the NTSC decomp's func_003BE0D0. */

/* Retail reaches the word at 0x001D9D30 through lui/lw in the destination register, not $gp: the
   assembler's expansion, through an alias declared sized with an `.extern X, 16` hint (docs/wiki/Matching-Patterns.md: gcc leaves the access to the assembler as one macro, which the hint makes it expand with lui, as SN's single-pass Ps2EeAs did). */


/* localdecomp:start func_003C35F0 */
extern s32 packet_limit;
__asm__(".extern D_001D9D30_003C35F0, 16");
extern u8 moby_anim_scratch_init[];
extern s32 packet_early_limit;
extern void flush_cache_syscall(s32);
extern void moby_anim_proc();
/* Flushes the cache, copies 0x800 bytes from `moby_anim_scratch_init` to the scratchpad at 0x70003800, then
   runs the moby animation processor on `packet_limit` and `packet_early_limit`. */
void moby_anim_proc_run(void) {
    flush_cache_syscall(0);
    copy_qwords((u32 *)0x70003800, (s32)moby_anim_scratch_init, 0x800);
    moby_anim_proc(packet_limit, packet_early_limit);
}
/* localdecomp:end func_003C35F0 */
