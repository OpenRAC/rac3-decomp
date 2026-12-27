#include "common.h"
#include "structs/globals_ui.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start mp_read_menu_archive */
extern struct MpDiscDirectory mp_disc_directory;
extern s32 *mp_archive_header;
extern u8 mp_menu_archive_ceiling[];
extern s32 mp_submit_menu_read();
/*
 * Reserve a page-rounded buffer below high memory and read the menu archive after its 0x60-byte
 * header. Return 1.
 */
s32 mp_read_menu_archive(void) {
    struct MpDiscDirectory *disc = &mp_disc_directory;
    u32 bytes;
    s32 *archive;
    bytes = ((disc->menu_sectors << 11) + 0x1057) & 0xFFFFF000;
    archive = (s32 *)((s32)(mp_menu_archive_ceiling - bytes) & -16);
    mp_archive_header = archive;
    *archive = 0x60;
    mp_submit_menu_read((s32)mp_archive_header + mp_archive_header[0], disc->menu_sector + disc->base_64C, disc->menu_sectors);
    return 1;
}
/* localdecomp:end mp_read_menu_archive */
TEXT_PADDING(2);
