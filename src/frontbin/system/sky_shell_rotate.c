#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/system/sky_shell_rotate.h"
#include "structs/frontbin_records.h"
#include "vu0.h"
#include "structs/render_types.h"
#include "structs/globals_render.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void sky_draw_shells(void);
/* --- end of declarations from other files --- */

extern struct SkyData *sky_data_003CE098;
extern s32 sky_shell_matrix[2];
extern void mat4_from_euler_ee(void *, void *);
/* localdecomp:start func_003CE098 */
/* Advances the three 16-bit rotation angles of a sky shell by its spin, steps times, and builds
   the shell's rotation matrix in `sky_shell_matrix`. Same code as boot_elf's `sky_shell_rotate`. */
s32 sky_shell_rotate(s32 shell, s32 steps) {
    f32 angles[4] __attribute__((aligned(16)));
    struct SkyShellRotateHeader *header = sky_data_003CE098->arr[shell];
    if (steps > 0) {
        s32 spin_x = (u16)header->spin_x, spin_y = (u16)header->spin_y, spin_z = (u16)header->spin_z;
        s32 next_x, next_y, next_z;
        s32 angle_x = (u16)header->angle_x, angle_y = (u16)header->angle_y, angle_z = (u16)header->angle_z;
        do {
            next_x = angle_x + spin_x;
            next_y = angle_y + spin_y;
            next_z = angle_z + spin_z;
            angle_x = next_x;
            angle_y = next_y;
            angle_z = next_z;
        } while (--steps);
        header->angle_z = next_z;
        header->angle_y = next_y;
        header->angle_x = next_x;
    }
    qzero(angles);
    if (header->angle_x != 0) angles[0] = header->angle_x * 9.58738019107841e-05f;
    if (header->angle_y != 0) angles[1] = header->angle_y * 9.58738019107841e-05f;
    if (header->angle_z != 0) angles[2] = header->angle_z * 9.58738019107841e-05f;
    mat4_from_euler_ee(sky_shell_matrix, angles);
}
/* localdecomp:end func_003CE098 */

extern s32 sky_shell_rotate(s32, s32);
s32 sky_draw_shell(s32);
/* localdecomp:start func_003CE1B0 */
/* declarations of 3CE2E8.c's earlier functions (tools/port_from_us.py) */

extern s32 sky_shell_rotate_003CE1B0(s32, s32);
s32 sky_draw_shell(s32);                         /* extern */
extern s32 level_frame_counter;
extern struct SkyData *sky_data_003CE1B0_003CE1B0;
extern s32 sky_last_draw_frame;


/* Rotates and draws every sky shell, advancing the rotation by the frames passed since the last
   call (at most 2). */
void sky_draw_shells(void) {
    s32 elapsed;
    s32 steps;
    s32 shell;

    shell = 0;
    elapsed = level_frame_counter - sky_last_draw_frame;
    steps = (elapsed >= 3) ? 2 : elapsed;
    if ((sky_data_003CE1B0_003CE1B0->unk_06) > 0) {
        do {
            sky_shell_rotate_003CE1B0(shell, steps);
            sky_draw_shell(shell);
            shell += 1;
        } while (shell < (sky_data_003CE1B0_003CE1B0->unk_06));
    }
    sky_last_draw_frame = level_frame_counter;
}
/* localdecomp:end func_003CE1B0 */
