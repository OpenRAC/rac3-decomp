#include "common.h"
#include "structs/moby.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void mp_resolve_animation_frames();
extern s32 mp_reserve_blend_pose();
/* --- end of declarations from other files --- */

/* localdecomp:start mp_play_skipped_animation_sounds */
extern s32 mp_play_moby_sound();
typedef struct {
    /* 0x00 */ u16 soundId;
    /* 0x02 */ u16 time;
} SoundCue;
typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 frameCount;
    /* 0x11 */ u8 unk_11;
    /* 0x12 */ u8 cueCount;
    /* 0x13 */ u8 unk_13[9];
    /* 0x1C */ SoundCue frameTable[1];
} SoundSequence;
typedef struct {
    /* 0x00 */ u8 unk_00[0xC];
    /* 0x0C */ u8 sequenceCount;
    /* 0x0D */ u8 unk_0D[0x3B];
    /* 0x48 */ SoundSequence *sequences[1];
} SoundModel;
/*
 * Play the moby's sound cues from the start of the chosen sequence through the requested frame.
 * This catches up when a blend starts partway through a sequence.
 */
void mp_play_skipped_animation_sounds(struct Moby *moby, s32 sequenceIndex, u16 frame) {
    SoundModel *model = moby->pclass;
    SoundSequence *sequence;
    SoundCue *cues;
    s32 index;
    if (model != 0 && sequenceIndex < model->sequenceCount) {
        sequence = model->sequences[sequenceIndex];
        if (sequence->cueCount != 0) {
            /* Sound cues follow the frame pointers. Cue times are in sixteenths of a frame. */
            cues = (SoundCue *)((u8 *)sequence + (sequence->frameCount * 4 + 0x1C));
            for (index = 0; index < sequence->cueCount && (frame << 4) >= cues[index].time; index++) {
                mp_play_moby_sound(cues[index].soundId, 0, moby);
            }
        }
    }
}
/* localdecomp:end mp_play_skipped_animation_sounds */
TEXT_PADDING(2);

LINKER_REMNANT("asm/mp_core/remnants", func_0029C428);

/* localdecomp:start mp_resolve_animation_frames */
typedef struct {
    /* 0x00 */ u8 unk_00[0x48];
    /* 0x48 */ u8 *sequences[1];
} AnimationModel;
typedef struct {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ AnimationModel *model;
    /* 0x28 */ u8 unk_28[0x18];
    /* 0x40 */ u8 sourceFrame;
    /* 0x41 */ u8 targetFrame;
    /* 0x42 */ u8 sourceSequence;
    /* 0x43 */ u8 targetSequence;
    /* 0x44 */ u8 unk_44[0x14];
    /* 0x58 */ s32 sourceData;
    /* 0x5C */ s32 targetData;
    /* 0x60 */ u8 unk_60[0xC];
    /* 0x6C */ u8 sequenceFlags;
    /* 0x6D */ u8 unk_6D;
    /* 0x6E */ u8 cueCount;
} AnimationState;
extern u8 mp_scene_scratch[];
/*
 * Set the moby's source and target frame pointers and copy the source sequence flags and sound
 * count. A source sequence of 0xFF selects a saved blend pose.
 */
void mp_resolve_animation_frames(AnimationState *moby)
{
  u8 *sourceEntry;
  int targetOffset;
  if (moby->sourceSequence != 0xFF)
  {
    sourceEntry = moby->model->sequences[moby->sourceSequence] + (moby->sourceFrame * 4);
    moby->sourceData = *((s32 *) (sourceEntry + 0x1C));
    moby->cueCount = moby->model->sequences[moby->sourceSequence][0x12];
    moby->sequenceFlags = moby->model->sequences[moby->sourceSequence][0x11];
  }
  else
  {
    moby->sequenceFlags = moby->sourceSequence;
    moby->cueCount = 0;
    /* Each saved pose occupies 2048 bytes. */
    moby->sourceData = (s32) (mp_scene_scratch + (moby->sourceFrame << 11));
  }
  moby->targetData = *((s32 *) ((moby->model->sequences[moby->targetSequence] + (targetOffset = moby->targetFrame * 4)) + 0x1C));
}
/* localdecomp:end mp_resolve_animation_frames */

LINKER_REMNANT("asm/mp_core/remnants", func_0029C500);

/* localdecomp:start mp_reserve_blend_pose */
#include "vu0.h"
extern s32 mp_blend_pose_owners[];
extern s32 mp_blend_pose_state[];
/*
 * Claim the first empty slot or one already held by this moby. Clear its state and return the slot
 * index, or -1 if all 16 are occupied.
 */
s32 mp_reserve_blend_pose(s32 moby) {
    s32 slot;
    for (slot = 0; slot < 16; slot++) {
        if (mp_blend_pose_owners[slot] == 0 || mp_blend_pose_owners[slot] == moby) {
            mp_blend_pose_owners[slot] = moby;
            mp_blend_pose_state[slot] = 0;
            return slot;
        }
    }
    return -1;
}
/* localdecomp:end mp_reserve_blend_pose */
