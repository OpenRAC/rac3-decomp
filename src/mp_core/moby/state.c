#include "common.h"
#include "structs/moby.h"
#include "structs/mp_moby_state.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start mp_set_moby_animation_frame */
typedef struct {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ MobyModel *model;
    /* 0x28 */ u8 unk_28[0x18];
    /* 0x40 */ u8 sourceFrame;
    /* 0x41 */ u8 targetFrame;
    /* 0x42 */ u8 sourceSequence;
    /* 0x43 */ u8 targetSequence;
    /* 0x44 */ s32 blend;
    /* 0x48 */ f32 speed;
    /* 0x4C */ f32 blendStep;
    /* 0x50 */ u8 unk_50[8];
    /* 0x58 */ f32 *sourceData;
    /* 0x5C */ u8 p5c[4];
    /* 0x60 */ u8 animFlags;
    /* 0x61 */ u8 unk_61[0xB];
    /* 0x6C */ u8 sequenceFlags;
} AnimatedMoby;
extern void mp_resolve_animation_frames();
/*
 * Select a sequence and starting frame on the moby without a blend. Clamp both frame indices to
 * the sequence end and reload the frame pointers.
 */
void mp_set_moby_animation_frame(AnimatedMoby *moby, s32 sequence, s32 startFrame) {
    s32 frame;
    s32 lastFrame;
    frame = startFrame;
    if (!(startFrame < moby->model->sequences[sequence]->frameCount)) frame = moby->model->sequences[sequence]->frameCount - 1;
    moby->sourceSequence = sequence;
    moby->sourceFrame = frame;
    moby->targetFrame = frame + 1;
    lastFrame = moby->model->sequences[sequence]->frameCount - 1;
    if (lastFrame < moby->targetFrame) moby->targetFrame = lastFrame;
    moby->targetSequence = sequence;
    moby->blend = 0;
    if (!(moby->targetFrame < moby->model->sequences[sequence]->frameCount)) moby->targetFrame = 0;
    mp_resolve_animation_frames(moby);
    moby->blendStep = *moby->sourceData;
    moby->animFlags &= 0xFD;
    moby->sequenceFlags = moby->model->sequences[sequence]->flags;
}
/* localdecomp:end mp_set_moby_animation_frame */

/* localdecomp:start mp_blend_moby_animation */
typedef struct {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ MobyModel *model;
    /* 0x28 */ u8 unk_28[0x18];
    /* 0x40 */ u8 sourceFrame;
    /* 0x41 */ u8 targetFrame;
    /* 0x42 */ u8 sourceSequence;
    /* 0x43 */ u8 targetSequence;
    /* 0x44 */ f32 blend;
    /* 0x48 */ f32 speed;
    /* 0x4C */ f32 blendStep;
    /* 0x50 */ void *sourceOverride;
    /* 0x54 */ void *targetOverride;
    /* 0x58 */ u8 unk_58[8];
    /* 0x60 */ u8 animFlags;
    /* 0x61 */ u8 unk_61[0xB];
    /* 0x6C */ u8 sequenceFlags;
    /* 0x6D */ u8 unk_6D[0x13];
    /* 0x80 */ vu0_q poseVector;
    /* 0x90 */ u8 unk_90[0x19];
    /* 0xA9 */ u8 previousSequence;
} MobyAnimationState;
extern vu0_q mp_saved_pose_vectors[];
extern void mp_set_moby_animation_frame();
extern void mp_play_skipped_animation_sounds_0029A8B8(void *, s32, u16);
extern s32 mp_reserve_blend_pose();
extern void func_0029C6F0();

/* Port of frontbin's `moby_anim_blend`. */
/*
 * Blend the moby into a target sequence and frame over the specified number of frames. A
 * nonpositive duration selects the frame immediately.
 */
