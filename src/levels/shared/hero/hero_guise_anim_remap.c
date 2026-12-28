#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/levels/single/d_l01_001d673c.h"
#include "names/variants/levels/shared/hero/hero_guise_anim_remap.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/shared_hero_records.h"
#include "structs/effects_types.h"
#include "structs/hero_types.h"
#include "structs/cutscene.h"

typedef struct {
    char pad0[0x10];
    u8 keyframes;
} HeroGuiseAnimRemapAnim;
typedef struct {
    char pad0[0x48];
    HeroGuiseAnimRemapAnim *anims[1];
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
    struct Moby *p[3];
    u8 padC[0x28 - 0xC];
    s32 item_id;
    u8 pad2C[0x50 - 0x2C];
} HeroItemSlot;
typedef struct {
    u8 pad0[0xBF8];
    struct Moby *p3064;
    u8 padBFC[0x1200 - 0xBFC];
    HeroItemSlot e[1];
    u8 pad1250[0x12FC - 0x1250];
    struct Moby *p4860;
    u8 pad1300[0x1A24 - 0x1300];
    struct Moby *p6692;
    u8 pad1A28[0x25E4 - 0x1A28];
    u8 body_kind;
} HeroItemMobys;
typedef struct {
    u8 pad0[0x20];
    s16 h32;
} K_50C8E8;
typedef struct {
    f32 m[16];
} HeroGuiseAnimRemapHeroFacingMatrix;
typedef struct {
    f32 v[4];
} HeroGuiseAnimRemapHeroFacingVector;


/* localdecomp:start func_L01_0050F9E8 */
extern Moby *hero_moby[];
/* Translates a hero animation id to the matching sequence of the disguise body in use (moby
   classes 0x1A4E and 0x173B). Other classes, and ids without an entry, get the id back. */
s32 hero_guise_anim_remap(s32 anim) {
    s32 class_id = ((struct Moby *)hero_moby[0])->oclass;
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
    u8 prev_key;
    u8 cur_key;
    u8 sequence;
    u8 sequence2;
    f32 anim_time;
    u8 pad48[0x58 - 0x48];
    s32 prev_keyframe;
    s32 cur_keyframe;
    u8 pad60[0x6C - 0x60];
    u8 count;
    u8 pad6D[0xA9 - 0x6D];
    u8 sequence3;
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
    s32 unk_2800;
    u8 pad2804[0x2830 - 0x2804];
    s32 fire_sequence;
    u8 pad2834[0x2884 - 0x2834];
    s16 unk_2884;
} H_50FB40;

extern struct Hero hero;
extern u8 mirror_mode_enabled;
extern HeroGuiseAnimRemapView hero_pose_buffer[];
extern HeroGuiseAnimRemapView hero_next_pose_buffer[];
extern Vec4 anim_pose_slot_positions[];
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
extern s32 moby_anim_frame(Moby *, s32, s32, HeroGuiseAnimRemapView *);


/* Starts an animation of the hero, blended from the current pose. A guise and mirror mode can
   change which one. */
