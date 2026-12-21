#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
extern s32 mp_pick_reaction_sequence();
/* --- end of declarations from other files --- */

/* localdecomp:start mp_pick_reaction_sequence */
typedef struct { u8 type; u8 startFrame; u8 pad[2]; f32 extraAccel, horizontalSpeed, verticalSpeed, horizontalAccel, verticalAccel, firstLimit, secondLimit; } SequenceReaction;
typedef struct { u8 pad[0x14]; SequenceReaction *reaction; } ReactionSequence;
typedef struct { u8 pad[0xC]; u8 sequenceCount; u8 pad2[0x3B]; ReactionSequence *sequences[1]; } ReactionModel;
typedef struct { u8 pad[0x24]; ReactionModel *model; } ReactionMoby;
extern s32 mp_random_below();
extern f32 mp_random_float(f32, f32);
/* mp_pick_reaction_sequence: Choose a random sequence on the moby with the requested reaction
   type. Write its index, speeds, accelerations, limits and any nonzero start frame. Vary the
   motion slightly. Return 1 on success or 0 if no match exists. */
s32 mp_pick_reaction_sequence(ReactionMoby *moby, s32 reactionType, s32 *sequence, f32 *horizontalSpeed, f32 *verticalSpeed, f32 *horizontalAccel, f32 *verticalAccel, f32 *firstLimit, f32 *secondLimit, f32 *extraAccel, u8 *startFrame) {
    SequenceReaction *reaction;
    s32 matchCount = 0;
    s32 choice;
    s32 index;
    s32 candidate;
    for (candidate = 0; candidate < moby->model->sequenceCount; candidate++) {
        if (moby->model->sequences[candidate]->reaction) {
            if (moby->model->sequences[candidate]->reaction->type == reactionType) matchCount++;
        }
    }
    if (matchCount == 0) return 0;
    choice = mp_random_below(matchCount);
    for (index = 0; index < moby->model->sequenceCount; index++) {
        reaction = moby->model->sequences[index]->reaction;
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
