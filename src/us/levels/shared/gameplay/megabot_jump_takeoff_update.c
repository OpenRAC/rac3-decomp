#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/shared_gameplay_records.h"
#include "structs/moby.h"

extern s32 moby_state_entered(void *);
extern void moby_anim_blend_with_part(u8 *, struct MegabotRecord *, s32, s32, s32);
extern s32 megabot_turret_center_us(s32, struct MegabotRecord *);
extern void moby_set_state(u8 *, s32, s32);

/* localdecomp:start func_L06_003558B8 */
extern void walker_set_params(void *, f32, f32, f32, f32);
/* Takeoff for a jump: on entry disarms, marks the robot airborne at height 2 and plays sequence
   6. When that finishes, goes to state 9 and returns 1. */
s32 megabot_jump_takeoff_update_us(struct Moby *a0) {
    struct MegabotRecord *v = a0->pvar;
    if (moby_state_entered(a0)) {
        v->unk_384 = 0;
        v->unk_350 = 1;
        v->unk_354 = 2.0f;
        v->unk_A4 = 0.15f;
        walker_set_params(a0, 0.0027777778f, 0.16666667f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        moby_anim_blend_with_part(a0, v, 6, 0, 10);
    }
    megabot_turret_center_us((s32)a0, v);
    if (a0->anim_flags & 2) {
        moby_set_state(a0, 9, -1);
        moby_anim_blend_with_part(a0, v, 7, 0, 5);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L06_003558B8 */
