#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/system/sky_shell_rotate.h"
#include "vu0.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void sky_draw_shells(void);
/* --- end of declarations from other files --- */

typedef struct { u8 pad[0x20]; s16 *arr[1]; } SkyHeader;
extern SkyHeader *sky_data_003CE098;
extern s32 sky_shell_matrix[2];
extern void mat4_from_euler_ee(void *, void *);
/* localdecomp:start func_003CE098 */
/* Advances the three 16-bit rotation angles of a sky shell by its spin, steps times, and builds
   the shell's rotation matrix in `sky_shell_matrix`. Same code as boot_elf's func_003CE450. */
s32 sky_shell_rotate(s32 shell, s32 steps) {
    f32 angles[4] __attribute__((aligned(16)));
    s16 *header = sky_data_003CE098->arr[shell];
    if (steps > 0) {
        s32 spin_x = (u16)header[5], spin_y = (u16)header[6], spin_z = (u16)header[7];
        s32 next_x, next_y, next_z;
        s32 angle_x = (u16)header[2], angle_y = (u16)header[3], angle_z = (u16)header[4];
        do {
            next_x = angle_x + spin_x;
            next_y = angle_y + spin_y;
            next_z = angle_z + spin_z;
            angle_x = next_x;
            angle_y = next_y;
            angle_z = next_z;
        } while (--steps);
        header[4] = next_z;
        header[3] = next_y;
        header[2] = next_x;
    }
    qzero(angles);
    if (header[2] != 0) angles[0] = header[2] * 9.58738019107841e-05f;
    if (header[3] != 0) angles[1] = header[3] * 9.58738019107841e-05f;
    if (header[4] != 0) angles[2] = header[4] * 9.58738019107841e-05f;
    mat4_from_euler_ee(sky_shell_matrix, angles);
}
/* localdecomp:end func_003CE098 */

extern s32 sky_shell_rotate(s32, s32);
s32 sky_draw_shell(s32);
extern s32 level_frame_counter;
extern void *sky_data_003CE1B0;
extern s32 sky_last_draw_frame;
/* localdecomp:start func_003CE1B0 */
/* declarations of 3CE2E8.c's earlier functions (tools/port_from_us.py) */
typedef struct { u8 pad[0x20]; s16 *arr[1]; } S_3C8B28_003CE1B0;
extern S_3C8B28_003CE1B0 *sky_data_003CE098_003CE1B0;
extern s32 sky_shell_matrix_003CE1B0[2];
extern void func_0038D728(void *, void *);

extern s32 sky_shell_rotate_003CE1B0(s32, s32);
s32 sky_draw_shell(s32);                         /* extern */
extern s32 level_frame_counter_003CE1B0;
extern void *sky_data_003CE1B0_003CE1B0;
extern s32 sky_last_draw_frame_003CE1B0;

/* Rotates and draws every sky shell, advancing the rotation by the frames passed since the last
   call (at most 2). */
void sky_draw_shells(void) {
    s32 elapsed;
    s32 steps;
    s32 shell;

    shell = 0;
    elapsed = level_frame_counter_003CE1B0 - sky_last_draw_frame_003CE1B0;
    steps = (elapsed >= 3) ? 2 : elapsed;
    if ((*(s16 *)((u8 *)(sky_data_003CE1B0_003CE1B0) + 6)) > 0) {
        do {
            sky_shell_rotate_003CE1B0(shell, steps);
            sky_draw_shell(shell);
            shell += 1;
        } while (shell < (*(s16 *)((u8 *)(sky_data_003CE1B0_003CE1B0) + 6)));
    }
    sky_last_draw_frame_003CE1B0 = level_frame_counter_003CE1B0;
}
/* localdecomp:end func_003CE1B0 */
