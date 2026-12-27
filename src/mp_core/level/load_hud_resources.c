#include "common.h"
#include "structs/mp_core_records.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void mp_load_hud_resources(void);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_load_hud_resources */
extern s32 *mp_archive_header;
__asm__(".extern mp_archive_header, 16");
extern s32 mp_hud_group_sizes[5];
__asm__(".extern mp_hud_group_sizes, 32");
extern s32 *mp_hud_groups;
__asm__(".extern mp_hud_groups, 16");
extern s32 mp_hud_keys;
__asm__(".extern mp_hud_keys, 16");
extern s32 mp_hud_frame_refs;
__asm__(".extern mp_hud_frame_refs, 16");
extern s32 mp_hud_images;
__asm__(".extern mp_hud_images, 16");
extern s32 mp_hud_palettes;
__asm__(".extern mp_hud_palettes, 16");
extern char mp_hud_allocation_label[];
extern char mp_hud_bank_label[];
extern s32 mp_memory_slots[];
extern struct MpLoadHudDirectory *mp_hud_alloc(s32, s32, char *, s32);
extern void func_00280220(struct MpLoadHudDirectory *, s32, s32);
extern void mp_unpack_hud_group_002865F8(s32, s32);
extern s32 mp_upload_dma_block_002865F8(s32, s32, s32, char *);
extern void mp_upload_hud_bank(s32, s32, s32);
extern void func_001264E0(s32);
extern void mp_relocate_hud_group(s32, s32);
extern void mp_hud_texels_remaining(void);

/*
 * Copy the HUD directory from the multiplayer archive and resolve its arrays. Upload the first
 * bank immediately and allocate the optional second group.
 */
void mp_load_hud_resources(void)
{
    struct MpArchiveHeader *header = mp_archive_header;
    s32 *slots;
    s32 group;
    s32 directorySize;
    struct MpLoadHudDirectory *directory;
    s32 staging;
    s32 bankSize;

    group = 0;
    do {
        s32 nextGroup = group + 1;
        mp_hud_group_sizes[group] = (((s32 *)header)[9 + group * 2] + 0x3F) & 0xFFFFFFC0u;
        group = nextGroup;
    } while (group < 5);
    directorySize = (header->unk_1C + 0x3F) & 0xFFFFFFC0u;
    slots = mp_memory_slots;
    directory = mp_hud_alloc(directorySize, 0, mp_hud_allocation_label, 0x39E);
    func_00280220(directory, header->unk_18 + (s32)header, directorySize);
    mp_hud_groups = directory;
    mp_hud_keys = (s32)directory + ((s32 *)directory)[1];
    staging = slots[4] + 0x30000;
    mp_hud_frame_refs = (s32)directory + ((s32 *)directory)[2];
    mp_hud_palettes = (s32)directory + ((s32 *)directory)[3];
    mp_hud_images = (s32)directory + ((s32 *)directory)[4];
    if (((s32 *)directory)[0x54 / 4] != 0) {
        bankSize = ((header->unk_24 + 0x3F) & 0xFFFFFFC0u) >> 4;
        mp_unpack_hud_group_002865F8(0, staging);
        mp_hud_groups[0x94 / 4] = mp_upload_dma_block_002865F8(header->unk_20 + (s32)header, bankSize, bankSize, mp_hud_bank_label);
        mp_upload_hud_bank(0, staging, 1);
    }
    if (mp_hud_groups[0x58 / 4] != 0) {
        s32 secondBase = (s32)mp_hud_alloc(mp_hud_groups[0x58 / 4], 0, mp_hud_allocation_label, 0x3CE);
        mp_unpack_hud_group_002865F8(1, secondBase);
        func_001264E0(0);
        mp_relocate_hud_group(1, secondBase);
    }
    mp_hud_texels_remaining();
}
/* localdecomp:end mp_load_hud_resources */
