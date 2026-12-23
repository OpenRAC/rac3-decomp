#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/hud_load.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void hud_load(void);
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

/* localdecomp:start func_00399230 */
typedef struct { s32 off; s32 size; } HudBankEntry;
typedef struct { u8 p0[0x18]; s32 f18; s32 f1C; HudBankEntry e[5]; } HudArchive;
typedef struct { u8 p0[4]; s32 f4; s32 f8; s32 fC; s32 f10; u8 p14[0x40]; s32 f54; s32 f58; s32 f5C; s32 f60; s32 f64; u8 p68[0x2C]; s32 f94; u8 p98[4]; s32 f9C; s32 fA0; s32 fA4; } HudHeader;
typedef struct { u8 p0[0x10]; s32 f10; } PacketBufferInfo;
extern HudArchive *hud_archive;
extern int hud_header;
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
/* Probably loads the HUD: copies the header block out of the HUD archive, sets the pointers to
   its tables, then loads the five banks, decompressing the first two and copying the others to
   IOP memory. */
void hud_load(void) {
    HudArchive *archive;
    s32 *hud;
    s32 *q;
    s32 bank;
    s32 header_size, scratch, bank_buffer;
    archive = hud_archive;
    for (bank = 0; bank < 5; bank++) {
        hud_bank_sizes[bank] = (archive->e[bank].size + 0x3F) & 0xFFFFFFC0;
    }
    header_size = (archive->f1C + 0x3F) & 0xFFFFFFC0;
    q = (s32 *)packet_buffer_info;
    hud = (s32 *)hud_heap_alloc(header_size, 0, D_001D5F50, 0x39E);
    copy_qwords(hud, (void *)(archive->f18 + (s32)archive), header_size);
    scratch = q[4] + 0x30000;
    hud_header = (int)hud;
    hud_anim_defs = (s32)hud + hud[1];
    hud_frame_refs = (s32)hud + hud[2];
    hud_palette_pages = (s32)hud + hud[3];
    hud_image_pages = (s32)hud + hud[4];
    if (hud[0x15]) {
        u32 quadwords = (u32)((archive->e[0].size + 0x3F) & 0xFFFFFFC0) >> 4;
        archive_chunk_decompress(0, scratch);
        *(s32 *)(hud_header + 0x94) = queue_buffer_upload((void *)(archive->e[0].off + (s32)archive), quadwords, quadwords, D_001D5F60);
        hud_upload_bank(0, scratch, 1);
    }
    if (*(s32 *)(hud_header + 0x58)) {
        bank_buffer = hud_heap_alloc(*(s32 *)(hud_header + 0x58), 0, D_001D5F50, 0x3CE);
        archive_chunk_decompress(1, bank_buffer);
        flush_cache_syscall(0);
        hud_link_bank(1, bank_buffer);
    }
    if (*(s32 *)(hud_header + 0x5C)) {
        s32 quadwords = ((archive->e[2].size + 0x3F) & 0xFFFFFFC0);
        quadwords = (u32)quadwords >> 4;
        *(s32 *)(hud_header + 0x9C) = queue_buffer_upload((void *)(archive->e[2].off + (s32)archive), quadwords, quadwords, D_001D5F70);
    }
    if (*(s32 *)(hud_header + 0x60)) {
        s32 quadwords = ((archive->e[3].size + 0x3F) & 0xFFFFFFC0);
        quadwords = (u32)quadwords >> 4;
        *(s32 *)(hud_header + 0xA0) = queue_buffer_upload((void *)(archive->e[3].off + (s32)archive), quadwords, quadwords, D_001D5F80);
    }
    if (*(s32 *)(hud_header + 0x64)) {
        s32 quadwords = ((archive->e[4].size + 0x3F) & 0xFFFFFFC0);
        quadwords = (u32)quadwords >> 4;
        *(s32 *)(hud_header + 0xA4) = queue_buffer_upload((void *)(archive->e[4].off + (s32)archive), quadwords, quadwords, D_001D5F90);
    }
    hud_vram_free();
}
/* localdecomp:end func_00399230 */
