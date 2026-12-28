#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/shared_gameplay_records.h"
#include "structs/moby.h"

/* localdecomp:start func_L06_00355290 */
extern s32 moby_state_entered(u8 *);
extern void moby_set_state(u8 *, s32, s32);
extern void moby_anim_blend_with_part(u8 *, struct MegabotRecord *, s32, s32, s32);
extern s32 megabot_turret_center_us(s32, struct MegabotRecord *);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern f32 megabot_path_marker_value(struct MegabotRecord *, s32);
/* Takeoff onto a raised stretch: on entry marks the robot airborne, takes the height from the
   path marker and plays sequence 6. When that finishes, goes to state 6 and returns 1. */
s32 megabot_takeoff_update_us(struct Moby *a0) {
    struct MegabotRecord *v = a0->pvar;
    if (moby_state_entered(a0)) {
        v->unk_350 = 1;
        v->unk_354 = megabot_path_marker_value(v, v->segment);
        v->unk_A4 = 0.15f;
        walker_set_params(a0, 0.00277777785f, 0.166666672f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        moby_anim_blend_with_part(a0, v, 6, 0, 10);
    }
    megabot_turret_center_us((s32)a0, v);
    if (a0->anim_flags & 2) {
        moby_set_state(a0, 6, -1);
        moby_anim_blend_with_part(a0, v, 7, 0, 5);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L06_00355290 */
