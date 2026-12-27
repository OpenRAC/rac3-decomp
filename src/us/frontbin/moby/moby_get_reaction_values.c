#include "common.h"
#include "names/us/frontbin.h"
#include "structs/frontbin_records.h"

/* NTSC-U version of `moby_get_reaction_values`: (frontbin). */
#include "vu0.h"
#include "structs/moby.h"
#include "structs/moby_types.h"
extern void moby_get_reaction_values();


/* localdecomp:start func_U_003C0D70 */
/* Not carried: differs: did not build, or built to other bytes, in PAL. */

/* NTSC-U uses 60 Hz frame and angular scales. */

/* Reads the reaction values of one animation sequence of a moby, scaled to per-frame units,
   without random variation. Writes nothing if the sequence has no reaction data, and leaves the
   keyframe alone if it is 0. */
void moby_get_reaction_values(struct Moby *moby, s32 anim, f32 *speed, f32 *up_speed, f32 *arg4, f32 *arg5, f32 *arg6, f32 *arg7, f32 *arg_sp0, u8 *arg_sp8) {
    u8 keyframe;
    struct MobyGetReactionRecord *temp_3;
    ReactionAnimClass *s;

    s = moby->pclass;
    temp_3 = (((ReactionAnimClassA *)s->a[anim])->unk_14);
    if (temp_3 != 0) {
        *speed = (temp_3->unk_08) * 0.01666666753590107f;
        *up_speed = (temp_3->unk_0C) * 0.01666666753590107f;
        *arg4 = (temp_3->unk_10) * 0.00027777778450399637f;
        *arg5 = (temp_3->unk_14) * 0.00027777778450399637f;
        *arg_sp0 = (temp_3->unk_04) * 0.00027777778450399637f;
        *arg6 = (temp_3->unk_18);
        *arg7 = (temp_3->unk_1C);
        keyframe = (temp_3->keyframe);
        if (keyframe != 0) {
            *arg_sp8 = keyframe;
        }
    }
}
/* localdecomp:end func_U_003C0D70 */
