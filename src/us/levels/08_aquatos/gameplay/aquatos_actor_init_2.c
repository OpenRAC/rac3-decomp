#include "common.h"
#include "names/us/levels/level_08.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L08_0039AC38 (src/levels/08_aquatos/L08_0039A9D8.c): 0.0432 -> 0.03; 0.432 -> 0.3 */
/* localdecomp:start func_L08_00399238 */
extern u8 cutscene_joint_scale_enabled;
__asm__(".extern D_001D5471, 16");
void aquatos_actor_look_at_update(void *, void *, s32, s32);
void joint_layer_drive(void *, void *, s32, f32, f32);

/* Per-frame update of an active moby: sets +0xA8 to 0xFF, sets a float at +0x5C0 to 2.75 when
 * `cutscene_joint_scale_enabled` is nonzero, and calls `aquatos_actor_look_at_update` and joint_layer_drive on its vars. */
void aquatos_scripted_actor_joints_update_us(u8 *a0) {
    u8 *p;

    if (a0[0x20] != 0) {
        p = *(u8 **)(a0 + 0x68);
        *(u8 *)(a0 + 0xA8) = 0xFF;
        if (cutscene_joint_scale_enabled != 0) {
            *(f32 *)(p + 0x5C0) = 2.75f;
        }
        aquatos_actor_look_at_update(a0, p + 0x280, 2, 3);
        joint_layer_drive(a0, p + 0x4D0, 4, 0.0299999993f, 0.300000012f);
    }
}
/* localdecomp:end func_L08_00399238 */
