#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
extern void mp_resolve_animation_frames();
extern s32 mp_reserve_blend_pose();
/* --- end of declarations from other files --- */

/* localdecomp:start mp_play_skipped_animation_sounds */
extern s32 mp_play_moby_sound();
typedef struct { u16 soundId; u16 time; } SoundCue;
typedef struct { u8 p0[0x10]; u8 frameCount; u8 p11; u8 cueCount; u8 p13[9]; SoundCue frameTable[1]; } SoundSequence;
typedef struct { u8 p0[0xC]; u8 sequenceCount; u8 pD[0x3B]; SoundSequence *sequences[1]; } SoundModel;
typedef struct { u8 p0[0x24]; SoundModel *model; } SoundMoby;
/* mp_play_skipped_animation_sounds: Play the moby's sound cues from the start of the chosen
   sequence through the requested frame. This catches up when a blend starts partway through a
   sequence. */
void mp_play_skipped_animation_sounds(SoundMoby *moby, s32 sequenceIndex, u16 frame) {
    SoundModel *model = moby->model;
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
typedef struct { u8 p0[0x48]; u8 *sequences[1]; } AnimationModel;
typedef struct { u8 p0[0x24]; AnimationModel *model; u8 p28[0x18]; u8 sourceFrame; u8 targetFrame; u8 sourceSequence; u8 targetSequence; u8 p44[0x14]; s32 sourceData; s32 targetData; u8 p60[0xC]; u8 sequenceFlags; u8 p6D; u8 cueCount; } AnimationState;
extern u8 mp_scene_scratch[];
/* mp_resolve_animation_frames: Set the moby's source and target frame pointers and copy the
   source sequence flags and sound count. A source sequence of 0xFF selects a saved blend pose. */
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
/* mp_reserve_blend_pose: Claim the first empty slot or one already held by this moby. Clear its
   state and return the slot index, or -1 if all 16 are occupied. */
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
