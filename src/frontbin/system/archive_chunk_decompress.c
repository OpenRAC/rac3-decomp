#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/system/archive_chunk_decompress.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern unsigned long preset_texture_table[3];
extern void moby_class_relocate(s32, s32, void *, s32);
extern void archive_chunk_decompress();
/* --- end of declarations from other files --- */

/* localdecomp:start func_003990F0 */
/* declarations of 398040.c's earlier functions (tools/port_from_us.py) */
extern s32 exec_boot_option_fff[];
extern s32 exec_program_path_fff[];
extern s32 D_001D9F4C_fff;
extern s32 exec_argv_fff;
extern void encode_boot_options_fff();
extern void func_003980A0_f();
typedef struct { u8 pad[0x10]; s32 a; u16 b; u8 pad2[0x1A]; } S_3934E8_fff;
extern void func_00123C90_ff(void);
extern void func_00123C20_ff(void);
extern s32 sif_set_dma_syscall_ff();
extern s32 sif_dma_status_syscall_ff();
extern s32 boot_iop_load_module_buffer_no_result_ff();
extern void func_003981B0_f(void);
extern u8 memory_regions_00398288_f[];
extern u8 D_3F3777_f[];
extern u8 D_01FF8000_ff[];
extern u8 D_01FFC000_ff[];
extern u32 packet_buffer_size_ff;
extern s32 func_0011A264_ff(s32, s32, s32);
extern void func_0038E4C8_f();
extern u8 resource_block_ff[];
extern s32 resource_block_pointers_ff[];
typedef struct { s32 a, b; } P_3936A8_ff;
extern P_3936A8_ff D_002FC840_ff[];
extern s32 D_001DA5D4_ff;
extern void func_0038D068_f();
typedef struct { unsigned long z; s16 h8; s16 hA; s16 hC; s16 hE; } E_393878_ff;
typedef struct { s16 h0; s16 h2; s16 h4; u8 p6[0x1A]; s32 f20; } F_393878_ff;
typedef struct { u8 p0[4]; s16 h4; s16 h6; u8 p8[4]; s16 hC; u8 pE[2]; s32 f10; s32 f14; s32 f18; s32 f1C; s32 f20[1]; } H_393878_ff;
extern H_393878_ff *sky_data_ff;
typedef struct { s32 a, b, c, d; } E_00393A18_ff;
typedef struct { u8 p0[0x1EB4]; s32 x1EB4; E_00393A18_ff e[1]; } S_160C40_00393A18_ff;
typedef struct { u8 p0[0x10]; s32 x10; u8 p14[0x10]; s32 x24; } S_1A1ED0_00393A18_ff;
typedef struct { u8 p0[8]; s16 h8; u8 pA[2]; s16 hC; } T_00393A18_ff;
extern S_160C40_00393A18_ff disc_toc_00398BE8_f;
extern S_1A1ED0_00393A18_ff front_vram_layout_00398BE8_f;
extern unsigned long armor_texture_tex0_short_ff[1];
extern s32 func_003A2B50(s32);
extern s32 func_003A2AF0(s32, s32, s32);
extern s32 func_00381BC0(void);
extern void sceGsSetDefLoadImage_fff(void *, s16, s16, s32, s32, s32, s16, s16);
extern void flush_cache_syscall_fff(s32);
extern void sceGsExecLoadImage_fff(void *, void *);
extern s32 WaitGsPathsIdle_fff(s32, s32);
extern unsigned long preset_texture_table_ff[3];
extern s32 D_002DDC30_ff[];
extern s32 moby_class_table_ff[];
extern s32 armor_buffer_ff;
extern s32 armor_texture_count_ff;
extern unsigned long armor_texture_tex0_ff[1];
extern s32 D_001D5F40_ff;
extern s32 moby_class_texture_remaps_ff[];
typedef struct { u8 p0[8]; u8 f8; u8 f9; u8 pa[5]; u8 fF; u8 p10[4]; s32 f14; } S_393C98_ff;
typedef struct { s32 a; s32 b; } E_393C98_ff;
extern E_393C98_ff armor_patch_blocks_ff[];
extern void func_00399D08();
extern void func_0038CF58();
extern s32 func_00381BC0();
extern void func_0038D108();
typedef struct { u8 p0[0x18]; s32 f18; u8 p1c[0x1C]; unsigned long f38; } S_16C580_00393DC8_f;
typedef struct { u8 p0[0x1284]; s32 f1284; u8 p1[0xAD8]; struct { s32 a; s32 b; } e[1]; } S_160C40_00393DC8_f;
extern S_16C580_00393DC8_f D_16C580_f;
extern S_160C40_00393DC8_f disc_toc_f;
extern s32 ship_model_buffer_f[];
extern unsigned long preset_texture_table_ff[3];
extern s32 D_001D5F30_f;
extern void func_003A96A8(s32);
extern s32 func_003A2AF0(s32, s32, s32);
extern void func_00399E28(s32, s32, void *, s32);
typedef struct { u8 p0[0x30]; s32 x30; u8 p34[4]; unsigned long x38; } S_16C580_00393E90_ff;
typedef struct { u8 p0[0x1284]; s32 f1284; u8 p1[0xAF0]; struct { s32 a; s32 b; } e[1]; } S_160C40_00393E90_ff;
typedef struct { u8 p0[0x18]; s32 x18; u8 p1c[0x10]; s32 x2C; } S_1A1ED0_00393E90_ff;
typedef struct { u8 p0[8]; s16 h8; u8 pA[2]; s16 hC; } T_00393E90_ff;
extern S_16C580_00393E90_ff D_16C580_00399060_f;
extern S_160C40_00393E90_ff disc_toc_00399060_f;
extern S_1A1ED0_00393E90_ff front_vram_layout_00399060_f;
extern s32 packet_buffer_index_ff;
extern s32 packet_buffers_ff[];
extern s32 func_003A2B50(s32);
extern s32 func_003A2AF0(s32, s32, s32);
extern void sceGsSetDefLoadImage_fff(void *, s16, s16, s32, s32, s32, s16, s16);
extern void flush_cache_syscall_fff(s32);
extern void sceGsExecLoadImage_fff(void *, void *);
extern s32 WaitGsPathsIdle_fff(s32, s32);
typedef struct { s32 off; s32 size; } E_94060_f;
typedef struct { u8 p0[0x18]; s32 f18; s32 f1C; E_94060_f e[5]; } B_94060_f;
typedef struct { u8 p0[4]; s32 f4; s32 f8; s32 fC; s32 f10; u8 p14[0x40]; s32 f54; s32 f58; s32 f5C; s32 f60; s32 f64; u8 p68[0x2C]; s32 f94; u8 p98[4]; s32 f9C; s32 fA0; s32 fA4; } G_94060_f;
typedef struct { u8 p0[0x10]; s32 f10; } Q_94060_f;
extern B_94060_f *front_level_archive_00399230;
extern int D_001D9EA0_00399230;
extern s32 hud_bank_sizes_f[5];
extern u8 D_001D5F50_f[];
extern u8 D_001D5F60_f[];
extern u8 D_001D5F70_f[];
extern u8 D_001D5F80_f[];
extern u8 D_001D5F90_f[];
extern s32 hud_anim_defs_f;
extern s32 hud_frame_refs_f;
extern s32 hud_image_pages_f;
extern s32 hud_palette_pages_f;
extern Q_94060_f memory_regions_f[];
extern s32 func_003936A0();
extern void func_0038D108();
extern s32 func_003A8A30();
extern void func_00393548();
extern void flush_cache_syscall_fff();
extern void func_003933B0();
extern void func_00393518();

