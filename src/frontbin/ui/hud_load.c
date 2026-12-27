#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/hud_load.h"
#include "structs/globals_system.h"
#include "structs/globals_ui.h"
#include "structs/system_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void hud_load(void);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00398E50 */
extern struct FrontLevelArchive *front_level_archive;
extern ArchiveChunkDecompressHudHeader *D_001D9EA0_00398E50;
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
extern struct MemoryRegions memory_regions[];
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
    struct FrontLevelArchive *archive;
    s32 *hud;
    s32 *memory_slots;
    s32 bank;
    s32 header_size, scratch, bank_buffer;
    archive = front_level_archive;
    for (bank = 0; bank < 5; bank++) {
        hud_bank_sizes[bank] = (((struct FrontLevelArchiveUnk20 *)&archive->unk_20)[bank].size + 0x3F) & 0xFFFFFFC0;
    }
    header_size = (archive->unk_1C + 0x3F) & 0xFFFFFFC0;
    memory_slots = (s32 *)memory_regions;
    hud = (s32 *)hud_heap_alloc(header_size, 0, D_001D5F50, 0x39E);
    copy_qwords(hud, (archive->unk_18 + (s32)archive), header_size);
    scratch = memory_slots[4] + 0x30000;
    D_001D9EA0_00398E50 = (ArchiveChunkDecompressHudHeader *)hud;
    hud_anim_defs = (s32)hud + hud[1];
    hud_frame_refs = (s32)hud + hud[2];
    hud_palette_pages = (s32)hud + hud[3];
    hud_image_pages = (s32)hud + hud[4];
    if (hud[0x15]) {
        u32 quadwords = (u32)((archive->size + 0x3F) & 0xFFFFFFC0) >> 4;
        archive_chunk_decompress(0, scratch);
        D_001D9EA0_00398E50->unk_94 = queue_buffer_upload((archive->unk_20 + (s32)archive), quadwords, quadwords, D_001D5F60);
        hud_upload_bank(0, scratch, 1);
    }
    if (D_001D9EA0_00398E50->size) {
        bank_buffer = hud_heap_alloc(D_001D9EA0_00398E50->size, 0, D_001D5F50, 0x3CE);
        archive_chunk_decompress(1, bank_buffer);
        flush_cache_syscall(0);
        hud_link_bank(1, bank_buffer);
    }
    if (D_001D9EA0_00398E50->unk_5C) {
        s32 quadwords = ((archive->size_34 + 0x3F) & 0xFFFFFFC0);
        quadwords = (u32)quadwords >> 4;
        D_001D9EA0_00398E50->unk_9C = queue_buffer_upload((archive->unk_30 + (s32)archive), quadwords, quadwords, D_001D5F70);
    }
    if (D_001D9EA0_00398E50->unk_60) {
        s32 quadwords = ((archive->size_3C + 0x3F) & 0xFFFFFFC0);
        quadwords = (u32)quadwords >> 4;
        D_001D9EA0_00398E50->unk_A0 = queue_buffer_upload((archive->unk_38 + (s32)archive), quadwords, quadwords, D_001D5F80);
    }
    if (D_001D9EA0_00398E50->unk_64) {
        s32 quadwords = ((archive->size_44 + 0x3F) & 0xFFFFFFC0);
        quadwords = (u32)quadwords >> 4;
        D_001D9EA0_00398E50->unk_A4 = queue_buffer_upload((archive->unk_40 + (s32)archive), quadwords, quadwords, D_001D5F90);
    }
    hud_vram_free();
}
/* localdecomp:end func_00398E50 */
