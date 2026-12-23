#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/levels/single/d_l01_001d673c.h"
#include "names/levels/single/d_l01_001d6740.h"
#include "names/levels/single/d_l01_002f6460.h"
#include "names/variants/levels/shared/hero/hero_guise_anim_remap.h"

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
} hero_t;
typedef struct {
    u8 pad0[0x20];
    u8 b32;
    u8 pad21[0x34 - 0x21];
    u16 mode_flags;
    u8 pad36[0xAA - 0x36];
    s16 moby_class;
} HeroItemMoby;
typedef struct {
    HeroItemMoby *p[3];
    u8 padC[0x28 - 0xC];
    s32 item_id;
    u8 pad2C[0x50 - 0x2C];
} HeroItemSlot;
typedef struct {
    u8 pad0[0xBF8];
    HeroItemMoby *p3064;
    u8 padBFC[0x1200 - 0xBFC];
    HeroItemSlot e[1];
    u8 pad1250[0x12FC - 0x1250];
    HeroItemMoby *p4860;
    u8 pad1300[0x1A24 - 0x1300];
    HeroItemMoby *p6692;
    u8 pad1A28[0x25E4 - 0x1A28];
    u8 body_kind;
} HeroItemMobys;
typedef struct {
    u8 pad0[0x44];
    s16 moby_count;
    u8 pad46[0x1A0 - 0x46];
    HeroItemMoby *arr[1];
} PlayingSceneMobys;
typedef struct {
    u8 pad0[0x20];
    s16 h32;
} K_50C8E8;
typedef struct {
    f32 m[16];
} HeroFacingMatrix;
typedef struct {
    f32 v[4];
} HeroFacingVector;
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
extern Moby *hero_moby[];
/* Translates a hero animation id to the matching sequence of the disguise body in use (moby
   classes 0x1A4E and 0x173B). Other classes, and ids without an entry, get the id back. */
s32 hero_guise_anim_remap(s32 anim) {
    s32 class_id = *(s16 *)((u8 *)hero_moby[0] + 0xAA);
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
 * -2 is 16: the curve table `hero_anim_blend_ticks`, read through $gp). */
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
    Moby *body_moby;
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

extern hero_t hero;
extern u8 mirror_mode_enabled;
extern Buf hero_pose_buffer[];
extern Buf hero_next_pose_buffer[];
extern Vec4_50FB40 anim_pose_slot_positions[];
__asm__(".extern D_L01_001DBE50, 0");
extern s32 hero_anim_blend_ticks[] __attribute__((section(".sdata")));
extern s32 hero_guise_anim_remap(s32);
extern void hero_clear_queued_sequence(void);
extern void hero_back_follow_anim(s32, s32, f32);
extern void hero_follower_clear(void);
extern void hero_follower_set_anim(s32, s32, f32);
extern s32 anim_pose_slot_claim(Moby *);
extern void moby_anim_keys(Moby *);
extern void capture_moby_blend_pose(Moby *, s32);
extern void moby_play_triggers_until(Moby *, s32, u16);
extern void flush_cache_syscall(s32);
extern s32 moby_anim_frame(Moby *, s32, s32, Buf *);

