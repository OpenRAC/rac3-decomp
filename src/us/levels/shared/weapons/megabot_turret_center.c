#include "names/us/levels/shared.h"
#include "vu0.h"
#include "common.h"
#include "structs/shared_gameplay_records.h"

/* localdecomp:start func_L06_00350528 */
extern void megabot_cannons_relax_us(s32, struct MegabotRecord *);
extern f32 func_L06_00428E58(void *, f32, void *, f32, f32, f32, s32);
extern f32 func_L06_003F1AE0(f32, f32);
/* Relaxes the cannons and turns the turret yaw back to 0. Returns 1 once it is there (within 5
   degrees, when it is snapped to 0), else 0. */
s32 megabot_turret_center_us(s32 a0, struct MegabotRecord *a1) {
    megabot_cannons_relax_us(a0, a1);
    if (a1->unk_370 == 0.0f) {
        return 1;
    }
    func_L06_00428E58(&a1->unk_370, 0.0f, &a1->goal, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME, 0);
    if (fabs_asm(func_L06_003F1AE0(a1->unk_370, 0.0f)) < DEG_TO_RAD(5.0f)) {
        a1->unk_370 = 0.0f;
        a1->goal = 0.0f;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L06_00350528 */
