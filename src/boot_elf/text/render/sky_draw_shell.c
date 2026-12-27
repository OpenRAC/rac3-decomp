#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/render/sky_draw_shell.h"
#include "structs/globals_render.h"
#include "structs/render_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3CE2E8.c's earlier functions (tools/port_from_us.py) */
void sky_draw_shell_003CE568(s32);

LINKER_REMNANT("asm/boot_elf/remnants", func_003CE790);

/* localdecomp:start func_003CE798 */
extern struct SkyData *sky_data[];
extern void sky_draw_shell_gouraud(SkyDrawShellTexturedView *);
extern void sky_draw_shell_textured(SkyDrawShellTexturedView *);
/* Draws entry i of the header at `sky_data`, choosing the routine by its flag bit 0.
   Out-of-range indices are ignored. */
void sky_draw_shell(s32 i) {
    struct SkyData *header = sky_data[0];
    if (i < header->unk_06) {
        SkyDrawShellTexturedView *entry = header->arr[i];
        if (entry->flags & 1) sky_draw_shell_gouraud(entry);
        else sky_draw_shell_textured(entry);
    }
}
/* localdecomp:end func_003CE798 */