void hero_anim_set(s32 sequence, s32 start_key, f32 blend) {
    Moby *moby = (*(H_50FB40 *)&hero).body_moby;
    M_50FB40 *m = (M_50FB40 *)moby;
    s32 pose_slot;

    if ((*(H_50FB40 *)&hero).critter_mode == 3) {
        sequence = hero_guise_anim_remap(sequence);
    }
    /* anim_flags & 2 (the sequence's end flag, per the research): the keyframe time restarts */
    if ((*(H_50FB40 *)&hero).anim_flags & 2) {
        *(s32 *)&m->f44 = 0;
    }
    /* a flag at 0x1D5469 swaps sequences 44 and 45 */
    if (mirror_mode_enabled) {
        if (sequence == 44) {
            sequence = 45;
        } else if (sequence == 45) {
            sequence = 44;
        }
    }
    /* keyframes 1 to 11 also go to `moby_play_triggers_until` (not named yet) */
    if ((u32)(start_key - 1) < 11) {
        moby_play_triggers_until((*(H_50FB40 *)&hero).body_moby, sequence, (u16)start_key);
    }
    pose_slot = anim_pose_slot_claim(moby);
    if (pose_slot >= 0) {
        capture_moby_blend_pose(moby, pose_slot | 0x300);
        flush_cache_syscall(0);
        anim_pose_slot_positions[pose_slot] = *(Vec4_50FB40 *)moby;
        if (m->b42 != 0xFF) {
            m->bA9 = m->b42;
        }
        /* the moby's 16 bytes at 0x80 are what the entry keeps */
        anim_pose_slot_positions[pose_slot] = *(Vec4_50FB40 *)((u8 *)moby + 0x80);
        m->b42 = 0xFF;
        m->b40 = pose_slot;
    }
    m->b41 = start_key;
    m->b43 = sequence;
    moby_anim_keys(moby);
    if (m->b42 != 0xFF) {
        m->w58 = moby_anim_frame(moby, m->b42, m->b40, hero_pose_buffer);
    }
    m->w5C = moby_anim_frame(moby, m->b43, m->b41, hero_next_pose_buffer);

    (*(H_50FB40 *)&hero).anim_rate = 1.0f;
    if (blend > 0.0f) {
        (*(H_50FB40 *)&hero).anim_key_rate = 1.0f / blend;
        m->f44 = 0.0f;
        (*(H_50FB40 *)&hero).curve_index = -1;
    } else {
        (*(H_50FB40 *)&hero).anim_key_rate = 1.0f;
        (*(H_50FB40 *)&hero).curve_pos = 0;
        (*(H_50FB40 *)&hero).curve_index = (s32)(-blend) - 1;
        m->f44 = 0.0f;
    }

    hero_clear_queued_sequence();
    m->b6C = ((A_50FB40 *)m->cls->anims[sequence])->count;
    (*(H_50FB40 *)&hero).anim_blend = 1;
    if (blend < 0.0f) {
        blend = (f32)hero_anim_blend_ticks[(*(H_50FB40 *)&hero).curve_index];
    }

    if ((*(H_50FB40 *)&hero).critter_mode == 0) {
        if ((*(H_50FB40 *)&hero).h2884 == 0) {
            hero_back_follow_anim(sequence, start_key, blend);
        }
        if ((*(H_50FB40 *)&hero).critter_mode == 0
            && (*(H_50FB40 *)&hero).firing_held == 0
            && sequence != (*(H_50FB40 *)&hero).fire_sequence) {
            (*(H_50FB40 *)&hero).firing = 0;
        }
    }
    hero_follower_clear();
    if ((*(H_50FB40 *)&hero).w2800 != 0) {
        hero_follower_set_anim(sequence, start_key, blend);
    }
}
/* localdecomp:end func_L01_0050FB40 */

/* localdecomp:start func_L01_0050FDD8 */




extern Moby *hero_moby[];
extern Buf hero_pose_buffer[];
extern void moby_anim_keys(Moby *);
extern s32 moby_anim_frame(Moby *, s32, s32, Buf *);

/* Cuts the hero's moby straight to a keyframe of a sequence, with no blend, and fetches the two
   poses around it. The next keyframe is clamped to the last one. */
void hero_anim_cut(s32 sequence, s32 keyframe) {
    Moby *moby = hero_moby[0];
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
    moby_anim_keys(moby);
    moby->pose = moby_anim_frame(moby, moby->previous_sequence, moby->key, &hero_pose_buffer[0]);
    moby->next_pose = moby_anim_frame(moby, moby->sequence, moby->next_key, &hero_pose_buffer[1]);
}
/* localdecomp:end func_L01_0050FDD8 */

/* localdecomp:start func_L01_0050FE88 */
extern hero_t hero;
/* Queues a keyframe jump: once the hero's animation passes after_key it continues from
   target_key. Ignored if target_key is negative or after_key is past the current sequence's end. */
