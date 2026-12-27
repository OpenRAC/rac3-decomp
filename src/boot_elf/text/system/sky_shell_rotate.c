#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/system/sky_shell_rotate.h"
#include "structs/boot_elf_records.h"
#include "structs/globals_render.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_003CE450 */
#include "vu0.h"
extern struct SkyData *sky_data;
extern s32 sky_shell_rotation_matrix[2];
extern void mat4_from_euler_ee(void *, void *);
/* Advances the three rotation angles of entry idx by n steps of their speeds (65536 to a turn)
   and builds its rotation matrix at `sky_shell_rotation_matrix`; probably a sky shell. */
s32 sky_shell_rotate(s32 idx, s32 steps) {
    f32 angles[4] __attribute__((aligned(16)));
    struct SkyShellRotateRecord *entry = sky_data->arr[idx];
    if (steps > 0) {
        s32 speed_x = (u16)entry->speed_x, speed_y = (u16)entry->speed_y, speed_z = (u16)entry->speed_z;
        s32 a, b, c;
        s32 x = (u16)entry->angle_x, y = (u16)entry->angle_y, z = (u16)entry->angle_z;
        do {
            a = x + speed_x;
            b = y + speed_y;
            c = z + speed_z;
            x = a;
            y = b;
            z = c;
        } while (--steps);
        entry->angle_z = c;
        entry->angle_y = b;
        entry->angle_x = a;
    }
    qzero(angles);
    if (entry->angle_x != 0) angles[0] = entry->angle_x * 9.58738019107841e-05f;
    if (entry->angle_y != 0) angles[1] = entry->angle_y * 9.58738019107841e-05f;
    if (entry->angle_z != 0) angles[2] = entry->angle_z * 9.58738019107841e-05f;
    mat4_from_euler_ee(sky_shell_rotation_matrix, angles);
}
/* localdecomp:end func_003CE450 */
