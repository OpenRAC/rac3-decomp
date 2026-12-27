#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_0025f740.h"
#include "names/variants/levels/shared/weapons/rocket_spawn_mp.h"
#include "structs/shared_weapons_records.h"
#include "structs/globals_weapons.h"
#include "structs/weapons_types.h"
#include "structs/globals_network.h"
#include "structs/globals_gameplay.h"
#include "structs/enemy.h"
#include "structs/moby.h"

/* declared by functions of L39_0054A250.c, which this file was cut from */
extern struct DamageRecord *moby_damage_record(void *);
extern s32 hero_weapon_upgraded_mp(void *, s32);
extern u8 hero_value_decode_table[];
extern struct MpWeaponTable mp_weapon_table[];
extern s32 rocket_by_id_table_mp[][24];

/* localdecomp:start func_L39_0054AC10 */
#include "vu0.h"


extern struct Moby *moby_spawn(s32, s32);
extern struct RocketRecord *moby_get_guber(void *);
extern f32 vec_distance(void *, void *);
extern void vec_scale(vu0_q *, vu0_q *, f32);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void direction_clamped_to_cone(u8 *, f32 *, void *, f32, f32, f32);
extern f32 rand_range_mp(f32, f32);
extern f32 rand_range_signed_mp(f32, f32);
extern f32 rand_angle_mp(void);
extern void gravity_up_at_mp(void *, void *, s32);
extern f32 vec3_dot(void *, void *);
extern void player_moby_lists_coll_on(s32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void player_moby_lists_coll_off(void);
extern void annihilator_missile_tail_point(u8 *a0, u8 *a1);
extern void moby_update_bounds(void *);
extern void append_unique_moby_index(void *p, short *a, short n);
extern s32 gravity_slot_alloc(void *, void *, f32, f32, f32);
extern void dme_get_median_ping(u32 *, s32);

extern u32 rocket_trail_next_slot_mp __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B078, 4");

/* Returns row weapon_id of the multiplayer weapon table. */
static __inline__ MpRocketSpeedRow *Entry_0054AC10(s32 weapon_id) {
    return &((MpRocketSpeedRow *)mp_weapon_table)[weapon_id];
}
extern s32 non_flat_gravity_mp;
__asm__(".extern D_L39_002429BC, 16");
extern RocketHero *mp_player_objects_0054AC10[2] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024CE20_0054AC10, 16");
extern vu0_v4 coll_hit_point_mp;
extern u8 rocket_trail_history_mp[];
extern short rocket_moby_list_mp[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024C040, 16");

/* Whether the hero's state is not 0x92 and the word at +4 of his player info is set; decides
   whether he takes part in rocket ids and lag compensation. */
static __inline__ s32 Check_0054AC10(RocketHero *ratchet) {
    s16 result = 0;

    if (ratchet != 0) {
        u32 buf[2];
        u8 *b;
        u8 *p = &ratchet->chk;
        s32 x = 0;
        s32 i;
        long t;

        t = *p;
        if (t != 0) {
            s32 n = *p;
            s32 m = n + 1;
            s32 k = ((s32)p - n) & 7;
            b = (u8 *)buf;
            for (i = 0; i < 40; i += 5) {
                *b++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
            }
            buf[0] ^= (u32)p;
            buf[1] ^= buf[0];
            x = buf[1];
        }
        if ((x ^ 0x92) != 0) {
            RocketPlayerInfo *q = ratchet->info;
            if (q != 0) {
                if (q->unk_04 != 0) {
                    result++;
                }
            }
        }
    }
    return (u8)result;
}

/* Whether the hero belongs to this console. */
static __inline__ s32 Dead_0054AC10(RocketHero *ratchet) {
    return ratchet->is_local != 0;
}

/* Copies a quadword. */
static __inline__ void vcopy_0054AC10(void *out, void *in) {
    *(vu0_q *)out = *(vu0_q *)in;
}

/* Line test with the collision of the mobys listed for the player index in team turned on. */
static __inline__ s32 Los_0054AC10(void *from, void *to, u8 *ignore, s32 team) {
    s32 hit;

    player_moby_lists_coll_on(team);
    hit = coll_line(from, to, 0, ignore, 0);
    player_moby_lists_coll_off();
    return hit;
}

/* Spawns a homing rocket at pos aimed at target (or along the given direction), registers it
   under the owner's rocket id and returns it. Speed comes from the weapon table; it is reduced
   to compensate for a remote target's ping. */
RocketMoby *rocket_spawn_mp(struct Moby *launcher, vu0_v4 *pos, struct Moby *target, vu0_v4 aim_dir, RocketHero *ratchet, s32 rocket_id, f32 target_height, f32 lock_strength) {
    struct Moby *rocket;
    RocketVars *vars;
    RocketHero *target_hero;
    f32 speed;
    f32 turn_scale;
    MpRocketSpeedRow *weapon_row;
    s32 trail_slot;
    u8 *r0;
    u8 *r1;
    vu0_v4 *p30;
    u8 *r2;

    if (ratchet == 0) {
        return 0;
    }
    rocket = moby_spawn(0x108C, 0x80);
    if (rocket != 0) {
    rocket->update_dist = 0xFF;
    rocket->in_view = 1;
    rocket->state = 0;
    rocket->draw_dist = 0xFF;
    rocket->mode_flags |= 0x100;
    rocket->parent = launcher;
    vars = rocket->pvar;
    if (rocket_trail_next_slot_mp >= 0xC1) {
        rocket_trail_next_slot_mp = 0;
    }
    trail_slot = rocket_trail_next_slot_mp;
    vars->slot = trail_slot;
    rocket_trail_next_slot_mp = (s32)(trail_slot + 1) % 192;
    vars->owner = (u8 *)ratchet;
    rocket->guber = ratchet->collector_uid;
    if (hero_weapon_upgraded_mp((u8 *)ratchet, 4) != 0) {
        weapon_row = Entry_0054AC10(Entry_0054AC10(4)->weapon_id);
    } else {
        weapon_row = Entry_0054AC10(4);
    }
    speed = weapon_row->unk_24 * 0.020000001f;
    vars->team = -1;
    vars->unk_64 = -1;
    if (ratchet->is_local != 0) {
        rocket_id_unreserve_mp(rocket_id);
    }
    r0 = (u8 *)&rocket->matrix[0];
    r1 = (u8 *)&rocket->matrix[1];
    r2 = (u8 *)&rocket->matrix[2];
    p30 = &vars->unk_30;
    turn_scale = lock_strength * lock_strength;
    if (target != 0) {
        struct RocketRecord *r = moby_get_guber(target);

        target_hero = 0;
        if (r != 0 && (r->unk_03 & 0xF) == 0) {
            target_hero = (RocketHero *)r;
        }
        if (target_hero != 0) {
            if (Check_0054AC10(ratchet) && rocket_id != -1) {
                s32 team = ratchet->info->team;
                vars->unk_64 = rocket_id;
                vars->team = team;
                rocket_by_id_table_mp[team][rocket_id] = (s32)rocket;
            }
            if (target_hero->is_local == 0 && Check_0054AC10(target_hero)) {
                f32 d = vec_distance(&target_hero->pos, pos);

                if (d > 6.0f) {
                    u32 tmp = 0;
                    f32 r6;
                    f32 c;
                    f32 c2;
                    f32 lim;

                    dme_get_median_ping(&tmp, target_hero->info->team);
                    r6 = 6.0f / d;
                    tmp += (s32)((f32)(target_hero->info->unk_C38 * 4) * 20.0f);
                    c = r6 * 3.0f;
                    if (c > 3.0f) {
                        c = 3.0f;
                    }
                    c2 = ((f32)tmp * 50.0f / 1000.0f + c) / d;
                    if (c2 > 0.6f / speed) {
                        vars->unk_6F = 1;
                    }
                    lim = 0.65f / speed;
                    if (c2 > lim) {
                        c2 = lim;
                    }
                    speed = 1.0f / (1.0f / speed + c2);
                } else {
                    vars->unk_6F = 1;
                }
            } else if (Dead_0054AC10(target_hero)) {
                vars->unk_6D = 1;
            }
        }
    }
    rocket->position = *pos;
    {
        vu0_v4 v10;
        vu0_v4 v20;
        vu0_v4 v30;

        if (target != 0) {
            vec_scale((vu0_q *)&v20, (vu0_q *)&target->matrix[2], target_height);
            vec_add_ba(&v10, &target->position, &v20);
        } else {
            qzero(&v10);
        }
        if (target != 0) {
            vec_sub_ab(&rocket->matrix[0], &v10, &rocket->position);
            vec_set_length(r0, r0, 1.0f);
            vec3_cross(r1, r0, ratchet->body_moby + 0xE0);
            vec_set_length(r1, r1, 1.0f);
            vec3_cross(r2, r1, r0);
        } else {
            rocket->matrix[0] = aim_dir;
            if (ratchet->look_cam_mode != 0 && ratchet->wading == 0) {
                direction_clamped_to_cone((u8 *)ratchet, (f32 *)(r0), pos, 1.0f, 75.0f, 0.52359879f);
            }
            vec3_cross(r1, r0, &ratchet->unk_3A0);
            vec_set_length(r1, r1, 1.0f);
            vec3_cross(r2, r1, r0);
        }
    rocket->matrix[0].w = rocket->matrix[1].w = rocket->matrix[2].w = 0.0f;
    vars->turn_scale = turn_scale;
    vars->launcher = launcher;
    vars->unk_1C = rand_range_mp(2.0f, 5.0f);
    if (target != 0) {
        vars->unk_1C = 0.0f;
    }
    vars->unk_20 = rand_range_signed_mp(6.0f, 10.0f);
    vars->unk_18 = speed;
    vars->angle = rand_angle_mp();
    vars->target = target;
    vars->counter = 1;
    vars->unk_26 = 1;
    vars->unk_5C = 3.0f;
    if (ratchet->is_local != 0) {
        vars->unk_5C = 1.0f;
    }
    vcopy_0054AC10(&vars->unk_30, &rocket->matrix[0]);
    qzero(&vars->unk_40);
    if (non_flat_gravity_mp != 0) {
        f32 k;

        gravity_up_at_mp(&rocket->position, &v20, 1);
        k = vec3_dot(&v20, p30);
        vec_scale((vu0_q *)&v30, (vu0_q *)&v20, k);
        vec_sub_ab(&vars->unk_30, &vars->unk_30, &v30);
    }
    if (target != 0) {
        struct DamageRecord *r = moby_damage_record(target);

        if (r != 0) {
            r->target_flags |= 0x80;
            if (r->no_homing != 0) {
                vars->unk_26 = 0;
            }
        }
    }
    vars->timer = 95.0f / speed;
    if (target != 0) {
        vec_scale((vu0_q *)&v20, (vu0_q *)&target->matrix[2], target_height);
        vec_add_ab(&v20, &target->position, &v20);
        vars->x = v20.x;
        vars->y = v20.y;
        vars->z = v20.z;
        vars->target_height = target_height;
    }
    {
        RocketHero *s;
        u8 *w;
        s32 k;

        v20 = launcher->position;
        v20.z = pos->z;
        k = ratchet->player_index;
        s = mp_player_objects_0054AC10[k];
        w = ratchet->body_moby;
        k = -1;
        if (s != 0) {
            k = s->team;
        }
        if (Los_0054AC10(&v20, pos, w, k) != 0) {
            rocket->class_byte = 1;
            rocket->position = coll_hit_point_mp;
        }
    }
    annihilator_missile_tail_point((u8 *)rocket, rocket_trail_history_mp + vars->slot * 64);
    moby_update_bounds(rocket);
    append_unique_moby_index(rocket, rocket_moby_list_mp, 0x1F);
    rocket->scale *= 2.5f;
    vars->gravity = gravity_slot_alloc(rocket, 0, 1.0f, 1.0f, 1.0f);
    }
    }
    return rocket;
}
/* localdecomp:end func_L39_0054AC10 */

/* localdecomp:start func_L39_0054B4B8 */


/* Returns row weapon_id of the multiplayer weapon table. */
static __inline__ MpRocketDamageRow *Entry_0054B4B8(s32 weapon_id) {
    return &((MpRocketDamageRow *)mp_weapon_table)[weapon_id];
}

extern RocketHero *mp_player_objects[] __attribute__((section(".sdata")));
/*
 * The rocket's line test, with collision turned on for the mobys listed under the index of player
 * a's record.
 */
static __inline__ s32 Los_0054B4B8(void *from, void *to, s32 mask, void *ignore, s32 info, s32 player_index) {
    RocketHero *b = mp_player_objects[player_index];
    s32 hit;

    player_index = -1;
    if (b != 0) {
        player_index = b->team;
    }
    player_moby_lists_coll_on(player_index);
    hit = coll_line(from, to, mask, ignore, info);
    player_moby_lists_coll_off();
    return hit;
}

extern struct CollResult coll_result;
extern RocketHero *mp_player_objects[];
extern struct MpNetworkState mp_network_state;
extern s32 rocket_status_message_id_mp;
__asm__(".extern D_L39_0024112C, 4");
extern s32 frame_count_mp;

extern f32 vec_length(void *);
extern void quat_rotate_vec(void *, void *, void *);
extern f32 fast_asin(f32);
extern f32 fast_sin(f32);
extern f32 fast_cos(f32);
extern f32 vec_distance_xy(void *, void *);
extern s32 timer_tick_short(void *);
extern void func_L19_003B1A70(s32, void *, s32);
extern void damage_queue(void *, void *);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern void big_blast_spawn(void *, void *, void *, s32, f32);
extern void rocket_explode_mp(void *, void *, void *, s32);
extern void rocket_trail_fx_mp(void *, void *, s32);
extern void rocket_incoming_check_mp(void *, void *, void *, f32);
extern void annihilator_missile_draw_callback(void *);
extern s32 sphere_in_view_mp(void *, void *, f32);
extern void draw_callback_add(void *, void *);
extern void projectile_curve_release(s32);
extern void RemoveMobyFromIndexList(void *, void *);
extern void rocket_id_release_mp(void *);
extern void moby_remove(void *);
extern void dme_send_app(s32, s32, s32, s32, s32, void *);

/* Loads a quadword vector into a VU0 register. */
static __inline__ vu0_q vq_load(void *s) {
    vu0_q q;
    __asm__("lqc2 %0, %1" : "=j"(q) : "m"(*(vu0_v4 *)s));
    return q;
}
/* Stores qa plus the vector at b into out (x, y and z). */
static __inline__ void vq_add_qb(void *out, vu0_q qa, void *b) {
    vu0_q qb, qr;
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)b));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)out) : "j"(qr));
}
/* Stores the vector at a minus qb into out (x, y and z). */
static __inline__ void vq_sub_aq(void *out, void *a, vu0_q qb) {
    vu0_q qa, qr;
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)a));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)out) : "j"(qr));
}
/* Per-frame update of a homing rocket: steers towards the target with a limited turn rate,
   moves, leaves its trail, tests for hits and explodes. When the target is a local hero, this
   console reports the outcome to the others. */
