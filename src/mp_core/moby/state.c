#include "common.h"
#include "structs/moby.h"
#include "structs/mp_moby_state.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start mp_set_moby_animation_frame */
extern void mp_resolve_animation_frames();
/*
 * Select a sequence and starting frame on the moby without a blend. Clamp both frame indices to
 * the sequence end and reload the frame pointers.
 */
void mp_set_moby_animation_frame(struct Moby *moby, s32 sequence, s32 startFrame) {
    s32 frame;
    s32 lastFrame;
    frame = startFrame;
    if (!(startFrame < moby->pclass->sequences[sequence]->frame_count)) frame = moby->pclass->sequences[sequence]->frame_count - 1;
    moby->prev_seq = sequence;
    moby->prev_key = frame;
    moby->cur_key = frame + 1;
    lastFrame = moby->pclass->sequences[sequence]->frame_count - 1;
    if (lastFrame < moby->cur_key) moby->cur_key = lastFrame;
    moby->cur_seq = sequence;
    *(s32 *)&moby->anim_time = 0;
    if (!(moby->cur_key < moby->pclass->sequences[sequence]->frame_count)) moby->cur_key = 0;
    mp_resolve_animation_frames(moby);
    moby->anim_step = *(f32 *)moby->prev_keyframe;
    moby->anim_flags &= 0xFD;
    moby->loop_sound = moby->pclass->sequences[sequence]->sound;
}
/* localdecomp:end mp_set_moby_animation_frame */

/* localdecomp:start mp_blend_moby_animation */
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
void mp_blend_moby_animation(struct Moby *moby, s32 sequence, s32 startFrame, s32 blendFrames) {
    s32 slot;
    if (startFrame >= moby->pclass->sequences[sequence]->frame_count) startFrame = moby->pclass->sequences[sequence]->frame_count - 1;
    if (blendFrames <= 0) {
        mp_set_moby_animation_frame(moby, sequence, startFrame);
        return;
    }
    if (moby->prev_seq == moby->cur_seq) {
        if (moby->anim_flags & 2) moby->anim_time = 0.0f;
    }
    /* Play sound cues skipped by starting partway into the sequence. */
    if (startFrame >= 1 && startFrame <= 11) mp_play_skipped_animation_sounds_0029A8B8(moby, sequence, startFrame);
    if (moby->anim_time > 0.025f || moby->anim_layer != 0 || moby->first_joint_layer != 0) {
        slot = mp_reserve_blend_pose(moby);
        if (slot >= 0) {
            func_0029C6F0(moby, slot | 0x300);
            mp_saved_pose_vectors[slot] = *(vu0_q *)&moby->bsphere_class;
            if (moby->prev_seq != 0xFF) moby->prev_seq2 = moby->prev_seq;
            /* Sequence 0xFF makes the source frame index refer to a saved pose. */
            moby->prev_seq = 0xFF;
            moby->prev_key = slot;
        }
    }
    moby->cur_key = startFrame;
    moby->cur_seq = sequence;
    mp_resolve_animation_frames(moby);
    moby->anim_speed = 1.0f;
    moby->anim_time = 0.0f;
    moby->anim_step = 1.0f / (f32)blendFrames;
    moby->anim_flags &= 0xFD;
    moby->loop_sound = moby->pclass->sequences[sequence]->sound;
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
