#include "common.h"

typedef struct {
    char pad0[0x10];
    u8 keyframes;
} Anim;
typedef struct {
    char pad0[0x48];
    Anim *anims[1];
} Class;
typedef struct {
    char pad0[0x24];
    Class *cls;
    char pad28[0x40 - 0x28];
    u8 key;
    u8 next_key;
    u8 previous_sequence;
    u8 sequence;
    s32 key_time;
    char pad48[0x58 - 0x48];
    s32 pose;
    s32 next_pose;
} Moby;
typedef struct {
    char data[0x600];
} Buf;
typedef struct {
    u8 pad0[0xC20];
    s32 xC20;
    s32 xC24;
    s32 xC28;
} D_001A4BE0_t;
typedef struct {
    u8 pad0[0x20];
    u8 b32;
    u8 pad21[0x34 - 0x21];
    u16 h52;
    u8 pad36[0xAA - 0x36];
    s16 h170;
} M_50C8E8;
typedef struct {
    M_50C8E8 *p[3];
    u8 padC[0x28 - 0xC];
    s32 w40;
    u8 pad2C[0x50 - 0x2C];
} E_50C8E8;
typedef struct {
    u8 pad0[0xBF8];
    M_50C8E8 *p3064;
    u8 padBFC[0x1200 - 0xBFC];
    E_50C8E8 e[1];
    u8 pad1250[0x12FC - 0x1250];
    M_50C8E8 *p4860;
    u8 pad1300[0x1A24 - 0x1300];
    M_50C8E8 *p6692;
    u8 pad1A28[0x25E4 - 0x1A28];
    u8 b9700;
} G_50C8E8;
typedef struct {
    u8 pad0[0x44];
    s16 h68;
    u8 pad46[0x1A0 - 0x46];
    M_50C8E8 *arr[1];
} H_50C8E8;
typedef struct {
    u8 pad0[0x20];
    s16 h32;
} K_50C8E8;
typedef struct {
    f32 m[16];
} M_0050D430;
typedef struct {
    f32 v[4];
} V_0050D430;
typedef struct {
    f32 v[4];
} __attribute__((aligned(16))) Vec4_50D4D8;
typedef struct {
    u8 pad0[64];
    Vec4_50D4D8 m;
    u8 pad50[9636];
    u8 b25F4;
} G_50D4D8;
typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
typedef struct {
    u8 m0[64];
    u8 m40[9716 - 64];
    u8 mode;
} S_50D530;
typedef struct {
    f32 m0[4][4];
    f32 m1[4][4];
    u8 pad[0x25F4 - 0x80];
    u8 mode;
} Cam50D5B0;
typedef struct {
    f32 v[4];
} __attribute__((aligned(16))) Vec4_00511618;
typedef struct {
    u8 m0[64];
    u8 m40[9716 - 64];
    u8 mode;
} S_50D870;
typedef struct {
    u8 pad[138];
    u16 h8A;
    u8 pad2[240 - 140];
} S_50D8F8;
typedef struct {
    u8 pad0[0x8A];
    u16 h8A;
    u8 pad8C[0xF0 - 0x8C];
} S_50DA08;
typedef struct {
    u8 arr[0x40];
} S_50DA08a;
typedef struct {
    s32 arr[0x40];
} S_50DA08b;
typedef struct {
    u8 pad0[52];
    s32 x34;
} G_0050F828;

typedef struct {
    u8 pad0[0x78];
    s32 color78;
} Node_005124D8;
typedef struct {
    u8 pad0[0x1340];
    Node_005124D8 *p1340;
    Node_005124D8 *p1344;
    Node_005124D8 *p1348;
    u8 pad134C[0x1390 - 0x134C];
    Node_005124D8 *p1390;
    u8 pad1394[0x2890 - 0x1394];
    f32 f2890;
    f32 f2894;
    f32 f2898;
    f32 f289C;
} Glob_005124D8;

typedef struct Manip_00512A30 {
    u8 pad0;
    u8 initialized;
    u8 pad2[0x1E];
    f32 scale[3];
    u8 pad2C[0x14];
} Manip_00512A30;

/* localdecomp:start func_L01_0050F9E8 */
extern Moby *D_001A71A0[];
/* Translates a hero animation id to the matching sequence of the disguise body in use (moby
   classes 0x1A4E and 0x173B). Other classes, and ids without an entry, get the id back. */
s32 func_L01_0050F9E8(s32 anim) {
    s32 class_id = *(s16 *)((u8 *)D_001A71A0[0] + 0xAA);
    if (class_id == 0x1a4e) {
        switch (anim) {
        case 1: return 0;
        case 2: return 1;
        case 4: return 3;
        case 5: return 4;
        case 6: return 11;
        case 7: return 12;
        case 8: return 13;
        case 9: return 14;
        case 10: return 15;
        case 11: return 16;
        case 12: return 17;
        case 13: return 18;
        case 14: return 19;
        case 15: return 20;
        case 16: return 21;
        case 17: return 22;
        case 18: return 23;
        case 20: return 9;
        case 19: return 27;
        case 3: return 25;
        case 21: return 24;
        case 22: return 26;
        }
    }
    else if (class_id == 0x173b) {
        switch (anim) {
        case 1: return 1;
        case 2: return 2;
        case 3: return 3;
        case 4: return 4;
        case 5: return 5;
        case 18: return 6;
        case 20: return 8;
        case 19: return 7;
        case 21: return 9;
        case 22: return 10;
        }
    }
    return anim;
}
/* localdecomp:end func_L01_0050F9E8 */

