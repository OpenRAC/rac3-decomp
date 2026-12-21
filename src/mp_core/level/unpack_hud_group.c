#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_unpack_hud_group */
typedef struct { s32 offset; s32 size; } ArchivePart;
typedef struct { u8 pad[0x18]; ArchivePart parts[1]; } HudArchive;
typedef struct { u8 pad[0x74]; s32 bases[1]; } HudGroups;
extern HudArchive *mp_archive_header;
extern HudGroups *mp_hud_groups;
void func_0028BBE0(u8 *, u32);
/* mp_unpack_hud_group: Unpack group into the aligned destination if present. Clear its
   relocation base so the next bind resolves the new offsets. */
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
