#include "common.h"
#include "structs/globals_gameplay.h"
#include "structs/mp_level_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start mp_unpack_hud_group */
typedef struct {
    /* 0x00 */ u8 pad[0x18];
    /* 0x18 */ ArchivePart parts[1];
} HudArchive;
extern HudArchive *mp_archive_header;
extern struct MpHudGroups *mp_hud_groups;
void func_0028BBE0(u8 *, u32);
/*
 * Unpack group into the aligned destination if present. Clear its relocation base so the next bind
 * resolves the new offsets.
 */
void mp_unpack_hud_group(s32 group, u32 destination) {
    HudArchive *archive;
    destination = (destination + 15) & 0xFFFFFFF0;
    if (destination) {
        archive = mp_archive_header;
        func_0028BBE0((u8 *)(archive->parts[group + 1].offset + (s32)archive), destination);
    }
    mp_hud_groups->bases[group] = 0;
}
/* localdecomp:end mp_unpack_hud_group */
