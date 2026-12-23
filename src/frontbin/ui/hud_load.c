#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/hud_load.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void hud_load(void);
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00398E50 */
typedef struct { s32 off; s32 size; } HudBankEntry;
typedef struct { u8 p0[0x18]; s32 f18; s32 f1C; HudBankEntry e[5]; } HudArchive;
typedef struct { u8 p0[4]; s32 f4; s32 f8; s32 fC; s32 f10; u8 p14[0x40]; s32 f54; s32 f58; s32 f5C; s32 f60; s32 f64; u8 p68[0x2C]; s32 f94; u8 p98[4]; s32 f9C; s32 fA0; s32 fA4; } HudHeader;
typedef struct { u8 p0[0x10]; s32 f10; } Q_94060;
extern HudArchive *front_level_archive;
extern HudHeader *D_001D9EA0_00398E50;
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
extern Q_94060 memory_regions[];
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
    s32 *memory_slots;
    s32 bank;
    s32 header_size, scratch, bank_buffer;
    archive = front_level_archive;
    for (bank = 0; bank < 5; bank++) {
        hud_bank_sizes[bank] = (archive->e[bank].size + 0x3F) & 0xFFFFFFC0;
    }
    header_size = (archive->f1C + 0x3F) & 0xFFFFFFC0;
    memory_slots = (s32 *)memory_regions;
    hud = (s32 *)hud_heap_alloc(header_size, 0, D_001D5F50, 0x39E);
    copy_qwords(hud, (void *)(archive->f18 + (s32)archive), header_size);
    scratch = memory_slots[4] + 0x30000;
    D_001D9EA0_00398E50 = (HudHeader *)hud;
    hud_anim_defs = (s32)hud + hud[1];
    hud_frame_refs = (s32)hud + hud[2];
    hud_palette_pages = (s32)hud + hud[3];
    hud_image_pages = (s32)hud + hud[4];
    if (hud[0x15]) {
        u32 quadwords = (u32)((archive->e[0].size + 0x3F) & 0xFFFFFFC0) >> 4;
        archive_chunk_decompress(0, scratch);
        D_001D9EA0_00398E50->f94 = queue_buffer_upload((void *)(archive->e[0].off + (s32)archive), quadwords, quadwords, D_001D5F60);
        hud_upload_bank(0, scratch, 1);
    }
    if (D_001D9EA0_00398E50->f58) {
        bank_buffer = hud_heap_alloc(D_001D9EA0_00398E50->f58, 0, D_001D5F50, 0x3CE);
        archive_chunk_decompress(1, bank_buffer);
        flush_cache_syscall(0);
        hud_link_bank(1, bank_buffer);
    }
    if (D_001D9EA0_00398E50->f5C) {
        s32 quadwords = ((archive->e[2].size + 0x3F) & 0xFFFFFFC0);
        quadwords = (u32)quadwords >> 4;
        D_001D9EA0_00398E50->f9C = queue_buffer_upload((void *)(archive->e[2].off + (s32)archive), quadwords, quadwords, D_001D5F70);
    }
    if (D_001D9EA0_00398E50->f60) {
        s32 quadwords = ((archive->e[3].size + 0x3F) & 0xFFFFFFC0);
        quadwords = (u32)quadwords >> 4;
        D_001D9EA0_00398E50->fA0 = queue_buffer_upload((void *)(archive->e[3].off + (s32)archive), quadwords, quadwords, D_001D5F80);
    }
    if (D_001D9EA0_00398E50->f64) {
        s32 quadwords = ((archive->e[4].size + 0x3F) & 0xFFFFFFC0);
        quadwords = (u32)quadwords >> 4;
        D_001D9EA0_00398E50->fA4 = queue_buffer_upload((void *)(archive->e[4].off + (s32)archive), quadwords, quadwords, D_001D5F90);
    }
    hud_vram_free();
}
/* localdecomp:end func_00398E50 */
