#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L07_003B6870 (src/levels/07_annihilation_nation/L07_003AF398.c) */
/* localdecomp:start func_L07_003B4F80 */
extern void joint_layer_drive(void *, void *, s32, f32, f32);

/* Drives two joint layers (data block offsets 0x1B0 and 0x230, layers 0 and 1) of the moby with
 * joint_layer_drive using the same rates 0.03 and 0.3. */
void jumping_boss_update_joint_layers_us(u8 *a0)
{
    u8 *p = *(u8 **)(a0 + 0x68);

    joint_layer_drive(a0, p + 0x1B0, 0, 0.03f, 0.3f);
    joint_layer_drive(a0, p + 0x230, 1, 0.03f, 0.3f);
}
/* localdecomp:end func_L07_003B4F80 */
