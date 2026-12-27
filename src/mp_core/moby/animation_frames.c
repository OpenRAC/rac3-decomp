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
extern u8 mp_scene_scratch[];
/*
 * Set the moby's source and target frame pointers and copy the source sequence flags and sound
 * count. A source sequence of 0xFF selects a saved blend pose.
 */
void mp_resolve_animation_frames(struct Moby *moby)
{
  u8 *sourceEntry;
  int targetOffset;
  if (moby->prev_seq != 0xFF)
  {
    sourceEntry = ((u8 *)moby->pclass->sequences[moby->prev_seq]) + (moby->prev_key * 4);
    moby->prev_keyframe = (s32) ((struct MobySequence *) sourceEntry)->frames[0];
    moby->anim_trigger_count = moby->pclass->sequences[moby->prev_seq]->trigger_count;
    moby->loop_sound = moby->pclass->sequences[moby->prev_seq]->sound;
  }
  else
  {
    moby->loop_sound = moby->prev_seq;
    moby->anim_trigger_count = 0;
    /* Each saved pose occupies 2048 bytes. */
    moby->prev_keyframe = (s32) (mp_scene_scratch + (moby->prev_key << 11));
  }
  moby->cur_keyframe = (s32) ((struct MobySequence *) (((u8 *)moby->pclass->sequences[moby->cur_seq]) + (targetOffset = moby->cur_key * 4)))->frames[0];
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