void mp_blend_moby_animation(MobyAnimationState *moby, s32 sequence, s32 startFrame, s32 blendFrames) {
    s32 slot;
    if (startFrame >= moby->model->sequences[sequence]->frameCount) startFrame = moby->model->sequences[sequence]->frameCount - 1;
    if (blendFrames <= 0) {
        mp_set_moby_animation_frame(moby, sequence, startFrame);
        return;
    }
    if (moby->sourceSequence == moby->targetSequence) {
        if (moby->animFlags & 2) moby->blend = 0.0f;
    }
    /* Play sound cues skipped by starting partway into the sequence. */
    if (startFrame >= 1 && startFrame <= 11) mp_play_skipped_animation_sounds_0029A8B8(moby, sequence, startFrame);
    if (moby->blend > 0.025f || moby->sourceOverride != 0 || moby->targetOverride != 0) {
        slot = mp_reserve_blend_pose(moby);
        if (slot >= 0) {
            func_0029C6F0(moby, slot | 0x300);
            mp_saved_pose_vectors[slot] = moby->poseVector;
            if (moby->sourceSequence != 0xFF) moby->previousSequence = moby->sourceSequence;
            /* Sequence 0xFF makes the source frame index refer to a saved pose. */
            moby->sourceSequence = 0xFF;
            moby->sourceFrame = slot;
        }
    }
    moby->targetFrame = startFrame;
    moby->targetSequence = sequence;
    mp_resolve_animation_frames(moby);
    moby->speed = 1.0f;
    moby->blend = 0.0f;
    moby->blendStep = 1.0f / (f32)blendFrames;
    moby->animFlags &= 0xFD;
    moby->sequenceFlags = moby->model->sequences[sequence]->flags;
}
/* localdecomp:end mp_blend_moby_animation */
TEXT_PADDING(4);
LINKER_REMNANT("asm/mp_core/remnants", func_0029AA70);

/* localdecomp:start mp_start_moby_colour_timer */
#include "vu0.h"
typedef struct MobyColourEffect {
    s16 framesLeft, durationChanged;
    u8 originalRed,originalGreen,originalBlue,pad[5];
    s16 duration, previousDuration;
} MobyColourEffect;
/*
 * Start a timed colour effect on the moby and save its original RGB. A pending duration change
 * preserves the fraction of time remaining in the supplied state.
 */
void mp_start_moby_colour_timer(struct Moby *moby, MobyColourEffect *effect) {
    extern void func_0029C6B8(void *, s32 *, s32 *, s32 *);
    s32 red,green,blue;
    s32 remaining=effect->framesLeft;
    if (remaining && !effect->durationChanged) return;
    effect->durationChanged=0;
    /* Convert from 60 Hz ticks to 50 Hz frames. */
    effect->framesLeft=(effect->duration*5+2)/6;
    if (remaining) {
        effect->framesLeft=(s16)((f32)((effect->duration*5+2)/6)*((f32)remaining/(f32)((effect->previousDuration*5+2)/6)));
        if (effect->framesLeft<=0) effect->framesLeft=1;
    } else {
        func_0029C6B8(moby,&red,&green,&blue);
        effect->originalRed=red;
        effect->originalGreen=green;
        effect->originalBlue=blue;
    }
}
/* localdecomp:end mp_start_moby_colour_timer */

LINKER_REMNANT("asm/mp_core/remnants", func_0029AD90);

/* localdecomp:start mp_is_type_nine_moby */
extern u8 *mp_moby_range_start;
extern u8 *mp_moby_range_limit;

/*
 * Return 1 if the pointer lies within the moby range and the model type byte is 9. Otherwise
 * return 0.
 */
s32 mp_is_type_nine_moby(struct Moby *moby)
{
    struct MobyClass *model;
    u8 modelType;

    if (moby != 0) {
        goto check;
    }
fail:
    return 0;
check:
    if (moby < mp_moby_range_start) {
        goto fail;
    }
    if (moby > mp_moby_range_limit) {
        goto fail;
    }
    model = moby->pclass;
    if (model != 0) {
        modelType = model->kind;
        if (modelType == 9) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end mp_is_type_nine_moby */