/* localdecomp:start func_L01_0050FB40 */
/* hero_anim_set (open-rac-engine's name, NTSC-U 0x50BB98; docs/research/hero-controller.md):
 * starts a hero animation. The pose he is in is kept while the sequence's keyframe
 * `start_key` plays in over `blend` ticks; a negative blend is a curve index (-1 is 11 ticks,
 * -2 is 16: the curve table D_L01_001DBE50, read through $gp). */
typedef struct {
    u8 pad0[0x11];
    u8 count;
} A_50FB40;
typedef struct {
    u8 pad0[0x24];
    Class *cls;
    u8 pad28[0x40 - 0x28];
    u8 b40;
    u8 b41;
    u8 b42;
    u8 b43;
    f32 f44;
    u8 pad48[0x58 - 0x48];
    s32 w58;
    s32 w5C;
    u8 pad60[0x6C - 0x60];
    u8 b6C;
    u8 pad6D[0xA9 - 0x6D];
    u8 bA9;
} M_50FB40;
typedef struct {
    u8 pad0[0xC00];
    f32 anim_rate;
    f32 anim_key_rate;
    s32 anim_flags;
    s32 anim_blend;
    s32 curve_index;
    s32 curve_pos;
    u8 padC18[0x25C0 - 0xC18];
    Moby *hero_moby;
    u8 pad25C4[0x25E4 - 0x25C4];
    u8 critter_mode;
    u8 pad25E5[0x25E9 - 0x25E5];
    u8 firing;
    u8 pad25EA[0x25EB - 0x25EA];
    u8 firing_held;
    u8 pad25EC[0x2800 - 0x25EC];
    s32 w2800;
    u8 pad2804[0x2830 - 0x2804];
    s32 fire_sequence;
    u8 pad2834[0x2884 - 0x2834];
    s16 h2884;
} H_50FB40;
typedef struct {
    f32 v[4];
} __attribute__((aligned(16))) Vec4_50FB40;

extern D_001A4BE0_t D_001A4BE0;
extern u8 D_001D5469;
extern Buf D_L01_00252880[];
extern Buf D_L01_00252E80[];
extern Vec4_50FB40 D_L01_001FCB40[];
__asm__(".extern D_L01_001DBE50, 0");
extern s32 D_L01_001DBE50[] __attribute__((section(".sdata")));
extern s32 func_L01_0050F9E8(s32);
extern void func_L01_0050FED0(void);
extern void func_L01_0050F4C0(s32, s32, f32);
extern void func_L01_0050F7E0(void);
extern void func_L01_0050F858(s32, s32, f32);
extern s32 func_003C2D30(Moby *);
extern void func_003C29B0(Moby *);
extern void func_003C8B18(Moby *, s32);
extern void func_003C6EA0(Moby *, s32, u16);
extern void func_0011F0A0(s32);
extern s32 func_L01_004DFCC8(Moby *, s32, s32, Buf *);

