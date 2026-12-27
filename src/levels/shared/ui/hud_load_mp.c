#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/shared_ui_records.h"

/* localdecomp:start func_L39_0059F5F8 */
extern s32 *mp_archive_header;
__asm__(".extern D_00240290, 16");
extern s32 hud_bank_sizes_mp[5];
__asm__(".extern D_L39_0024BD20, 32");
extern s32 *hud_directory_mp;
__asm__(".extern D_L39_0024BCF8, 16");
extern s32 hud_anim_defs_mp;
__asm__(".extern D_L39_0024BCFC, 16");
extern s32 hud_frame_refs_mp;
__asm__(".extern D_L39_0024BD00, 16");
extern s32 hud_image_pages_mp;
__asm__(".extern D_L39_0024BD04, 16");
extern s32 hud_palette_pages_mp;
__asm__(".extern D_L39_0024BD08, 16");
extern char hud_load_alloc_label[];
extern char hud_load_transfer_tag[];
extern s32 memory_slots_mp[];
extern struct HudLoadDirectory *hud_heap_alloc(s32, s32, char *, s32);
extern void copy_qwords(struct HudLoadDirectory *, s32, s32);
extern void archive_chunk_decompress(s32, s32);
extern s32 iop_arena_upload(s32, s32, s32, char *);
extern void hud_send_resident_bank(s32, s32, s32);
extern void mp_flush_cache(s32);
extern void hud_link_bank(s32, s32);
extern void hud_vram_free(void);

/* Loads the HUD from the archive header: rounds the five bank sizes up to 64 bytes, copies the
   HUD directory into the HUD heap, sets the pointers to its tables, and unpacks and uploads the
   first texture bank and the second if present. */
void hud_load_mp(void)
{
    struct MpArchiveHeader2 *archive = mp_archive_header;
    s32 *mem_slots;
    s32 i;
    s32 size;
    struct HudLoadDirectory *directory;
    s32 bank_address;
    s32 unpacked_qwords;

    i = 0;
    do {
        s32 j = i + 1;
        hud_bank_sizes_mp[i] = (((s32 *)archive)[9 + i * 2] + 0x3F) & 0xFFFFFFC0u;
        i = j;
    } while (i < 5);
    size = (archive->unk_1C + 0x3F) & 0xFFFFFFC0u;
    mem_slots = memory_slots_mp;
    directory = hud_heap_alloc(size, 0, hud_load_alloc_label, 0x39E);
    copy_qwords(directory, archive->unk_18 + (s32)archive, size);
    hud_directory_mp = directory;
    hud_anim_defs_mp = (s32)directory + ((s32 *)directory)[1];
    bank_address = mem_slots[4] + 0x30000;
    hud_frame_refs_mp = (s32)directory + ((s32 *)directory)[2];
    hud_palette_pages_mp = (s32)directory + ((s32 *)directory)[3];
    hud_image_pages_mp = (s32)directory + ((s32 *)directory)[4];
    if (((s32 *)directory)[0x54 / 4] != 0) {
        unpacked_qwords = ((archive->unk_24 + 0x3F) & 0xFFFFFFC0u) >> 4;
        archive_chunk_decompress(0, bank_address);
        hud_directory_mp[0x94 / 4] = iop_arena_upload(archive->unk_20 + (s32)archive, unpacked_qwords, unpacked_qwords, hud_load_transfer_tag);
        hud_send_resident_bank(0, bank_address, 1);
    }
    if (hud_directory_mp[0x58 / 4] != 0) {
        s32 bank_buffer = (s32)hud_heap_alloc(hud_directory_mp[0x58 / 4], 0, hud_load_alloc_label, 0x3CE);
        archive_chunk_decompress(1, bank_buffer);
        mp_flush_cache(0);
        hud_link_bank(1, bank_buffer);
    }
    hud_vram_free();
}
/* localdecomp:end func_L39_0059F5F8 */
