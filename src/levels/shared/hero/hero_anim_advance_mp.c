#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_hero_records.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L39_00622450 */


extern f32 hero_anim_blend_curves[][25];
extern const f32 hero_anim_loop_exit_rate_mp __attribute__((section(".data")));
extern u8 mp_sound_state[];
extern f32 moby_anim_frame_number(void *);
extern void hero_anim_clear_loop_mp(void *);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern void sound_stop_mp(s32);

/* Advances the hero's moby animation by one frame: steps the keyframe time at the hero's rate
   (or a blend curve), moves to the next keyframes, loops or jumps as asked, plays the sequence's
   sound events and updates the moby's voice sound and its frame position. */
void hero_anim_advance_mp(MpHeroAnimAdvanceState *ratchet) {
    MpAnimatedHeroMoby *moby = ratchet->body_moby;
    u8 old_keyframe;
    f32 old_time;
    s32 not_blending;
    f32 time_step;
    s32 i;
    s32 old_position, new_position;
    s32 event;
    f32 old_frame;

    ratchet->anim_flags &= ~3;
    old_keyframe = moby->keyframe;
    old_time = moby->anim_time;
    not_blending = (moby->anim_index == moby->anim_index2);
    if (moby->anim_index == moby->anim_index2) {
        moby->anim_time = old_time + ratchet->anim_speed * (ratchet->anim_key_rate * 1.2f);
    } else if (ratchet->anim_blend_curve >= 0) {
        moby->anim_time = hero_anim_blend_curves[ratchet->anim_blend_curve][ratchet->anim_blend_step++];
    } else {
        moby->anim_time = old_time + ratchet->anim_key_rate * 1.2f;
    }
    if (moby->anim_time > 0.99f && moby->anim_time < 1.01f) {
        moby->anim_time = 1.0f;
    }
    if (moby->anim_time > -0.01f && moby->anim_time < 0.01f) {
        moby->anim_time = 0.0f;
    }
    time_step = moby->anim_time - old_time;
    while (moby->anim_time >= 1.0f) {
        if (moby->anim_index != moby->anim_index2) {
            moby->anim_index = moby->anim_index2;
            moby->anim_trigger_count = moby->pclass->anim[moby->anim_index]->anim_trigger_count;
        }
        ratchet->anim_blend_curve = -1;
        ratchet->anim_flags |= 1;
        moby->keyframe = moby->counter;
        moby->prev_keyframe = moby->cur_keyframe;
        moby->counter++;
        if (ratchet->queued_frame_request != 0) {
            ratchet->queued_frame_request = 0;
            ratchet->anim_key_rate = hero_anim_loop_exit_rate_mp;
            moby->anim_time = ratchet->queued_frame_request;
            moby->counter = ratchet->queued_anim_frame;
            moby->cur_keyframe = moby->pclass->anim[moby->anim_index2]->unk_1C[moby->counter];
            hero_anim_clear_loop_mp(ratchet);
        } else {
            if (ratchet->anim_loop_frame != -1 && ratchet->queued_anim_frame < moby->counter) {
                ratchet->anim_key_rate = 0.33333334f;
                moby->anim_time = 0.0f;
                moby->counter = ratchet->anim_loop_frame;
                moby->cur_keyframe = moby->pclass->anim[moby->anim_index2]->unk_1C[moby->counter];
            } else {
                if (moby->counter >= moby->pclass->anim[moby->anim_index2]->unk_10) {
                    moby->counter = 0;
                    ratchet->anim_flags |= 2;
                }
                moby->cur_keyframe = moby->pclass->anim[moby->anim_index2]->unk_1C[moby->counter];
                moby->anim_time -= 1.0f;
                moby->anim_time /= ratchet->anim_key_rate;
                ratchet->anim_key_rate = *moby->prev_keyframe;
                moby->anim_time *= ratchet->anim_key_rate;
            }
        }
    }
    if (not_blending && moby->anim_trigger_count != 0) {
        MpAnimSequence *sequence = moby->pclass->anim[moby->anim_index];
        s32 *events = (s32 *)&sequence->unk_1C[sequence->unk_10];
        new_position = (moby->keyframe << 4) + (s32)(moby->anim_time * 16.0f);
        old_position = (old_keyframe << 4) + (s32)(old_time * 16.0f);
        for (i = 0; i < sequence->anim_trigger_count; i++, events++) {
            event = *events;
            if (old_position < (event >> 16) && !(new_position < (event >> 16))) {
                if (moby->anim_index != moby->anim_index2 || moby->anim_index != 0x28) {
                    u16 id = event;
                    if (id - 0x25 < 3U && moby->oclass != 0x171C) id = 0;
                    moby_play_sound_mp(id, 0, moby);
                }
                break;
            }
        }
    }
    if (moby->sound_slot != 0xFF) {
        struct HeroAnimAdvanceSlot *slot = mp_sound_state + (moby->sound_slot << 7);
        if (slot->unk_DC != moby) {
            moby->sound_slot = 0xFF;
        } else if (slot->unk_CA != moby->loop_sound) {
            sound_stop_mp(moby->sound_slot);
            moby->sound_slot = 0xFF;
        }
    } else if (moby->loop_sound != 0xFF) {
        moby->sound_slot = moby_play_sound_mp(moby->loop_sound, 4, moby);
    }
    old_frame = ratchet->anim_frame;
    {
        f32 d = moby_anim_frame_number(moby);
        ratchet->anim_frame = d;
        if (old_frame <= d) {
            ratchet->anim_step = d - old_frame;
        } else {
            ratchet->anim_step = time_step;
        }
    }
    ratchet->anim_changing = (moby->anim_index != moby->anim_index2);
}
/* localdecomp:end func_L39_00622450 */