void func_L01_0050FB40(s32 sequence, s32 start_key, f32 blend) {
    Moby *moby = (*(H_50FB40 *)&D_001A4BE0).hero_moby;
    M_50FB40 *m = (M_50FB40 *)moby;
    s32 pose_slot;

    if ((*(H_50FB40 *)&D_001A4BE0).critter_mode == 3) {
        sequence = func_L01_0050F9E8(sequence);
    }
    /* anim_flags & 2 (the sequence's end flag, per the research): the keyframe time restarts */
    if ((*(H_50FB40 *)&D_001A4BE0).anim_flags & 2) {
        *(s32 *)&m->f44 = 0;
    }
    /* a flag at 0x1D5469 swaps sequences 44 and 45 */
    if (D_001D5469) {
        if (sequence == 44) {
            sequence = 45;
        } else if (sequence == 45) {
            sequence = 44;
        }
    }
    /* keyframes 1 to 11 also go to func_003C6EA0 (not named yet) */
    if ((u32)(start_key - 1) < 11) {
        func_003C6EA0((*(H_50FB40 *)&D_001A4BE0).hero_moby, sequence, (u16)start_key);
    }
    pose_slot = func_003C2D30(moby);
    if (pose_slot >= 0) {
        func_003C8B18(moby, pose_slot | 0x300);
        func_0011F0A0(0);
        D_L01_001FCB40[pose_slot] = *(Vec4_50FB40 *)moby;
        if (m->b42 != 0xFF) {
            m->bA9 = m->b42;
        }
        /* the moby's 16 bytes at 0x80 are what the entry keeps */
        D_L01_001FCB40[pose_slot] = *(Vec4_50FB40 *)((u8 *)moby + 0x80);
        m->b42 = 0xFF;
        m->b40 = pose_slot;
    }
    m->b41 = start_key;
    m->b43 = sequence;
    func_003C29B0(moby);
    if (m->b42 != 0xFF) {
        m->w58 = func_L01_004DFCC8(moby, m->b42, m->b40, D_L01_00252880);
    }
    m->w5C = func_L01_004DFCC8(moby, m->b43, m->b41, D_L01_00252E80);

    (*(H_50FB40 *)&D_001A4BE0).anim_rate = 1.0f;
    if (blend > 0.0f) {
        (*(H_50FB40 *)&D_001A4BE0).anim_key_rate = 1.0f / blend;
        m->f44 = 0.0f;
        (*(H_50FB40 *)&D_001A4BE0).curve_index = -1;
    } else {
        (*(H_50FB40 *)&D_001A4BE0).anim_key_rate = 1.0f;
        (*(H_50FB40 *)&D_001A4BE0).curve_pos = 0;
        (*(H_50FB40 *)&D_001A4BE0).curve_index = (s32)(-blend) - 1;
        m->f44 = 0.0f;
    }

    func_L01_0050FED0();
    m->b6C = ((A_50FB40 *)m->cls->anims[sequence])->count;
    (*(H_50FB40 *)&D_001A4BE0).anim_blend = 1;
    if (blend < 0.0f) {
        blend = (f32)D_L01_001DBE50[(*(H_50FB40 *)&D_001A4BE0).curve_index];
    }

    if ((*(H_50FB40 *)&D_001A4BE0).critter_mode == 0) {
        if ((*(H_50FB40 *)&D_001A4BE0).h2884 == 0) {
            func_L01_0050F4C0(sequence, start_key, blend);
        }
        if ((*(H_50FB40 *)&D_001A4BE0).critter_mode == 0
            && (*(H_50FB40 *)&D_001A4BE0).firing_held == 0
            && sequence != (*(H_50FB40 *)&D_001A4BE0).fire_sequence) {
            (*(H_50FB40 *)&D_001A4BE0).firing = 0;
        }
    }
    func_L01_0050F7E0();
    if ((*(H_50FB40 *)&D_001A4BE0).w2800 != 0) {
        func_L01_0050F858(sequence, start_key, blend);
    }
}
/* localdecomp:end func_L01_0050FB40 */

/* localdecomp:start func_L01_0050FDD8 */




extern Moby *D_001A71A0[];
extern Buf D_L01_00252880[];
extern void func_003C29B0(Moby *);
extern s32 func_L01_004DFCC8(Moby *, s32, s32, Buf *);

/* Cuts the hero's moby straight to a keyframe of a sequence, with no blend, and fetches the two
   poses around it. The next keyframe is clamped to the last one. */
void func_L01_0050FDD8(s32 sequence, s32 keyframe) {
    Moby *moby = D_001A71A0[0];
    s32 last_keyframe;

    moby->next_key = keyframe + 1;
    moby->key = keyframe;
    last_keyframe = moby->cls->anims[sequence]->keyframes - 1;
    if (last_keyframe < moby->next_key) {
        moby->next_key = last_keyframe;
    }
    moby->key_time = 0;
    moby->previous_sequence = sequence;
    moby->sequence = sequence;
    func_003C29B0(moby);
    moby->pose = func_L01_004DFCC8(moby, moby->previous_sequence, moby->key, &D_L01_00252880[0]);
    moby->next_pose = func_L01_004DFCC8(moby, moby->sequence, moby->next_key, &D_L01_00252880[1]);
}
/* localdecomp:end func_L01_0050FDD8 */

/* localdecomp:start func_L01_0050FE88 */
extern D_001A4BE0_t D_001A4BE0;
/* Queues a keyframe jump: once the hero's animation passes after_key it continues from
   target_key. Ignored if target_key is negative or after_key is past the current sequence's end. */
void func_L01_0050FE88(s32 target_key, s32 after_key) {
    if (target_key >= 0) {
        Moby *moby = ((H_50FB40 *)&D_001A4BE0)->hero_moby;
        if (after_key < moby->cls->anims[moby->sequence]->keyframes) {
            D_001A4BE0.xC20 = target_key;
            D_001A4BE0.xC24 = after_key;
        }
    }
}
/* localdecomp:end func_L01_0050FE88 */

/* localdecomp:start func_L01_0050FED0 */
extern D_001A4BE0_t D_001A4BE0;

/* Cancels any queued keyframe jump (hero +0xC20 and +0xC28). */
void func_L01_0050FED0(void) {
    D_001A4BE0.xC20 = -1;
    D_001A4BE0.xC28 = 0;
}
/* localdecomp:end func_L01_0050FED0 */

