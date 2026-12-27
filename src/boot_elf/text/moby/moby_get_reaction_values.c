#include "common.h"
#include "names/boot_elf.h"
#include "structs/boot_elf_records.h"
#include "structs/moby.h"
#include "structs/moby_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void moby_get_reaction_values();
/* --- end of declarations from other files --- */


/* PAL retail runs at 50 Hz, so the frame scale is 1/50 (0x3CA3D70B) and the angular
   scale is 1/50*1/50 (0x39D1B718); the US 60 Hz constants (1/60, 1/3600) are wrong here. */

/* localdecomp:start func_003C6680 */
/* Reads the knockback parameters of sequence arg1, converted to per-tick units. Leaves the
   outputs unchanged if the sequence has none, and the start key unchanged if the record's is 0. */
void moby_get_reaction_values(struct Moby *moby, s32 seq, f32 *speed, f32 *up_speed, f32 *arg4, f32 *arg5, f32 *arg6, f32 *arg7, f32 *arg_sp0, u8 *start_key) {
    u8 key;
    struct MobyGetReactionParams *params;
    ReactionModelUs *s;

    s = (ReactionModelUs *)moby->pclass;
    params = (((ReactionModelUsA *)s->a[seq])->unk_14);
    if (params != 0) {
        *speed = (params->unk_08) * 0.020000001f;
        *up_speed = (params->unk_0C) * 0.020000001f;
        *arg4 = (params->unk_10) * 0.00040000001f;
        *arg5 = (params->unk_14) * 0.00040000001f;
        *arg_sp0 = (params->unk_04) * 0.00040000001f;
        *arg6 = (params->unk_18);
        *arg7 = (params->unk_1C);
        key = (params->key);
        if (key != 0) {
            *start_key = key;
        }
    }
}
/* localdecomp:end func_003C6680 */
