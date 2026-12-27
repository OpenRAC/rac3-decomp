#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/hud_load.h"
#include "structs/boot_elf_records.h"
#include "structs/globals_render.h"
#include "structs/globals_save.h"
#include "structs/globals_system.h"
#include "structs/hero.h"
#include "structs/render_types.h"
#include "structs/network_types.h"
#include "structs/system_types.h"
#include "structs/globals_ui.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void hud_load(void);
/* --- end of declarations from other files --- */

/* declarations of 398040.c's earlier functions (tools/port_from_us.py) */
extern void flush_cache_syscall(s32);
extern void copy_qwords();

/* localdecomp:start func_00399230 */
extern HudLoadHudArchive *hud_archive;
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
extern struct PacketBufferInfo packet_buffer_info[];
extern s32 hud_heap_alloc();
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
    HudLoadHudArchive *archive;
    s32 *hud;
    s32 *q;
    s32 bank;
    s32 header_size, scratch, bank_buffer;
    archive = hud_archive;
    for (bank = 0; bank < 5; bank++) {
        hud_bank_sizes[bank] = (archive->e[bank].size + 0x3F) & 0xFFFFFFC0;
    }
    header_size = (archive->unk_1C + 0x3F) & 0xFFFFFFC0;
    q = (s32 *)packet_buffer_info;
    hud = (s32 *)hud_heap_alloc(header_size, 0, D_001D5F50, 0x39E);
    copy_qwords(hud, (archive->unk_18 + (s32)archive), header_size);
    scratch = q[4] + 0x30000;
    hud_header = (int)hud;
    hud_anim_defs = (s32)hud + hud[1];
    hud_frame_refs = (s32)hud + hud[2];
    hud_palette_pages = (s32)hud + hud[3];
    hud_image_pages = (s32)hud + hud[4];
    if (hud[0x15]) {
        u32 quadwords = (u32)((archive->e[0].size + 0x3F) & 0xFFFFFFC0) >> 4;
        archive_chunk_decompress(0, scratch);
        ((struct HudHeader *)hud_header)->unk_94 = queue_buffer_upload((archive->e[0].off + (s32)archive), quadwords, quadwords, D_001D5F60);
        hud_upload_bank(0, scratch, 1);
    }
    if (((struct HudHeader *)hud_header)->unk_34[9]) {
        bank_buffer = hud_heap_alloc(((struct HudHeader *)hud_header)->unk_34[9], 0, D_001D5F50, 0x3CE);
        archive_chunk_decompress(1, bank_buffer);
        flush_cache_syscall(0);
        hud_link_bank(1, bank_buffer);
    }
    if (((struct HudHeader *)hud_header)->unk_34[10]) {
        s32 quadwords = ((archive->e[2].size + 0x3F) & 0xFFFFFFC0);
        quadwords = (u32)quadwords >> 4;
        ((struct HudHeader *)hud_header)->unk_9C = queue_buffer_upload((archive->e[2].off + (s32)archive), quadwords, quadwords, D_001D5F70);
    }
    if (((struct HudHeader *)hud_header)->unk_34[11]) {
        s32 quadwords = ((archive->e[3].size + 0x3F) & 0xFFFFFFC0);
        quadwords = (u32)quadwords >> 4;
        ((struct HudHeader *)hud_header)->unk_A0 = queue_buffer_upload((archive->e[3].off + (s32)archive), quadwords, quadwords, D_001D5F80);
    }
    if (((struct HudHeader *)hud_header)->unk_34[12]) {
        s32 quadwords = ((archive->e[4].size + 0x3F) & 0xFFFFFFC0);
        quadwords = (u32)quadwords >> 4;
        ((struct HudHeader *)hud_header)->unk_A4 = queue_buffer_upload((archive->e[4].off + (s32)archive), quadwords, quadwords, D_001D5F90);
    }
    hud_vram_free();
}
/* localdecomp:end func_00399230 */