void hero_anim_set(s32 sequence, s32 start_key, f32 blend) {
    Moby *moby = (Moby *)hero.body_moby;
    M_50FB40 *m = (M_50FB40 *)moby;
    s32 pose_slot;

    if (hero.body_kind == 3) {
        sequence = hero_guise_anim_remap(sequence);
    }
    /* anim_flags & 2 (the sequence's end flag, per the research): the keyframe time restarts */
    if (hero.anim_flags & 2) {
        *(s32 *)&m->anim_time = 0;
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
        moby_play_triggers_until((Moby *)hero.body_moby, sequence, start_key);
    }
    pose_slot = anim_pose_slot_claim(moby);
    if (pose_slot >= 0) {
        capture_moby_blend_pose(moby, pose_slot | 0x300);
        flush_cache_syscall(0);
        anim_pose_slot_positions[pose_slot] = *(Vec4 *)moby;
        if (m->sequence != 0xFF) {
            m->sequence3 = m->sequence;
        }
        /* the moby's 16 bytes at 0x80 are what the entry keeps */
        anim_pose_slot_positions[pose_slot] = *(Vec4 *)&*(vu0_q *)&((struct Moby *)moby)->bsphere_class;
        m->sequence = 0xFF;
        m->prev_key = pose_slot;
    }
    m->cur_key = start_key;
    m->sequence2 = sequence;
    moby_anim_keys(moby);
    if (m->sequence != 0xFF) {
        m->prev_keyframe = moby_anim_frame(moby, m->sequence, m->prev_key, hero_pose_buffer);
    }
    m->cur_keyframe = moby_anim_frame(moby, m->sequence2, m->cur_key, hero_next_pose_buffer);

    hero.anim_rate = 1.0f;
    if (blend > 0.0f) {
        hero.anim_key_rate = 1.0f / blend;
        m->anim_time = 0.0f;
        (*(H_50FB40 *)&(*(struct Hero *)&hero)).curve_index = -1;
    } else {
        hero.anim_key_rate = 1.0f;
        (*(H_50FB40 *)&(*(struct Hero *)&hero)).curve_pos = 0;
        (*(H_50FB40 *)&(*(struct Hero *)&hero)).curve_index = (s32)(-blend) - 1;
        m->anim_time = 0.0f;
    }

    hero_clear_queued_sequence();
    m->count = ((A_50FB40 *)m->cls->anims[sequence])->count;
    hero.anim_changing = 1;
    if (blend < 0.0f) {
        blend = (f32)hero_anim_blend_ticks[(*(H_50FB40 *)&(*(struct Hero *)&hero)).curve_index];
    }

    if (hero.body_kind == 0) {
        if (hero.pack_moves_locked == 0) {
            hero_back_follow_anim(sequence, start_key, blend);
        }
        if (hero.body_kind == 0
            && hero.firing_held == 0
            && sequence != hero.rest_sequence) {
            hero.firing = 0;
        }
    }
    hero_follower_clear();
    if (hero.unk_2800 != 0) {
        hero_follower_set_anim(sequence, start_key, blend);
    }
}
/* localdecomp:end func_L01_0050FB40 */

/* localdecomp:start func_L01_0050FDD8 */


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
/* Queues a keyframe jump: once the hero's animation passes after_key it continues from
   target_key. Ignored if target_key is negative or after_key is past the current sequence's end. */
void hero_queue_sequence(s32 target_key, s32 after_key) {
    if (target_key >= 0) {
        Moby *moby = (Moby *)hero.body_moby;
        if (after_key < moby->cls->anims[moby->sequence]->keyframes) {
            hero.anim_loop_frame = target_key;
            hero.queued_anim_frame = after_key;
        }
    }
}
/* localdecomp:end func_L01_0050FE88 */

/* localdecomp:start func_L01_0050FED0 */

/* Cancels any queued keyframe jump (hero +0xC20 and +0xC28). */
void hero_clear_queued_sequence(void) {
    hero.anim_loop_frame = -1;
    hero.queued_frame_request = 0;
}
/* localdecomp:end func_L01_0050FED0 */

/* localdecomp:start func_L01_0050FEE8 */
extern s32 hero_anim_jump_pending[];
/*
 * Stores the value (4 for -1) at hero +0xC28. While it is non-zero, the next keyframe step in
 * hero_anim_update jumps to the keyframe held.
 */
void hero_anim_jump_next_step(s32 value) {
    if (value == -1) value = 4;
    hero_anim_jump_pending[0] = value;
}
/* localdecomp:end func_L01_0050FEE8 */

/* localdecomp:start func_L01_0050FF00 */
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

