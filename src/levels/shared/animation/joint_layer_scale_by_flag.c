#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "structs/shared_animation_records.h"

/* localdecomp:start func_L07_004522E8 */
extern unsigned char joint_layer_scale_enabled_l07 __attribute__((section(".sdata")));
extern void joint_layer_hook(unsigned char *, unsigned int, unsigned char *);
extern void moby_remove_joint_layer(char *, char *);
/* from rac2-decomp's func_L06_003660F0 */
void joint_layer_scale_by_flag(unsigned char *object, unsigned int index,
                       struct JointLayerScaleRecord *node, float value)
{
    if (joint_layer_scale_enabled_l07 != 0) {
        if (node->unk_01 == 0)
            joint_layer_hook(object, index, node);
        node->unk_20 = value;
        node->unk_24 = value;
        node->unk_28 = value;
    } else if (node->unk_01 != 0) {
        moby_remove_joint_layer(object, (char *)node);
    }
}
/* localdecomp:end func_L07_004522E8 */