void hero_queue_sequence(s32 target_key, s32 after_key) {
    if (target_key >= 0) {
        Moby *moby = ((H_50FB40 *)&hero)->body_moby;
        if (after_key < moby->cls->anims[moby->sequence]->keyframes) {
            hero.xC20 = target_key;
            hero.xC24 = after_key;
        }
    }
}
/* localdecomp:end func_L01_0050FE88 */

/* localdecomp:start func_L01_0050FED0 */
extern hero_t hero;

/* Cancels any queued keyframe jump (hero +0xC20 and +0xC28). */
void hero_clear_queued_sequence(void) {
    hero.xC20 = -1;
    hero.xC28 = 0;
}
/* localdecomp:end func_L01_0050FED0 */

/* localdecomp:start func_L01_0050FEE8 */
extern s32 hero_anim_jump_pending[];
/* Stores the value (4 for -1) at hero +0xC28. While it is non-zero, the next keyframe step in
   hero_anim_update jumps to the keyframe held at +0xC24. */
void hero_anim_jump_next_step(s32 value) {
    if (value == -1) value = 4;
    hero_anim_jump_pending[0] = value;
}
/* localdecomp:end func_L01_0050FEE8 */

/* localdecomp:start func_L01_0050FF00 */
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
    s32 item_in_hand;
    u8 pad122C[0x25C0 - 0x122C];
    HeroAnimMoby *body_moby;
    s32 state;
} H_50FF00;

