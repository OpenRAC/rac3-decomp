#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/render/set_up_vis_gif_viewer.h"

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
typedef struct { u8 p0[4]; s32 f4; s32 f8; s32 fC; s32 f10; u8 p14[0x40]; s32 f54; s32 f58; s32 f5C; s32 f60; s32 f64; u8 p68[0x2C]; s32 f94; u8 p98[4]; s32 f9C; s32 fA0; s32 fA4; } G_94060;
typedef struct { u8 p0[0x10]; s32 f10; } Q_94060;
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
extern Q_94060 packet_buffer_info[];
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

/* localdecomp:start func_00399830 */
extern unsigned long special_texture_registers[];
extern unsigned long special_texture_registers_second[];
/* Like `texture_write_gs_regs`, but takes TEX0, MIPTBP1 and the mip level bits from the preset table
   `texture_preset_registers` (three words per texture) and not from a texture entry. */
void texture_write_preset_gs_regs(unsigned long *packet, s32 lod_k, s32 min_filter, s32 wrap_s, s32 wrap_t, s32 tex_index) {
    unsigned long tex0 = texture_preset_registers[tex_index * 3];
    unsigned long tex1_bits = texture_preset_registers[tex_index * 3 + 1];
    unsigned long miptbp = texture_preset_registers[tex_index * 3 + 2];
    if (tex_index >= 0) {
        packet[0] = (((tex1_bits & 0x1C) | 0x20) | ((unsigned long)min_filter << 6)) | ((unsigned long)lod_k << 32);
        packet += 2;
        packet[0] = wrap_s | ((unsigned long)wrap_t << 2) | ((unsigned long)tex_index << 24);
        packet += 2;
        packet[0] = tex0;
        packet[2] = miptbp;
        return;
    }
    if (tex_index < -1) {
        unsigned long *preset = special_texture_registers;
        if (tex_index == -3) preset = special_texture_registers_second;
        packet[0] = (((unsigned long)min_filter << 6) | 0x20) | ((unsigned long)lod_k << 32);
        packet += 2;
        packet[0] = 5;
        packet += 2;
        packet[0] = preset[0];
        packet[2] = preset[2];
    } else {
        packet[0] = (((unsigned long)min_filter << 6) | 0x20) | ((unsigned long)lod_k << 32);
        packet += 2;
        packet[0] = 5;
        packet += 2;
        packet[0] = 0x80000004CC007FFBUL;
        packet[2] = 0;
    }
}
/* localdecomp:end func_00399830 */

/* localdecomp:start func_00399980 */
typedef struct { u8 p0[0x20]; s32 x20; u8 p24[0x10]; s32 x34; } S_1A1ED0_003947B0;
extern S_1A1ED0_003947B0 gs_buffer_addresses_00399980;
extern s32 vram_alloc_ptr;
extern s32 vram_alloc_base;
extern int sceGsSetDefLoadImage(void *, s16, s16, s32, s32, s32, s16, s16);
typedef s32 (*F12C9A0_3947B0)(void *, s16, s16, s32, s32, s32, s16, s16);
extern void flush_cache_syscall(s32);
extern int sceGsExecLoadImage(void *, void *);
extern s32 WaitGsPathsIdle(s32, s32);
/* Uploads textures from base to GS memory: first image_count entries (8-bit, 16-bit or 32-bit,
   chosen by the entry's pixel format) at consecutive blocks, then indexed_count PSMT8H images
   from a second VRAM base. Each entry is four words: format, height << 16 | width and two data
   offsets. */
void textures_upload_to_gs(u8 *base, s32 image_count, s32 indexed_count, s32 *entry) {
    u8 buf[0x60];
    s32 vram_start, high_vram, i, j;
    { S_1A1ED0_003947B0 *g = &gs_buffer_addresses_00399980; vram_start = g->x20; }
    vram_alloc_ptr = vram_start;
    vram_alloc_base = vram_start;
    if (image_count > 0) {
        s32 one = 1;
        i = image_count;
        do {
            u8 *pixels = base + entry[3];
            s32 width = entry[1] & 0xFFFF;
            s32 height = entry[1] >> 16;
            s32 vram_addr = vram_alloc_ptr;
            if (entry[0] == 0x13) {
                s32 t = width >> 6;
                s32 size;
                if (t == 0) t = one;
                ((F12C9A0_3947B0)sceGsSetDefLoadImage)(buf, vram_addr >> 8, t, 0x13, 0, 0, width, height);
                size = width * height;
                if (size <= 0xFF) size = 0x100;
                vram_alloc_ptr += size;
            } else if (entry[0] == 2) {
                ((F12C9A0_3947B0)sceGsSetDefLoadImage)(buf, vram_addr >> 8, 1, 2, 0, 0, 0x10, 0x10);
                vram_alloc_ptr += 0x200;
            } else if (entry[0] == 0) {
                ((F12C9A0_3947B0)sceGsSetDefLoadImage)(buf, vram_addr >> 8, 1, 0, 0, 0, 0x10, 0x10);
                vram_alloc_ptr += 0x400;
            }
            flush_cache_syscall(0);
            i--;
            entry += 4;
            sceGsExecLoadImage(buf, pixels);
            WaitGsPathsIdle(0, 0);
        } while (i != 0);
    }
    high_vram = gs_buffer_addresses_00399980.x34;
    vram_alloc_base = vram_alloc_ptr;
    if (indexed_count > 0) {
        j = indexed_count;
        do {
            s32 width = entry[1] & 0xFFFF;
            s32 height = entry[1] >> 16;
            u8 *pixels = base + entry[2];
            s32 t = width >> 6;
            if (t == 0) t = 1;
            ((F12C9A0_3947B0)sceGsSetDefLoadImage)(buf, high_vram >> 8, t, 0x1B, 0, 0, width, height);
            j--;
            entry += 4;
            high_vram += width * height * 4;
            flush_cache_syscall(0);
            sceGsExecLoadImage(buf, pixels);
            WaitGsPathsIdle(0, 0);
        } while (j != 0);
    }
}
/* localdecomp:end func_00399980 */
