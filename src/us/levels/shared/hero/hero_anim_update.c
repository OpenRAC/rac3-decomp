#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_0050FF00 (src/levels/shared/L01_0050F9E8.c). */
#include "common.h"

typedef struct Moby Moby;
typedef struct { char data[0x600]; } Buf;

/* localdecomp:start func_L01_0050BF58 */
typedef struct {
    u8 pad0[0x10];
    u8 frames;
    u8 sound;
    u8 triggers;
    u8 pad13[0x1C - 0x13];
} HeroAnimSequence;
typedef struct {
    u8 pad0[0x48];
    HeroAnimSequence *anims[1];
} HeroAnimClass;
typedef struct HeroAnimMoby {
    u8 pad0[0x24];
    HeroAnimClass *cls;
    u8 pad28[0x40 - 0x28];
    u8 key;
    u8 key_next;
    u8 seq;
    u8 seq_want;
    f32 key_time;
    u8 pad48[0x58 - 0x48];
    Buf *pose_cur;
    s32 pose_next;
    u8 pad60[0x6C - 0x60];
    u8 slot_last;
    u8 slot;
    u8 triggers;
} HeroAnimMoby;
typedef struct {
    u8 pad0[0xC00];
    f32 anim_rate;
    f32 anim_key_rate;
    s32 anim_flags;
    s32 anim_changing;
    s32 blend_count;
    s32 blend_index;
    f32 anim_frame;
    f32 anim_step;
    union { s32 w; u8 b; } c20;
    union { s32 w; u8 b; } c24;
    s32 c28;
    u8 pad_C2C[0x1228 - 0xC2C];
    s32 held_item;
    u8 pad122C[0x25C0 - 0x122C];
    HeroAnimMoby *body_moby;
    s32 state;
} H_50FF00;

extern H_50FF00 hero_us;
extern H_50FF00 D_001A4BE0_0050BF58;
extern Buf hero_pose_buffer_us[];
extern Buf hero_next_pose_buffer_us[];
extern u8 sound_slots_base_us[];
extern const f32 hero_anim_jump_key_rate_us[];
extern f32 hero_anim_blend_curves_us[][25];
extern void func_00388550(void *, void *, s32);
extern s32 func_0039FE80(s32, s32, void *);
extern void func_0039FB08(s32);
extern void hero_follower_clear(void);
extern void hero_clear_queued_sequence(void);
extern s32 moby_anim_frame(Moby *, s32, s32, Buf *);
extern void hero_back_follow_speed(void);
extern void hero_follower_set_speed(void);
extern void sync_hero_mapped_moby_animation_frames(void);
extern f32 moby_anim_frame_number(void *);

void hero_anim_update_us(void) {
    HeroAnimMoby *m = hero_us.body_moby;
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
    } else if (hero_us.blend_count >= 0) {
        s32 bi = hero_us.blend_index;

        m->key_time = hero_anim_blend_curves_us[hero_us.blend_count][bi];
        hero_us.blend_index = bi + 1;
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
        Buf *b0 = &hero_pose_buffer_us[0];
        H_50FF00 *h;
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
            hero_us.blend_count = -1;
            hero_us.anim_flags |= 1;
            m->pose_cur = b0;
            m->key = m->key_next;
            func_00388550(b0, b0 + 1, 0x600);
            m->key_next++;

            if (hero_us.c28 != 0) {
                hero_us.c28 = 0;
                hero_us.anim_key_rate = rate_kf;
                m->key_time = zero;
                m->key_next = hero_us.c24.b;
                m->pose_next = moby_anim_frame((Moby *)m, m->seq_want, m->key_next, b0 + 1);
                hero_clear_queued_sequence();
                sync_hero_mapped_moby_animation_frames();
            } else if (hero_us.c20.w != -1 && hero_us.c24.w < m->key_next) {
                hero_us.anim_key_rate = 0.33333334f;
                m->key_time = 0.0f;
                m->key_next = hero_us.c20.b;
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
        s32 new_frame = ((s32)m->key << 4) + (s32)(m->key_time * 16.0f);
        s32 old_frame = (prev_key << 4) + (s32)(entry_time * 16.0f);
        s32 *trig = (s32 *)((u8 *)anim + 0x1C + anim->frames * 4);
        s32 i;

        for (i = 0; i < anim->triggers; i++, trig++) {
            s32 entry = *trig;
            s32 stamp = entry >> 16;

            if (old_frame < stamp && stamp <= new_frame) {
                if (hero_us.held_item != 0x7F || (u32)(hero_us.state - 19) >= 2) {
                    func_0039FE80((u16)entry, 0, m);
                }
                break;
            }
        }
    }

    if (m->slot != 0xFF) {
        u8 *row = sound_slots_base_us + (m->slot << 7);

        if (*(HeroAnimMoby **)(row + 0xDC) != m) {
            m->slot = 0xFF;
        } else if (*(s16 *)(row + 0xCA) != m->slot_last) {
            func_0039FB08(m->slot);
            m->slot = 0xFF;
        }
    } else if (m->slot_last != 0xFF) {
        m->slot = func_0039FE80(m->slot_last, 4, m);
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
