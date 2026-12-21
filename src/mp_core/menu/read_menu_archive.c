#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_read_menu_archive */
typedef struct { u8 p0[0x64C]; s32 baseSector; u8 p650[0x670 - 0x650]; s32 menuSector; s32 menuSectors; } MenuDisc;
extern MenuDisc mp_disc_directory;
extern s32 *mp_archive_header;
extern u8 mp_menu_archive_ceiling[];
extern s32 mp_submit_menu_read();
/* mp_read_menu_archive: Reserve a page-rounded buffer below high memory and read the menu
   archive after its 0x60-byte header. Return 1. */
s32 mp_read_menu_archive(void) {
    MenuDisc *disc = &mp_disc_directory;
    u32 bytes;
    s32 *archive;
    bytes = ((disc->menuSectors << 11) + 0x1057) & 0xFFFFF000;
    archive = (s32 *)((s32)((u32)mp_menu_archive_ceiling - bytes) & -16);
    mp_archive_header = archive;
    *archive = 0x60;
    mp_submit_menu_read((s32)mp_archive_header + mp_archive_header[0], disc->menuSector + disc->baseSector, disc->menuSectors);
    return 1;
}
/* localdecomp:end mp_read_menu_archive */
TEXT_PADDING(2);
