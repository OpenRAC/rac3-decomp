#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/render/texture_write_gs_regs.h"
#include "structs/globals_render.h"
#include "structs/globals_save.h"
#include "structs/globals_system.h"
#include "structs/globals_ui.h"
#include "structs/hero.h"
#include "structs/render_types.h"
#include "structs/system_types.h"
#include "structs/network_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 398040.c's earlier functions (tools/port_from_us.py) */
void wad_decompress(u8 *, u32);

/* localdecomp:start func_00399538 */
#include "vu0.h"
/* `texture_write_gs_regs` log:
 * - straight port of rac1-decomp's build_indexed_resident_render_packet (plus the count == 0 arm with the
 *   tbp from D_1A1ED0+0x34): 179 diff; header/format sub-expressions as rac1's locals: 154
 * - per-arm w0/w1 with the stores in each arm (the shared tail is cross-jumping): 4 diff
 * - tbp = t->f0 first, then rebased (one pseudo, retail's $t4): one swap left; the TEX0 word as one
 *   chain tbp|bw<<14|0x1B<<20|tw<<26|th<<30: MATCH with --as ps2as
 * - BLOCKED: plzcw (log2dim, twice) is an MMI instruction the compiler never emits; asm for it is not
 *   allowed now (Matching-Patterns.md), and the file's flags lack @ps2as (Ps2EeAs constant expansion).
 */
typedef struct {
    /* 0x00 */ s32 tbp;
    /* 0x04 */ s16 width;
    /* 0x06 */ s16 height;
    /* 0x08 */ s16 count;
    /* 0x0A */ s16 cbp;
    /* 0x0C */ s16 mip0;
    /* 0x0E */ s16 mip1;
} GsTextureEntry;
typedef struct {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 unk_24[0x10];
    /* 0x34 */ s32 high_vram;
} TextureVramLayout;
extern TextureVramLayout gs_buffer_addresses;
extern unsigned long special_texture_registers[];
extern unsigned long special_texture_registers_second[];
/* Returns the base-2 logarithm of x, rounded down, for a positive x (30 - plzcw). */
static __inline__ s32 log2dim_00399538(s32 x) {
    return 30 - plzcw_asm(x);
}
/* Writes the GS register values for one texture (TEX1, CLAMP, TEX0 and MIPTBP1) into packet. A
   tex_index of 0 or more uses the texture entry's VRAM layout; -2 and -3 use preset TEX0/MIPTBP1
   pairs, and -1 a fixed TEX0. The counterpart of build_indexed_resident_render_packet in the
   first game, with log2dim inlined. */
void texture_write_gs_regs(unsigned long *packet, GsTextureEntry *tex, s32 lod_k, s32 min_filter, s32 wrap_s, s32 wrap_t, s32 tex_index) {
    TextureVramLayout *r = &gs_buffer_addresses;
    s32 buffer_width, mip_buffer_width, tw, th, base, mip3_block, clut_block, mip2_block, mip_count;
    unsigned long *preset;

    buffer_width = tex->width >> 6;
    mip_buffer_width = tex->width >> 7;
    if (buffer_width <= 0) buffer_width = 1;
    if (mip_buffer_width <= 0) mip_buffer_width = 1;
    tw = log2dim_00399538(tex->width);
    th = log2dim_00399538(tex->height);
    base = r->unk_20 >> 8;
    clut_block = tex->cbp + base;
    mip2_block = tex->mip0 + base;
    mip3_block = tex->mip1 + base;
    mip_count = tex->count;
    if (tex_index >= 0) {
        if (mip_count == 0) {
            unsigned long w0, w1;
            s32 tbp = tex->tbp;
            tbp = (r->high_vram + tbp * 4) >> 8;
            {
                unsigned long v = (unsigned long)min_filter << 6;
                unsigned long u = ((unsigned long)lod_k << 32) | 0x20;
                packet[0] = v | u;
            }
            packet += 2;
            packet[0] = wrap_s | ((unsigned long)wrap_t << 2) | ((unsigned long)tex_index << 24);
            packet += 2;
            {
                unsigned long adr;
                w0 = ((((unsigned long)tbp | ((unsigned long)buffer_width << 14)) | ((unsigned long)0x1B << 20)) | ((unsigned long)tw << 26)) | ((unsigned long)th << 30);
                adr = ((unsigned long)clut_block << 37) | ((unsigned long)0x8000 << 19);
                w0 |= adr;
                w0 |= (unsigned long)-1 << 63;
            }
            w1 = 0x40000400004000;
            packet[0] = w0;
            packet[2] = w1;
        } else {
            unsigned long w0, w1;
            unsigned long filter, hdr, fmt, adr, madr;
            filter = ((unsigned long)min_filter << 6) | 0x20;
            hdr = ((unsigned long)(mip_count - 1) << 2) | filter;
            hdr |= (unsigned long)lod_k << 32;
            packet[0] = hdr;
            packet += 2;
            packet[0] = wrap_s | ((unsigned long)wrap_t << 2) | ((unsigned long)tex_index << 24);
            packet += 2;
            fmt = ((unsigned long)tw << 26) | 0x1300000;
            w0 = (((unsigned long)buffer_width << 14) | fmt) | ((unsigned long)th << 30);
            adr = ((unsigned long)0x8000 << 19) | ((unsigned long)clut_block << 37);
            w1 = ((unsigned long)mip_buffer_width << 14) | ((unsigned long)mip2_block << 20);
            madr = ((unsigned long)mip3_block << 40) | ((unsigned long)0x8000 << 19);
            w1 |= madr;
            w0 |= adr;
            w0 |= (unsigned long)-1 << 63;
            w1 |= (unsigned long)0x8000 << 39;
            packet[0] = w0;
            packet[2] = w1;
        }
    } else if (tex_index < -1) {
        preset = special_texture_registers;
        if (tex_index == -3) preset = special_texture_registers_second;
        {
            unsigned long v = (unsigned long)min_filter << 6;
            unsigned long u = ((unsigned long)lod_k << 32) | 0x20;
            packet[0] = v | u;
        }
        packet += 2;
        packet[0] = 5;
        packet += 2;
        packet[0] = preset[0];
        packet[2] = preset[2];
    } else {
        {
            unsigned long v = (unsigned long)min_filter << 6;
            unsigned long u = ((unsigned long)lod_k << 32) | 0x20;
            packet[0] = v | u;
        }
        packet += 2;
        packet[0] = 5;
        packet += 2;
        packet[0] = 0x80000004CC007FFBUL;
        packet[2] = 0;
    }
}
/* localdecomp:end func_00399538 */
