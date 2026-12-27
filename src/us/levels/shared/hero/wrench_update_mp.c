#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/globals_weapons.h"
#include "structs/hero_types.h"
#include "structs/mp_hero.h"
#include "structs/moby.h"

extern f32 fast_atan2_us(f32, f32);
extern f32 angle_between_us(f32, f32);
extern f32 vec_length_us(void *);
extern void vec_set_length_us(void *, void *, f32);

/* localdecomp:start func_L39_0055AA60 */
#include "vu0.h"

extern u8 hero_value_decode_table_us[];
extern struct HeroAttackRow hero_attack_table_l39_us[];
extern struct Moby *coll_result_mp_us[];
extern struct Moby *coll_query_moby_list_us[];
extern struct MpWeaponTable mp_weapon_table_us[];
extern MpWrenchSoundSlot mp_sound_state_us[];
extern s32 D_001D4BC0_sda_0055AA60;

extern u8 *guber_find(s32);
extern void moby_remove_us(void *);
extern void reticle_marker_add(s32, void *, u32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern void wrench_swing_trail_draw_mp(void);
extern void draw_callback_add(void *, void *);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_anim_cut_us(void *, s32, s32);
extern void wrench_sync_anim_mp_us(u8 *);
extern void moby_point_position_us(void *, s32, void *);
extern f32 angle_add_us(f32, f32);
extern void hero_raise_along_up(void *, void *, void *, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern s32 coll_line_us(void *, void *, s32, s32, s32);
extern s32 collision_hit_material_us(void);
extern s32 moby_is_class_1f6(void *);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern void wrench_sparks_mp_us(void *, void *);
extern void damage_queue_add(void *, void *, s32, void *, void *, f32);
extern s32 hero_anim_passed_frame_mp(void *, f32);
extern s32 hero_weapon_upgraded_mp_us(u8 *, s32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void set_vector_length_xy_us(void *, void *, f32);
extern void moby_add_local_offset(void *, void *, f32, f32, f32);
extern s32 wrench_sweep_test(void *, void *, void *, void *, void *, void *, s32);
extern s32 wrench_hit_blocked(void);
extern s32 wrench_hit_sound(void);
extern s32 ball_damage_us(void *, f32, s32, void *, void *);
extern void update_moby_transform_history(void *, s32);
extern void moby_rotate_angles(void *, f32, f32, f32);
extern s32 timer_tick_us(void *);
extern f32 raycast_down_height_us(void *, s32, s32, f32);
extern f32 approach_float_us(f32 *, f32, f32);
extern void vec_scale_us(void *, void *, f32);
/* level 39 calls func_L01_00348160's place; other levels call another copy of that empty function */
extern void func_L01_003477F0_0055AA60(void *);
extern void hero_anim_exit_loop_mp_us(void *, s32);
extern void sound_stop_mp(s32);
extern void hero_play_sound_mp(void *, s32, s32);
extern void clear_moby_transform_history(void *);
extern s32 moby_is_class_type_9_mp(void *);
extern struct Moby *moby_damage_record_us(void *);
extern void math_lerp_vec4_us(void *, void *, void *, f32);
extern void wrench_spark_burst_mp_us(void *, s32);

/* the hero state's decoder (as `wrench_sync_anim_mp_us` writes it) */
static __inline__ u32 Dec_0055B4D8(u8 *p) {
    u32 buf[2];
    u8 *b;
    s32 x;
    long t;
    s32 i;

    t = *p;
    if (t == 0) {
        x = 0;
    } else {
        s32 m;
        s32 k;
        s32 n = *p;
        m = n + 1;
        k = ((s32)p - n) & 7;
        b = (u8 *)buf;
        for (i = 0; i < 40; i += 5) {
            *b++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
        }
        buf[0] ^= (u32)p;
        buf[1] ^= buf[0];
        x = buf[1];
    }
    return x;
}

/* the same decoder with the key read once (Dec_00663DA8's form) */
static __inline__ u32 DecB_0055B4D8(u8 *q) {
    u32 buf[2];
    u32 r;
    s32 n;
    s32 m;
    s32 k;
    s32 i;
    u8 *d;

    if (*q == 0) {
        r = 0;
    } else {
        n = *q;
        m = n + 1;
        k = ((s32)q - n) & 7;
        d = (u8 *)buf;
        for (i = 0; i < 40; i += 5) {
            *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
        }
        buf[0] ^= (u32)q;
        buf[1] ^= buf[0];
        r = buf[1];
    }
    return r;
}

/* Returns 1 when the two words are equal. */
static __inline__ s32 Eq_0055B4D8(u32 a, u32 b) {
    return (a ^ b) == 0;
}

static __inline__ s32 IsB_0055B4D8(u8 *p, u32 v) {
    return Eq_0055B4D8(DecB_0055B4D8(p), v);
}

static __inline__ s32 Is_0055B4D8(u8 *p, u32 v) {
    return Eq_0055B4D8(Dec_0055B4D8(p), v);
}

/* the weapon table entry of gadget id (its upgraded row when `hero_weapon_upgraded_mp_us` says so) */
static __inline__ struct MpWeaponTable *Weap_0055B4D8(u8 *h, s32 id) {
    if (hero_weapon_upgraded_mp_us(h, id) != 0) {
        return &mp_weapon_table_us[mp_weapon_table_us[id].mp_weapon_index2];
    }
    return &mp_weapon_table_us[id];
}

/* Per-frame update of the multiplayer wrench. In the hand it picks its animation, traces the
   swing and combo hits, sparks and damages what it meets; thrown (state 10) it flies out slowing
   down, then returns to the hero (state 11) until it is caught or recalled. */
void wrench_update_mp_us(struct Moby *m) {
    struct MpHero *H;
    struct Moby *pv;
    s32 st;

    H = (struct MpHero *)guber_find(*(s32 *)&m->guber);
    if (H == 0) {
        moby_remove_us(m);
        return;
    }
    pv = (struct Moby *)*(u8 **)&m->pvar;
    H->unk_46C = 0;
    if (H->unk_474 == 3) {
        return;
    }
    st = m->state;
    switch (st) {
    case 0: {
        s32 ok;
        s32 hit;
        f32 yaw;
        f32 d;
        struct HeroAttackRow *row;

        *(u8 **)&m->parent = *(u8 **)&H->body_moby;
        st = Dec_0055B4D8(&H->state);
        if (Eq_0055B4D8(st, 1) || Is_0055B4D8(&H->state, 0x1D)) {
            if (((struct Moby *)*(u8 **)&H->body_moby)->mode_flags & 1) {
                if (H->is_local != 0) {
                    reticle_marker_add(H->local_player, m, 0xFF917267, 0, 0x25, -1, 4, 1.0f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
                }
            }
        }
        if (pv != 0 && pv->height_min != 0.0f) {
            draw_callback_add(wrench_swing_trail_draw_mp, m);
        }
        if (D_001D4BC0_sda_0055AA60 == 0) {
            m->mode_flags &= ~0x10;
        } else {
            *(u32 *)&m->glow_color = 0x80909090;
            m->mode_flags |= 0x10;
        }
        st = m->cur_seq;
        switch ((u8)st) {
        case 0:
            break;
        case 0xE:
            if (m->anim_flags & 2) {
                moby_anim_blend_us(m, 1, 0, 5);
            }
            return;
        default:
            if (H->unk_1A10 != 0) {
                if ((u8)(st - 0xF) >= 2) {
                    moby_anim_blend_us(m, 0xF, 0, 4);
                } else if ((m->anim_flags & 2) && (u8)st == 0xF) {
                    moby_anim_blend_us(m, 0x10, 0, 5);
                }
                return;
            }
            if ((u8)(st - 0xF) < 2) {
                moby_anim_blend_us(m, 0xE, 0, 2);
                return;
            }
            break;
        }
        if ((m->anim_flags & 2) && !Is_0055B4D8(&H->state, 0x37)
            && !Is_0055B4D8(H->state_type, 0x22) && m->cur_seq != 1) {
            moby_anim_blend_us(m, 1, 0, 5);
        }
        if (m->prev_seq == 6) {
            moby_anim_cut_us(m, 1, 0);
        }
        wrench_sync_anim_mp_us((u8 *)m);
        if (!Is_0055B4D8(&H->state, 0x13) && !Is_0055B4D8(&H->state, 0x20)
            && !Is_0055B4D8(&H->state, 0x2A) && !Is_0055B4D8(&H->state, 0x6F)
            && !Is_0055B4D8(&H->state, 0x14)) {
            if (m->cur_seq >= 3) {
                if (m->cur_seq < 6) {
                    moby_anim_blend_us(m, 1, 0, 4);
                }
            }
        }
        {
            struct Moby *o = (struct Moby *)*(u8 **)&H->body_moby;
            if (o->cur_seq != o->prev_seq || o->cur_key - o->prev_key >= 3) {
                ((u16 *)pv)[0x3A]++;
            }
        }
        m->anim_speed = H->anim_speed;
        row = &hero_attack_table_l39_us[H->attack_record];
        if (!IsB_0055B4D8(H->state_type, 6) && !Is_0055B4D8(&H->state, 0x2A)) {
            return;
        }
        ok = 1;
        if (H->anim_changing != 0 || H->anim_frame < (f32)row->hit_from
            || (f32)row->hit_to < H->anim_frame) {
            ok = 0;
        }
        hit = 0;
        if (*(s16 *)&pv->bangles != *(s16 *)&pv->height_max) {
            u8 a = ((struct Moby *)*(u8 **)&H->body_moby)->prev_seq;
            if (a == ((struct Moby *)*(u8 **)&H->body_moby)->cur_seq) {
                if (a == 0x17) {
                    s32 x = 0.0f <= H->anim_frame;
                    hit = x;
                } else if (a == 0x18) {
                    s32 x = 0.0f <= H->anim_frame;
                    hit = x;
                } else if (a == 0x19) {
                    s32 x = 12.0f <= H->anim_frame;
                    hit = x;
                } else if (a == 0x27) {
                    s32 x = 23.0f <= H->anim_frame;
                    hit = x;
                }
            }
        }
        if (hit) {
            pv->height_min = 1.0f;
            *(s16 *)&pv->bangles = *(s16 *)&pv->height_max;
        }
        d = 0.0f;
        ((vu0_q *)H)[0x101] = ((vu0_q *)H)[0xFF];
        ((vu0_q *)H)[0x100] = ((vu0_q *)H)[0xFE];
        yaw = H->rotation.z;
        moby_point_position_us(m, 1, &H->unk_FF0);
        moby_point_position_us(*(u8 **)&H->body_moby, 0, H->unk_FE0);
        if (Is_0055B4D8(&H->state, 0x13) || Is_0055B4D8(&H->state, 0x6F)
            || Is_0055B4D8(&H->state, 0x2A)) {
            yaw = fast_atan2_us(H->unk_FF0 - H->position.x, H->unk_FF4 - H->position.y);
            if (hero_attack_table_l39_us[H->attack_record].step == 1) {
                yaw = angle_add_us(yaw, -1.5707964f);
            } else {
                yaw = angle_add_us(yaw, 1.5707964f);
            }
        }
        {
            vu0_v4 s0;

            {
                vec_sub_ab(&s0, &H->unk_FF0, H->unk_FE0);
                vec_set_length_us(&s0, &s0, vec_length_us(&s0) + 0.17f);
                if (!Is_0055B4D8(H->state_type, 0xF) && !Is_0055B4D8(&H->state, 0x6F)
                    && !Is_0055B4D8(&H->state, 0x14)) {
                    d = angle_between_us(H->rotation.z, fast_atan2_us(H->unk_FF0 - H->position.x, H->unk_FF4 - H->position.y));
                    if (d > 1.5707964f) {
                        ok = 0;
                    }
                    wrench_line_shorten_mp(((u8 *)H), (f32 *)&s0);
                }
                vec_add_ab(&H->unk_FF0, H->unk_FE0, &s0);
            }
        }
        if (!Is_0055B4D8(&H->state, 0x2A) && !Is_0055B4D8(&H->state, 0x6F) && d < 1.2217305f
            && H->state_timer >= 11) {
            vu0_v4 s0, s1, s2, s3;
            f32 ang;

            {
                *(vu0_q *)&s0 = *(vu0_q *)&H->position;
                hero_raise_along_up(H, &s0, &s0, 0.5f);
                ang = fast_atan2_us(H->unk_FF0 - H->position.x, H->unk_FF4 - H->position.y);
                *(vu0_q *)&s1 = *(vu0_q *)&H->position;
                hero_raise_along_up(H, &s1, &s1, 0.5f);
                s2.x = fast_cos_us(ang) * 1.4f;
                s2.y = fast_sin_us(ang) * 1.4f;
                s2.z = 0.0f;
                wrench_line_shorten_mp(((u8 *)H), (f32 *)&s2);
                vec_add_ab(&s1, &s1, &s2);
                if (H->wrench_hit_latch == 0 && coll_line_us(&s0, &s1, 2, 0, 0) != 0 && collision_hit_material_us() != 0
                    && (coll_result_mp_us[0x18 / 4] == 0 || moby_is_class_1f6(coll_result_mp_us[0x18 / 4]) != 0)) {
                    H->wrench_hit_latch = 1;
                    moby_play_sound_mp(2, 0, m);
                    wrench_sparks_mp_us(m, H);
                    if (coll_result_mp_us[0x18 / 4] != 0) {
                        if (H->gravity_mode == 0) {
                            s3.x = fast_cos_us(yaw);
                            s3.y = fast_sin_us(yaw);
                            s3.z = 0.0f;
                        } else {
                            *(vu0_q *)&s3 = *(vu0_q *)&H->matrix_x;
                        }
                        damage_queue_add(coll_result_mp_us[0x18 / 4], m, 0x10001, &coll_result_mp_us[0x20 / 4], &s3, 1.0f);
                    }
                }
            }
        }
        if (Is_0055B4D8(&H->state, 0x14) && hero_anim_passed_frame_mp(H, 27.0f) != 0) {
            vu0_v4 s0, s1;

            {
                moby_play_sound_mp(2, 0, m);
                *(vu0_q *)&s1 = *(vu0_q *)&s0 = ((vu0_q *)H)[0xFF];
                hero_raise_along_up(H, &s0, &s0, 0.7f);
                hero_raise_along_up(H, &s1, &s1, -0.9f);
                if (coll_line_us(&s0, &s1, 2, 0, 0) != 0) {
                    wrench_sparks_mp_us(m, H);
                }
            }
        }
        if (!ok) {
            return;
        }
        {
            vu0_v4 s0, s1, s2, s3;
            f32 rad;
            f32 k;
            f32 dmg;

            dmg = Weap_0055B4D8(((u8 *)H), 10)->damage;
            k = 1.0f;
            if (IsB_0055B4D8(&H->state, 0x14)) {
                dmg = Weap_0055B4D8(((u8 *)H), 10)->damage2;
                k = 1.55f;
            }
            s3.x = fast_cos_us(yaw);
            s3.y = fast_sin_us(yaw);
            s3.z = 0.0f;
            damage_info_fill(&s0, m, 0x10001, dmg, &s3);
            set_vector_length_xy_us(&s0, &s0, k);
            s0.w = 5627.925f;
            ((u8 *)&s0)[0x19] = 1;
            ((u16 *)&s0)[0x1A / 2] = *(u16 *)&m->oclass;
            s0.z = 1.0f;
            ((u8 *)&s0)[0x18] = 0;
            if (H->gravity_mode != 0) {
                qzero(&s3);
                moby_add_local_offset(*(u8 **)&H->body_moby, &s3, 1.0f, 0.0f, 1.0f);
            }
            if (wrench_sweep_test(H->unk_FE0, &H->unk_FF0, H->unk_1000, H->unk_1010, *(u8 **)&H->body_moby, &s0, 5) != 0
                && coll_result_mp_us[0x18 / 4] != 0 && wrench_hit_blocked() == 0 && H->wrench_hit_latch == 0) {
                if (coll_result_mp_us[0x18 / 4] == 0 || (struct Moby *)*(u8 **)&coll_result_mp_us[0x18 / 4]->pclass == 0
                    || ((u8 *)((struct Moby *)*(u8 **)&coll_result_mp_us[0x18 / 4]->pclass))[0x46] != 0x14) {
                    H->wrench_hit_latch = 1;
                    moby_play_sound_mp(wrench_hit_sound(), 0, m);
                    wrench_sparks_mp_us(m, H);
                }
            }
            {
                vu0_v4 s4, s5;

                vec_sub_ab(&s5, &H->unk_FF0, H->unk_FE0);
                vec_set_length_us(&s5, &s5, vec_length_us(&s5) - 0.085f);
                vec_add_ab(&s4, &s5, H->unk_FE0);
                rad = 0.35f;
                if (Is_0055B4D8(H->state_type, 0xF)) {
                    rad = 0.7f;
                }
                if (Is_0055B4D8(&H->state, 0x14)) {
                    rad = 0.47f;
                }
                if (ball_damage_us(&s4, rad, 0, *(u8 **)&H->body_moby, &s0) != 0) {
                    if ((coll_query_moby_list_us[0] == 0 || *(u8 **)&coll_query_moby_list_us[0]->pclass == 0
                         || ((u8 *)((struct Moby *)*(u8 **)&coll_query_moby_list_us[0]->pclass))[0x46] != 0x12)
                        && wrench_hit_blocked() == 0 && H->wrench_hit_latch == 0) {
                        H->wrench_hit_latch = 1;
                        moby_play_sound_mp(wrench_hit_sound(), 0, m);
                        wrench_sparks_mp_us(m, H);
                    }
                }
            }
        }
        break;
    }
    case 10:
    case 11: {
        vu0_v4 s0, s1;
        s32 reached;
        s32 close;
        s32 hit;
        f32 dist;
        f32 k;

        update_moby_transform_history(H->item_trail, 0);
        *(u8 **)&m->parent = *(u8 **)&H->body_moby;
        H->unk_46C = 2;
        if (m->state == 10) {
            s32 id = H->unk_2404;
            MpWrenchSoundSlot *e;
            if (id == -1 || (e = &mp_sound_state_us[id], *(u8 **)&e->b[0xDC] != *(u8 **)&H->body_moby) || e->b[0xD0] == 0) {
                H->unk_2404 = moby_play_sound_mp(0xB, 4, *(u8 **)&H->body_moby);
            }
        }
        moby_rotate_angles(m, 0.0f, 0.0f, 0.40724349f);
        if (H->wrench_hit_latch != 0 && timer_tick_us(&pv->loop_sound) != 0) {
            H->wrench_hit_latch = 0;
        }
        if (H->gravity_mode == 0) {
            f32 g = raycast_down_height_us(&*(vu0_q *)&m->position, 0, 0, 0.5f);
            f32 y = m->position.z;
            if (y - g < 0.8f) {
                g += 0.55f;
                if (y < g) {
                    approach_float_us(&m->position.z, g, 0.0666666701f);
                } else {
                    approach_float_us(&m->position.z, g, 0.0166666675f);
                }
            }
        }
        *(vu0_q *)&s0 = *(vu0_q *)&m->position;
        if (m->state == 10) {
            *(vu0_q *)&s1 = *(vu0_q *)&H->unk_180;
            vec_scale_us(&s1, &s1, 0.98f);
            vec_add_ba(&*(vu0_q *)&m->position, &*(vu0_q *)&m->position, &s1);
            vec_set_length_us(&s1, &*(vu0_q *)&pv->prev_key, *(f32 *)&pv->anim_flags);
            vec_add_ab(&*(vu0_q *)&m->position, &*(vu0_q *)&m->position, &s1);
            *(f32 *)&pv->update += 0.000787037017f;
            approach_float_us(&*(f32 *)&pv->anim_flags, 0.0f, *(f32 *)&pv->update);
            if (*(f32 *)&pv->anim_flags == 0.0f) {
                m->state = 11;
            }
            close = 0;
            if (Is_0055B4D8(&H->state, 0x31) || Is_0055B4D8(&H->state, 0x64)
                || Is_0055B4D8(&H->state, 0x66)) {
                close = 1;
            }
            if (close) {
                m->state = 11;
            }
        } else {
            reached = 0;
            *(vu0_q *)&s1 = *(vu0_q *)&H->unk_180;
            vec_scale_us(&s1, &s1, 0.98f);
            vec_add_ba(&*(vu0_q *)&m->position, &*(vu0_q *)&m->position, &s1);
            func_L01_003477F0_0055AA60(m);
            vec_sub_ab(&s1, H->unk_430, &*(vu0_q *)&m->position);
            *(f32 *)&pv->update += 0.000250000012f;
            *(f32 *)&pv->anim_flags += *(f32 *)&pv->update;
            dist = vec_length_us(&s1);
            if (dist / *(f32 *)&pv->anim_flags < 5.0f && m->cur_seq != 1) {
                moby_anim_blend_us(m, 1, 0, 5);
            }
            if (dist <= *(f32 *)&pv->anim_flags) {
                *(f32 *)&pv->anim_flags = dist;
                reached = 1;
            }
            vec_set_length_us(&s1, &s1, *(f32 *)&pv->anim_flags);
            vec_add_ab(&*(vu0_q *)&m->position, &*(vu0_q *)&m->position, &s1);
            if (dist / *(f32 *)&pv->anim_flags < 4.0f && H->anim_loop_frame != -1) {
                s32 id;
                MpWrenchSoundSlot *e;
                hero_anim_exit_loop_mp_us(H, 2);
                H->queued_anim_frame = 0xD;
                id = H->unk_2404;
                if (id != -1 && (e = &mp_sound_state_us[id], *(u8 **)&e->b[0xDC] == *(u8 **)&H->body_moby) && e->b[0xD0] != 0) {
                    sound_stop_mp(id);
                }
                H->unk_2404 = -1;
            }
            close = 0;
            if (Is_0055B4D8(&H->state, 0x31) || Is_0055B4D8(&H->state, 0x64)
                || Is_0055B4D8(&H->state, 0x66) || dist > 32.0f) {
                close = 1;
            }
            if (reached || close) {
                s32 id;
                MpWrenchSoundSlot *e;
                if (!close) {
                    hero_play_sound_mp(H, 5, 0);
                }
                id = H->unk_2404;
                if (id != -1 && (e = &mp_sound_state_us[id], *(u8 **)&e->b[0xDC] == *(u8 **)&H->body_moby) && e->b[0xD0] != 0) {
                    sound_stop_mp(id);
                }
                H->unk_2404 = -1;
                clear_moby_transform_history(H->item_trail);
                H->unk_46A = 0;
                m->state = 0;
            }
        }
        hit = 0;
        if (coll_line_us(&s0, &*(vu0_q *)&m->position, 2, 0, 0) != 0 && collision_hit_material_us() != 0) {
            if (coll_result_mp_us[0x18 / 4] == 0 || moby_is_class_type_9_mp(coll_result_mp_us[0x18 / 4]) == 0) {
                hit = ((s32 *)coll_result_mp_us)[0x1C / 4] != 0;
            }
        }
        if (hit || ((s16 *)pv)[0x3B] != 0) {
            ((s16 *)pv)[0x3B] = 0;
            if (H->wrench_hit_latch == 0) {
                *(s32 *)&pv->loop_sound = 0x1E;
                H->wrench_hit_latch = 1;
                moby_play_sound_mp(2, 0, m);
            }
            if (m->state == 10) {
                wrench_sparks_mp_us(m, H);
                *(f32 *)&pv->anim_flags *= 0.5f;
                m->state = 11;
            }
        }
        k = 1.2f;
        if (m->state == 11) {
            k = -0.37f;
        }
        {
            vu0_v4 s2, s3, s4, s5, s6, s7;

            vec_set_length_us(&s4, &*(vu0_q *)&pv->prev_key, k);
            damage_info_fill(&s1, m, 0x10001, Weap_0055B4D8(((u8 *)H), 10)->damage, &s4);
            s1.z = 1.0f;
            if (H->gravity_mode != 0) {
                qzero(&s1);
                moby_add_local_offset(*(u8 **)&H->body_moby, &s1, k, 0.0f, 1.0f);
            }
            ((u8 *)&s1)[0x19] = 1;
            s1.w = 5627.925f;
            ((u8 *)&s1)[0x18] = 0;
            ((u16 *)&s1)[0x1A / 2] = *(u16 *)&H->wrench_throw_flip + 1;
            moby_point_position_us(m, 1, &s5);
            if (ball_damage_us(&s5, 0.4f, 0, *(u8 **)&H->body_moby, &s1) != 0
                || (moby_point_position_us(m, 0, &s5), ball_damage_us(&s5, 0.4f, 0, *(u8 **)&H->body_moby, &s1) != 0)) {
                if (H->wrench_hit_latch == 0 && coll_result_mp_us[0x18 / 4] != 0
                    && (*(u8 **)&coll_result_mp_us[0x18 / 4]->pclass == 0 || ((u8 *)((struct Moby *)*(u8 **)&coll_result_mp_us[0x18 / 4]->pclass))[0x46] != 0x14)) {
                    struct Moby *q = moby_damage_record_us(coll_result_mp_us[0x18 / 4]);
                    if (q == 0 || *(s16 *)&q->position.w == 0 || (struct Moby *)*(u8 **)&q->position.z != m) {
                        *(vu0_q *)&s7 = *(vu0_q *)&coll_result_mp_us[0x18 / 4]->position.x;
                        math_lerp_vec4_us(&s6, &s5, &s7, 0.5f);
                        wrench_spark_burst_mp_us(&s6, 5);
                        *(s32 *)&pv->loop_sound = 0x1E;
                        H->wrench_hit_latch = 1;
                        moby_play_sound_mp(wrench_hit_sound(), 0, m);
                    }
                }
            }
        }
        break;
    }
    }
}
/* localdecomp:end func_L39_0055AA60 */
