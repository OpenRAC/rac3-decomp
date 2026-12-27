#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_003B4F80 */
extern void joint_layer_drive(void *, void *, s32, f32, f32);

/* Drives two joint layers (data block offsets 0x1B0 and 0x230, layers 0 and 1) of the moby with
 * joint_layer_drive using the same rates 0.03 and 0.3. */
void jumping_boss_update_joint_layers_us(struct Moby *a0)
{
    struct JumpingBossVars *p = a0->pvar;

    joint_layer_drive(a0, &p->layer_1B0, 0, 0.03f, 0.3f);
    joint_layer_drive(a0, &p->layer_230, 1, 0.03f, 0.3f);
}
/* localdecomp:end func_L07_003B4F80 */
