#include "common.h"
#include "names/boot_elf.h"
#include "structs/globals_render.h"
#include "structs/globals_save.h"
#include "structs/globals_system.h"
#include "structs/globals_ui.h"
#include "structs/hero.h"
#include "structs/render_types.h"
#include "structs/system_types.h"
#include "structs/network_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void archive_chunk_decompress();
/* --- end of declarations from other files --- */

/* declarations of 398040.c's earlier functions (tools/port_from_us.py) */

/* localdecomp:start func_003994D0 */
typedef struct {
    /* 0x00 */ u8 pad[0x18];
    /* 0x18 */ struct HudArchiveUnk18 e[1];
} H_394300;
extern H_394300 *hud_archive;
extern struct HudHeader *hud_header;
void wad_decompress(u8 *, u32);
/* Decompresses entry index + 1 of the level archive to dest, rounded up to 16 bytes (skipped
   when dest is 0), and clears the word kept for that index. */
void archive_chunk_decompress(s32 index, u32 dest) {
    H_394300 *archive;
    dest = (dest + 15) & 0xFFFFFFF0;
    if (dest) {
        archive = hud_archive;
        wad_decompress((u8 *)(archive->e[index + 1].unk_00 + (s32)archive), dest);
    }
    hud_header->arr[index] = 0;
}
/* localdecomp:end func_003994D0 */
