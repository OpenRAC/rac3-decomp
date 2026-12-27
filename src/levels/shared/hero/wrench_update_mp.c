#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_0025f740.h"
#include "structs/hero.h"
#include "structs/globals_weapons.h"
#include "structs/hero_types.h"
#include "structs/mp_hero.h"
#include "structs/moby.h"

/* declared by functions of L39_0055B418.c, which this file was cut from */
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern f32 vec_length(void *);
extern void vec_set_length(void *, void *, f32);

/* localdecomp:start func_L39_0055B4D8 */
#include "vu0.h"

extern u8 hero_value_decode_table[];
extern struct HeroAttackRow hero_attack_table[];
extern struct Moby *coll_result[];
extern struct Moby *coll_query_moby_list[];
extern struct MpWeaponTable mp_weapon_table[];
extern MpWrenchSoundSlot mp_sound_block[];
extern s32 D_001D4BC0_sda;

extern u8 *guber_find(s32);
extern void moby_remove(void *);
extern void reticle_marker_add(s32, void *, u32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern void wrench_swing_trail_draw_mp(void);
extern void draw_callback_add(void *, void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_anim_cut(void *, s32, s32);
extern void wrench_sync_anim_mp(u8 *);
extern void moby_point_position(void *, s32, void *);
extern f32 angle_add(f32, f32);
extern void hero_raise_along_up(void *, void *, void *, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 coll_line(void *, void *, s32, s32, s32);
extern s32 collision_hit_material(void);
extern s32 moby_is_class_1f6(void *);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern void wrench_sparks_mp(void *, void *);
extern void damage_queue_add(void *, void *, s32, void *, void *, f32);
extern s32 hero_anim_passed_frame_mp(void *, f32);
extern s32 hero_weapon_upgraded_mp(u8 *, s32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void set_vector_length_xy(void *, void *, f32);
extern void moby_add_local_offset(void *, void *, f32, f32, f32);
extern s32 wrench_sweep_test(void *, void *, void *, void *, void *, void *, s32);
extern s32 wrench_hit_blocked(void);
extern s32 wrench_hit_sound(void);
extern s32 ball_damage(void *, f32, s32, void *, void *);
extern void update_moby_transform_history(void *, s32);
extern void moby_rotate_angles(void *, f32, f32, f32);
extern s32 timer_tick(void *);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern f32 approach_float(f32 *, f32, f32);
extern void vec_scale(void *, void *, f32);
/* level 39 calls func_L01_00348160's place; other levels call another copy of that empty function */
extern void func_L01_00348160_0055B4D8(void *);
extern void hero_anim_exit_loop_mp(void *, s32);
extern void sound_stop_mp(s32);
extern void hero_play_sound_mp(void *, s32, s32);
extern void clear_moby_transform_history(void *);
extern s32 moby_is_class_type_9_mp(void *);
extern struct Moby *moby_damage_record(void *);
extern void math_lerp_vec4(void *, void *, void *, f32);
extern void wrench_spark_burst_mp(void *, s32);

/* the hero state's decoder (as `wrench_sync_anim_mp` writes it) */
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
            *b++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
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
            *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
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

/* Returns 1 when the protected byte behind the handle decodes to v (key read once). */
static __inline__ s32 IsB_0055B4D8(u8 *p, u32 v) {
    return Eq_0055B4D8(DecB_0055B4D8(p), v);
}

/* Returns 1 when the protected byte behind the handle decodes to v. */
static __inline__ s32 Is_0055B4D8(u8 *p, u32 v) {
    return Eq_0055B4D8(Dec_0055B4D8(p), v);
}

/* the weapon table entry of gadget id (its upgraded row when `hero_weapon_upgraded_mp` says so) */
static __inline__ struct MpWeaponTable *Weap_0055B4D8(u8 *h, s32 id) {
    if (hero_weapon_upgraded_mp(h, id) != 0) {
        return &mp_weapon_table[mp_weapon_table[id].mp_weapon_index2];
    }
    return &mp_weapon_table[id];
}

/* Per-frame update of the multiplayer wrench. In the hand it picks its animation, traces the
   swing and combo hits, sparks and damages what it meets; thrown (state 10) it flies out slowing
   down, then returns to the hero (state 11) until it is caught or recalled. */
void wrench_update_mp(struct Moby *wrench) {
    struct MpHero *ratchet;
    struct Moby *vars;
    s32 st;

    ratchet = (struct MpHero *)guber_find(*(s32 *)&wrench->guber);
    if (ratchet == 0) {
        moby_remove(wrench);
        return;
    }
    vars = (struct Moby *)*(u8 **)&wrench->pvar;
    ratchet->unk_46C = 0;
    if (ratchet->unk_474 == 3) {
        return;
    }
    st = wrench->state;
    switch (st) {
    case 0: {
        s32 can_hit;
        s32 swing_start;
        f32 yaw;
        f32 aim_diff;
        struct HeroAttackRow *weapon_row;

        *(u8 **)&wrench->parent = *(u8 **)&ratchet->body_moby;
        st = Dec_0055B4D8(&ratchet->state);
        if (Eq_0055B4D8(st, 1) || Is_0055B4D8(&ratchet->state, 0x1D)) {
            if (((struct Moby *)*(u8 **)&ratchet->body_moby)->mode_flags & 1) {
                if (ratchet->is_local != 0) {
                    reticle_marker_add(ratchet->local_player, wrench, 0xFF917267, 0, 0x25, -1, 4, 1.0f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
                }
            }
        }
        if (vars != 0 && vars->height_min != 0.0f) {
            draw_callback_add(wrench_swing_trail_draw_mp, wrench);
        }
        if (D_001D4BC0_sda == 0) {
            wrench->mode_flags &= ~0x10;
        } else {
            *(u32 *)&wrench->glow_color = 0x80909090;
            wrench->mode_flags |= 0x10;
        }
        st = wrench->cur_seq;
        switch ((u8)st) {
        case 0:
            break;
        case 0xE:
            if (wrench->anim_flags & 2) {
                moby_anim_blend(wrench, 1, 0, 4);
            }
            return;
        default:
            if (ratchet->unk_1A10 != 0) {
                if ((u8)(st - 0xF) >= 2) {
                    moby_anim_blend(wrench, 0xF, 0, 3);
                } else if ((wrench->anim_flags & 2) && (u8)st == 0xF) {
                    moby_anim_blend(wrench, 0x10, 0, 4);
                }
                return;
            }
            if ((u8)(st - 0xF) < 2) {
                moby_anim_blend(wrench, 0xE, 0, 2);
                return;
            }
            break;
        }
        if ((wrench->anim_flags & 2) && !Is_0055B4D8(&ratchet->state, 0x37)
            && !Is_0055B4D8(ratchet->state_type, 0x22) && wrench->cur_seq != 1) {
            moby_anim_blend(wrench, 1, 0, 4);
        }
        if (wrench->prev_seq == 6) {
            moby_anim_cut(wrench, 1, 0);
        }
        wrench_sync_anim_mp((u8 *)wrench);
        if (!Is_0055B4D8(&ratchet->state, 0x13) && !Is_0055B4D8(&ratchet->state, 0x20)
            && !Is_0055B4D8(&ratchet->state, 0x2A) && !Is_0055B4D8(&ratchet->state, 0x6F)
            && !Is_0055B4D8(&ratchet->state, 0x14)) {
            if (wrench->cur_seq >= 3) {
                if (wrench->cur_seq < 6) {
                    moby_anim_blend(wrench, 1, 0, 3);
                }
            }
        }
        {
            struct Moby *o = (struct Moby *)*(u8 **)&ratchet->body_moby;
            if (o->cur_seq != o->prev_seq || o->cur_key - o->prev_key >= 3) {
                ((u16 *)vars)[0x3A]++;
            }
        }
        wrench->anim_speed = ratchet->anim_speed;
        weapon_row = &hero_attack_table[ratchet->attack_record];
        if (!IsB_0055B4D8(ratchet->state_type, 6) && !Is_0055B4D8(&ratchet->state, 0x2A)) {
            return;
        }
        can_hit = 1;
        if (ratchet->anim_changing != 0 || ratchet->anim_frame < (f32)weapon_row->hit_from
            || (f32)weapon_row->hit_to < ratchet->anim_frame) {
            can_hit = 0;
        }
        swing_start = 0;
        if (*(s16 *)&vars->bangles != *(s16 *)&vars->height_max) {
            u8 a = ((struct Moby *)*(u8 **)&ratchet->body_moby)->prev_seq;
            if (a == ((struct Moby *)*(u8 **)&ratchet->body_moby)->cur_seq) {
                if (a == 0x17) {
                    s32 x = 0.0f <= ratchet->anim_frame;
                    swing_start = x;
                } else if (a == 0x18) {
                    s32 x = 0.0f <= ratchet->anim_frame;
                    swing_start = x;
                } else if (a == 0x19) {
                    s32 x = 12.0f <= ratchet->anim_frame;
                    swing_start = x;
                } else if (a == 0x27) {
                    s32 x = 23.0f <= ratchet->anim_frame;
                    swing_start = x;
                }
            }
        }
        if (swing_start) {
            vars->height_min = 1.0f;
            *(s16 *)&vars->bangles = *(s16 *)&vars->height_max;
        }
        aim_diff = 0.0f;
        ((vu0_q *)ratchet)[0x101] = ((vu0_q *)ratchet)[0xFF];
        ((vu0_q *)ratchet)[0x100] = ((vu0_q *)ratchet)[0xFE];
        yaw = ratchet->rotation.z;
        moby_point_position(wrench, 1, &ratchet->unk_FF0);
        moby_point_position(*(u8 **)&ratchet->body_moby, 0, ratchet->unk_FE0);
        if (Is_0055B4D8(&ratchet->state, 0x13) || Is_0055B4D8(&ratchet->state, 0x6F)
            || Is_0055B4D8(&ratchet->state, 0x2A)) {
            yaw = fast_atan2(ratchet->unk_FF0 - ratchet->position.x, ratchet->unk_FF4 - ratchet->position.y);
            if (hero_attack_table[ratchet->attack_record].step == 1) {
                yaw = angle_add(yaw, -1.5707964f);
            } else {
                yaw = angle_add(yaw, 1.5707964f);
            }
        }
        {
            vu0_v4 s0;

            {
                vec_sub_ab(&s0, &ratchet->unk_FF0, ratchet->unk_FE0);
                vec_set_length(&s0, &s0, vec_length(&s0) + 0.17f);
                if (!Is_0055B4D8(ratchet->state_type, 0xF) && !Is_0055B4D8(&ratchet->state, 0x6F)
                    && !Is_0055B4D8(&ratchet->state, 0x14)) {
                    aim_diff = angle_between(ratchet->rotation.z, fast_atan2(ratchet->unk_FF0 - ratchet->position.x, ratchet->unk_FF4 - ratchet->position.y));
                    if (aim_diff > 1.5707964f) {
                        can_hit = 0;
                    }
                    wrench_line_shorten_mp(((u8 *)ratchet), (f32 *)&s0);
                }
                vec_add_ab(&ratchet->unk_FF0, ratchet->unk_FE0, &s0);
            }
        }
        if (!Is_0055B4D8(&ratchet->state, 0x2A) && !Is_0055B4D8(&ratchet->state, 0x6F) && aim_diff < 1.2217305f
            && ratchet->state_timer >= 9) {
            vu0_v4 s0, s1, s2, s3;
            f32 ang;

            {
                *(vu0_q *)&s0 = *(vu0_q *)&ratchet->position;
                hero_raise_along_up(ratchet, &s0, &s0, 0.5f);
                ang = fast_atan2(ratchet->unk_FF0 - ratchet->position.x, ratchet->unk_FF4 - ratchet->position.y);
                *(vu0_q *)&s1 = *(vu0_q *)&ratchet->position;
                hero_raise_along_up(ratchet, &s1, &s1, 0.5f);
                s2.x = fast_cos(ang) * 1.4f;
                s2.y = fast_sin(ang) * 1.4f;
                s2.z = 0.0f;
                wrench_line_shorten_mp(((u8 *)ratchet), (f32 *)&s2);
                vec_add_ab(&s1, &s1, &s2);
                if (ratchet->wrench_hit_latch == 0 && coll_line(&s0, &s1, 2, 0, 0) != 0 && collision_hit_material() != 0
                    && (coll_result[0x18 / 4] == 0 || moby_is_class_1f6(coll_result[0x18 / 4]) != 0)) {
                    ratchet->wrench_hit_latch = 1;
                    moby_play_sound_mp(2, 0, wrench);
                    wrench_sparks_mp(wrench, ratchet);
                    if (coll_result[0x18 / 4] != 0) {
                        if (ratchet->gravity_mode == 0) {
                            s3.x = fast_cos(yaw);
                            s3.y = fast_sin(yaw);
                            s3.z = 0.0f;
                        } else {
                            *(vu0_q *)&s3 = *(vu0_q *)&ratchet->matrix_x;
                        }
                        damage_queue_add(coll_result[0x18 / 4], wrench, 0x10001, &coll_result[0x20 / 4], &s3, 1.0f);
                    }
                }
            }
        }
        if (Is_0055B4D8(&ratchet->state, 0x14) && hero_anim_passed_frame_mp(ratchet, 27.0f) != 0) {
            vu0_v4 s0, s1;

            {
                moby_play_sound_mp(2, 0, wrench);
                *(vu0_q *)&s1 = *(vu0_q *)&s0 = ((vu0_q *)ratchet)[0xFF];
                hero_raise_along_up(ratchet, &s0, &s0, 0.7f);
                hero_raise_along_up(ratchet, &s1, &s1, -0.9f);
                if (coll_line(&s0, &s1, 2, 0, 0) != 0) {
                    wrench_sparks_mp(wrench, ratchet);
                }
            }
        }
        if (!can_hit) {
            return;
        }
        {
            vu0_v4 s0, s1, s2, s3;
            f32 radius;
            f32 push_scale;
            f32 damage;

            damage = Weap_0055B4D8(((u8 *)ratchet), 10)->damage;
            push_scale = 1.0f;
            if (IsB_0055B4D8(&ratchet->state, 0x14)) {
                damage = Weap_0055B4D8(((u8 *)ratchet), 10)->damage2;
                push_scale = 1.55f;
            }
            s3.x = fast_cos(yaw);
            s3.y = fast_sin(yaw);
            s3.z = 0.0f;
            damage_info_fill(&s0, wrench, 0x10001, damage, &s3);
            set_vector_length_xy(&s0, &s0, push_scale);
            s0.w = 5627.925f;
            ((u8 *)&s0)[0x19] = 1;
            ((u16 *)&s0)[0x1A / 2] = *(u16 *)&wrench->oclass;
            s0.z = 1.0f;
            ((u8 *)&s0)[0x18] = 0;
            if (ratchet->gravity_mode != 0) {
                qzero(&s3);
                moby_add_local_offset(*(u8 **)&ratchet->body_moby, &s3, 1.0f, 0.0f, 1.0f);
            }
            if (wrench_sweep_test(ratchet->unk_FE0, &ratchet->unk_FF0, ratchet->unk_1000, ratchet->unk_1010, *(u8 **)&ratchet->body_moby, &s0, 5) != 0
                && coll_result[0x18 / 4] != 0 && wrench_hit_blocked() == 0 && ratchet->wrench_hit_latch == 0) {
                if (coll_result[0x18 / 4] == 0 || (struct Moby *)*(u8 **)&coll_result[0x18 / 4]->pclass == 0
                    || ((u8 *)((struct Moby *)*(u8 **)&coll_result[0x18 / 4]->pclass))[0x46] != 0x14) {
                    ratchet->wrench_hit_latch = 1;
                    moby_play_sound_mp(wrench_hit_sound(), 0, wrench);
                    wrench_sparks_mp(wrench, ratchet);
                }
            }
            {
                vu0_v4 s4, s5;

                vec_sub_ab(&s5, &ratchet->unk_FF0, ratchet->unk_FE0);
                vec_set_length(&s5, &s5, vec_length(&s5) - 0.085f);
                vec_add_ab(&s4, &s5, ratchet->unk_FE0);
                radius = 0.35f;
                if (Is_0055B4D8(ratchet->state_type, 0xF)) {
                    radius = 0.7f;
                }
                if (Is_0055B4D8(&ratchet->state, 0x14)) {
                    radius = 0.47f;
                }
                if (ball_damage(&s4, radius, 0, *(u8 **)&ratchet->body_moby, &s0) != 0) {
                    if ((coll_query_moby_list[0] == 0 || *(u8 **)&coll_query_moby_list[0]->pclass == 0
                         || ((u8 *)((struct Moby *)*(u8 **)&coll_query_moby_list[0]->pclass))[0x46] != 0x12)
                        && wrench_hit_blocked() == 0 && ratchet->wrench_hit_latch == 0) {
                        ratchet->wrench_hit_latch = 1;
                        moby_play_sound_mp(wrench_hit_sound(), 0, wrench);
                        wrench_sparks_mp(wrench, ratchet);
                    }
                }
            }
        }
        break;
    }
    /* States 10 and 11 are the thrown wrench: flying out, then coming back. */
    case 10:
    case 11: {
        vu0_v4 s0, s1;
        s32 caught;
        s32 recall;
        s32 swing_start;
        f32 dist;
        f32 push_scale;

        update_moby_transform_history(ratchet->item_trail, 0);
        *(u8 **)&wrench->parent = *(u8 **)&ratchet->body_moby;
        ratchet->unk_46C = 2;
        if (wrench->state == 10) {
            s32 id = ratchet->unk_2404;
            MpWrenchSoundSlot *e;
            if (id == -1 || (e = &mp_sound_block[id], *(u8 **)&e->b[0xDC] != *(u8 **)&ratchet->body_moby) || e->b[0xD0] == 0) {
                ratchet->unk_2404 = moby_play_sound_mp(0xB, 4, *(u8 **)&ratchet->body_moby);
            }
        }
        moby_rotate_angles(wrench, 0.0f, 0.0f, 0.48869219f);
        if (ratchet->wrench_hit_latch != 0 && timer_tick(&vars->loop_sound) != 0) {
            ratchet->wrench_hit_latch = 0;
        }
        if (ratchet->gravity_mode == 0) {
            f32 g = raycast_down_height_front(&*(vu0_q *)&wrench->position, 0, 0, 0.5f);
            f32 y = wrench->position.z;
            if (y - g < 0.8f) {
                g += 0.55f;
                if (y < g) {
                    approach_float(&wrench->position.z, g, 0.080000006f);
                } else {
                    approach_float(&wrench->position.z, g, 0.020000001f);
                }
            }
        }
        *(vu0_q *)&s0 = *(vu0_q *)&wrench->position;
        if (wrench->state == 10) {
            *(vu0_q *)&s1 = *(vu0_q *)&ratchet->unk_180;
            vec_scale(&s1, &s1, 0.98f);
            vec_add_ba(&*(vu0_q *)&wrench->position, &*(vu0_q *)&wrench->position, &s1);
            vec_set_length(&s1, &*(vu0_q *)&vars->prev_key, *(f32 *)&vars->anim_flags);
            vec_add_ab(&*(vu0_q *)&wrench->position, &*(vu0_q *)&wrench->position, &s1);
            *(f32 *)&vars->update += 0.00136f;
            approach_float(&*(f32 *)&vars->anim_flags, 0.0f, *(f32 *)&vars->update);
            if (*(f32 *)&vars->anim_flags == 0.0f) {
                wrench->state = 11;
            }
            recall = 0;
            if (Is_0055B4D8(&ratchet->state, 0x31) || Is_0055B4D8(&ratchet->state, 0x64)
                || Is_0055B4D8(&ratchet->state, 0x66)) {
                recall = 1;
            }
            if (recall) {
                wrench->state = 11;
            }
        } else {
            caught = 0;
            *(vu0_q *)&s1 = *(vu0_q *)&ratchet->unk_180;
            vec_scale(&s1, &s1, 0.98f);
            vec_add_ba(&*(vu0_q *)&wrench->position, &*(vu0_q *)&wrench->position, &s1);
            func_L01_00348160_0055B4D8(wrench);
            vec_sub_ab(&s1, ratchet->unk_430, &*(vu0_q *)&wrench->position);
            *(f32 *)&vars->update += 0.00036f;
            *(f32 *)&vars->anim_flags += *(f32 *)&vars->update;
            dist = vec_length(&s1);
            if (dist / *(f32 *)&vars->anim_flags < 4.0f && wrench->cur_seq != 1) {
                moby_anim_blend(wrench, 1, 0, 4);
            }
            if (dist <= *(f32 *)&vars->anim_flags) {
                *(f32 *)&vars->anim_flags = dist;
                caught = 1;
            }
            vec_set_length(&s1, &s1, *(f32 *)&vars->anim_flags);
            vec_add_ab(&*(vu0_q *)&wrench->position, &*(vu0_q *)&wrench->position, &s1);
            if (dist / *(f32 *)&vars->anim_flags < 3.0f && ratchet->anim_loop_frame != -1) {
                s32 id;
                MpWrenchSoundSlot *e;
                hero_anim_exit_loop_mp(ratchet, 2);
                ratchet->queued_anim_frame = 0xD;
                id = ratchet->unk_2404;
                if (id != -1 && (e = &mp_sound_block[id], *(u8 **)&e->b[0xDC] == *(u8 **)&ratchet->body_moby) && e->b[0xD0] != 0) {
                    sound_stop_mp(id);
                }
                ratchet->unk_2404 = -1;
            }
            recall = 0;
            if (Is_0055B4D8(&ratchet->state, 0x31) || Is_0055B4D8(&ratchet->state, 0x64)
                || Is_0055B4D8(&ratchet->state, 0x66) || dist > 32.0f) {
                recall = 1;
            }
            if (caught || recall) {
                s32 id;
                MpWrenchSoundSlot *e;
                if (!recall) {
                    hero_play_sound_mp(ratchet, 5, 0);
                }
                id = ratchet->unk_2404;
                if (id != -1 && (e = &mp_sound_block[id], *(u8 **)&e->b[0xDC] == *(u8 **)&ratchet->body_moby) && e->b[0xD0] != 0) {
                    sound_stop_mp(id);
                }
                ratchet->unk_2404 = -1;
                clear_moby_transform_history(ratchet->item_trail);
                ratchet->unk_46A = 0;
                wrench->state = 0;
            }
        }
        swing_start = 0;
        if (coll_line(&s0, &*(vu0_q *)&wrench->position, 2, 0, 0) != 0 && collision_hit_material() != 0) {
            if (coll_result[0x18 / 4] == 0 || moby_is_class_type_9_mp(coll_result[0x18 / 4]) == 0) {
                swing_start = ((s32 *)coll_result)[0x1C / 4] != 0;
            }
        }
        if (swing_start || ((s16 *)vars)[0x3B] != 0) {
            ((s16 *)vars)[0x3B] = 0;
            if (ratchet->wrench_hit_latch == 0) {
                *(s32 *)&vars->loop_sound = 0x19;
                ratchet->wrench_hit_latch = 1;
                moby_play_sound_mp(2, 0, wrench);
            }
            if (wrench->state == 10) {
                wrench_sparks_mp(wrench, ratchet);
                *(f32 *)&vars->anim_flags *= 0.5f;
                wrench->state = 11;
            }
        }
        push_scale = 1.2f;
        if (wrench->state == 11) {
            push_scale = -0.37f;
        }
        {
            vu0_v4 s2, s3, s4, s5, s6, s7;

            vec_set_length(&s4, &*(vu0_q *)&vars->prev_key, push_scale);
            damage_info_fill(&s1, wrench, 0x10001, Weap_0055B4D8(((u8 *)ratchet), 10)->damage, &s4);
            s1.z = 1.0f;
            if (ratchet->gravity_mode != 0) {
                qzero(&s1);
                moby_add_local_offset(*(u8 **)&ratchet->body_moby, &s1, push_scale, 0.0f, 1.0f);
            }
            ((u8 *)&s1)[0x19] = 1;
            s1.w = 5627.925f;
            ((u8 *)&s1)[0x18] = 0;
            ((u16 *)&s1)[0x1A / 2] = *(u16 *)&ratchet->wrench_throw_flip + 1;
            moby_point_position(wrench, 1, &s5);
            if (ball_damage(&s5, 0.4f, 0, *(u8 **)&ratchet->body_moby, &s1) != 0
                || (moby_point_position(wrench, 0, &s5), ball_damage(&s5, 0.4f, 0, *(u8 **)&ratchet->body_moby, &s1) != 0)) {
                if (ratchet->wrench_hit_latch == 0 && coll_result[0x18 / 4] != 0
                    && (*(u8 **)&coll_result[0x18 / 4]->pclass == 0 || ((u8 *)((struct Moby *)*(u8 **)&coll_result[0x18 / 4]->pclass))[0x46] != 0x14)) {
                    struct Moby *q = moby_damage_record(coll_result[0x18 / 4]);
                    if (q == 0 || *(s16 *)&q->position.w == 0 || (struct Moby *)*(u8 **)&q->position.z != wrench) {
                        *(vu0_q *)&s7 = *(vu0_q *)&coll_result[0x18 / 4]->position.x;
                        math_lerp_vec4(&s6, &s5, &s7, 0.5f);
                        wrench_spark_burst_mp(&s6, 5);
                        *(s32 *)&vars->loop_sound = 0x19;
                        ratchet->wrench_hit_latch = 1;
                        moby_play_sound_mp(wrench_hit_sound(), 0, wrench);
                    }
                }
            }
        }
        break;
    }
    }
}
/* localdecomp:end func_L39_0055B4D8 */
