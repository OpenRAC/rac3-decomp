#include "common.h"
#include "structs/moby.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 mp_pick_reaction_sequence();
/* --- end of declarations from other files --- */

/* localdecomp:start mp_pick_reaction_sequence */
typedef struct {
    /* 0x00 */ u8 type;
    /* 0x01 */ u8 startFrame;
    /* 0x02 */ u8 pad[2];
    /* 0x04 */ f32 extraAccel;
    /* 0x08 */ f32 horizontalSpeed;
    /* 0x0C */ f32 verticalSpeed;
    /* 0x10 */ f32 horizontalAccel;
    /* 0x14 */ f32 verticalAccel;
    /* 0x18 */ f32 firstLimit;
    /* 0x1C */ f32 secondLimit;
} SequenceReaction;
typedef struct {
    /* 0x00 */ u8 pad[0x14];
    /* 0x14 */ SequenceReaction *reaction;
} ReactionSequence;
typedef struct {
    /* 0x00 */ u8 pad[0xC];
    /* 0x0C */ u8 sequenceCount;
    /* 0x0D */ u8 pad2[0x3B];
    /* 0x48 */ ReactionSequence *sequences[1];
} ReactionModel;
extern s32 mp_random_below();
extern f32 mp_random_float(f32, f32);
/*
 * Choose a random sequence on the moby with the requested reaction type. Write its index, speeds,
 * accelerations, limits and any nonzero start frame. Vary the motion slightly. Return 1 on success
 * or 0 if no match exists.
 */
s32 mp_pick_reaction_sequence(struct Moby *moby, s32 reactionType, s32 *sequence, f32 *horizontalSpeed, f32 *verticalSpeed, f32 *horizontalAccel, f32 *verticalAccel, f32 *firstLimit, f32 *secondLimit, f32 *extraAccel, u8 *startFrame) {
    SequenceReaction *reaction;
    s32 matchCount = 0;
    s32 choice;
    s32 index;
    s32 candidate;
    for (candidate = 0; candidate < ((ReactionModel *)moby->pclass)->sequenceCount; candidate++) {
        if (((ReactionModel *)moby->pclass)->sequences[candidate]->reaction) {
            if (((ReactionModel *)moby->pclass)->sequences[candidate]->reaction->type == reactionType) matchCount++;
        }
    }
    if (matchCount == 0) return 0;
    choice = mp_random_below(matchCount);
    for (index = 0; index < ((ReactionModel *)moby->pclass)->sequenceCount; index++) {
        reaction = ((ReactionModel *)moby->pclass)->sequences[index]->reaction;
        if (reaction && reaction->type == reactionType) {
            if (choice != 0) {
                choice--;
            } else {
                /* At 50 frames per second, divide speeds by 50 and accelerations by 2500. */
                *horizontalSpeed = reaction->horizontalSpeed * 0.020000001f;
                *verticalSpeed = reaction->verticalSpeed * 0.020000001f;
                *horizontalAccel = reaction->horizontalAccel * 0.00040000002f;
                *verticalAccel = reaction->verticalAccel * 0.00040000002f;
                *extraAccel = reaction->extraAccel * 0.00040000002f;
                *firstLimit = reaction->firstLimit;
                *secondLimit = reaction->secondLimit;
                if (reaction->startFrame) *startFrame = reaction->startFrame;
                *horizontalSpeed = mp_random_float(*horizontalSpeed * 0.87f, *horizontalSpeed * 1.13f);
                *verticalSpeed = mp_random_float(*verticalSpeed * 0.85f, *verticalSpeed * 1.15f);
                *horizontalAccel = mp_random_float(*horizontalAccel * 0.85f, *horizontalAccel * 1.15f);
                *extraAccel = mp_random_float(*extraAccel * 0.9f, *extraAccel * 1.1f);
                *sequence = index;
                return 1;
            }
        }
    }
    return 0;
}
/* localdecomp:end mp_pick_reaction_sequence */