extern struct Hero hero_0050FF00;
extern u8 sound_slots_base[];
extern const f32 hero_anim_jump_key_rate[];
extern f32 hero_anim_blend_curves[][25];
extern void copy_memory_aligned(void *, void *, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void sound_stop(s32);
extern void hero_back_follow_speed(void);
extern void hero_follower_set_speed(void);
extern void sync_hero_mapped_moby_animation_frames(void);
extern f32 moby_anim_frame_number(void *);

/* Advances the hero's animation by one tick: moves the keyframe time, steps keyframes (including
   queued jumps and looping), plays the sounds triggered on the way and keeps the follower mobys
   and frame number up to date. */
void hero_anim_update(void) {
    struct Moby *moby = (struct Moby *)hero.body_moby;
    s32 prev_key;
    s32 same_sequence;
    f32 old_key_time;
    f32 step;

    hero_follower_clear();
    hero.anim_flags &= ~3;
    prev_key = moby->prev_key;
    same_sequence = moby->prev_seq == moby->cur_seq;
    old_key_time = moby->anim_time;

    if (moby->prev_seq == moby->cur_seq) {
        moby->anim_time = old_key_time + hero.anim_rate * (hero.anim_key_rate * 1.2f);
    } else if ((*(H_50FF00 *)&(*(struct Hero *)&hero)).blend_count >= 0) {
        s32 curve_step = (*(H_50FF00 *)&(*(struct Hero *)&hero)).blend_index;

        moby->anim_time = hero_anim_blend_curves[(*(H_50FF00 *)&(*(struct Hero *)&hero)).blend_count][curve_step];
        (*(H_50FF00 *)&(*(struct Hero *)&hero)).blend_index = curve_step + 1;
    } else {
        moby->anim_time = old_key_time + hero.anim_key_rate * 1.2f;
    }

    if (0.99f < moby->anim_time && moby->anim_time < 1.01f) {
        moby->anim_time = 1.0f;
    }
    if (-0.01f < moby->anim_time && moby->anim_time < 0.01f) {
        moby->anim_time = 0.0f;
    }
    step = moby->anim_time - old_key_time;

    if (1.0f <= moby->anim_time) {
        f32 jump_rate = hero_anim_jump_key_rate[0];
        HeroGuiseAnimRemapView *pose_buffers = &hero_pose_buffer[0];
        H_50FF00 *h;
        f32 zero;
        do {
            s32 izero = 0;
            h = &hero_0050FF00;
            zero = *(f32 *)&izero;
        } while (0);

        do {
            if (moby->prev_seq != moby->cur_seq) {
                moby->prev_seq = moby->cur_seq;
                moby->anim_trigger_count = moby->pclass->sequences[moby->prev_seq]->trigger_count;
            }
            (*(H_50FF00 *)&(*(struct Hero *)&hero)).blend_count = -1;
            hero.anim_flags |= 1;
            moby->prev_keyframe = pose_buffers;
            moby->prev_key = moby->cur_key;
            copy_memory_aligned(pose_buffers, pose_buffers + 1, 0x600);
            moby->cur_key++;

            if ((*(H_50FF00 *)&(*(struct Hero *)&hero)).c28 != 0) {
                (*(H_50FF00 *)&(*(struct Hero *)&hero)).c28 = 0;
                hero.anim_key_rate = jump_rate;
                moby->anim_time = zero;
                moby->cur_key = hero.queued_anim_frame;
                moby->cur_keyframe = moby_anim_frame((Moby *)moby, moby->cur_seq, moby->cur_key, pose_buffers + 1);
                hero_clear_queued_sequence();
                sync_hero_mapped_moby_animation_frames();
            } else if ((*(H_50FF00 *)&(*(struct Hero *)&hero)).c20.w != -1 && (*(H_50FF00 *)&(*(struct Hero *)&hero)).c24.w < moby->cur_key) {
                hero.anim_key_rate = 0.33333334f;
                moby->anim_time = 0.0f;
                moby->cur_key = hero.anim_loop_frame;
                moby->cur_keyframe = moby_anim_frame((Moby *)moby, moby->cur_seq, moby->cur_key, pose_buffers + 1);
                sync_hero_mapped_moby_animation_frames();
            } else {
                HeroAnimSequence *anim = ((HeroAnimSequence *)moby->pclass->sequences[moby->cur_seq]);

                if (moby->cur_key >= anim->frames) {
                    moby->cur_key = 0;
                    h->anim_flags |= 2;
                }
                moby->cur_keyframe = moby_anim_frame((Moby *)moby, moby->cur_seq, moby->cur_key, &hero_next_pose_buffer[0]);
                moby->anim_time = moby->anim_time - 1.0f;
                moby->anim_time = moby->anim_time / h->anim_key_rate;
                h->anim_key_rate = ((vu0_v4 *) moby->prev_keyframe)->x;
                moby->anim_time = moby->anim_time * h->anim_key_rate;
            }
        } while (1.0f <= moby->anim_time);
    }

    /* Each trigger is a frame stamp in the high half and a sound number in the low half; frames
       are keyframe * 16 plus the time into it. */
    if (same_sequence && moby->anim_trigger_count != 0) {
        HeroAnimSequence *anim = ((HeroAnimSequence *)moby->pclass->sequences[moby->prev_seq]);
        s32 new_frame = ((s32)moby->prev_key << 4) + (s32)(moby->anim_time * 16.0f);
        s32 old_frame = (prev_key << 4) + (s32)(old_key_time * 16.0f);
        s32 *trig = (s32 *)((u8 *)anim + 0x1C + anim->frames * 4);
        s32 i;

        for (i = 0; i < anim->triggers; i++, trig++) {
            s32 entry = *trig;
            s32 stamp = entry >> 16;

            if (old_frame < stamp && stamp <= new_frame) {
                if ((*(H_50FF00 *)&(*(struct Hero *)&hero)).item_in_hand != 0x7F || (u32)(hero.state - 19) >= 2) {
                    moby_play_sound((u16)entry, 0, moby);
                }
                break;
            }
        }
    }

    if (moby->sound_slot != 0xFF) {
        struct HeroAnimRow *row = sound_slots_base + (moby->sound_slot << 7);

        if (row->unk_DC != moby) {
            moby->sound_slot = 0xFF;
        } else if (row->unk_CA != moby->loop_sound) {
            sound_stop(moby->sound_slot);
            moby->sound_slot = 0xFF;
        }
    } else if (moby->loop_sound != 0xFF) {
        moby->sound_slot = moby_play_sound(moby->loop_sound, 4, moby);
    }

    hero_back_follow_speed();
    hero_follower_set_speed();
    {
        f32 frame_old = hero.anim_frame;
        f32 frame_new = moby_anim_frame_number(moby);

        hero.anim_frame = frame_new;
        if (frame_old <= frame_new) {
            hero.anim_step = frame_new - frame_old;
        } else {
            hero.anim_step = step;
        }
    }
    hero.anim_changing = moby->prev_seq != moby->cur_seq;
}
/* localdecomp:end func_L01_0050FF00 */

/* localdecomp:start func_L01_00510478 */
#include "vu0.h"
extern GatlingVec4 coll_hit_normal;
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
    extern f32 hero_frame_angle_from_up(GatlingVec4 *);
    extern f32 hero_up_component(f32 *);
    extern s32 quadratic_solve(f32, f32, f32, f32 *, f32 *);
    GatlingVec4 path_end, path_start, curve, start;
    f32 root0, root1, root2, root3, root4, root5;
    struct Hero *ratchet = (u8 *)&hero;

    switch (ratchet->gravity_mode) {
    case 0:
        if (ground_z < 0.0f) {
            vec_scale(&path_end, &ratchet->intended_vel, cap);
            path_end.f[2] -= (cap * cap + cap) * 0.5f * gravity;
            vec_add_ba(&path_end, &path_end, &ratchet->pos);
            path_start = *(GatlingVec4 *)&ratchet->pos;
            coll_segment_clip_positive(&path_start, &path_end);
            path_start = *(GatlingVec4 *)&ratchet->pos;
            if (coll_line(&path_start, &path_end, 0x22, 0, 0)) {
                if (hero_frame_angle_from_up(&coll_hit_normal) <= DEG_TO_RAD(50.0f)) {
                    ground_z = *((f32 *)&coll_hit_normal - 6);
                }
            }
        }
        if (ground_z > 0.0f) {
            struct Hero *g = (u8 *)&hero;
            f32 half = gravity * -0.5f;
            if (quadratic_solve(half, g->intended_vel.z - half,
                    g->pos.z - ground_z, &root0, &root1) > 0 && root0 > 0.0f) {
                return root0;
            }
        }
        break;
    case 1:
        path_start = *(GatlingVec4 *)&ratchet->ground_normal;
        vec_set_length(&path_start, &path_start, gravity);
        vec_scale(&path_start, &path_start, -1.0f);
        vec_scale(&path_end, &ratchet->intended_vel, cap);
        vec_scale(&curve, &path_start, (cap * cap + cap) * 0.5f * gravity);
        vec_add_ba(&path_end, &curve, &path_end);
        vec_add_ab(&path_end, &ratchet->pos, &path_end);
        start = *(GatlingVec4 *)&ratchet->pos;
        coll_segment_clip_positive(&start, &path_end);
        if (coll_line(&ratchet->pos, &path_end, 0x22, 0, 0)) {
            f32 half, b, c;
            half = gravity * -0.5f;
            b = hero_up_component(&ratchet->intended_vel.x) - half;
            c = hero_up_component(&ratchet->pos.x);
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
        vec_sub_ab(&path_start, &ratchet->pos, &curve);
        vec_set_length(&path_start, &path_start, gravity);
        vec_scale(&path_start, &path_start, -1.0f);
        vec_scale(&path_end, &ratchet->intended_vel, cap);
        vec_scale(&curve, &path_start, (cap * cap + cap) * 0.5f * gravity);
        vec_add_ba(&path_end, &curve, &path_end);
        vec_add_ab(&path_end, &ratchet->pos, &path_end);
        start = *(GatlingVec4 *)&ratchet->pos;
        coll_segment_clip_positive(&start, &path_end);
        if (coll_line(&ratchet->pos, &path_end, 0x22, 0, 0)) {
            f32 half, b, c;
            half = gravity * -0.5f;
            b = hero_up_component(&ratchet->intended_vel.x) - half;
            c = hero_up_component(&ratchet->pos.x);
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


extern CutscenePlayback playing_scene;
extern K_50C8E8 D_0016C580;
extern s32 game_mode_current;
extern s32 hero_camera_allowed(void);

typedef struct {
    /* 0x00 */ char *moby;
    /* 0x04 */ u8 pad_04[0x4C];
} HeroGuiseAnimRemapMobyEntry;

typedef struct {
    /* 0x00 */ char *moby;
    /* 0x04 */ u8 pad_04[0x4C];
} HeroGuiseAnimRemapMoby2Entry;

typedef struct {
    /* 0x00 */ char *moby;
    /* 0x04 */ u8 pad_04[0x4C];
} HeroGuiseAnimRemapMoby3Entry;


/* Hides the hero's item mobys by setting bit 0 of their mode flags. The hand item stays visible
   in first person unless hide_hand_item is set, and a thrown wrench is shown again. */
void set_hero_item_moby_flag_bit0(s32 hide_hand_item) {
    s32 slot;
    s32 j;
    s32 game_mode;
    s32 keep_items;
    struct Moby *wrench;
    HeroItemMobys *g;
    HeroItemMobys *base;

    hero.own_moby->mode_flags |= 1;
    for (slot = 0; slot < 7; slot++) {
        if (slot == 0 && hero_camera_allowed() == 2 && hide_hand_item == 0) {
            continue;
        }
        game_mode = game_mode_current;
        if (game_mode == 2) {
            keep_items = 0;
            for (j = 0; j < playing_scene.actor_count; j++) {
                if (playing_scene.actors[j] != 0 && playing_scene.actors[j]->oclass == 0) {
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
    if ((*(HeroItemMobys *)&(*(struct Hero *)&hero)).p4860 != 0) {
        (*(HeroItemMobys *)&(*(struct Hero *)&hero)).p4860->mode_flags |= 1;
    }
    if (hero.body_kind == 1 && (*(HeroItemMobys *)&(*(struct Hero *)&hero)).p6692 != 0) {
        (*(HeroItemMobys *)&(*(struct Hero *)&hero)).p6692->mode_flags |= 1;
    }
    if ((*(HeroItemMobys *)&(*(struct Hero *)&hero)).e[0].item_id == 9) {
        wrench = (*(HeroItemMobys *)&(*(struct Hero *)&hero)).e[0].p[0];
        if (wrench != 0 && game_mode_current == 0 && wrench->state != 0) {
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
    struct Hero *ratchet = (char *)&hero;
    struct Moby *moby;
    int slot;

    moby = (s8 *)ratchet->own_moby;
    moby->mode_flags &= 0xFFFE;

    for (slot = 0; slot < 7; slot++) {
        moby = ((HeroGuiseAnimRemapMobyEntry *)(&ratchet->item_slots[0].moby))[slot].moby;
        if (moby != 0)
            moby->mode_flags &= 0xFFFE;
        moby = ((HeroGuiseAnimRemapMoby2Entry *)(&ratchet->item_slots[0].moby2))[slot].moby;
        if (moby != 0)
            moby->mode_flags &= 0xFFFE;
        moby = ((HeroGuiseAnimRemapMoby3Entry *)(&ratchet->item_slots[0].moby3))[slot].moby;
        if (moby != 0)
            moby->mode_flags &= 0xFFFE;
    }

    if (1) {
        struct Hero *c = (char *)&hero;
        moby = *(char **)c->item_slots[3].unk_2C;
        if (moby != 0)
            moby->mode_flags &= 0xFFFE;
    }

    if (1) {
        struct Hero *c = (char *)&hero;
        if (c->body_kind == 1) {
            c = (char *)&hero;
            moby = c->unk_1A24;
            if (moby != 0)
                moby->mode_flags &= 0xFFFE;
        }
    }

    if (1) {
        struct Hero *c = (char *)&hero;
        if (c->pack_moves_locked != 0) {
            c = (char *)&hero;
            moby = c->item_slots[3].moby;
            if (moby != 0)
                moby->mode_flags |= 0x41;
            c = (char *)&hero;
            moby = c->item_slots[3].moby2;
            if (moby != 0)
                moby->mode_flags |= 0x41;
            c = (char *)&hero;
            moby = *(char **)c->item_slots[3].unk_2C;
            if (moby != 0)
                moby->mode_flags |= 0x41;
        }
    }

    if (1) {
        struct Hero *c = (char *)&hero;
        if ((c->unk_25EF != 0 && c->item_slots[0].item == 9) ||
            c->no_hold != 0) {
            struct Hero *d = (char *)&hero;
            moby = d->item_slots[0].moby;
            if (moby != 0)
                moby->mode_flags |= 0x41;
        }
    }
}
/* localdecomp:end func_L01_00510AD0 */

/* localdecomp:start func_L01_00510C28 */
/* Hides the hero's body moby and the moby, if any, by setting bit 0 of their mode flags. */
void set_hero_moby_flag_bit0(void) {
    struct Hero *ratchet = (char *)&hero;
    struct BodyRecord *body = (struct BodyRecord *)ratchet->body_moby;
    struct Moby *extra;

    body->mode_flags |= 1;
    extra = ratchet->unk_1A20;
    if (extra != 0) {
        extra->mode_flags |= 1;
    }
}
/* localdecomp:end func_L01_00510C28 */

/* localdecomp:start func_L01_00510C60 */
/* Shows the hero's body moby and the moby, if any, by clearing bit 0 of their mode flags. */
void clear_hero_moby_flag_bit0(void) {
    struct Hero *ratchet = (u8 *)&hero;
    struct BodyRecord *body = (struct BodyRecord *)ratchet->body_moby;
    struct Moby *extra;

    body->mode_flags &= 0xFFFE;
    extra = ratchet->unk_1A20;
    if (extra != 0) {
        extra->mode_flags &= 0xFFFE;
    }
}
/* localdecomp:end func_L01_00510C60 */

LINKER_REMNANT("asm/levels", func_L01_00510C98);

/* localdecomp:start func_L01_00510CA0 */
/*
 * Stores the settings of the hero's point effect: two floats, a word, a halfword, and a flag set
 * updated by clearing clear_bits and then setting set_bits.
 */
void configure_hero_point_effect_emission(s16 a0, u8 a1, u8 set_bits, u8 clear_bits, f32 f12, f32 f13) {
    struct ConfigureHeroPointRatchet *ratchet = ((u8 *)&(*(HeroItemMobys *)&hero));
    ratchet->unk_1418 = a0;
    ratchet->unk_141C = a1;
    ratchet->unk_141E = (ratchet->unk_141E & ~clear_bits) | set_bits;
    ratchet->unk_1410 = f12;
    ratchet->unk_1414 = f13;
}
/* localdecomp:end func_L01_00510CA0 */

/* localdecomp:start func_L01_00510CE8 */
#include "vu0.h"
/*
 * Returns the yaw of the direction the hero faces. When his up axis is tilted, the direction is
 * first turned into a frame where that axis is vertical.
 */
f32 hero_facing_yaw(void) {
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern f32 fast_atan2(f32, f32);
    extern void matrix_from_angles(HeroGuiseAnimRemapHeroFacingMatrix *, u8 *);
    extern void vec4_transform(HeroGuiseAnimRemapHeroFacingVector *, HeroGuiseAnimRemapHeroFacingVector *, HeroGuiseAnimRemapHeroFacingMatrix *);
    HeroGuiseAnimRemapHeroFacingMatrix matrix;
    HeroGuiseAnimRemapHeroFacingVector facing;
    GatlingVec4 yaw_angles;
    GatlingVec4 pitch_angles;
    GatlingVec4 up;
    struct Hero *ratchet;
    facing.v[0] = fast_cos(0.0f);
    facing.v[1] = fast_sin(0.0f);
    facing.v[2] = 0.0f;
    matrix_from_angles(&matrix, &hero.rot);
    vec4_transform(&facing, &facing, &matrix);
    ratchet = (u8 *)&hero;
    if (ratchet->ground_normal.x != 0.0f ||
        ratchet->ground_normal.y != 0.0f) {
        up.q = *(vu0_q *)&ratchet->ground_normal;
        qzero(&yaw_angles.q);
        qzero(&pitch_angles.q);
        yaw_angles.f[2] = -fast_atan2(ratchet->ground_normal.x, ratchet->ground_normal.y);
        matrix_from_angles(&matrix, (u8 *)&yaw_angles);
        vec4_transform(&facing, &facing, &matrix);
        vec4_transform((HeroGuiseAnimRemapHeroFacingVector *)&up, (HeroGuiseAnimRemapHeroFacingVector *)&up, &matrix);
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
extern s32 level_custom_gravity;
extern s32 gravity_cylinder_mode;
__asm__(".extern D_L01_001D6740, 4");
extern u8 gravity_boots_owned[];

/*
 * Chooses the hero's gravity mode (written to +0x25F4 by the caller): normally the requested mode,
 * forced to 1 or 2 by certain states and flags.
 */
s32 hero_pick_gravity_mode(void) {
    s32 gravity_mode = hero.gravity_boots_on;
    if (level_custom_gravity != 0 && gravity_cylinder_mode == 0) {
        gravity_mode = 2;
    }
    if (gravity_cylinder_mode != 0 || hero.state == 0x3B || (hero.state == 0x73 && hero.on_no_jump_ground == 0) || hero.state == 0x72 ||
        hero.unk_218 != 0 || (hero.walk_slow_flag != 0 && gravity_boots_owned[0] != 0 && hero.state == 0 && hero.air_frames < 3)) {
        gravity_mode = 1;
    }
    if (gravity_mode == 1 && hero.on_no_jump_ground != 0 && hero.walk_slow_flag == 0) {
        gravity_mode = 0;
    }
    return gravity_mode;
}
/* localdecomp:end func_L01_00510E40 */
