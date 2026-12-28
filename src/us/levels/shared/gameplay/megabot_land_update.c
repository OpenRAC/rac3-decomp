#include "common.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"

/* localdecomp:start func_L06_003557A0 */
extern s32 moby_state_entered(struct Moby *);
extern void moby_set_state(struct Moby *, s32, s32);
extern void moby_anim_blend_with_part(struct Moby *, struct MegabotLandVars *, s32, s32, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern s32 walker_step_in_place(struct Moby *);
/* Landing state: marks the robot as on the ground, plays sequence 8 and, when it finishes, goes
   to state 3 and returns 1. While still above the height at pvars +0x100 it steps in place. */
s32 megabot_land_update_us(struct Moby *a0) {
    struct MegabotLandVars *v = a0->pvar;

    if (moby_state_entered(a0)) {
        v->unk_350 = 0;
        v->unk_A4 = 0.5f;
        walker_set_params(a0, 0.00388888898f, 0.0833333358f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
    }
    if (a0->cur_seq == 8 && (a0->anim_flags & 2)) {
        moby_set_state(a0, 3, -1);
        moby_anim_blend_with_part(a0, v, 2, 0, 10);
        return 1;
    }
    if (v->unk_100 < a0->position.z) {
        walker_step_in_place(a0);
        return 0;
    }
    if (a0->cur_seq != 8) {
        moby_anim_blend_with_part(a0, v, 8, 0, 5);
    }
    return 0;
}
/* localdecomp:end func_L06_003557A0 */
