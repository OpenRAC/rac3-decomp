#include "common.h"
#include "structs/moby.h"
#include "structs/mp_core_records.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void mp_read_reaction_sequence();
/* --- end of declarations from other files --- */

typedef struct {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ void *reaction;
} ReactionModelSequences;


/* localdecomp:start mp_read_reaction_sequence */
typedef struct {
    /* 0x00 */ u8 pad[0x48];
    /* 0x48 */ void *sequences[1];
} ReactionModel;
/*
 * Read the named sequence on a moby's model. Write its per-frame speeds, accelerations, limits and
 * nonzero start frame. Leave the outputs alone if the sequence lacks reaction data.
 */
void mp_read_reaction_sequence(struct Moby *moby, s32 sequence, f32 *horizontalSpeed, f32 *verticalSpeed, f32 *horizontalAccel, f32 *verticalAccel, f32 *firstLimit, f32 *secondLimit, f32 *extraAccel, u8 *startFrame) {
    u8 frame;
    struct MpReadReactionRecord *reaction;
    ReactionModel *model;

    model = (ReactionModel *)moby->pclass;
    reaction = (((ReactionModelSequences *)model->sequences[sequence])->reaction);
    if (reaction != 0) {
        *horizontalSpeed = (reaction->unk_08) * 0.020000001f;
        *verticalSpeed = (reaction->unk_0C) * 0.020000001f;
        *horizontalAccel = (reaction->unk_10) * 0.00040000001f;
        *verticalAccel = (reaction->unk_14) * 0.00040000001f;
        *extraAccel = (reaction->unk_04) * 0.00040000001f;
        *firstLimit = (reaction->unk_18);
        *secondLimit = (reaction->unk_1C);
        frame = (reaction->frame);
        if (frame != 0) {
            *startFrame = frame;
        }
    }
}
/* localdecomp:end mp_read_reaction_sequence */
