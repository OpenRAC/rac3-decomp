#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "common.h"
#include "structs/moby.h"
#include "structs/shared_hero_records.h"
#include "structs/hero_types.h"

typedef struct Moby Moby;

/* localdecomp:start func_L01_0050BF58 */

extern struct Hero hero_us;
extern struct Hero D_001A4BE0_0050BF58;
extern HeroGuiseAnimRemapView hero_pose_buffer_us[];
extern HeroGuiseAnimRemapView hero_next_pose_buffer_us[];
extern u8 sound_slots_base_us[];
extern const f32 hero_anim_jump_key_rate_us[];
extern f32 hero_anim_blend_curves_us[][25];
extern void copy_memory_aligned_us(void *, void *, s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void sound_stop_us(s32);
extern void hero_follower_clear(void);
extern void hero_clear_queued_sequence(void);
extern s32 moby_anim_frame(Moby *, s32, s32, HeroGuiseAnimRemapView *);
extern void hero_back_follow_speed(void);
extern void hero_follower_set_speed(void);
extern void sync_hero_mapped_moby_animation_frames(void);
extern f32 moby_anim_frame_number(void *);

/* Advances the hero's animation by one tick: moves the keyframe time, steps keyframes (including
   queued jumps and looping), plays the sounds triggered on the way and keeps the follower mobys
   and frame number up to date. */
void hero_anim_update_us(void) {
    HeroAnimMoby *m = (HeroAnimMoby *)hero_us.body_moby;
    s32 prev_key;
    s32 same;
    f32 entry_time;
    f32 step;

    hero_follower_clear();
    hero_us.anim_flags &= ~3;
    prev_key = m->key;
    same = m->seq == m->seq_want;
    entry_time = m->key_time;

    if (m->seq == m->seq_want) {
        m->key_time = entry_time + hero_us.anim_rate * hero_us.anim_key_rate;
    } else if (hero_us.anim_blend_curve >= 0) {
        s32 bi = hero_us.anim_blend_step;

        m->key_time = hero_anim_blend_curves_us[hero_us.anim_blend_curve][bi];
        hero_us.anim_blend_step = bi + 1;
    } else {
        m->key_time = entry_time + hero_us.anim_key_rate;
    }

    if (0.99f < m->key_time && m->key_time < 1.01f) {
        m->key_time = 1.0f;
    }
    if (-0.01f < m->key_time && m->key_time < 0.01f) {
        m->key_time = 0.0f;
    }
    step = m->key_time - entry_time;

    if (1.0f <= m->key_time) {
        f32 rate_kf = hero_anim_jump_key_rate_us[0];
        HeroGuiseAnimRemapView *b0 = &hero_pose_buffer_us[0];
        struct Hero *h;
        f32 zero;
        do {
            s32 izero = 0;
            h = &D_001A4BE0_0050BF58;
            zero = *(f32 *)&izero;
        } while (0);

        do {
            if (m->seq != m->seq_want) {
                m->seq = m->seq_want;
                m->triggers = m->cls->anims[m->seq]->triggers;
            }
            hero_us.anim_blend_curve = -1;
            hero_us.anim_flags |= 1;
            m->pose_cur = b0;
            m->key = m->key_next;
            copy_memory_aligned_us(b0, b0 + 1, 0x600);
            m->key_next++;

            if (hero_us.queued_frame_request != 0) {
                hero_us.queued_frame_request = 0;
                hero_us.anim_key_rate = rate_kf;
                m->key_time = zero;
                m->key_next = hero_us.queued_anim_frame;
                m->pose_next = moby_anim_frame((Moby *)m, m->seq_want, m->key_next, b0 + 1);
                hero_clear_queued_sequence();
                sync_hero_mapped_moby_animation_frames();
            } else if (hero_us.anim_loop_frame != -1 && hero_us.queued_anim_frame < m->key_next) {
                hero_us.anim_key_rate = 0.33333334f;
                m->key_time = 0.0f;
                m->key_next = hero_us.anim_loop_frame;
                m->pose_next = moby_anim_frame((Moby *)m, m->seq_want, m->key_next, b0 + 1);
                sync_hero_mapped_moby_animation_frames();
            } else {
                HeroAnimSequence *anim = m->cls->anims[m->seq_want];

                if (m->key_next >= anim->frames) {
                    m->key_next = 0;
                    h->anim_flags |= 2;
                }
                m->pose_next = moby_anim_frame((Moby *)m, m->seq_want, m->key_next, &hero_next_pose_buffer_us[0]);
                m->key_time = m->key_time - 1.0f;
                m->key_time = m->key_time / h->anim_key_rate;
                h->anim_key_rate = ((f32 *)m->pose_cur)[0];
                m->key_time = m->key_time * h->anim_key_rate;
            }
        } while (1.0f <= m->key_time);
    }

    if (same && m->triggers != 0) {
        HeroAnimSequence *anim = m->cls->anims[m->seq];
        s32 new_frame = (m->key << 4) + (s32)(m->key_time * 16.0f);
        s32 old_frame = (prev_key << 4) + (s32)(entry_time * 16.0f);
        s32 *trig = (s32 *)((u8 *)anim + 0x1C + anim->frames * 4);
        s32 i;

        for (i = 0; i < anim->triggers; i++, trig++) {
            s32 entry = *trig;
            s32 stamp = entry >> 16;

            if (old_frame < stamp && stamp <= new_frame) {
                if (hero_us.item_slots[0].item != 0x7F || (u32)(hero_us.state - 19) >= 2) {
                    moby_play_sound_us((u16)entry, 0, m);
                }
                break;
            }
        }
    }

    if (m->slot != 0xFF) {
        struct HeroAnimRow *row = sound_slots_base_us + (m->slot << 7);

        if (row->unk_DC != m) {
            m->slot = 0xFF;
        } else if (row->unk_CA != m->slot_last) {
            sound_stop_us(m->slot);
            m->slot = 0xFF;
        }
    } else if (m->slot_last != 0xFF) {
        m->slot = moby_play_sound_us(m->slot_last, 4, m);
    }

    hero_back_follow_speed();
    hero_follower_set_speed();
    {
        f32 frame_old = hero_us.anim_frame;
        f32 frame_new = moby_anim_frame_number(m);

        hero_us.anim_frame = frame_new;
        if (frame_old <= frame_new) {
            hero_us.anim_step = frame_new - frame_old;
        } else {
            hero_us.anim_step = step;
        }
    }
    hero_us.anim_changing = m->seq != m->seq_want;
}
/* localdecomp:end func_L01_0050BF58 */
