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
} Seq_50FF00;
typedef struct {
    u8 pad0[0x48];
    Seq_50FF00 *anims[1];
} Cls_50FF00;
typedef struct M_50FF00 {
    u8 pad0[0x24];
    Cls_50FF00 *cls;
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
} M_50FF00;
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
    M_50FF00 *hero_moby;
    s32 state;
} H_50FF00;

extern H_50FF00 D_001A4BE0;
extern H_50FF00 D_001A4BE0_0050BF58;
extern Buf D_L01_00252900[];
extern Buf D_L01_00252F00[];
extern u8 D_001A30B0[];
extern const f32 D_L01_001DC06C[];
extern f32 D_L01_002F64A0[][25];
extern void func_00388550(void *, void *, s32);
extern s32 func_0039FE80(s32, s32, void *);
extern void func_0039FB08(s32);
extern void func_L01_0050B838(void);
extern void func_L01_0050BF28(void);
extern s32 func_L01_004DBFE8(Moby *, s32, s32, Buf *);
extern void func_L01_0050B7B0(void);
extern void func_L01_0050B948(void);
extern void func_L01_0050B9A8(void);
extern f32 func_L01_00436500(void *);

void func_L01_0050BF58(void) {
    M_50FF00 *m = D_001A4BE0.hero_moby;
    s32 prev_key;
    s32 same;
    f32 entry_time;
    f32 step;

    func_L01_0050B838();
    D_001A4BE0.anim_flags &= ~3;
    prev_key = m->key;
    same = m->seq == m->seq_want;
    entry_time = m->key_time;

    if (m->seq == m->seq_want) {
        m->key_time = entry_time + D_001A4BE0.anim_rate * D_001A4BE0.anim_key_rate;
    } else if (D_001A4BE0.blend_count >= 0) {
        s32 bi = D_001A4BE0.blend_index;

        m->key_time = D_L01_002F64A0[D_001A4BE0.blend_count][bi];
        D_001A4BE0.blend_index = bi + 1;
    } else {
        m->key_time = entry_time + D_001A4BE0.anim_key_rate;
    }

    if (0.99f < m->key_time && m->key_time < 1.01f) {
        m->key_time = 1.0f;
    }
    if (-0.01f < m->key_time && m->key_time < 0.01f) {
        m->key_time = 0.0f;
    }
    step = m->key_time - entry_time;

    if (1.0f <= m->key_time) {
        f32 rate_kf = D_L01_001DC06C[0];
        Buf *b0 = &D_L01_00252900[0];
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
            D_001A4BE0.blend_count = -1;
            D_001A4BE0.anim_flags |= 1;
            m->pose_cur = b0;
            m->key = m->key_next;
            func_00388550(b0, b0 + 1, 0x600);
            m->key_next++;

            if (D_001A4BE0.c28 != 0) {
                D_001A4BE0.c28 = 0;
                D_001A4BE0.anim_key_rate = rate_kf;
                m->key_time = zero;
                m->key_next = D_001A4BE0.c24.b;
                m->pose_next = func_L01_004DBFE8((Moby *)m, m->seq_want, m->key_next, b0 + 1);
                func_L01_0050BF28();
                func_L01_0050B9A8();
            } else if (D_001A4BE0.c20.w != -1 && D_001A4BE0.c24.w < m->key_next) {
                D_001A4BE0.anim_key_rate = 0.33333334f;
                m->key_time = 0.0f;
                m->key_next = D_001A4BE0.c20.b;
                m->pose_next = func_L01_004DBFE8((Moby *)m, m->seq_want, m->key_next, b0 + 1);
                func_L01_0050B9A8();
            } else {
                Seq_50FF00 *anim = m->cls->anims[m->seq_want];

                if (m->key_next >= anim->frames) {
                    m->key_next = 0;
                    h->anim_flags |= 2;
                }
                m->pose_next = func_L01_004DBFE8((Moby *)m, m->seq_want, m->key_next, &D_L01_00252F00[0]);
                m->key_time = m->key_time - 1.0f;
                m->key_time = m->key_time / h->anim_key_rate;
                h->anim_key_rate = ((f32 *)m->pose_cur)[0];
                m->key_time = m->key_time * h->anim_key_rate;
            }
        } while (1.0f <= m->key_time);
    }

    if (same && m->triggers != 0) {
        Seq_50FF00 *anim = m->cls->anims[m->seq];
        s32 new_frame = ((s32)m->key << 4) + (s32)(m->key_time * 16.0f);
        s32 old_frame = (prev_key << 4) + (s32)(entry_time * 16.0f);
        s32 *trig = (s32 *)((u8 *)anim + 0x1C + anim->frames * 4);
        s32 i;

        for (i = 0; i < anim->triggers; i++, trig++) {
            s32 entry = *trig;
            s32 stamp = entry >> 16;

            if (old_frame < stamp && stamp <= new_frame) {
                if (D_001A4BE0.held_item != 0x7F || (u32)(D_001A4BE0.state - 19) >= 2) {
                    func_0039FE80((u16)entry, 0, m);
                }
                break;
            }
        }
    }

    if (m->slot != 0xFF) {
        u8 *row = D_001A30B0 + (m->slot << 7);

        if (*(M_50FF00 **)(row + 0xDC) != m) {
            m->slot = 0xFF;
        } else if (*(s16 *)(row + 0xCA) != m->slot_last) {
            func_0039FB08(m->slot);
            m->slot = 0xFF;
        }
    } else if (m->slot_last != 0xFF) {
        m->slot = func_0039FE80(m->slot_last, 4, m);
    }

    func_L01_0050B7B0();
    func_L01_0050B948();
    {
        f32 frame_old = D_001A4BE0.anim_frame;
        f32 frame_new = func_L01_00436500(m);

        D_001A4BE0.anim_frame = frame_new;
        if (frame_old <= frame_new) {
            D_001A4BE0.anim_step = frame_new - frame_old;
        } else {
            D_001A4BE0.anim_step = step;
        }
    }
    D_001A4BE0.anim_changing = m->seq != m->seq_want;
}
/* localdecomp:end func_L01_0050BF58 */
