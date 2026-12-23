#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/render/sky_draw_shells.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void sky_draw_shells(void);
/* --- end of declarations from other files --- */

/* declarations of 3CE2E8.c's earlier functions (tools/port_from_us.py) */
typedef struct { u8 pad[0x20]; s16 *arr[1]; } S_3C8B28;
extern S_3C8B28 *sky_data_003CE450;
extern s32 sky_shell_rotation_matrix[2];
extern void mat4_from_euler_ee(void *, void *);

/* localdecomp:start func_003CE568 */
extern s32 sky_shell_rotate(s32, s32);
void sky_draw_shell(s32);                         /* extern */
extern s32 level_frame_counter;
extern void *sky_data_003CE568;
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
    if ((*(s16 *)((u8 *)(sky_data_003CE568) + 6)) > 0) {
        do {
            sky_shell_rotate(i, steps);
            sky_draw_shell(i);
            i += 1;
        } while (i < (*(s16 *)((u8 *)(sky_data_003CE568) + 6)));
    }
    sky_last_draw_frame = level_frame_counter;
}
/* localdecomp:end func_003CE568 */
