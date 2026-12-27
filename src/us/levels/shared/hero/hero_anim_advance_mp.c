#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/shared_hero_records.h"
#include "structs/hero_types.h"
#include "structs/moby.h"

/* localdecomp:start func_L39_0061FCB0 */


extern f32 hero_anim_blend_curves_l39_us[][25];
extern const f32 hero_anim_loop_exit_rate_mp_us __attribute__((section(".data")));
extern u8 mp_sound_state_us[];
extern f32 moby_anim_frame_number(void *);
extern void hero_anim_clear_loop_mp(void *);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern void sound_stop_mp(s32);

/* from rac1-decomp's advance_hero_animation */
void hero_anim_advance_mp_us(MpHeroAnimAdvanceState *s) {
    struct Moby *a = s->body_moby;
    u8 oldIdx;
    f32 old;
    s32 same;
    f32 delta;
    s32 i;
    s32 pOld, pNew;
    s32 ev;
    f32 prev;

    s->anim_flags &= ~3;
    oldIdx = a->prev_key;
    old = a->anim_time;
    same = (a->prev_seq == a->cur_seq);
    if (a->prev_seq == a->cur_seq) {
        a->anim_time = old + s->anim_speed * s->anim_key_rate;
    } else if (s->anim_blend_curve >= 0) {
        a->anim_time = hero_anim_blend_curves_l39_us[s->anim_blend_curve][s->anim_blend_step++];
    } else {
        a->anim_time = old + s->anim_key_rate;
    }
    if (a->anim_time > 0.99f && a->anim_time < 1.01f) {
        a->anim_time = 1.0f;
    }
    if (a->anim_time > -0.01f && a->anim_time < 0.01f) {
        a->anim_time = 0.0f;
    }
    delta = a->anim_time - old;
    while (a->anim_time >= 1.0f) {
        if (a->prev_seq != a->cur_seq) {
            a->prev_seq = a->cur_seq;
            a->anim_trigger_count = a->pclass->sequences[a->prev_seq]->trigger_count;
        }
        s->anim_blend_curve = -1;
        s->anim_flags |= 1;
        a->prev_key = a->cur_key;
        a->prev_keyframe = a->cur_keyframe;
        a->cur_key++;
        if (s->queued_frame_request != 0) {
            s->queued_frame_request = 0;
            s->anim_key_rate = hero_anim_loop_exit_rate_mp_us;
            a->anim_time = s->queued_frame_request;
            a->cur_key = s->queued_anim_frame;
            a->cur_keyframe = a->pclass->sequences[a->cur_seq]->frames[a->cur_key];
            hero_anim_clear_loop_mp(s);
        } else {
            if (s->anim_loop_frame != -1 && s->queued_anim_frame < a->cur_key) {
                s->anim_key_rate = 0.33333334f;
                a->anim_time = 0.0f;
                a->cur_key = s->anim_loop_frame;
                a->cur_keyframe = a->pclass->sequences[a->cur_seq]->frames[a->cur_key];
            } else {
                if (a->cur_key >= a->pclass->sequences[a->cur_seq]->frame_count) {
                    a->cur_key = 0;
                    s->anim_flags |= 2;
                }
                a->cur_keyframe = a->pclass->sequences[a->cur_seq]->frames[a->cur_key];
                a->anim_time -= 1.0f;
                a->anim_time /= s->anim_key_rate;
                s->anim_key_rate = *(f32 *)a->prev_keyframe;
                a->anim_time *= s->anim_key_rate;
            }
        }
    }
    if (same && a->anim_trigger_count != 0) {
        MpAnimSequence *q = ((MpAnimSequence *)a->pclass->sequences[a->prev_seq]);
        s32 *ep = (s32 *)&q->unk_1C[q->unk_10];
        pNew = (a->prev_key << 4) + (s32)(a->anim_time * 16.0f);
        pOld = (oldIdx << 4) + (s32)(old * 16.0f);
        for (i = 0; i < q->anim_trigger_count; i++, ep++) {
            ev = *ep;
            if (pOld < (ev >> 16) && !(pNew < (ev >> 16))) {
                if (a->prev_seq != a->cur_seq || a->prev_seq != 0x28) {
                    u16 id = ev;
                    if (id - 0x25 < 3U && a->oclass != 0x171C) id = 0;
                    moby_play_sound_mp(id, 0, a);
                }
                break;
            }
        }
    }
    if (a->sound_slot != 0xFF) {
        struct HeroAnimAdvanceSlot *slot = mp_sound_state_us + (a->sound_slot << 7);
        if (slot->unk_DC != a) {
            a->sound_slot = 0xFF;
        } else if (slot->unk_CA != a->loop_sound) {
            sound_stop_mp(a->sound_slot);
            a->sound_slot = 0xFF;
        }
    } else if (a->loop_sound != 0xFF) {
        a->sound_slot = moby_play_sound_mp(a->loop_sound, 4, a);
    }
    prev = s->anim_frame;
    {
        f32 d = moby_anim_frame_number(a);
        s->anim_frame = d;
        if (prev <= d) {
            s->anim_step = d - prev;
        } else {
            s->anim_step = delta;
        }
    }
    s->anim_changing = (a->prev_seq != a->cur_seq);
}
/* localdecomp:end func_L39_0061FCB0 */
