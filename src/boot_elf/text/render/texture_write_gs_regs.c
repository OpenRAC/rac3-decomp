#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/render/texture_write_gs_regs.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 398040.c's earlier functions (tools/port_from_us.py) */
extern s32 exec_boot_option_prefix[];
extern s32 exec_program_path[];
extern s32 exec_boot_args_second;
extern s32 exec_boot_args;
extern void encode_boot_options();
extern void shutdown_and_exec();
typedef struct { u8 pad[0x10]; s32 a; u16 b; u8 pad2[0x1A]; } S_3934E8;
extern u32 func_00123C90(void);
extern u32 func_00123C20(void);
extern s32 sif_set_dma_syscall();
extern s32 sif_dma_status_syscall();
extern s32 boot_iop_load_module_buffer_no_result();
extern void func_003981B0(void);
extern u8 packet_buffer_info_00398288[];
extern u8 D_3F3777[];
extern u8 D_01FF8000[];
extern u8 D_01FFC000[];
extern u32 packet_buffer_size;
extern s32 func_0011A264(s32, s32, s32);
extern void fonts_init();
extern u8 relocated_asset_data[];
extern s32 relocated_asset_pointers[];
typedef struct { s32 a, b; } P_3936A8;
extern P_3936A8 D_002FC840[];
extern s32 D_001DA5D4;
extern void copy_memory_aligned();
typedef struct { unsigned long z; s16 h8; s16 hA; s16 hC; s16 hE; } SkyTexture;
typedef struct { s16 h0; s16 h2; s16 h4; u8 p6[0x1A]; s32 f20; } SkyLayer;
typedef struct { u8 p0[4]; s16 h4; s16 h6; u8 p8[4]; s16 hC; u8 pE[2]; s32 f10; s32 f14; s32 f18; s32 f1C; s32 f20[1]; } SkyHeader;
extern SkyHeader *sky_data;
typedef struct { s32 a, b, c, d; } ArmorTocEntry;
typedef struct { u8 p0[0x1EB4]; s32 x1EB4; ArmorTocEntry e[1]; } ArmorDiscToc;
typedef struct { u8 p0[0x10]; s32 x10; u8 p14[0x10]; s32 x24; } ArmorVramLayout;
typedef struct { u8 p0[8]; s16 h8; u8 pA[2]; s16 hC; } ArmorImageHeader;
extern ArmorDiscToc disc_toc_00398BE8;
extern ArmorVramLayout gs_buffer_addresses_00398BE8;
extern unsigned long armor_texture_registers_short[1];
extern s32 disc_read_update(s32);
extern s32 disc_read(s32, s32, s32);
extern s32 skin_get(void);
extern int sceGsSetDefLoadImage(void *, s16, s16, s32, s32, s32, s16, s16);
extern void flush_cache_syscall(s32);
extern int sceGsExecLoadImage(void *, void *);
extern s32 WaitGsPathsIdle(s32, s32);
extern unsigned long texture_preset_registers[3];
extern s32 D_002DDC30[];
extern s32 moby_class_defs[];
extern s32 armor_buffer;
extern s32 armor_texture_count;
extern unsigned long armor_texture_registers[1];
extern s32 armor_texture_remap;
extern s32 moby_class_texture_remaps[];
typedef struct { u8 p0[8]; u8 f8; u8 f9; u8 pa[5]; u8 fF; u8 p10[4]; s32 f14; } ArmorMobyClass;
typedef struct { s32 a; s32 b; } ArmorPatchBlock;
extern ArmorPatchBlock armor_patch_blocks[];
extern void armor_relocate();
extern void fill_words();
extern s32 skin_get();
extern void copy_qwords();
typedef struct { u8 p0[0x18]; s32 f18; u8 p1c[0x1C]; unsigned long f38; } HullScreenState;
typedef struct { u8 p0[0x1284]; s32 f1284; u8 p1[0xAD8]; struct { s32 a; s32 b; } e[1]; } S_160C40_00393DC8;
extern HullScreenState D_16C580;
extern S_160C40_00393DC8 disc_toc;
extern s32 ship_hull_buffer[];
extern unsigned long texture_preset_registers[3];
extern s32 D_001D5F30;
extern void packet_wait_flags(s32);
extern s32 disc_read(s32, s32, s32);
extern void moby_class_relocate(s32, s32, void *, s32);
typedef struct { u8 p0[0x30]; s32 x30; u8 p34[4]; unsigned long x38; } PaintScreenState;
typedef struct { u8 p0[0x1284]; s32 f1284; u8 p1[0xAF0]; struct { s32 a; s32 b; } e[1]; } S_160C40_00393E90;
typedef struct { u8 p0[0x18]; s32 x18; u8 p1c[0x10]; s32 x2C; } PaintVramLayout;
typedef struct { u8 p0[8]; s16 h8; u8 pA[2]; s16 hC; } PaintImageHeader;
extern PaintScreenState D_16C580_00399060;
extern S_160C40_00393E90 disc_toc_00399060;
extern PaintVramLayout gs_buffer_addresses_00399060;
extern s32 packet_buffer_index;
extern s32 packet_buffer_addresses[];
extern s32 disc_read_update(s32);
extern s32 disc_read(s32, s32, s32);
extern int sceGsSetDefLoadImage(void *, s16, s16, s32, s32, s32, s16, s16);
extern void flush_cache_syscall(s32);
extern int sceGsExecLoadImage(void *, void *);
extern s32 WaitGsPathsIdle(s32, s32);
typedef struct { s32 off; s32 size; } HudBankEntry;
typedef struct { u8 p0[0x18]; s32 f18; s32 f1C; HudBankEntry e[5]; } HudArchive;
typedef struct { u8 p0[4]; s32 f4; s32 f8; s32 fC; s32 f10; u8 p14[0x40]; s32 f54; s32 f58; s32 f5C; s32 f60; s32 f64; u8 p68[0x2C]; s32 f94; u8 p98[4]; s32 f9C; s32 fA0; s32 fA4; } HudHeader;
typedef struct { u8 p0[0x10]; s32 f10; } PacketBufferInfo;
extern HudArchive *hud_archive_00399230;
extern int hud_header_00399230;
extern s32 hud_bank_sizes[5];
extern u8 D_001D5F50[];
extern u8 D_001D5F60[];
extern u8 D_001D5F70[];
extern u8 D_001D5F80[];
extern u8 D_001D5F90[];
extern s32 hud_anim_defs;
extern s32 hud_frame_refs;
extern s32 hud_image_pages;
extern s32 hud_palette_pages;
extern PacketBufferInfo packet_buffer_info[];
extern s32 hud_heap_alloc();
extern void copy_qwords();
extern void archive_chunk_decompress();
extern s32 queue_buffer_upload();
extern void hud_upload_bank();
extern void flush_cache_syscall();
extern void hud_link_bank();
extern u32 hud_vram_free();
typedef struct { s32 off; s32 x4; } E_394300;
typedef struct { u8 pad[0x18]; E_394300 e[1]; } H_394300;
typedef struct { u8 pad[0x74]; s32 arr[1]; } G_394300;
extern H_394300 *hud_archive;
extern G_394300 *hud_header;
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
typedef struct { s32 f0; s16 width; s16 height; s16 count; s16 cbp; s16 mip0; s16 mip1; } GsTextureEntry;
typedef struct { u8 p0[0x20]; s32 x20; u8 p24[0x10]; s32 x34; } TextureVramLayout;
extern TextureVramLayout gs_buffer_addresses_00399538;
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
    TextureVramLayout *r = &gs_buffer_addresses_00399538;
    s32 buffer_width, mip_buffer_width, tw, th, base, mip3_block, clut_block, mip2_block, mip_count;
    unsigned long *preset;

    buffer_width = tex->width >> 6;
    mip_buffer_width = tex->width >> 7;
    if (buffer_width <= 0) buffer_width = 1;
    if (mip_buffer_width <= 0) mip_buffer_width = 1;
    tw = log2dim_00399538(tex->width);
    th = log2dim_00399538(tex->height);
    base = r->x20 >> 8;
    clut_block = tex->cbp + base;
    mip2_block = tex->mip0 + base;
    mip3_block = tex->mip1 + base;
    mip_count = tex->count;
    if (tex_index >= 0) {
        if (mip_count == 0) {
            unsigned long w0, w1;
            s32 tbp = tex->f0;
            tbp = (r->x34 + tbp * 4) >> 8;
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