void rocket_update_mp(struct Moby *rocket) {
    vu0_v4 old_pos;
    vu0_v4 up;
    vu0_v4 target_pos;
    vu0_v4 aim_point;
    vu0_v4 to_target;
    vu0_v4 v50;
    vu0_v4 v60;
    vu0_v4 v70;
    union {
        vu0_v4 v;
        u8 b[16];
    } u80;
    RocketDamageRecord damage_desc;
    union {
        vu0_v4 v;
        u8 b[16];
    } uC0;
    f32 dist;
    s32 can_hit;
    s32 proximity_hit;
    s32 remote_forced;
    RocketVars *vars;
    struct Moby *target;
    struct Moby *ignore_moby;
    MpRocketDamageRow *weapon_row;
    vu0_v4 *dirv;
    f32 turn_threshold;
    f32 max_climb;
    f32 max_turn_degrees;
    f32 lead_length;
    f32 dot;
    f32 steer_length;
    f32 range;
    s32 detail;
    s32 hit_target;
    s32 coll_mask;
    s32 i;
    /* hitpos: the 1 that m->bBC gets when the shot ends at a point (2: it hit an object). A local, not
     * the literal, for reload: it lives across calls (39) and is only ever set to 1, so local-alloc.c's
     * update_equiv_regs makes it REG_EQUIV to 1 and global.c leaves it without a register; reload1.c
     * then loads the 1 at each store. At the store in the b6E block v0 (&`coll_result`.v20) and v1
     * (the v20 copy) are live, so find_reload_regs takes a0 (order_regs_for_reload, REG_ALLOC_ORDER):
     * a0 joins the spill registers, finish_spills offers it at every insn where it is free, and the
     * round robin of allocate_reload_reg over {v0, v1, a0, vf1, vf2} gives the other reloads retail's
     * registers (with the literal a0 is never a spill register: 13 rows). Precedent for a local
     * holding a stored constant: `hero_hold_layers_update`
     * (src/levels/shared/L01_004E8EE0.c, `u8 v = 1; p->active = v; ... v = 0;`, for loop.c). */
    s32 hitpos = 1; /* FAKEMATCH: extra temporary holding the stored 1, so reload picks retail's spill registers */

    vars = rocket->pvar;
    target = vars->target;
    old_pos = rocket->position;
    gravity_up_at_mp(&rocket->position, &up, 1);
    can_hit = 1;
    if (target != 0) {
        struct DamageRecord *hp = moby_damage_record(target);

        if (target->state == 0xFE || (target->state == 0xFD || (hp != 0 && hp->health <= 0.0f))) {
            vars->target = 0;
            target = 0;
        } else {
            target_pos = target->position;
            if (hp != 0) {
                vec_scale((vu0_q *)&aim_point, (vu0_q *)&target->matrix[2], hp->aim_height);
                vec_add_ab(&target_pos, &target_pos, &aim_point);
            }
        }
    }
    proximity_hit = 0;
    remote_forced = 0;
    if (vars->unk_64 != -1 && vars->unk_6D == 0 && vars->unk_6F == 0 && vars->state != 2) {
        if (vars->state != 4) can_hit = 0;
    }
    if (target != 0 && ((frame_count_mp & 3) != 0 || (vars->state == 2 && vars->unk_6D == 0)) && vars->timer < 0x128
        && (s8)target->state >= 0 && vars->unk_26 != 0) {
        vu0_q vE0;
        vu0_q vF0;

        aim_point.x = vars->x;
        aim_point.y = vars->y;
        aim_point.z = vars->z;
        aim_point.w = 0.0f;
        turn_threshold = 2.0f;
        max_climb = 0.0187199991f;
        max_turn_degrees = 15.0f;
        vec_sub_ba(&to_target, &target_pos, &aim_point);
        vec_add_ab(&v50, &target_pos, &to_target);
        lead_length = vec_length(&to_target);
        vF0 = vq_load(&v50);
        vE0 = vq_load(&rocket->position);
        vq_add_qb(&v60, vF0, &vars->unk_40);
        vq_sub_aq(&v70, &v60, vE0);
        if (vars->unk_64 != -1 && vars->unk_6D == 0) {
            switch (vars->state) {
            case 2:
                turn_threshold = -7.0f;
                max_climb = 6.28318548f;
                max_turn_degrees = 360.0f;
                can_hit = 1;
                break;
            case 3:
                turn_threshold = 7.0f;
                break;
            case 4:
                can_hit = 1;
                turn_threshold = 7.0f;
                break;
            }
        }
        dot = vec3_dot(&vars->unk_30, &v70);
        steer_length = vec_length(&v70);
        range = vec_distance(&target_pos, &rocket->position);
        if (turn_threshold < dot && steer_length != 0.0f && lead_length != 0.0f) {
            f32 z = rocket->matrix[0].z;
            f32 d;

            vec3_cross(&u80.v, &v70, &vars->unk_30);
            vec_set_length(&u80.v, &u80.v, 1.0f);
            d = vec_length(&vars->unk_30) * vec_length(&v70);
            if (d == 0.0f) {
                rocket->matrix[0] = vars->unk_30;
            } else {
                f32 a = 1.57079637f - fast_asin(dot / d);
                f32 lim = max_turn_degrees * 0.0174532924f;
                f32 h;

                if (lim < a) {
                    a = lim;
                } else if (a < -lim) {
                    a = -lim;
                }
                h = a * 0.5f * vars->turn_scale;
                vec_scale((vu0_q *)&u80.v, (vu0_q *)&u80.v, fast_sin(h));
                u80.v.w = fast_cos(h);
                quat_rotate_vec(&rocket->matrix[0], &vars->unk_30, &u80.v);
            }
            {
                f32 dz = rocket->matrix[0].z - z;

                if (max_climb < fabs_asm(dz)) {
                    rocket->matrix[0].z = (0.0f < dz) ? z + max_climb : z - max_climb;
                }
            }
            vec3_cross(&rocket->matrix[1], &rocket->matrix[0], &up);
            vec_set_length(&rocket->matrix[1], &rocket->matrix[1], 1.0f);
            vec3_cross(&rocket->matrix[2], &rocket->matrix[1], &rocket->matrix[0]);
            vars->unk_30 = rocket->matrix[0];
            if (range <= vars->unk_18 && can_hit != 0) {
                if (coll_line(&rocket->position, &target_pos, 0x12, ((RocketHero *)vars->owner)->body_moby, 0) == 0) {
                    *(vu0_q *)&coll_result.pos = *(vu0_q *)&target_pos;
                    coll_result.surface = -1;
                    proximity_hit = 1;
                    coll_result.moby = target;
                }
            }
        } else if (dot < 0.0f) {
            vars->unk_6E = 1;
            if (vars->unk_64 != 0 && vars->unk_6D != 0 && vars->state == 0) {
                u80.b[2] = vars->team;
                u80.b[0] = vars->unk_64;
                u80.b[1] = 3;
                if (mp_network_state.offline == 0) {
                    dme_send_app(mp_network_state.reliable | 0x80, mp_network_state.connection, -1, rocket_status_message_id_mp, 3, u80.b);
                }
                vars->state = 3;
            }
        }
        rocket_incoming_check_mp(rocket, &target_pos, &to_target, range);
    } else {
        func_L19_003B1A70(vars->gravity, &vars->unk_30, 0);
        rocket->matrix[0] = vars->unk_30;
        vec3_cross(&rocket->matrix[1], &rocket->matrix[0], &up);
        vec_set_length(&rocket->matrix[1], &rocket->matrix[1], 1.0f);
        vec3_cross(&rocket->matrix[2], &rocket->matrix[1], &rocket->matrix[0]);
    }
    if (target != 0) {
        vars->x = target_pos.x;
        vars->y = target_pos.y;
        vars->z = target_pos.z;
    }
    rocket->matrix[0].w = rocket->matrix[1].w = rocket->matrix[2].w = 0.0f;
    vec_scale((vu0_q *)&aim_point, (vu0_q *)&rocket->matrix[0], vars->unk_18);
    vec_add_ab(&rocket->position, &rocket->position, &aim_point);
    if (rocket->position.x < 2.0f || 1021.0f < rocket->position.x || rocket->position.y < 2.0f || 1021.0f < rocket->position.y
        || rocket->position.z < 2.0f || 1021.0f < rocket->position.z) {
        RemoveMobyFromIndexList(rocket, rocket_moby_list_mp);
        projectile_curve_release(vars->gravity);
        rocket_id_release_mp(rocket);
        moby_remove(rocket);
        return;
    }
    annihilator_missile_tail_point((u8 *)rocket, (u8 *)&to_target);
    {
        vu0_v4 *trail = (vu0_v4 *)(rocket_trail_history_mp + (vars->slot << 6));

        for (i = 3; i > 0; i--) {
            trail[i] = trail[i - 1];
        }
        trail[0] = to_target;
    }
    detail = 4;
    v50 = rocket->position;
    v50.w = 1.0f;
    if (sphere_in_view_mp(&v50, &dist, 96.0f) != -1) {
        if (dist < 1024.0f) {
            detail = 1;
        } else if (dist < 4096.0f) {
            detail = 2;
        } else {
            detail = 3;
        }
    }
    vars->counter++;
    if (detail < 4) {
        if (vars->counter >= 4) {
            draw_callback_add(annihilator_missile_draw_callback, rocket);
        }
        rocket_trail_fx_mp(rocket, &old_pos, detail);
    }
    v60 = rocket->position;
    vec_scale((vu0_q *)&v70, (vu0_q *)&up, -0.25f);
    vec_add_ba(&v70, &rocket->position, &v70);
    if (coll_line(&v60, &v70, 2, 0, 0) != 0) {
        vec_scale((vu0_q *)&v60, (vu0_q *)&up, 0.25f);
        vec_add_ba(&rocket->position, &coll_result.pos, &v60);
    }
    damage_desc.rocket = rocket;
    hit_target = 0;
    damage_desc.unk_14 = 0x1030001;
    if (hero_weapon_upgraded_mp(vars->owner, 4) != 0) {
        weapon_row = Entry_0054B4B8(Entry_0054B4B8(4)->weapon_id);
    } else {
        weapon_row = Entry_0054B4B8(4);
    }
    damage_desc.unk_1C = weapon_row->unk_30;
    damage_desc.unk_20 = 1;
    coll_mask = 0;
    damage_desc.dir = aim_point;
    vec_set_length(&damage_desc.dir, &damage_desc.dir, 1.5f);
    damage_desc.dir.w = 5627.9248f;
    damage_desc.unk_18 = 3;
    damage_desc.unk_19 = 3;
    damage_desc.oclass = rocket->oclass;
    damage_desc.unk_28 = vars->unk_54;
    ignore_moby = (struct Moby *)((RocketHero *)vars->owner)->body_moby;
    if (can_hit == 0) {
        coll_mask = 2;
    } else if (vars->state == 3) {
        ignore_moby = target;
    }
    if (proximity_hit == 0) {
        s32 r;

        r = Los_0054B4B8(&old_pos, &rocket->position, coll_mask, ignore_moby, (s32)&damage_desc, ((RocketHero *)vars->owner)->player_index);
        if (r == 0) {
            goto checked;
        }
    }
    ignore_moby = 0;
    if (proximity_hit != 0 && target != 0) {
        hit_target = 1;
        damage_queue(target, &damage_desc);
    }
    if (coll_result.moby != 0) {
        if ((u8 *)coll_result.moby != ((RocketHero *)vars->owner)->body_moby && coll_result.moby != vars->launcher) {
            rocket->class_byte = 2;
            ignore_moby = rocket;
            rocket->position = coll_result.pos;
            if (coll_result.moby == target) {
                hit_target = 1;
            }
        }
    } else if (coll_result.surface > 0) {
        rocket->class_byte = hitpos;
        rocket->position = coll_result.pos;
    }
checked:
    if (rocket->class_byte == 0 && vars->state == 1) {
        remote_forced = 1;
        rocket->class_byte = 1;
        *(vu0_q *)&coll_result.pos = *(vu0_q *)&rocket->position;
        coll_result.moby = rocket;
        coll_result.surface = -1;
    }
    if (vars->unk_6E != 0 && vars->state == 2) {
        /* Dead store (hitpos is 1 already), for sched1: with a set of hitpos in this block sched1 keeps
         * retail's order here (the v20 copy loaded after the lo_sum of &`coll_result`.v20), so
         * local-alloc gives v0/v1/a1/a0 as retail; reload deletes the set (reload1.c deletes the insns
         * that made the equivalence of a pseudo without a register). Without it: 23 rows (21 for the
         * best order of the four statements). Precedents: `shock_blaster_update`, `shuttle_fly_path`. */
        rocket->class_byte = hitpos = 1; /* FAKEMATCH: dead store to hitpos (already 1), keeps sched1's order in this block */
        *(vu0_q *)&coll_result.pos = *(vu0_q *)&target_pos;
        coll_result.moby = target;
        coll_result.surface = -1;
    }
    if (rocket->class_byte != 0) {
        s32 aim;

        if (vars->unk_64 != -1) {
            if (vars->unk_6D != 0) {
                u80.b[0] = vars->unk_64;
                u80.b[2] = vars->team;
                u80.b[1] = hit_target ? 2 : 4;
                if (mp_network_state.offline == 0) {
                    dme_send_app(mp_network_state.reliable | 0xC0, mp_network_state.connection, -1, rocket_status_message_id_mp, 3, u80.b);
                }
            } else if (vars->team == mp_network_state.client) {
                u80.b[0] = vars->unk_64;
                u80.b[2] = vars->team;
                u80.b[1] = 1;
                if (mp_network_state.offline == 0) {
                    dme_send_app(mp_network_state.reliable | 0x80, mp_network_state.connection, -1, rocket_status_message_id_mp, 3, u80.b);
                }
            }
        }
        moby_play_sound_mp(0, 0, rocket);
        gravity_up_at_mp(&rocket->position, &u80.v, 1);
        aim = 1;
        if (coll_result.moby != 0 && coll_result.surface <= 0) {
            vec_sub_ba(&uC0.v, (u8 *)vars->owner + 0x23A0, &rocket->position);
            vec_set_length(&uC0.v, &uC0.v, 1.0f);
        } else {
            vec_set_length(&uC0.v, &coll_result.normal, 1.0f);
            if (0.1f <= fabs_asm(vec3_dot(&uC0.v, &u80.v))) {
                aim = 0;
            }
        }
        {
            f32 h = 0.0f;

            if (aim != 0) {
                h = raycast_down_height_front(&rocket->position, 0, 0, 0.5f);
            }
            big_blast_spawn(rocket, &rocket->position, &uC0.v, detail, h);
        }
        rocket_explode_mp(rocket, &u80.v, ignore_moby, remote_forced);
        RemoveMobyFromIndexList(rocket, rocket_moby_list_mp);
        projectile_curve_release(vars->gravity);
        rocket_id_release_mp(rocket);
        moby_remove(rocket);
        return;
    }
    if (timer_tick_short(&vars->timer) == 0 && !(90.0f < vec_distance_xy(&rocket->position, &((RocketHero *)vars->owner)->pos))) {
        return;
    }
    if (vars->unk_64 != -1 && vars->unk_6D != 0) {
        uC0.b[0] = vars->unk_64;
        uC0.b[2] = vars->team;
        uC0.b[1] = 4;
        if (mp_network_state.offline == 0) {
            dme_send_app(mp_network_state.reliable | 0x80, mp_network_state.connection, -1, rocket_status_message_id_mp, 3, uC0.b);
        }
    }
    RemoveMobyFromIndexList(rocket, rocket_moby_list_mp);
    projectile_curve_release(vars->gravity);
    rocket_id_release_mp(rocket);
    moby_remove(rocket);
}
/* localdecomp:end func_L39_0054B4B8 */