extern hero_t hero;
extern H_50FF00 hero_0050FF00;
extern Buf hero_pose_buffer[];
extern Buf hero_next_pose_buffer[];
extern u8 sound_slots_base[];
extern const f32 hero_anim_jump_key_rate[];
extern f32 hero_anim_blend_curves[][25];
extern void copy_memory_aligned(void *, void *, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void sound_stop(s32);
extern void hero_follower_clear(void);
extern void hero_clear_queued_sequence(void);
extern s32 moby_anim_frame(Moby *, s32, s32, Buf *);
extern void hero_back_follow_speed(void);
extern void hero_follower_set_speed(void);
extern void sync_hero_mapped_moby_animation_frames(void);
extern f32 moby_anim_frame_number(void *);

/* Advances the hero's animation by one tick: moves the keyframe time, steps keyframes (including
   queued jumps and looping), plays the sounds triggered on the way and keeps the follower mobys
   and frame number up to date. */
void hero_anim_update(void) {
    HeroAnimMoby *moby = (*(H_50FF00 *)&hero).body_moby;
    s32 prev_key;
    s32 same_sequence;
    f32 old_key_time;
    f32 step;

    hero_follower_clear();
    (*(H_50FF00 *)&hero).anim_flags &= ~3;
    prev_key = moby->key;
    same_sequence = moby->seq == moby->seq_want;
    old_key_time = moby->key_time;

    if (moby->seq == moby->seq_want) {
        moby->key_time = old_key_time + (*(H_50FF00 *)&hero).anim_rate * ((*(H_50FF00 *)&hero).anim_key_rate * 1.2f);
    } else if ((*(H_50FF00 *)&hero).blend_count >= 0) {
        s32 curve_step = (*(H_50FF00 *)&hero).blend_index;

        moby->key_time = hero_anim_blend_curves[(*(H_50FF00 *)&hero).blend_count][curve_step];
        (*(H_50FF00 *)&hero).blend_index = curve_step + 1;
    } else {
        moby->key_time = old_key_time + (*(H_50FF00 *)&hero).anim_key_rate * 1.2f;
    }

    if (0.99f < moby->key_time && moby->key_time < 1.01f) {
        moby->key_time = 1.0f;
    }
    if (-0.01f < moby->key_time && moby->key_time < 0.01f) {
        moby->key_time = 0.0f;
    }
    step = moby->key_time - old_key_time;

    if (1.0f <= moby->key_time) {
        f32 jump_rate = hero_anim_jump_key_rate[0];
        Buf *pose_buffers = &hero_pose_buffer[0];
        H_50FF00 *h;
        f32 zero;
        do {
            s32 izero = 0;
            h = &hero_0050FF00;
            zero = *(f32 *)&izero;
        } while (0);

        do {
            if (moby->seq != moby->seq_want) {
                moby->seq = moby->seq_want;
                moby->triggers = moby->cls->anims[moby->seq]->triggers;
            }
            (*(H_50FF00 *)&hero).blend_count = -1;
            (*(H_50FF00 *)&hero).anim_flags |= 1;
            moby->pose_cur = pose_buffers;
            moby->key = moby->key_next;
            copy_memory_aligned(pose_buffers, pose_buffers + 1, 0x600);
            moby->key_next++;

            if ((*(H_50FF00 *)&hero).c28 != 0) {
                (*(H_50FF00 *)&hero).c28 = 0;
                (*(H_50FF00 *)&hero).anim_key_rate = jump_rate;
                moby->key_time = zero;
                moby->key_next = (*(H_50FF00 *)&hero).c24.b;
                moby->pose_next = moby_anim_frame((Moby *)moby, moby->seq_want, moby->key_next, pose_buffers + 1);
                hero_clear_queued_sequence();
                sync_hero_mapped_moby_animation_frames();
            } else if ((*(H_50FF00 *)&hero).c20.w != -1 && (*(H_50FF00 *)&hero).c24.w < moby->key_next) {
                (*(H_50FF00 *)&hero).anim_key_rate = 0.33333334f;
                moby->key_time = 0.0f;
                moby->key_next = (*(H_50FF00 *)&hero).c20.b;
                moby->pose_next = moby_anim_frame((Moby *)moby, moby->seq_want, moby->key_next, pose_buffers + 1);
                sync_hero_mapped_moby_animation_frames();
            } else {
                HeroAnimSequence *anim = moby->cls->anims[moby->seq_want];

                if (moby->key_next >= anim->frames) {
                    moby->key_next = 0;
                    h->anim_flags |= 2;
                }
                moby->pose_next = moby_anim_frame((Moby *)moby, moby->seq_want, moby->key_next, &hero_next_pose_buffer[0]);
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
        HeroAnimSequence *anim = moby->cls->anims[moby->seq];
        s32 new_frame = ((s32)moby->key << 4) + (s32)(moby->key_time * 16.0f);
        s32 old_frame = (prev_key << 4) + (s32)(old_key_time * 16.0f);
        s32 *trig = (s32 *)((u8 *)anim + 0x1C + anim->frames * 4);
        s32 i;

        for (i = 0; i < anim->triggers; i++, trig++) {
            s32 entry = *trig;
            s32 stamp = entry >> 16;

            if (old_frame < stamp && stamp <= new_frame) {
                if ((*(H_50FF00 *)&hero).item_in_hand != 0x7F || (u32)((*(H_50FF00 *)&hero).state - 19) >= 2) {
                    moby_play_sound((u16)entry, 0, moby);
                }
                break;
            }
        }
    }

    if (moby->slot != 0xFF) {
        u8 *row = sound_slots_base + (moby->slot << 7);

        if (*(HeroAnimMoby **)(row + 0xDC) != moby) {
            moby->slot = 0xFF;
        } else if (*(s16 *)(row + 0xCA) != moby->slot_last) {
            sound_stop(moby->slot);
            moby->slot = 0xFF;
        }
    } else if (moby->slot_last != 0xFF) {
        moby->slot = moby_play_sound(moby->slot_last, 4, moby);
    }

    hero_back_follow_speed();
    hero_follower_set_speed();
    {
        f32 frame_old = (*(H_50FF00 *)&hero).anim_frame;
        f32 frame_new = moby_anim_frame_number(moby);

        (*(H_50FF00 *)&hero).anim_frame = frame_new;
        if (frame_old <= frame_new) {
            (*(H_50FF00 *)&hero).anim_step = frame_new - frame_old;
        } else {
            (*(H_50FF00 *)&hero).anim_step = step;
        }
    }
    (*(H_50FF00 *)&hero).anim_changing = moby->seq != moby->seq_want;
}
/* localdecomp:end func_L01_0050FF00 */

/* localdecomp:start func_L01_00510478 */
#include "vu0.h"
extern hero_t hero;
extern Vec4 coll_hit_normal;
extern f32 coll_hit_point_l01[];

/* Returns the number of frames until the hero lands, from his position, vertical speed and
   gravity, or cap if none is found. In gravity mode 0 a negative ground_z means the ground is
   first found by casting a line along the path over cap frames; modes 1 and 2 ignore ground_z
   and cast along the path. */
f32 hero_ticks_to_land(f32 cap, f32 gravity, f32 ground_z)
{
    extern void vec_scale(void *, void *, f32);
    extern void vec_set_length(void *, void *, f32);
    extern void coll_segment_clip_positive(void *, void *);
    extern s32 coll_line(void *, void *, s32, s32, s32);
    extern f32 hero_frame_angle_from_up(Vec4 *);
    extern f32 hero_up_component(f32 *);
    extern s32 quadratic_solve(f32, f32, f32, f32 *, f32 *);
    Vec4 path_end, path_start, curve, start;
    f32 root0, root1, root2, root3, root4, root5;
    u8 *ratchet = (u8 *)&hero;

    switch (ratchet[0x25F4]) {
    case 0:
        if (ground_z < 0.0f) {
            vec_scale(&path_end, ratchet + 0xF0, cap);
            path_end.f[2] -= (cap * cap + cap) * 0.5f * gravity;
            vec_add_ba(&path_end, &path_end, ratchet + 0x80);
            path_start = *(Vec4 *)(ratchet + 0x80);
            coll_segment_clip_positive(&path_start, &path_end);
            path_start = *(Vec4 *)(ratchet + 0x80);
            if (coll_line(&path_start, &path_end, 0x22, 0, 0)) {
                if (hero_frame_angle_from_up(&coll_hit_normal) <= 0.87266463f) {
                    ground_z = *((f32 *)&coll_hit_normal - 6);
                }
            }
        }
        if (ground_z > 0.0f) {
            u8 *g = (u8 *)&hero;
            f32 half = gravity * -0.5f;
            if (quadratic_solve(half, *(f32 *)(g + 0xF8) - half,
                    *(f32 *)(g + 0x88) - ground_z, &root0, &root1) > 0 && root0 > 0.0f) {
                return root0;
            }
        }
        break;
    case 1:
        path_start = *(Vec4 *)(ratchet + 0x2C0);
        vec_set_length(&path_start, &path_start, gravity);
        vec_scale(&path_start, &path_start, -1.0f);
        vec_scale(&path_end, ratchet + 0xF0, cap);
        vec_scale(&curve, &path_start, (cap * cap + cap) * 0.5f * gravity);
        vec_add_ba(&path_end, &curve, &path_end);
        vec_add_ab(&path_end, ratchet + 0x80, &path_end);
        start = *(Vec4 *)(ratchet + 0x80);
        coll_segment_clip_positive(&start, &path_end);
        if (coll_line(ratchet + 0x80, &path_end, 0x22, 0, 0)) {
            f32 half, b, c;
            half = gravity * -0.5f;
            b = hero_up_component((f32 *)(ratchet + 0xF0)) - half;
            c = hero_up_component((f32 *)(ratchet + 0x80));
            c -= hero_up_component(coll_hit_point_l01);
            if (quadratic_solve(half, b, c, &root2, &root3) > 0 && root2 > 0.0f) {
                return root2;
            }
        }
        break;
    case 2:
        curve.f[2] = 100.0f;
        curve.f[1] = 100.0f;
        curve.f[0] = 100.0f;
        vec_sub_ab(&path_start, ratchet + 0x80, &curve);
        vec_set_length(&path_start, &path_start, gravity);
        vec_scale(&path_start, &path_start, -1.0f);
        vec_scale(&path_end, ratchet + 0xF0, cap);
        vec_scale(&curve, &path_start, (cap * cap + cap) * 0.5f * gravity);
        vec_add_ba(&path_end, &curve, &path_end);
        vec_add_ab(&path_end, ratchet + 0x80, &path_end);
        start = *(Vec4 *)(ratchet + 0x80);
        coll_segment_clip_positive(&start, &path_end);
        if (coll_line(ratchet + 0x80, &path_end, 0x22, 0, 0)) {
            f32 half, b, c;
            half = gravity * -0.5f;
            b = hero_up_component((f32 *)(ratchet + 0xF0)) - half;
            c = hero_up_component((f32 *)(ratchet + 0x80));
            c -= hero_up_component(coll_hit_point_l01);
            if (quadratic_solve(half, b, c, &root4, &root5) > 0 && root4 > 0.0f) {
                return root4;
            }
        }
        break;
    }
    return cap;
}
/* localdecomp:end func_L01_00510478 */

/* localdecomp:start func_L01_005108C0 */
extern hero_t hero;





extern PlayingSceneMobys playing_scene;
extern K_50C8E8 D_0016C580;
extern s32 game_mode_current;
extern s32 hero_camera_allowed(void);

/* Hides the hero's item mobys by setting bit 0 of their mode flags. The hand item stays visible
   in first person unless hide_hand_item is set, and a thrown wrench is shown again. */
void set_hero_item_moby_flag_bit0(s32 hide_hand_item) {
    s32 slot;
    s32 j;
    s32 game_mode;
    s32 keep_items;
    HeroItemMoby *wrench;
    HeroItemMobys *g;
    HeroItemMobys *base;

    (*(HeroItemMobys *)&hero).p3064->mode_flags |= 1;
    for (slot = 0; slot < 7; slot++) {
        if (slot == 0 && hero_camera_allowed() == 2 && hide_hand_item == 0) {
            continue;
        }
        game_mode = game_mode_current;
        if (game_mode == 2) {
            keep_items = 0;
            for (j = 0; j < playing_scene.moby_count; j++) {
                if (playing_scene.arr[j] != 0 && playing_scene.arr[j]->moby_class == 0) {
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
        base = &(*(HeroItemMobys *)&hero);
        base = &(*(HeroItemMobys *)&hero);
        g = (HeroItemMobys *)((u8 *)base + slot * 80);
        if (g->e[0].p[0] != 0) {
            g->e[0].p[0]->mode_flags |= 1;
        }
        if (g->e[0].p[1] != 0) {
            g->e[0].p[1]->mode_flags |= 1;
        }
        if (g->e[0].p[2] != 0) {
            g->e[0].p[2]->mode_flags |= 1;
        }
    }
    if ((*(HeroItemMobys *)&hero).p4860 != 0) {
        (*(HeroItemMobys *)&hero).p4860->mode_flags |= 1;
    }
    if ((*(HeroItemMobys *)&hero).body_kind == 1 && (*(HeroItemMobys *)&hero).p6692 != 0) {
        (*(HeroItemMobys *)&hero).p6692->mode_flags |= 1;
    }
    if ((*(HeroItemMobys *)&hero).e[0].item_id == 9) {
        wrench = (*(HeroItemMobys *)&hero).e[0].p[0];
        if (wrench != 0 && game_mode_current == 0 && wrench->b32 != 0) {
            wrench->mode_flags &= ~0x41;
        }
    }
}
/* localdecomp:end func_L01_005108C0 */

/* localdecomp:start func_L01_00510AD0 */
/* Shows the hero's item mobys again by clearing bit 0 of their mode flags, then hides the ones
   that the current pose or mode should not show (back pack group, hand item). */
void hero_update_item_visibility(void)
{
    char *ratchet = (char *)&hero;
    char *moby;
    int slot;

    moby = *(char **)(ratchet + 3064);
    *(unsigned short *)(moby + 52) &= 0xFFFE;

    for (slot = 0; slot < 7; slot++) {
        moby = *(char **)(ratchet + 4608 + slot * 80);
        if (moby != 0)
            *(unsigned short *)(moby + 52) &= 0xFFFE;
        moby = *(char **)(ratchet + 4612 + slot * 80);
        if (moby != 0)
            *(unsigned short *)(moby + 52) &= 0xFFFE;
        moby = *(char **)(ratchet + 4616 + slot * 80);
        if (moby != 0)
            *(unsigned short *)(moby + 52) &= 0xFFFE;
    }

    if (1) {
        char *c = (char *)&hero;
        moby = *(char **)(c + 4860);
        if (moby != 0)
            *(unsigned short *)(moby + 52) &= 0xFFFE;
    }

    if (1) {
        char *c = (char *)&hero;
        if (*(unsigned char *)(c + 9700) == 1) {
            c = (char *)&hero;
            moby = *(char **)(c + 6692);
            if (moby != 0)
                *(unsigned short *)(moby + 52) &= 0xFFFE;
        }
    }

    if (1) {
        char *c = (char *)&hero;
        if (*(short *)(c + 10372) != 0) {
            c = (char *)&hero;
            moby = *(char **)(c + 4848);
            if (moby != 0)
                *(unsigned short *)(moby + 52) |= 0x41;
            c = (char *)&hero;
            moby = *(char **)(c + 4852);
            if (moby != 0)
                *(unsigned short *)(moby + 52) |= 0x41;
            c = (char *)&hero;
            moby = *(char **)(c + 4860);
            if (moby != 0)
                *(unsigned short *)(moby + 52) |= 0x41;
        }
    }

    if (1) {
        char *c = (char *)&hero;
        if ((*(unsigned char *)(c + 9711) != 0 && *(int *)(c + 4648) == 9) ||
            *(unsigned char *)(c + 9712) != 0) {
            char *d = (char *)&hero;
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
void set_hero_moby_flag_bit0(void) {
    char *ratchet = (char *)&hero;
    char *body = *(char **)(ratchet + 0x25C0);
    char *extra;

    *(u16 *)(body + 0x34) |= 1;
    extra = *(char **)(ratchet + 0x1A20);
    if (extra != 0) {
        *(u16 *)(extra + 0x34) |= 1;
    }
}
/* localdecomp:end func_L01_00510C28 */

/* localdecomp:start func_L01_00510C60 */
/* Shows the hero's body moby (+0x25C0) and the moby at +0x1A20, if any, by clearing bit 0 of
   their mode flags. */
void clear_hero_moby_flag_bit0(void) {
    u8 *ratchet = (u8 *)&hero;
    u8 *body = *(u8 **)(ratchet + 0x25C0);
    u8 *extra;

    *(u16 *)(body + 0x34) &= 0xFFFE;
    extra = *(u8 **)(ratchet + 0x1A20);
    if (extra != 0) {
        *(u16 *)(extra + 0x34) &= 0xFFFE;
    }
}
/* localdecomp:end func_L01_00510C60 */

LINKER_REMNANT("asm/levels", func_L01_00510C98);

/* localdecomp:start func_L01_00510CA0 */
extern hero_t hero;
/* Stores the settings of the hero's point effect at +0x1410: two floats, a word, a halfword, and
   a flag set updated by clearing clear_bits and then setting set_bits. */
void configure_hero_point_effect_emission(s16 a0, u8 a1, u8 set_bits, u8 clear_bits, f32 f12, f32 f13) {
    u8 *ratchet = ((u8 *)&(*(HeroItemMobys *)&hero));
    *(s32 *)(ratchet + 5144) = a0;
    *(u16 *)(ratchet + 5148) = a1;
    *(u16 *)(ratchet + 5150) = (*(u16 *)(ratchet + 5150) & ~clear_bits) | set_bits;
    *(f32 *)(ratchet + 5136) = f12;
    *(f32 *)(ratchet + 5140) = f13;
}
/* localdecomp:end func_L01_00510CA0 */

/* localdecomp:start func_L01_00510CE8 */
#include "vu0.h"
extern hero_t hero;
/* Returns the yaw of the direction the hero faces. When his up axis (+0x2C0) is tilted, the
   direction is first turned into a frame where that axis is vertical. */
f32 hero_facing_yaw(void) {
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern f32 fast_atan2(f32, f32);
    extern void matrix_from_angles(HeroFacingMatrix *, u8 *);
    extern void vec4_transform(HeroFacingVector *, HeroFacingVector *, HeroFacingMatrix *);
    HeroFacingMatrix matrix;
    HeroFacingVector facing;
    Vec4 yaw_angles;
    Vec4 pitch_angles;
    Vec4 up;
    u8 *ratchet;
    facing.v[0] = fast_cos(0.0f);
    facing.v[1] = fast_sin(0.0f);
    facing.v[2] = 0.0f;
    matrix_from_angles(&matrix, (u8 *)&hero + 0x90);
    vec4_transform(&facing, &facing, &matrix);
    ratchet = (u8 *)&hero;
    if (*(f32 *)(ratchet + 0x2C0) != 0.0f ||
        *(f32 *)(ratchet + 0x2C4) != 0.0f) {
        up.q = *(u128_t *)(ratchet + 0x2C0);
        qzero(&yaw_angles.q);
        qzero(&pitch_angles.q);
        yaw_angles.f[2] = -fast_atan2(*(f32 *)(ratchet + 0x2C0), *(f32 *)(ratchet + 0x2C4));
        matrix_from_angles(&matrix, (u8 *)&yaw_angles);
        vec4_transform(&facing, &facing, &matrix);
        vec4_transform((HeroFacingVector *)&up, (HeroFacingVector *)&up, &matrix);
        pitch_angles.f[1] = -fast_atan2(up.f[2], up.f[0]);
        matrix_from_angles(&matrix, (u8 *)&pitch_angles);
        vec4_transform(&facing, &facing, &matrix);
        yaw_angles.f[2] = -yaw_angles.f[2];
        matrix_from_angles(&matrix, (u8 *)&yaw_angles);
        vec4_transform(&facing, &facing, &matrix);
    }
    return fast_atan2(facing.v[0], facing.v[1]);
}
/* localdecomp:end func_L01_00510CE8 */

/* localdecomp:start func_L01_00510E40 */
typedef struct {
    u8 p0[0x218];
    s16 h218;
    u8 p21A[0x368 - 0x21A];
    s16 requested_gravity_mode;
    u8 p36A[0x36E - 0x36A];
    s16 h36E;
    u8 p370[0x1479 - 0x370];
    u8 b1479;
    u8 p147A[2];
    u8 b147C;
    u8 p147D[0x25C4 - 0x147D];
    s32 state;
} HeroGravityState;
extern s32 level_custom_gravity;
extern s32 gravity_cylinder_mode;
__asm__(".extern D_L01_001D6740, 4");
extern u8 gravity_boots_owned[];

/* Chooses the hero's gravity mode (written to +0x25F4 by the caller): normally the requested
   mode at +0x368, forced to 1 or 2 by certain states and flags. */
s32 hero_pick_gravity_mode(void) {
    s32 gravity_mode = (*(HeroGravityState *)&hero).requested_gravity_mode;
    if (level_custom_gravity != 0 && gravity_cylinder_mode == 0) {
        gravity_mode = 2;
    }
    if (gravity_cylinder_mode != 0 || (*(HeroGravityState *)&hero).state == 0x3B || ((*(HeroGravityState *)&hero).state == 0x73 && (*(HeroGravityState *)&hero).b147C == 0) || (*(HeroGravityState *)&hero).state == 0x72 ||
        (*(HeroGravityState *)&hero).h218 != 0 || ((*(HeroGravityState *)&hero).b1479 != 0 && gravity_boots_owned[0] != 0 && (*(HeroGravityState *)&hero).state == 0 && (*(HeroGravityState *)&hero).h36E < 3)) {
        gravity_mode = 1;
    }
    if (gravity_mode == 1 && (*(HeroGravityState *)&hero).b147C != 0 && (*(HeroGravityState *)&hero).b1479 == 0) {
        gravity_mode = 0;
    }
    return gravity_mode;
}
/* localdecomp:end func_L01_00510E40 */
