#include "names/us/levels/level_06.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "common.h"

/* localdecomp:start func_L06_003505D8 */
extern void func_L06_0042EC58(void *, void *, s32, f32, f32);
extern s32 megabot_cannon_joint_first_us;
__asm__(".extern D_L06_001DD318, 4");
extern s32 megabot_cannon_joint_second_us[];
void megabot_cannons_relax_us(s32 a0, u8 *a1) {
    qzero(a1 + 0x400);
    func_L06_0042EC58(*(void **)(a1 + 0x260), a1 + 0x3A0, megabot_cannon_joint_first_us, 0.03f, 0.3f);
    qzero(a1 + 0x480);
    func_L06_0042EC58(*(void **)(a1 + 0x260), a1 + 0x420, megabot_cannon_joint_second_us[0], 0.03f, 0.3f);
}
/* localdecomp:end func_L06_003505D8 */
