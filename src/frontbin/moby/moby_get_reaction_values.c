#include "common.h"
#include "names/frontbin.h"
#include "structs/frontbin_records.h"
#include "structs/moby.h"
#include "structs/moby_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void moby_get_reaction_values();
/* --- end of declarations from other files --- */

/* localdecomp:start func_003C62C8 */
/* Not carried: differs: did not build, or built to other bytes, in PAL. */

/* PAL retail runs at 50 Hz, so the frame scale is 1/50 (0x3CA3D70B) and the angular
   scale is 1/50*1/50 (0x39D1B718); the US 60 Hz constants (1/60, 1/3600) are wrong here. */

/* Reads the reaction values of one animation sequence of a moby, scaled to per-frame units,
   without random variation. Writes nothing if the sequence has no reaction data, and leaves the
   keyframe alone if it is 0. */
void moby_get_reaction_values(struct Moby *moby, s32 sequence, f32 *speed_out, f32 *up_speed_out, f32 *arg4, f32 *arg5, f32 *arg6, f32 *arg7, f32 *arg_sp0, u8 *keyframe_out) {
    u8 keyframe;
    struct MobyGetReactionRecord *info;
    ReactionAnimClass *moby_class;

    moby_class = (ReactionAnimClass *)moby->pclass;
    info = (((ReactionAnimClassA *)moby_class->a[sequence])->unk_14);
    if (info != 0) {
        *speed_out = (info->unk_08) * 0.020000001f;
        *up_speed_out = (info->unk_0C) * 0.020000001f;
        *arg4 = (info->unk_10) * 0.00040000001f;
        *arg5 = (info->unk_14) * 0.00040000001f;
        *arg_sp0 = (info->unk_04) * 0.00040000001f;
        *arg6 = (info->unk_18);
        *arg7 = (info->unk_1C);
        keyframe = (info->keyframe);
        if (keyframe != 0) {
            *keyframe_out = keyframe;
        }
    }
}
/* localdecomp:end func_003C62C8 */
