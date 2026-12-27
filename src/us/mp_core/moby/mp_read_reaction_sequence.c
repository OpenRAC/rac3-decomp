#include "common.h"
#include "names/us/mp_core.h"
#include "structs/mp_core_records.h"
#include "structs/moby_types.h"

/* NTSC-U version of func_0029BF88 (src/mp_core/moby/read_reaction_sequence.c): 0.02 -> 0.0166667; 0.0004 -> 0.000277778 */

extern void mp_read_reaction_sequence_us();

typedef struct {
    /* 0x00 */ u8 pad_00[0x24];
    /* 0x24 */ void *unk_24;
} MpReadReactionSequenceData;


/* localdecomp:start func_U_0029BF18 */
/* Read the named sequence on a moby's model. Write its per-frame speeds, accelerations, limits
   and nonzero start frame. Leave the outputs alone if the sequence lacks reaction data. */
void mp_read_reaction_sequence_us(MpReadReactionSequenceData *moby, s32 sequence, f32 *horizontal_speed, f32 *vertical_speed, f32 *horizontal_accel, f32 *vertical_accel, f32 *first_limit, f32 *second_limit, f32 *arg_sp0, u8 *arg_sp8) {
    u8 frame;
    struct MpReadReactionRecord *temp_3;
    ReactionModelUs *s;

    s = (moby->unk_24);
    temp_3 = (((ReactionModelUsA *)s->a[sequence])->unk_14);
    if (temp_3 != 0) {
        *horizontal_speed = (temp_3->unk_08) * 0.0166666675f;
        *vertical_speed = (temp_3->unk_0C) * 0.0166666675f;
        *horizontal_accel = (temp_3->unk_10) * 0.000277777785f;
        *vertical_accel = (temp_3->unk_14) * 0.000277777785f;
        *arg_sp0 = (temp_3->unk_04) * 0.000277777785f;
        *first_limit = (temp_3->unk_18);
        *second_limit = (temp_3->unk_1C);
        frame = (temp_3->frame);
        if (frame != 0) {
            *arg_sp8 = frame;
        }
    }
}
/* localdecomp:end func_U_0029BF18 */