typedef struct { s32 off; s32 x4; } E_394300_f;
typedef struct { u8 pad[0x18]; E_394300_f e[1]; } H_394300_f;
typedef struct { u8 pad[0x74]; s32 arr[1]; } G_394300_f;
extern H_394300_f *front_level_archive_f;
extern G_394300_f *D_001D9EA0_f;
void wad_decompress(u8 *, u32);
/* Decompresses entry index + 1 of the level archive to dest, rounded up to 16 bytes (skipped
   when dest is 0), and clears the word kept for that index. */
void archive_chunk_decompress(s32 index, u32 dest) {
    H_394300_f *archive;
    dest = (dest + 15) & 0xFFFFFFF0;
    if (dest) {
        archive = front_level_archive_f;
        wad_decompress((u8 *)(archive->e[index + 1].off + (s32)archive), dest);
    }
    D_001D9EA0_f->arr[index] = 0;
}
/* localdecomp:end func_003990F0 */

/* localdecomp:start func_00399158 */
#include "vu0.h"
typedef struct { s32 x0; s16 h4; s16 h6; s16 h8; s16 hA; s16 hC; s16 hE; } VramTextureEntry;
typedef struct { u8 p0[0x20]; s32 x20; u8 p24[0x10]; s32 x34; } VramBaseState;
extern VramBaseState front_vram_layout_00399158;
extern unsigned long texture_preset_minus2[];
extern unsigned long texture_preset_minus3[];

/* Writes the GS register values for one texture (TEX1, CLAMP, TEX0 and MIPTBP1) into packet. A
   tex_index of 0 or more uses the texture entry's VRAM layout; -2 and -3 use preset TEX0/MIPTBP1
   pairs, and -1 a fixed TEX0. */
