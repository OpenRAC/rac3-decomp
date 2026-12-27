#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/render/sky_draw_shells.h"
#include "structs/globals_render.h"
#include "structs/render_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void sky_draw_shells(void);
/* --- end of declarations from other files --- */

/* declarations of 3CE2E8.c's earlier functions (tools/port_from_us.py) */

/* localdecomp:start func_003CE568 */
extern s32 sky_shell_rotate(s32, s32);
void sky_draw_shell(s32);                         /* extern */
extern s32 level_frame_counter;
extern struct SkyData *sky_data;
extern s32 sky_last_draw_frame;


/* Advances and draws every entry of the header at `sky_data` (probably the sky shells), by the
   ticks since the last call, at most 2. */
void sky_draw_shells(void) {
    s32 elapsed;
    s32 steps;
    s32 i;

    i = 0;
    elapsed = level_frame_counter - sky_last_draw_frame;
    steps = (elapsed >= 3) ? 2 : elapsed;
    if ((sky_data->unk_06) > 0) {
        do {
            sky_shell_rotate(i, steps);
            sky_draw_shell(i);
            i += 1;
        } while (i < (sky_data->unk_06));
    }
    sky_last_draw_frame = level_frame_counter;
}
/* localdecomp:end func_003CE568 */