/* localdecomp:start func_L01_0050FEE8 */
extern s32 D_001A5808[];
/* Stores the value (4 for -1) at hero +0xC28. While it is non-zero, the next keyframe step in
   hero_anim_update jumps to the keyframe held at +0xC24. */
void func_L01_0050FEE8(s32 value) {
    if (value == -1) value = 4;
    D_001A5808[0] = value;
}
/* localdecomp:end func_L01_0050FEE8 */

/* localdecomp:start func_L01_0050FF00 */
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

extern D_001A4BE0_t D_001A4BE0;
extern H_50FF00 D_001A4BE0_0050FF00;
extern Buf D_L01_00252880[];
extern Buf D_L01_00252E80[];
extern u8 D_001A30B0[];
extern const f32 D_L01_001DC02C[];
extern f32 D_L01_002F6460[][25];
extern void func_0038CC88(void *, void *, s32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_003A4F28(s32);
extern void func_L01_0050F7E0(void);
extern void func_L01_0050FED0(void);
extern s32 func_L01_004DFCC8(Moby *, s32, s32, Buf *);
extern void func_L01_0050F758(void);
extern void func_L01_0050F8F0(void);
extern void func_L01_0050F950(void);
extern f32 func_L01_004395E0(void *);

/* Advances the hero's animation by one tick: moves the keyframe time, steps keyframes (including
   queued jumps and looping), plays the sounds triggered on the way and keeps the follower mobys
   and frame number up to date. */
void func_L01_0050FF00(void) {
    M_50FF00 *moby = (*(H_50FF00 *)&D_001A4BE0).hero_moby;
    s32 prev_key;
    s32 same_sequence;
    f32 old_key_time;
    f32 step;

    func_L01_0050F7E0();
    (*(H_50FF00 *)&D_001A4BE0).anim_flags &= ~3;
    prev_key = moby->key;
    same_sequence = moby->seq == moby->seq_want;
    old_key_time = moby->key_time;

    if (moby->seq == moby->seq_want) {
        moby->key_time = old_key_time + (*(H_50FF00 *)&D_001A4BE0).anim_rate * ((*(H_50FF00 *)&D_001A4BE0).anim_key_rate * 1.2f);
    } else if ((*(H_50FF00 *)&D_001A4BE0).blend_count >= 0) {
        s32 curve_step = (*(H_50FF00 *)&D_001A4BE0).blend_index;

        moby->key_time = D_L01_002F6460[(*(H_50FF00 *)&D_001A4BE0).blend_count][curve_step];
        (*(H_50FF00 *)&D_001A4BE0).blend_index = curve_step + 1;
    } else {
        moby->key_time = old_key_time + (*(H_50FF00 *)&D_001A4BE0).anim_key_rate * 1.2f;
    }

    if (0.99f < moby->key_time && moby->key_time < 1.01f) {
        moby->key_time = 1.0f;
    }
    if (-0.01f < moby->key_time && moby->key_time < 0.01f) {
        moby->key_time = 0.0f;
    }
    step = moby->key_time - old_key_time;

    if (1.0f <= moby->key_time) {
        f32 jump_rate = D_L01_001DC02C[0];
        Buf *pose_buffers = &D_L01_00252880[0];
        H_50FF00 *h;
        f32 zero;
        do {
            s32 izero = 0;
            h = &D_001A4BE0_0050FF00;
            zero = *(f32 *)&izero;
        } while (0);

        do {
            if (moby->seq != moby->seq_want) {
                moby->seq = moby->seq_want;
                moby->triggers = moby->cls->anims[moby->seq]->triggers;
            }
            (*(H_50FF00 *)&D_001A4BE0).blend_count = -1;
            (*(H_50FF00 *)&D_001A4BE0).anim_flags |= 1;
            moby->pose_cur = pose_buffers;
            moby->key = moby->key_next;
            func_0038CC88(pose_buffers, pose_buffers + 1, 0x600);
            moby->key_next++;

            if ((*(H_50FF00 *)&D_001A4BE0).c28 != 0) {
                (*(H_50FF00 *)&D_001A4BE0).c28 = 0;
                (*(H_50FF00 *)&D_001A4BE0).anim_key_rate = jump_rate;
                moby->key_time = zero;
                moby->key_next = (*(H_50FF00 *)&D_001A4BE0).c24.b;
                moby->pose_next = func_L01_004DFCC8((Moby *)moby, moby->seq_want, moby->key_next, pose_buffers + 1);
                func_L01_0050FED0();
                func_L01_0050F950();
            } else if ((*(H_50FF00 *)&D_001A4BE0).c20.w != -1 && (*(H_50FF00 *)&D_001A4BE0).c24.w < moby->key_next) {
                (*(H_50FF00 *)&D_001A4BE0).anim_key_rate = 0.33333334f;
                moby->key_time = 0.0f;
                moby->key_next = (*(H_50FF00 *)&D_001A4BE0).c20.b;
                moby->pose_next = func_L01_004DFCC8((Moby *)moby, moby->seq_want, moby->key_next, pose_buffers + 1);
                func_L01_0050F950();
            } else {
                Seq_50FF00 *anim = moby->cls->anims[moby->seq_want];

                if (moby->key_next >= anim->frames) {
                    moby->key_next = 0;
                    h->anim_flags |= 2;
                }
                moby->pose_next = func_L01_004DFCC8((Moby *)moby, moby->seq_want, moby->key_next, &D_L01_00252E80[0]);
                moby->key_time = moby->key_time - 1.0f;
                moby->key_time = moby->key_time / h->anim_key_rate;
                h->anim_key_rate = ((f32 *)moby->pose_cur)[0];
                moby->key_time = moby->key_time * h->anim_key_rate;
            }
        } while (1.0f <= moby->key_time);
    }

    /* Each trigger is a frame stamp in the high half and a sound number in the low half; frames
       are keyframe * 16 plus the time into it. */
    if (same_sequence && moby->triggers != 0) {
        Seq_50FF00 *anim = moby->cls->anims[moby->seq];
        s32 new_frame = ((s32)moby->key << 4) + (s32)(moby->key_time * 16.0f);
        s32 old_frame = (prev_key << 4) + (s32)(old_key_time * 16.0f);
        s32 *trig = (s32 *)((u8 *)anim + 0x1C + anim->frames * 4);
        s32 i;

        for (i = 0; i < anim->triggers; i++, trig++) {
            s32 entry = *trig;
            s32 stamp = entry >> 16;

            if (old_frame < stamp && stamp <= new_frame) {
                if ((*(H_50FF00 *)&D_001A4BE0).held_item != 0x7F || (u32)((*(H_50FF00 *)&D_001A4BE0).state - 19) >= 2) {
                    func_003A52A0((u16)entry, 0, moby);
                }
                break;
            }
        }
    }

    if (moby->slot != 0xFF) {
        u8 *row = D_001A30B0 + (moby->slot << 7);

        if (*(M_50FF00 **)(row + 0xDC) != moby) {
            moby->slot = 0xFF;
        } else if (*(s16 *)(row + 0xCA) != moby->slot_last) {
            func_003A4F28(moby->slot);
            moby->slot = 0xFF;
        }
    } else if (moby->slot_last != 0xFF) {
        moby->slot = func_003A52A0(moby->slot_last, 4, moby);
    }

    func_L01_0050F758();
    func_L01_0050F8F0();
    {
        f32 frame_old = (*(H_50FF00 *)&D_001A4BE0).anim_frame;
        f32 frame_new = func_L01_004395E0(moby);

        (*(H_50FF00 *)&D_001A4BE0).anim_frame = frame_new;
        if (frame_old <= frame_new) {
            (*(H_50FF00 *)&D_001A4BE0).anim_step = frame_new - frame_old;
        } else {
            (*(H_50FF00 *)&D_001A4BE0).anim_step = step;
        }
    }
    (*(H_50FF00 *)&D_001A4BE0).anim_changing = moby->seq != moby->seq_want;
}
/* localdecomp:end func_L01_0050FF00 */

/* localdecomp:start func_L01_00510478 */
#include "vu0.h"
extern D_001A4BE0_t D_001A4BE0;
extern Vec4 D_L01_001EAA40;
extern f32 D_L01_001EAA20[];

/* Returns the number of frames until the hero lands, from his position, vertical speed and
   gravity, or cap if none is found. In gravity mode 0 a negative ground_z means the ground is
   first found by casting a line along the path over cap frames; modes 1 and 2 ignore ground_z
   and cast along the path. */
f32 func_L01_00510478(f32 cap, f32 gravity, f32 ground_z)
{
    extern void func_0038CE20(void *, void *, f32);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_L01_0044A850(void *, void *);
    extern s32 func_003D3CB0(void *, void *, s32, s32, s32);
    extern f32 func_L01_00511848(Vec4 *);
    extern f32 func_L01_005114B0(f32 *);
    extern s32 func_L01_004461B8(f32, f32, f32, f32 *, f32 *);
    Vec4 path_end, path_start, curve, start;
    f32 root0, root1, root2, root3, root4, root5;
    u8 *hero = (u8 *)&D_001A4BE0;

    switch (hero[0x25F4]) {
    case 0:
        if (ground_z < 0.0f) {
            func_0038CE20(&path_end, hero + 0xF0, cap);
            path_end.f[2] -= (cap * cap + cap) * 0.5f * gravity;
            vec_add_ba(&path_end, &path_end, hero + 0x80);
            path_start = *(Vec4 *)(hero + 0x80);
            func_L01_0044A850(&path_start, &path_end);
            path_start = *(Vec4 *)(hero + 0x80);
            if (func_003D3CB0(&path_start, &path_end, 0x22, 0, 0)) {
                if (func_L01_00511848(&D_L01_001EAA40) <= 0.87266463f) {
                    ground_z = *((f32 *)&D_L01_001EAA40 - 6);
                }
            }
        }
        if (ground_z > 0.0f) {
            u8 *g = (u8 *)&D_001A4BE0;
            f32 half = gravity * -0.5f;
            if (func_L01_004461B8(half, *(f32 *)(g + 0xF8) - half,
                    *(f32 *)(g + 0x88) - ground_z, &root0, &root1) > 0 && root0 > 0.0f) {
                return root0;
            }
        }
        break;
    case 1:
        path_start = *(Vec4 *)(hero + 0x2C0);
        func_0038CF68(&path_start, &path_start, gravity);
        func_0038CE20(&path_start, &path_start, -1.0f);
        func_0038CE20(&path_end, hero + 0xF0, cap);
        func_0038CE20(&curve, &path_start, (cap * cap + cap) * 0.5f * gravity);
        vec_add_ba(&path_end, &curve, &path_end);
        vec_add_ab(&path_end, hero + 0x80, &path_end);
        start = *(Vec4 *)(hero + 0x80);
        func_L01_0044A850(&start, &path_end);
        if (func_003D3CB0(hero + 0x80, &path_end, 0x22, 0, 0)) {
            f32 half, b, c;
            half = gravity * -0.5f;
            b = func_L01_005114B0((f32 *)(hero + 0xF0)) - half;
            c = func_L01_005114B0((f32 *)(hero + 0x80));
            c -= func_L01_005114B0(D_L01_001EAA20);
            if (func_L01_004461B8(half, b, c, &root2, &root3) > 0 && root2 > 0.0f) {
                return root2;
            }
        }
        break;
    case 2:
        curve.f[2] = 100.0f;
        curve.f[1] = 100.0f;
        curve.f[0] = 100.0f;
        vec_sub_ab(&path_start, hero + 0x80, &curve);
        func_0038CF68(&path_start, &path_start, gravity);
        func_0038CE20(&path_start, &path_start, -1.0f);
        func_0038CE20(&path_end, hero + 0xF0, cap);
        func_0038CE20(&curve, &path_start, (cap * cap + cap) * 0.5f * gravity);
        vec_add_ba(&path_end, &curve, &path_end);
        vec_add_ab(&path_end, hero + 0x80, &path_end);
        start = *(Vec4 *)(hero + 0x80);
        func_L01_0044A850(&start, &path_end);
        if (func_003D3CB0(hero + 0x80, &path_end, 0x22, 0, 0)) {
            f32 half, b, c;
            half = gravity * -0.5f;
            b = func_L01_005114B0((f32 *)(hero + 0xF0)) - half;
            c = func_L01_005114B0((f32 *)(hero + 0x80));
            c -= func_L01_005114B0(D_L01_001EAA20);
            if (func_L01_004461B8(half, b, c, &root4, &root5) > 0 && root4 > 0.0f) {
                return root4;
            }
        }
        break;
    }
    return cap;
}
/* localdecomp:end func_L01_00510478 */

/* localdecomp:start func_L01_005108C0 */
extern D_001A4BE0_t D_001A4BE0;





extern H_50C8E8 D_L01_001E6D80;
extern K_50C8E8 D_0016C580;
extern s32 D_L01_001D6694;
extern s32 func_L01_00513EF0(void);

/* Hides the hero's item mobys by setting bit 0 of their mode flags. The hand item stays visible
   in first person unless hide_hand_item is set, and a thrown wrench is shown again. */
void func_L01_005108C0(s32 hide_hand_item) {
    s32 slot;
    s32 j;
    s32 game_mode;
    s32 keep_items;
    M_50C8E8 *wrench;
    G_50C8E8 *g;
    G_50C8E8 *base;

    (*(G_50C8E8 *)&D_001A4BE0).p3064->h52 |= 1;
    for (slot = 0; slot < 7; slot++) {
        if (slot == 0 && func_L01_00513EF0() == 2 && hide_hand_item == 0) {
            continue;
        }
        game_mode = D_L01_001D6694;
        if (game_mode == 2) {
            keep_items = 0;
            for (j = 0; j < D_L01_001E6D80.h68; j++) {
                if (D_L01_001E6D80.arr[j] != 0 && D_L01_001E6D80.arr[j]->h170 == 0) {
                    keep_items = 1;
                }
            }
            if (keep_items) {
                continue;
            }
        }
        if (game_mode == 6 && (D_0016C580.h32 == 0 || D_0016C580.h32 == 3) && (slot == 1 || slot == 2)) {
            continue;
        }
        base = &(*(G_50C8E8 *)&D_001A4BE0);
        base = &(*(G_50C8E8 *)&D_001A4BE0);
        g = (G_50C8E8 *)((u8 *)base + slot * 80);
        if (g->e[0].p[0] != 0) {
            g->e[0].p[0]->h52 |= 1;
        }
        if (g->e[0].p[1] != 0) {
            g->e[0].p[1]->h52 |= 1;
        }
        if (g->e[0].p[2] != 0) {
            g->e[0].p[2]->h52 |= 1;
        }
    }
    if ((*(G_50C8E8 *)&D_001A4BE0).p4860 != 0) {
        (*(G_50C8E8 *)&D_001A4BE0).p4860->h52 |= 1;
    }
    if ((*(G_50C8E8 *)&D_001A4BE0).b9700 == 1 && (*(G_50C8E8 *)&D_001A4BE0).p6692 != 0) {
        (*(G_50C8E8 *)&D_001A4BE0).p6692->h52 |= 1;
    }
    if ((*(G_50C8E8 *)&D_001A4BE0).e[0].w40 == 9) {
        wrench = (*(G_50C8E8 *)&D_001A4BE0).e[0].p[0];
        if (wrench != 0 && D_L01_001D6694 == 0 && wrench->b32 != 0) {
            wrench->h52 &= ~0x41;
        }
    }
}
/* localdecomp:end func_L01_005108C0 */

/* localdecomp:start func_L01_00510AD0 */
/* Shows the hero's item mobys again by clearing bit 0 of their mode flags, then hides the ones
   that the current pose or mode should not show (back pack group, hand item). */
void func_L01_00510AD0(void)
{
    char *hero = (char *)&D_001A4BE0;
    char *moby;
    int slot;

    moby = *(char **)(hero + 3064);
    *(unsigned short *)(moby + 52) &= 0xFFFE;

    for (slot = 0; slot < 7; slot++) {
        moby = *(char **)(hero + 4608 + slot * 80);
        if (moby != 0)
            *(unsigned short *)(moby + 52) &= 0xFFFE;
        moby = *(char **)(hero + 4612 + slot * 80);
        if (moby != 0)
            *(unsigned short *)(moby + 52) &= 0xFFFE;
        moby = *(char **)(hero + 4616 + slot * 80);
        if (moby != 0)
            *(unsigned short *)(moby + 52) &= 0xFFFE;
    }

    if (1) {
        char *c = (char *)&D_001A4BE0;
        moby = *(char **)(c + 4860);
        if (moby != 0)
            *(unsigned short *)(moby + 52) &= 0xFFFE;
    }

    if (1) {
        char *c = (char *)&D_001A4BE0;
        if (*(unsigned char *)(c + 9700) == 1) {
            c = (char *)&D_001A4BE0;
            moby = *(char **)(c + 6692);
            if (moby != 0)
                *(unsigned short *)(moby + 52) &= 0xFFFE;
        }
    }

    if (1) {
        char *c = (char *)&D_001A4BE0;
        if (*(short *)(c + 10372) != 0) {
            c = (char *)&D_001A4BE0;
            moby = *(char **)(c + 4848);
            if (moby != 0)
                *(unsigned short *)(moby + 52) |= 0x41;
            c = (char *)&D_001A4BE0;
            moby = *(char **)(c + 4852);
            if (moby != 0)
                *(unsigned short *)(moby + 52) |= 0x41;
            c = (char *)&D_001A4BE0;
            moby = *(char **)(c + 4860);
            if (moby != 0)
                *(unsigned short *)(moby + 52) |= 0x41;
        }
    }

    if (1) {
        char *c = (char *)&D_001A4BE0;
        if ((*(unsigned char *)(c + 9711) != 0 && *(int *)(c + 4648) == 9) ||
            *(unsigned char *)(c + 9712) != 0) {
            char *d = (char *)&D_001A4BE0;
            moby = *(char **)(d + 4608);
            if (moby != 0)
                *(unsigned short *)(moby + 52) |= 0x41;
        }
    }
}
/* localdecomp:end func_L01_00510AD0 */

/* localdecomp:start func_L01_00510C28 */
/* Hides the hero's body moby (+0x25C0) and the moby at +0x1A20, if any, by setting bit 0 of
   their mode flags. */
void func_L01_00510C28(void) {
    char *hero = (char *)&D_001A4BE0;
    char *body = *(char **)(hero + 0x25C0);
    char *extra;

    *(u16 *)(body + 0x34) |= 1;
    extra = *(char **)(hero + 0x1A20);
    if (extra != 0) {
        *(u16 *)(extra + 0x34) |= 1;
    }
}
/* localdecomp:end func_L01_00510C28 */

/* localdecomp:start func_L01_00510C60 */
/* Shows the hero's body moby (+0x25C0) and the moby at +0x1A20, if any, by clearing bit 0 of
   their mode flags. */
void func_L01_00510C60(void) {
    u8 *hero = (u8 *)&D_001A4BE0;
    u8 *body = *(u8 **)(hero + 0x25C0);
    u8 *extra;

    *(u16 *)(body + 0x34) &= 0xFFFE;
    extra = *(u8 **)(hero + 0x1A20);
    if (extra != 0) {
        *(u16 *)(extra + 0x34) &= 0xFFFE;
    }
}
/* localdecomp:end func_L01_00510C60 */

LINKER_REMNANT("asm/levels", func_L01_00510C98);

/* localdecomp:start func_L01_00510CA0 */
extern D_001A4BE0_t D_001A4BE0;
/* Stores the settings of the hero's point effect at +0x1410: two floats, a word, a halfword, and
   a flag set updated by clearing clear_bits and then setting set_bits. */
void func_L01_00510CA0(s16 a0, u8 a1, u8 set_bits, u8 clear_bits, f32 f12, f32 f13) {
    u8 *hero = ((u8 *)&(*(G_50C8E8 *)&D_001A4BE0));
    *(s32 *)(hero + 5144) = a0;
    *(u16 *)(hero + 5148) = a1;
    *(u16 *)(hero + 5150) = (*(u16 *)(hero + 5150) & ~clear_bits) | set_bits;
    *(f32 *)(hero + 5136) = f12;
    *(f32 *)(hero + 5140) = f13;
}
/* localdecomp:end func_L01_00510CA0 */

/* localdecomp:start func_L01_00510CE8 */
#include "vu0.h"
extern D_001A4BE0_t D_001A4BE0;
/* Returns the yaw of the direction the hero faces. When his up axis (+0x2C0) is tilted, the
   direction is first turned into a frame where that axis is vertical. */
f32 func_L01_00510CE8(void) {
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern f32 func_0038D160(f32, f32);
    extern void func_0038D328(M_0050D430 *, u8 *);
    extern void func_0038D028(V_0050D430 *, V_0050D430 *, M_0050D430 *);
    M_0050D430 matrix;
    V_0050D430 facing;
    Vec4 yaw_angles;
    Vec4 pitch_angles;
    Vec4 up;
    u8 *hero;
    facing.v[0] = func_0038D098(0.0f);
    facing.v[1] = func_0038D0B0(0.0f);
    facing.v[2] = 0.0f;
    func_0038D328(&matrix, (u8 *)&D_001A4BE0 + 0x90);
    func_0038D028(&facing, &facing, &matrix);
    hero = (u8 *)&D_001A4BE0;
    if (*(f32 *)(hero + 0x2C0) != 0.0f ||
        *(f32 *)(hero + 0x2C4) != 0.0f) {
        up.q = *(u128_t *)(hero + 0x2C0);
        qzero(&yaw_angles.q);
        qzero(&pitch_angles.q);
        yaw_angles.f[2] = -func_0038D160(*(f32 *)(hero + 0x2C0), *(f32 *)(hero + 0x2C4));
        func_0038D328(&matrix, (u8 *)&yaw_angles);
        func_0038D028(&facing, &facing, &matrix);
        func_0038D028((V_0050D430 *)&up, (V_0050D430 *)&up, &matrix);
        pitch_angles.f[1] = -func_0038D160(up.f[2], up.f[0]);
        func_0038D328(&matrix, (u8 *)&pitch_angles);
        func_0038D028(&facing, &facing, &matrix);
        yaw_angles.f[2] = -yaw_angles.f[2];
        func_0038D328(&matrix, (u8 *)&yaw_angles);
        func_0038D028(&facing, &facing, &matrix);
    }
    return func_0038D160(facing.v[0], facing.v[1]);
}
/* localdecomp:end func_L01_00510CE8 */

/* localdecomp:start func_L01_00510E40 */
typedef struct {
    u8 p0[0x218];
    s16 h218;
    u8 p21A[0x368 - 0x21A];
    s16 h368;
    u8 p36A[0x36E - 0x36A];
    s16 h36E;
    u8 p370[0x1479 - 0x370];
    u8 b1479;
    u8 p147A[2];
    u8 b147C;
    u8 p147D[0x25C4 - 0x147D];
    s32 state;
} H_510E40;
extern s32 D_L01_001D673C;
extern s32 D_L01_001D6740;
__asm__(".extern D_L01_001D6740, 4");
extern u8 D_00142CAD[];

/* Chooses the hero's gravity mode (written to +0x25F4 by the caller): normally the requested
   mode at +0x368, forced to 1 or 2 by certain states and flags. */
s32 func_L01_00510E40(void) {
    s32 gravity_mode = (*(H_510E40 *)&D_001A4BE0).h368;
    if (D_L01_001D673C != 0 && D_L01_001D6740 == 0) {
        gravity_mode = 2;
    }
    if (D_L01_001D6740 != 0 || (*(H_510E40 *)&D_001A4BE0).state == 0x3B || ((*(H_510E40 *)&D_001A4BE0).state == 0x73 && (*(H_510E40 *)&D_001A4BE0).b147C == 0) || (*(H_510E40 *)&D_001A4BE0).state == 0x72 ||
        (*(H_510E40 *)&D_001A4BE0).h218 != 0 || ((*(H_510E40 *)&D_001A4BE0).b1479 != 0 && D_00142CAD[0] != 0 && (*(H_510E40 *)&D_001A4BE0).state == 0 && (*(H_510E40 *)&D_001A4BE0).h36E < 3)) {
        gravity_mode = 1;
    }
    if (gravity_mode == 1 && (*(H_510E40 *)&D_001A4BE0).b147C != 0 && (*(H_510E40 *)&D_001A4BE0).b1479 == 0) {
        gravity_mode = 0;
    }
    return gravity_mode;
}
/* localdecomp:end func_L01_00510E40 */