void texture_write_gs_regs(unsigned long *packet, VramTextureEntry *tex, s32 lod_k, s32 min_filter, s32 wrap_s, s32 wrap_t, s32 tex_index) {
    s32 vram_block = front_vram_layout_00399158.x20;
    s32 mip_count = tex->h8;
    s32 width = tex->h4;
    s32 height = tex->h6;
    s32 hC = tex->hC;
    s32 hA = tex->hA;
    s32 hE = tex->hE;
    s32 tw, th, buffer_width, mip_buffer_width;
    s32 mip3_block, clut_block, mip2_block;
    vram_block >>= 8;
    mip3_block = hE + vram_block;
    mip2_block = hC + vram_block;
    clut_block = hA + vram_block;
    buffer_width = width >> 6;
    if (buffer_width <= 0) buffer_width = 1;
    mip_buffer_width = width >> 7;
    if (mip_buffer_width <= 0) mip_buffer_width = 1;
    tw = 30 - plzcw_asm(width);
    th = 30 - plzcw_asm(height);
    if (tex_index >= 0) {
        if (mip_count == 0) {
            s32 tbp = tex->x0;
            tbp = (front_vram_layout_00399158.x34 + tbp * 4) >> 8;
            packet[0] = ((unsigned long)1 << 5) | ((unsigned long)min_filter << 6) | ((unsigned long)lod_k << 32);
            packet += 2;
            packet[0] = (unsigned long)wrap_s | ((unsigned long)wrap_t << 2) | ((unsigned long)tex_index << 24);
            packet += 2;
            packet[0] = (unsigned long)tbp | ((unsigned long)buffer_width << 14) | ((unsigned long)0x1B << 20) | ((unsigned long)tw << 26)
                 | ((unsigned long)th << 30) | ((unsigned long)1 << 34) | ((unsigned long)clut_block << 37) | ((unsigned long)4 << 61);
            packet[2] = ((unsigned long)1 << 14) | ((unsigned long)1 << 34) | ((unsigned long)1 << 54);
        } else {
            packet[0] = ((unsigned long)(mip_count - 1) << 2) | ((unsigned long)1 << 5) | ((unsigned long)min_filter << 6) | ((unsigned long)lod_k << 32);
            packet += 2;
            packet[0] = (unsigned long)wrap_s | ((unsigned long)wrap_t << 2) | ((unsigned long)tex_index << 24);
            packet += 2;
            packet[0] = ((unsigned long)buffer_width << 14) | ((unsigned long)0x13 << 20) | ((unsigned long)tw << 26)
                 | ((unsigned long)th << 30) | ((unsigned long)1 << 34) | ((unsigned long)clut_block << 37) | ((unsigned long)4 << 61);
            packet[2] = ((unsigned long)mip_buffer_width << 14) | ((unsigned long)mip2_block << 20) | ((unsigned long)1 << 34)
                 | ((unsigned long)mip3_block << 40) | ((unsigned long)1 << 54);
        }
    } else if (tex_index < -1) {
        unsigned long *preset = texture_preset_minus2;
        if (tex_index == -3) preset = texture_preset_minus3;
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
/* localdecomp:end func_00399158 */

extern unsigned long texture_preset_minus2[];
extern unsigned long texture_preset_minus3[];
/* localdecomp:start func_00399450 */
/* declarations of 398040.c's earlier functions (tools/port_from_us.py) */
extern s32 exec_boot_option_ffff[];
extern s32 exec_program_path_ffff[];
extern s32 D_001D9F4C_ffff;
extern s32 exec_argv_ffff;
extern void encode_boot_options_ffff();
extern void func_003980A0_ff();
typedef struct { u8 pad[0x10]; s32 a; u16 b; u8 pad2[0x1A]; } S_3934E8_ffff;
extern void func_00123C90_fff(void);
extern void func_00123C20_fff(void);
extern s32 sif_set_dma_syscall_fff();
extern s32 sif_dma_status_syscall_fff();
extern s32 boot_iop_load_module_buffer_no_result_fff();
extern void func_003981B0_ff(void);
extern u8 memory_regions_00398288_ff[];
extern u8 D_3F3777_ff[];
extern u8 D_01FF8000_fff[];
extern u8 D_01FFC000_fff[];
extern u32 packet_buffer_size_fff;
extern s32 func_0011A264_fff(s32, s32, s32);
extern void func_0038E4C8_ff();
extern u8 resource_block_fff[];
extern s32 resource_block_pointers_fff[];
typedef struct { s32 a, b; } P_3936A8_fff;
extern P_3936A8_fff D_002FC840_fff[];
extern s32 D_001DA5D4_fff;
extern void func_0038D068_ff();
typedef struct { unsigned long z; s16 h8; s16 hA; s16 hC; s16 hE; } E_393878_fff;
typedef struct { s16 h0; s16 h2; s16 h4; u8 p6[0x1A]; s32 f20; } F_393878_fff;
typedef struct { u8 p0[4]; s16 h4; s16 h6; u8 p8[4]; s16 hC; u8 pE[2]; s32 f10; s32 f14; s32 f18; s32 f1C; s32 f20[1]; } H_393878_fff;
extern H_393878_fff *sky_data_fff;
typedef struct { s32 a, b, c, d; } E_00393A18_fff;
typedef struct { u8 p0[0x1EB4]; s32 x1EB4; E_00393A18_fff e[1]; } S_160C40_00393A18_fff;
typedef struct { u8 p0[0x10]; s32 x10; u8 p14[0x10]; s32 x24; } S_1A1ED0_00393A18_fff;
typedef struct { u8 p0[8]; s16 h8; u8 pA[2]; s16 hC; } T_00393A18_fff;
extern S_160C40_00393A18_fff disc_toc_00398BE8_ff;
extern S_1A1ED0_00393A18_fff front_vram_layout_00398BE8_ff;
extern unsigned long armor_texture_tex0_short_fff[1];
extern s32 func_003A2B50_f(s32);
extern s32 func_003A2AF0_f(s32, s32, s32);
extern s32 func_00381BC0_f(void);
extern void sceGsSetDefLoadImage_ffff(void *, s16, s16, s32, s32, s32, s16, s16);
extern void flush_cache_syscall_ffff(s32);
extern void sceGsExecLoadImage_ffff(void *, void *);
extern s32 WaitGsPathsIdle_ffff(s32, s32);
extern unsigned long preset_texture_table_fff[3];
extern s32 D_002DDC30_fff[];
extern s32 moby_class_table_fff[];
extern s32 armor_buffer_fff;
extern s32 armor_texture_count_fff;
extern unsigned long armor_texture_tex0_fff[1];
extern s32 D_001D5F40_fff;
extern s32 moby_class_texture_remaps_fff[];
typedef struct { u8 p0[8]; u8 f8; u8 f9; u8 pa[5]; u8 fF; u8 p10[4]; s32 f14; } S_393C98_fff;
typedef struct { s32 a; s32 b; } E_393C98_fff;
extern E_393C98_fff armor_patch_blocks_fff[];
extern void func_00399D08_f();
extern void func_0038CF58_f();
extern s32 func_00381BC0_f();
extern void func_0038D108_f();
typedef struct { u8 p0[0x18]; s32 f18; u8 p1c[0x1C]; unsigned long f38; } S_16C580_00393DC8_ff;
typedef struct { u8 p0[0x1284]; s32 f1284; u8 p1[0xAD8]; struct { s32 a; s32 b; } e[1]; } S_160C40_00393DC8_ff;
extern S_16C580_00393DC8_ff D_16C580_ff;
extern S_160C40_00393DC8_ff disc_toc_ff;
extern s32 ship_model_buffer_ff[];
extern unsigned long preset_texture_table_fff[3];
extern s32 D_001D5F30_ff;
extern void func_003A96A8_f(s32);
extern s32 func_003A2AF0_f(s32, s32, s32);
extern void func_00399E28_f(s32, s32, void *, s32);
typedef struct { u8 p0[0x30]; s32 x30; u8 p34[4]; unsigned long x38; } S_16C580_00393E90_fff;
typedef struct { u8 p0[0x1284]; s32 f1284; u8 p1[0xAF0]; struct { s32 a; s32 b; } e[1]; } S_160C40_00393E90_fff;
typedef struct { u8 p0[0x18]; s32 x18; u8 p1c[0x10]; s32 x2C; } S_1A1ED0_00393E90_fff;
typedef struct { u8 p0[8]; s16 h8; u8 pA[2]; s16 hC; } T_00393E90_fff;
extern S_16C580_00393E90_fff D_16C580_00399060_ff;
extern S_160C40_00393E90_fff disc_toc_00399060_ff;
extern S_1A1ED0_00393E90_fff front_vram_layout_00399060_ff;
extern s32 packet_buffer_index_fff;
extern s32 packet_buffers_fff[];
extern s32 func_003A2B50_f(s32);
extern s32 func_003A2AF0_f(s32, s32, s32);
extern void sceGsSetDefLoadImage_ffff(void *, s16, s16, s32, s32, s32, s16, s16);
extern void flush_cache_syscall_ffff(s32);
extern void sceGsExecLoadImage_ffff(void *, void *);
extern s32 WaitGsPathsIdle_ffff(s32, s32);
typedef struct { s32 off; s32 size; } E_94060_ff;
typedef struct { u8 p0[0x18]; s32 f18; s32 f1C; E_94060_ff e[5]; } B_94060_ff;
typedef struct { u8 p0[4]; s32 f4; s32 f8; s32 fC; s32 f10; u8 p14[0x40]; s32 f54; s32 f58; s32 f5C; s32 f60; s32 f64; u8 p68[0x2C]; s32 f94; u8 p98[4]; s32 f9C; s32 fA0; s32 fA4; } G_94060_ff;
typedef struct { u8 p0[0x10]; s32 f10; } Q_94060_ff;
extern B_94060_ff *front_level_archive_00399230_f;
extern int D_001D9EA0_00399230_f;
extern s32 hud_bank_sizes_ff[5];
extern u8 D_001D5F50_ff[];
extern u8 D_001D5F60_ff[];
extern u8 D_001D5F70_ff[];
extern u8 D_001D5F80_ff[];
extern u8 D_001D5F90_ff[];
extern s32 hud_anim_defs_ff;
extern s32 hud_frame_refs_ff;
extern s32 hud_image_pages_ff;
extern s32 hud_palette_pages_ff;
extern Q_94060_ff memory_regions_ff[];
extern s32 func_003936A0_f();
extern void func_0038D108_f();
extern void func_003994D0();
extern s32 func_003A8A30_f();
extern void func_00393548_f();
extern void flush_cache_syscall_ffff();
extern void func_003933B0_f();
extern void func_00393518_f();
typedef struct { s32 off; s32 x4; } E_394300_ff;
typedef struct { u8 pad[0x18]; E_394300_ff e[1]; } H_394300_ff;
typedef struct { u8 pad[0x74]; s32 arr[1]; } G_394300_ff;
extern H_394300_ff *front_level_archive_ff;
extern G_394300_ff *D_001D9EA0_ff;
void func_003A0B60(u8 *, u32);

extern unsigned long texture_preset_minus2_f[];
extern unsigned long texture_preset_minus3_f[];
/* Like `texture_write_gs_regs`, but takes TEX0, MIPTBP1 and the mip level bits from the preset table
   `preset_texture_table` (three words per texture) and not from a texture entry. */
void texture_write_preset_gs_regs(unsigned long *packet, s32 lod_k, s32 min_filter, s32 wrap_s, s32 wrap_t, s32 tex_index) {
    unsigned long tex0 = preset_texture_table_fff[tex_index * 3];
    unsigned long tex1_bits = preset_texture_table_fff[tex_index * 3 + 1];
    unsigned long miptbp = preset_texture_table_fff[tex_index * 3 + 2];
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
        unsigned long *preset = texture_preset_minus2_f;
        if (tex_index == -3) preset = texture_preset_minus3_f;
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
/* localdecomp:end func_00399450 */

typedef struct { u8 p0[0x20]; s32 x20; u8 p24[0x10]; s32 x34; } S_1A1ED0_003947B0;
extern S_1A1ED0_003947B0 front_vram_layout_003995A0;
extern s32 front_vram_next_free;
extern s32 front_vram_free_start;
extern void sceGsSetDefLoadImage(void *, s16, s16, s32, s32, s32, s16, s16);
typedef s32 (*F12C9A0_3947B0)(void *, s16, s16, s32, s32, s32, s16, s16);
extern void flush_cache_syscall(s32);
extern void sceGsExecLoadImage(void *, void *);
extern s32 WaitGsPathsIdle(s32, s32);
/* localdecomp:start func_003995A0 */
/* Uploads textures from base to GS memory: first image_count entries (8-bit, 16-bit or 32-bit,
   chosen by the entry's pixel format) at consecutive blocks, then indexed_count PSMT8H images
   from a second VRAM base. Each entry is four words: format, height << 16 | width and two data
   offsets. */
void textures_upload_to_gs(u8 *base, s32 image_count, s32 indexed_count, s32 *entry) {
    u8 buf[0x60];
    s32 vram_start, high_vram, i, j;
    { S_1A1ED0_003947B0 *g = &front_vram_layout_003995A0; vram_start = g->x20; }
    front_vram_next_free = vram_start;
    front_vram_free_start = vram_start;
    if (image_count > 0) {
        s32 one = 1;
        i = image_count;
        do {
            u8 *pixels = base + entry[3];
            s32 width = entry[1] & 0xFFFF;
            s32 height = entry[1] >> 16;
            s32 vram_addr = front_vram_next_free;
            if (entry[0] == 0x13) {
                s32 t = width >> 6;
                s32 size;
                if (t == 0) t = one;
                ((F12C9A0_3947B0)sceGsSetDefLoadImage)(buf, vram_addr >> 8, t, 0x13, 0, 0, width, height);
                size = width * height;
                if (size <= 0xFF) size = 0x100;
                front_vram_next_free += size;
            } else if (entry[0] == 2) {
                ((F12C9A0_3947B0)sceGsSetDefLoadImage)(buf, vram_addr >> 8, 1, 2, 0, 0, 0x10, 0x10);
                front_vram_next_free += 0x200;
            } else if (entry[0] == 0) {
                ((F12C9A0_3947B0)sceGsSetDefLoadImage)(buf, vram_addr >> 8, 1, 0, 0, 0, 0x10, 0x10);
                front_vram_next_free += 0x400;
            }
            flush_cache_syscall(0);
            i--;
            entry += 4;
            sceGsExecLoadImage(buf, pixels);
            WaitGsPathsIdle(0, 0);
        } while (i != 0);
    }
    high_vram = front_vram_layout_003995A0.x34;
    front_vram_free_start = front_vram_next_free;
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
/* localdecomp:end func_003995A0 */

/* localdecomp:start func_00399810 */
extern void texture_write_gs_regs();
extern void texture_write_preset_gs_regs();
/* Walks group_count groups of texture register blocks and rebuilds each block's GS registers,
   after mapping its texture index through remap. Uses the texture entries when given, otherwise
   the preset table. */
void texture_packets_setup(s32 *groups, u8 *textures, u8 *remap, s32 group_count) {
    s32 i, j, block_count, first_count, tex_index;
    s32 *block, *next_group;
    s32 *group = groups;
    for (i = 0; i < group_count; i++) {
        next_group = group + 4;
        block_count = group[1] >> 16;
        first_count = group[1] & 0xFFFF;
        group[1] = first_count;
        block = (s32 *)((u8 *)group[0] + ((first_count - block_count) << 4));
        for (j = 0; j < block_count; j += 4) {
            tex_index = block[8];
            if (tex_index >= 0) tex_index = remap[tex_index];
            if (textures) {
                texture_write_gs_regs(block, textures + (tex_index << 4), block[0], block[1], block[4], block[5], tex_index);
            } else {
                texture_write_preset_gs_regs((unsigned long *)block, block[0], block[1], block[4], block[5], tex_index);
            }
            block += 16;
        }
        group = next_group;
    }
}
/* localdecomp:end func_00399810 */

/* localdecomp:start func_00399928 */
typedef struct { s32 pad[2]; s32 f8; s32 pad2[8]; } S_227600_00394B38;
extern S_227600_00394B38 memory_regions_00399928;
extern void texture_packets_setup();
/* Turns the offsets in an armor model into pointers, remaps its texture index bytes through
   texture_remap (each list ends with 0xFF) and builds its texture registers. */
void armor_relocate(u8 *model, s32 textures, u8 *texture_remap) {
    s32 part_count, i;
    s32 *parts, *part, *list, *first_list;
    u8 *slot;
    part_count = model[0] + model[1] + model[2];
    parts = (s32 *)(model + *(s32 *)(model + 4));
    first_list = (s32 *)(model + *(s32 *)(model + 8));
    part = parts;
    for (i = 0; i < part_count; i++) {
        if (part[0] < memory_regions_00399928.f8) {
            part[0] = part[0] + (s32)model;
            part[2] = part[2] + (s32)model;
        }
        part += 4;
    }
    list = first_list;
    for (;;) {
        list[3] = list[3] + (s32)model;
        slot = (u8 *)list;
        if (*slot != 0xFF) {
            do {
                *slot = texture_remap[*slot];
                slot++;
            } while (*slot != 0xFF);
        }
        if (list[3] < 0) break;
        list += 4;
    }
    texture_packets_setup(parts, textures, texture_remap, part_count);
}
/* localdecomp:end func_00399928 */

/* localdecomp:start func_00399A08 */
/* Fills dest from a model header: copies its first four bytes to dest+4 and stores pointers to
   the two tables at the header's offsets +4 and +8. */
void armor_attach(u8 *dest, u8 *model) {
    dest[4] = model[0];
    dest[5] = model[1];
    dest[6] = model[2];
    dest[7] = model[3];
    *(u8 **)dest = model + *(s32 *)(model + 4);
    *(u8 **)(dest + 0x20) = model + *(s32 *)(model + 8);
}
/* localdecomp:end func_00399A08 */

/* localdecomp:start func_00399A48 */
typedef int u128_394C58 __attribute__((mode(TI)));
typedef struct 
{
  u8 p0[0xA];
  s16 hA;
  u8 pC[4];
} T_394C58;
typedef struct 
{
  u8 p0[0x20];
  s32 x20;
} ClutVramAddresses;
typedef struct 
{
  u8 p0[0x10];
  u8 b10;
  u8 p11[3];
  s32 x14;
  u8 p18[4];
  s32 x1C[1];
} MobyClassSequence;
typedef struct 
{
  u8 b0;
  u8 p1[0xB];
  s32 xC;
} MobyTextureList;
typedef struct 
{
  s32 x0;
  u8 b4;
  u8 b5;
  u8 b6;
  u8 b7;
  u8 b8;
  u8 b9;
  u8 bA;
  u8 bB;
  u8 bC;
  u8 pD[3];
  s32 x10;
  s32 x14;
  s32 x18;
  s32 x1C;
  s32 x20;
  s32 x24;
  s32 x28;
  u8 b2C;
  u8 p2D[0x1A];
  u8 b47;
  s32 x48[1];
} MobyClassHeader;
extern ClutVramAddresses front_vram_layout_00399A48;
extern u8 moby_class_index_by_id[];
extern s32 moby_class_texture_remaps[];
/* Prepares a loaded moby class: turns its offsets (packets, tables, animation sequences) into
   pointers, remaps its texture indices through remap, writes the CLUT block numbers it needs and
   builds its texture registers. class_id of 0 or more also stores the class's 16-byte remap. */
void moby_class_relocate(s32 class_addr, s32 textures, void *remap, s32 class_id)
{
  MobyClassHeader *moby_class = (MobyClassHeader *) class_addr;
  T_394C58 *tbl = (T_394C58 *) textures;
  u8 *remap_bytes = remap;
  u32 packet_count;
  s32 i;
  packet_count = (moby_class->b4 + moby_class->b5) + moby_class->b6;
  if (moby_class->b2C != 0)
  {
    packet_count += (((u8 *) moby_class) + (moby_class->b2C << 4))[1];
  }
  if (moby_class->x0 != 0)
  {
    s32 *q = (s32 *) (moby_class->x0 = ((s32) moby_class) + moby_class->x0);
    if (packet_count != 0)
    {
      u32 k0 = packet_count;
      do
      {
        q[0] = q[0] + ((s32) moby_class);
        q[2] = q[2] + ((s32) moby_class);
        q += 4;
      }
      while (--k0);
    }
  }
  if (moby_class->x10 != 0)
  {
    moby_class->x10 = ((s32) moby_class) + moby_class->x10;
  }
  if (moby_class->x14 != 0)
  {
    moby_class->x14 = ((s32) moby_class) + moby_class->x14;
  }
  if (moby_class->x18 != 0)
  {
    moby_class->x18 = ((s32) moby_class) + moby_class->x18;
  }
  if (moby_class->x1C != 0)
  {
    s32 m;
    moby_class->x1C = ((s32) moby_class) + moby_class->x1C;
    m = *((s32 *) moby_class->x1C);
    for (i = 0; i < m; i++)
    {
      s32 *e = (s32 *) ((i << 2) + moby_class->x1C);
      e[1] = e[1] + ((s32) moby_class);
    }

  }
  if (moby_class->x20 != 0)
  {
    MobyTextureList *e = (MobyTextureList *) (moby_class->x20 = ((s32) moby_class) + moby_class->x20);
    for (;;)
    {
      u8 *s = &e->b0;
      e->xC = e->xC + ((s32) moby_class);
      if (*s != 0xFF)
      {
        do
        {
          *s = remap_bytes[*s];
          s++;
        }
        while ((*s) != 0xFF);
      }
      if (e->xC < 0) break;
      e++;
    }
  }
  if (moby_class->bB != 0)
  {
    s32 hi = moby_class->bB >> 4;
    u16 *clut_blocks = (u16 *) ((moby_class->x20 - (((moby_class->bB & 0xF) * hi) * 1024)) - 0x10);
    s32 j;
    for (j = 0; j < hi; j++)
    {
      if (tbl != 0)
      {
        s32 t = tbl[remap_bytes[j]].hA + (front_vram_layout_00399A48.x20 >> 8);
        clut_blocks[j] = t;
      }
      else
      {
        clut_blocks[j] = (preset_texture_table[remap_bytes[j] * 3] >> 37) & 0x3FFF;
      }
    }
  }
  if (moby_class->x28 != 0)
  {
    moby_class->x28 = ((s32) moby_class) + moby_class->x28;
  }
  /* Animation sequences: each offset becomes a pointer, as do the pointers inside the sequence. */
  for (i = 0; i < moby_class->bC; i++)
  {
    if (moby_class->x48[i] != 0)
    {
      MobyClassSequence *sequence = (MobyClassSequence *) (((s32) moby_class) + moby_class->x48[i]);
      s32 j;
      moby_class->x48[i] = (s32) sequence;
      if (moby_class->b8 == 0)
      {
        if (sequence->b10 >= 2)
        {
          sequence->b10 = 1;
        }
      }
      if (sequence->x14 != 0)
      {
        sequence->x14 = ((s32) sequence) + sequence->x14;
      }
      for (j = 0; j < sequence->b10; j++)
      {
        sequence->x1C[j] = ((s32) moby_class) + sequence->x1C[j];
      }

    }
  }

  if (class_id >= 0)
  {
    *(((u128_394C58 *) moby_class_texture_remaps) + (*(moby_class_index_by_id + class_id))) = *((u128_394C58 *) remap_bytes);
  }
  if (moby_class->x0 != 0)
  {
    texture_packets_setup((s32 *)moby_class->x0, (u8 *)textures, remap_bytes, packet_count);
  }
  if (moby_class->b47 == 0xFF)
  {
    moby_class->b47 = 0;
  }
}
/* localdecomp:end func_00399A48 */

typedef struct { u8 p[0x2D]; u8 b2D; } S_4F78;
extern u8 moby_class_index_by_id[];
extern s16 moby_class_ids[];
extern s32 moby_class_table[];
extern s32 D_002DDC30[];
extern s32 moby_class_count;
extern s32 empty_moby_class_count;
extern void moby_class_set_update();
/* localdecomp:start func_00399D68 */
extern int moby_class_count;
extern int empty_moby_class_count;
extern unsigned char moby_class_index_by_id[];
extern short moby_class_ids[];
extern char *moby_class_table_00399D68[];
extern int D_002DDC30[];
extern void moby_class_set_update(int, int);


/* Registers a moby class under class_id. With no class data it only gives the id the next
   empty-class number; otherwise it adds the class to the loaded-class tables and relocates it. */
void moby_class_register(char *class_data, s32 textures, void *remap, s32 class_id)
{
    if (class_data == 0) {
        moby_class_set_update(class_id, 1);
        moby_class_index_by_id[class_id] = *(unsigned char *)&empty_moby_class_count;
        empty_moby_class_count = empty_moby_class_count + 1;
    } else {
        moby_class_ids[moby_class_count] = class_id;
        moby_class_index_by_id[class_id] = *(unsigned char *)&moby_class_count;
        moby_class_table_00399D68[moby_class_count] = class_data;
        D_002DDC30[moby_class_count] = (unsigned char)class_data[0x2D] << 10;
        if ((unsigned char)class_data[0x2D] == 255)
            D_002DDC30[moby_class_count] = 0x100000;
        moby_class_relocate((s32)class_data, textures, remap, class_id);
        moby_class_set_update(class_id, 0);
        ++moby_class_count;
    }
}
/* localdecomp:end func_00399D68 */

LINKER_REMNANT("asm/remnants", func_00399E78);

/* localdecomp:start func_00399E80 */
#include "vu0.h"
typedef struct { u8 p0[0x10]; s32 x10; u8 p14[8]; u16 x1C; u8 p1E[0xA]; u8 x28; u8 p29[0x17]; } TexPacketRecord;
typedef struct { s32 x0; s32 x4; f32 x8; s32 xC; } TexPacketTableHeader;
typedef struct { s32 w; s32 p4[3]; s32 x10; s32 x14; s32 p18[2]; s32 x20; s32 x24; } TexPacketParams;
typedef struct { u8 p0[4]; s16 h4; s16 h6; s16 h8; s16 hA; s16 hC; s16 hE; } T_00399E80;
typedef struct { u8 p0[0x20]; s32 x20; } S_1A1ED0_00399E80;
extern S_1A1ED0_00399E80 front_vram_layout_00399E80;
extern TexPacketRecord *tex_packet_records;
extern s32 tex_packet_record_count;
extern f32 tex_packet_table_scale;
extern f32 tex_packet_scale_multiples[];
extern s32 D_0022CC68[];
extern void tfrag_build_distance_blend_table(void);

/* Loads a table of records that trails the header: stores the count, a scale with its 6x, 4x and
   2x multiples and one more word, turns each record's offset into a pointer, then builds the GS
   texture registers of every 0x50-byte packet the records own. */
void screen_tex_table_load(s32 *header, u8 *textures) {
    TexPacketRecord *records;
    s32 i, j, n;
    f32 scale;
    tex_packet_record_count = header[1];
    scale = *(f32 *)&header[2];
    tex_packet_table_scale = scale;
    D_0022CC68[0] = header[3];
    tex_packet_scale_multiples[0] = scale * 6.0f;
    tex_packet_scale_multiples[1] = scale * 4.0f;
    tex_packet_scale_multiples[2] = scale + scale;
    tfrag_build_distance_blend_table();
    records = (TexPacketRecord *)((u8 *)header + header[0]);
    tex_packet_records = records;
    for (n = 0; n < tex_packet_record_count; n++) {
        records[n].x10 = (s32)records + records[n].x10;
    }
    for (i = 0; i < tex_packet_record_count; i++) {
        for (j = 0; j < tex_packet_records[i].x28; j++) {
            unsigned long *packet = (unsigned long *)(tex_packet_records[i].x10 + tex_packet_records[i].x1C + j * 0x50);
            TexPacketParams *params = (TexPacketParams *)packet;
            s32 vram_block = front_vram_layout_00399E80.x20 >> 8;
            s32 tex_index = params->w;
            T_00399E80 *tex = (T_00399E80 *)(textures + (tex_index << 4));
            s32 lod_k = params->x10;
            s32 min_filter = params->x14;
            s32 wrap_s = params->x20;
            s32 wrap_t = params->x24;
            s32 mip_count = tex->h8;
            s32 width = tex->h4;
            s32 mip3_block = tex->hE + vram_block;
            s32 mip2_block = tex->hC + vram_block;
            s32 clut_block = tex->hA + vram_block;
            s32 tw, th, buffer_width, mip_buffer_width;
            mip_buffer_width = width >> 7;
            if (mip_buffer_width <= 0) mip_buffer_width = 1;
            buffer_width = width >> 6;
            if (buffer_width <= 0) buffer_width = 1;
            th = 30 - plzcw_asm((s32)tex->h6);
            tw = 30 - plzcw_asm(width);
            /* The register parameters were read from the packet before these writes overwrite
               it: TEX0, TEX1, CLAMP, then MIPTBP1. */
            packet[0] = (unsigned long)0 | ((unsigned long)buffer_width << 14) | ((unsigned long)0x13 << 20) | ((unsigned long)tw << 26)
                 | ((unsigned long)th << 30) | ((unsigned long)1 << 34) | ((unsigned long)clut_block << 37) | ((unsigned long)4 << 61);
            packet += 2;
            packet[0] = 0 | ((unsigned long)(mip_count - 1) << 2) | ((unsigned long)1 << 5) | ((unsigned long)min_filter << 6) | ((unsigned long)lod_k << 32);
            packet += 2;
            packet[0] = (unsigned long)wrap_s | ((unsigned long)wrap_t << 2) | ((unsigned long)tex_index << 24);
            packet += 2;
            packet[2] = 0;
            packet[0] = 0 | ((unsigned long)mip_buffer_width << 14) | ((unsigned long)mip2_block << 20) | ((unsigned long)1 << 34)
                | ((unsigned long)mip3_block << 40) | ((unsigned long)1 << 54);
        }
    }
}
/* localdecomp:end func_00399E80 */

LINKER_REMNANT("asm/remnants", func_0039A148);

typedef struct { u8 p0[0x64C]; s32 f64C; u8 p650[0x668 - 0x650]; s32 f668; s32 f66C; } HudDiscToc;
extern HudDiscToc disc_toc;
extern s32 *front_level_archive_0039A150;
extern u8 main_memory_top[];
extern s32 disc_read_blocking();
/* localdecomp:start func_0039A150 */
/* Places the level archive header just below the top of memory, sets its first word to 0x60 (the
   offset of the data) and starts reading the data from disc after it. Returns 1. */
s32 hud_archive_load_start(void)
{
    HudDiscToc *toc = &disc_toc;
    s32 *archive = (s32 *)((s32)(main_memory_top - (((toc->f66C << 11) + 0x1057) & 0xFFFFF000)) & -16);
    front_level_archive_0039A150 = archive;
    *archive = 0x60;
    disc_read_blocking((u8 *)front_level_archive_0039A150 + *front_level_archive_0039A150, toc->f668 + toc->f64C, toc->f66C);
    return 1;
}
/* localdecomp:end func_0039A150 */
TEXT_PADDING(2);

LINKER_REMNANT("asm/remnants", func_0039A1D8);

typedef struct { u8 p0[0x79A4]; s32 f79A4; u8 p79A8[8]; s32 f79B0; s32 f79B4; u8 p79B8[8]; s32 f79C0; s32 f79C4; } TransitionDiscToc;
typedef struct { u8 p0[0x90]; u32 f90; u32 f94; } SoundBankStatus;
extern TransitionDiscToc disc_toc_0039A1E0;
extern SoundBankStatus sound_slots_base[];
extern s32 free_memory_end[];
extern s32 archive_load_stall_frames;
extern s32 archive_load_spindle_fallback;
extern s32 disc_read_spindle_mode;
extern s32 transition_load_progress;
extern s32 transition_load_started;
extern s32 level_archive_extra_block;
extern void func_13CA28(void);
extern s32 snd_Pump(void);
extern s32 snd_CheckLoadInProgress(s32);
extern s32 CdStopRead(void);
extern s32 sce_cd_get_error(void);
extern void func_003A4260(void);
extern void sound_bank_load_global(void);
extern void sound_bank_load_entry(s32);
extern void snd_queue_command_08(void);
/* localdecomp:start func_0039A1E0 */
/* Advances the background load of the level archive one step per call (step number in
   `transition_load_progress`: two disc reads, then the set-up calls). Returns 1 when everything has finished,
   else 0. */
s32 transition_load_step(void) {
    func_13CA28();
    snd_Pump();
    if (snd_CheckLoadInProgress(1) != 0) {
        archive_load_stall_frames++;
        if (disc_read_spindle_mode != 1) return 0;
        if (archive_load_stall_frames < 0x2D1) return 0;
        archive_load_spindle_fallback = disc_read_spindle_mode;
        disc_read_spindle_mode = 0;
        if (transition_load_progress < 3) transition_load_progress--;
        CdStopRead();
        return 0;
    }
    if (sce_cd_get_error() != 0) {
        if (archive_load_spindle_fallback == 0) {
            archive_load_spindle_fallback = 1;
            disc_read_spindle_mode = 0;
            if (transition_load_progress < 3) transition_load_progress--;
        }
    }
    switch (transition_load_progress) {
    case 0: {
        TransitionDiscToc *toc = &disc_toc_0039A1E0;
        u32 m = 0xFFFFF000;
        s32 a, x, c;
        x = ((toc->f79C4 << 11) + 0xFFF) & m;
        a = free_memory_end[0] - x;
        level_archive_extra_block = a;
        x = ((toc->f79B4 << 11) + 0xFFF) & m;
        c = a - x;
        /* `front_level_archive` by address: as a declared scalar, reorg moves this store into the b delay slot */
        *(s32 *)0x1D4B50 = c;
        disc_read_blocking(c, toc->f79B0 + toc->f79A4, toc->f79B4);
        transition_load_progress++;
        break;
    }
    case 1: {
        TransitionDiscToc *toc = &disc_toc_0039A1E0;
        disc_read_blocking(level_archive_extra_block, toc->f79C0 + toc->f79A4, toc->f79C4);
        transition_load_progress++;
        break;
    }
    case 2:
        if (transition_load_started != 0) return 0;
        func_003A4260();
        sound_bank_load_global();
        transition_load_progress++;
        break;
    case 3:
        snd_Pump();
        if (sound_slots_base[0].f90 == 0xFFFFFFFF) break;
        transition_load_progress++;
        break;
    case 4:
        sound_bank_load_entry(0);
        transition_load_progress++;
        break;
    case 5:
        snd_Pump();
        if (sound_slots_base[0].f94 == 0xFFFFFFFF) return 0;
        snd_queue_command_08();
        return 1;
    }
    return 0;
}
/* localdecomp:end func_0039A1E0 */

LINKER_REMNANT("asm/remnants", func_0039A418);

typedef struct { u8 p0[6]; u8 b6; u8 p7[5]; u8 bC; u8 pD[0x3B]; s32 w48[1]; } SceneActorClass;
typedef struct { u8 p0[0x24]; SceneActorClass *w24; u8 p28[0xA]; u16 h32; u16 h34; u8 p36[2]; long d38; u8 p40[2]; u8 b42; u8 b43; u8 p44[0x1E]; u8 b62; u8 b63; u8 p64[4]; s32 w68; u8 p6C[0x2C]; s32 w98; u8 p9C[0xE]; s16 hAA; u8 pAC[8]; s16 hB4; } SceneActorMoby;
typedef struct { u8 p0[0x38]; s32 w38; u8 p3C[4]; s16 h40; u8 p42[2]; s16 h44; u8 p46[2]; s16 h48; u8 p4A[0xA]; s32 w54; u8 p58[0xC]; s32 w64; u8 *w68; s32 w6C; u8 p70[0xC]; s16 h7C; s16 h7E; u8 p80[0x120]; SceneActorMoby *arr[1]; } SceneActorState;
typedef struct { u8 p0[0x25C0]; u8 *q25C0; } Q_395648;
extern SceneActorState moby_display_holder_0039A438;
extern Q_395648 hero;
extern SceneActorMoby *cutscene_hero_moby;
extern void flush_cache_syscall(s32);
extern SceneActorMoby *moby_spawn(s32, s32);
/* localdecomp:start func_0039A438 */
extern void moby_init();
/* Decompresses a scene block and creates or reuses one moby for each actor in it (class 0 uses
   an existing moby), then points each moby and its class at that actor's animation data.
   Probably sets up an in-engine cutscene. */
void front_scene_load(void) {
    u8 *scene;
    s32 *actor_offsets;
    s32 *actor;
    s32 i, k, class_id, b, x;
    s32 anim_data;
    SceneActorMoby *moby;
    flush_cache_syscall(0);
    wad_decompress((u8 *)moby_display_holder_0039A438.w6C, (u32)moby_display_holder_0039A438.w68);
    flush_cache_syscall(0);
    scene = moby_display_holder_0039A438.w68;
    moby_display_holder_0039A438.w38 = 0;
    actor_offsets = (s32 *)(scene + 0x14);
    moby_display_holder_0039A438.h40 = *(u16 *)(scene + 0);
    x = *(s32 *)(scene + 4);
    moby_display_holder_0039A438.h48 = *(u16 *)(scene + 8);
    moby_display_holder_0039A438.h44 = *(u16 *)(scene + 0xC);
    moby_display_holder_0039A438.w64 = (s32)scene + *(s32 *)(scene + 0x10);
    if (x != 0) {
        moby_display_holder_0039A438.h7C = x;
        moby_display_holder_0039A438.h7E = (x >> 16) + 1;
    }
    for (i = 0; i < moby_display_holder_0039A438.h44; i++) {
        actor = (s32 *)(scene + *actor_offsets++);
        class_id = *actor;
        actor += 3;
        anim_data = (s32)scene + *actor++;
        if (class_id == 0x215 || class_id == 0x10D1) class_id = 0xD54;
        moby = moby_display_holder_0039A438.arr[i];
        if (moby == 0) {
            if (class_id == 0) {
                moby = cutscene_hero_moby;
                moby_init(moby, 0);
            } else {
                moby = moby_spawn(class_id, 0);
            }
            moby->h32 = 0x1FF;
            moby->b62 = 0xFF;
            moby->h34 |= 6;
            moby->w98 = 0;
            moby->hB4 = 0;
            if (hero.q25C0 == 0) {
                moby->d38 = 0xE0E0E000UL << 22;
            } else {
                moby->d38 = *(long *)(hero.q25C0 + 0x38);
            }
            if (moby->w24->b6 != 0) moby->b63 = 0x18;
            b = moby->w24->bC;
            moby->w24->bC = b + 1;
            moby->b42 = b;
            moby->b43 = b;
            moby_display_holder_0039A438.arr[i] = moby;
            if (moby->hAA == 0xD54) moby_display_holder_0039A438.w54 = (s32)moby;
        }
        moby->w68 = anim_data;
        moby->w24->w48[moby->b42] = (s32)actor;
        for (k = 0; k < ((u8 *)actor)[0x10]; k++) {
            s32 *q = (s32 *)((u8 *)actor + 0x1C);
            q[k] = (s32)actor + q[k];
        }
    }
}
/* localdecomp:end func_0039A438 */

/* `front_scene_load_set`: from the US C of func_003958A0 (rac3-uya-decomp, commit 13cf5c5), matched here with
   this file's flags.

   PAL change: retail reads the word at 0x001DA058 (global `packet_buffer_size`) with %hi/%lo
   (lui/lw), not through $gp.  `packet_buffer_size` is declared sized, with an `.extern X, 16` hint, as in
   `init_memory_slots`'s block (src/frontbin/397D48.c, the file this code was in before the cut at
   0x00398E50), so the assembler expands the load with lui (see there). */

/* localdecomp:start func_0039A690 */
extern u32 packet_buffer_size;
__asm__(".extern D_001DA058, 16");
typedef struct {
    u8 pad0[0x6C];
    u32 f6C;
    u8 pad1[0x20];
    u32 slots[1];
} SceneChunkTable;

extern SceneChunkTable moby_display_holder[];
extern u32 D_00227590[];
extern void front_scene_load(void);

/* Loads scene number a0 with `front_scene_load`, using that scene's entry as the source, then
   restores the default source pointer. */
void front_scene_load_set(s32 scene_index) {
    u32 scene_source = moby_display_holder[0].slots[scene_index];

    moby_display_holder[0].f6C = scene_source;
    front_scene_load();
    moby_display_holder[0].f6C = D_00227590[0] + packet_buffer_size;
}
/* localdecomp:end func_0039A690 */
