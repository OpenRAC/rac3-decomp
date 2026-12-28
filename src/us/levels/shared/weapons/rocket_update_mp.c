#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/enemy.h"
/*
 * NTSC-U version of `rocket_update_mp` in src/levels/shared/weapons/rocket_spawn_mp.c: PAL's C
 * with NTSC-U names and the 60 Hz limit 0x127 (PAL 0x128).
 */
#include "common.h"

/* declared by functions of L39_0054A250.c, which this file was cut from */
extern f32 *moby_damage_record_us(void *);
extern s32 hero_weapon_upgraded_mp_us(void *, s32);
extern u8 hero_value_decode_table_us[];
extern struct MpWeaponTable mp_weapon_table_us[];

#include "vu0.h"
#include "structs/mp_hero.h"
#include "structs/globals_weapons.h"
#include "structs/weapons_types.h"
#include "structs/globals_network.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"


extern f32 vec_distance_us(void *, void *);
extern void vec_scale_us(vu0_q *, vu0_q *, f32);
extern void vec_set_length_us(void *, void *, f32);
extern void vec3_cross_us(void *, void *, void *);
extern void gravity_up_at_mp(void *, void *, s32);
extern f32 vec3_dot_us(void *, void *);
extern void player_moby_lists_coll_on(s32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern void player_moby_lists_coll_off(void);
extern void annihilator_missile_tail_point(u8 *a0, u8 *a1);

extern u32 hover_gunner_aim_scale_y_one_view_us __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B078, 4");

/* Returns row weapon_id of the multiplayer weapon table. */
static __inline__ struct MpWeaponTable *Entry_0054AC10(s32 i) {
    return &((struct MpWeaponTable *)mp_weapon_table_us)[i];
}
extern s32 non_flat_gravity_mp_us;
__asm__(".extern D_L39_00242B3C, 16");
extern struct MpHero *D_L39_0024CE20_0054AC10[2] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024CE20_0054AC10, 16");
extern u8 rocket_trail_history_mp_us[];
extern short rocket_moby_list_mp_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024C140, 16");

/* Whether the hero's state is not 0x92 and the word at +4 of his player info is set; decides
   whether he takes part in rocket ids and lag compensation. */
static __inline__ s32 Check_0054AC10(struct MpHero *g) {
    s16 flag = 0;

    if (g != 0) {
        u32 buf[2];
        u8 *b;
        u8 *p = &g->state;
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
                *b++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
            }
            buf[0] ^= (u32)p;
            buf[1] ^= buf[0];
            x = buf[1];
        }
        if ((x ^ 0x92) != 0) {
            RocketPlayerInfo *q = g->net_data;
            if (q != 0) {
                if (q->unk_04 != 0) {
                    flag++;
                }
            }
        }
    }
    return flag;
}

/* Whether the hero belongs to this console. */
static __inline__ s32 Dead_0054AC10(struct MpHero *p) {
    return p->is_local != 0;
}

static __inline__ void vcopy_0054AC10(void *d, void *s) {
    *(vu0_q *)d = *(vu0_q *)s;
}

/* Line test with the collision of the mobys listed for the player index in team turned on. */
static __inline__ s32 Los_0054AC10(void *from, void *to, u8 *ignore, s32 team) {
    s32 hit;

    player_moby_lists_coll_on(team);
    hit = coll_line_us(from, to, 0, ignore, 0);
    player_moby_lists_coll_off();
    return hit;
}

/* localdecomp:start func_L39_0054ABA0 */


/* Returns row weapon_id of the multiplayer weapon table. */
static __inline__ MpRocketDamageRow *Entry_0054B4B8(s32 i) {
    return &((MpRocketDamageRow *)mp_weapon_table_us)[i];
}

extern struct MpHero *mp_player_objects_us[] __attribute__((section(".sdata")));
/*
 * The rocket's line test, with collision turned on for the mobys listed under the index of player
 * a's record.
 */
static __inline__ s32 Los_0054B4B8(void *from, void *to, s32 kind, void *ignore, s32 info, s32 a) {
    struct MpHero *b = mp_player_objects_us[a];
    s32 hit;

    a = -1;
    if (b != 0) {
        a = b->team;
    }
    player_moby_lists_coll_on(a);
    hit = coll_line_us(from, to, kind, ignore, info);
    player_moby_lists_coll_off();
    return hit;
}

extern struct CollResult coll_result_mp_us;
extern struct MpHero *mp_player_objects_us[];
extern struct MpNetworkState mp_network_state_us;
extern s32 rocket_status_message_id_mp_us;
__asm__(".extern D_L39_002412AC, 4");
extern s32 frame_count_mp_us;

extern f32 vec_length_us(void *);
extern void quat_rotate_vec_us(void *, void *, void *);
extern f32 fast_asin_us(f32);
extern f32 fast_sin_us(f32);
extern f32 fast_cos_us(f32);
extern f32 vec_distance_xy_us(void *, void *);
extern s32 timer_tick_short_us(void *);
extern void func_L19_003AFE00(s32, void *, s32);
extern void damage_queue(void *, void *);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern f32 raycast_down_height_us(void *, s32, s32, f32);
extern void big_blast_spawn_us(void *, void *, void *, s32, f32);
extern void rocket_explode_mp(void *, void *, void *, s32);
extern void rocket_trail_fx_mp_us(void *, void *, s32);
extern void rocket_incoming_check_mp_us(void *, void *, void *, f32);
extern void annihilator_missile_draw_callback(void *);
extern s32 sphere_in_view_mp(void *, void *, f32);
extern void draw_callback_add(void *, void *);
extern void projectile_curve_release(s32);
extern void RemoveMobyFromIndexList(void *, void *);
extern void rocket_id_release_mp(void *);
extern void moby_remove_us(void *);
extern void dme_send_app_us(s32, s32, s32, s32, s32, void *);

/* Loads a quadword vector into a VU0 register. */
static __inline__ vu0_q vq_load(void *s) {
    vu0_q q;
    __asm__("lqc2 %0, %1" : "=j"(q) : "m"(*(vu0_v4 *)s));
    return q;
}
/* Stores qa plus the vector at b into out (x, y and z). */
static __inline__ void vq_add_qb(void *d, vu0_q qa, void *b) {
    vu0_q qb, qr;
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)b));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)d) : "j"(qr));
}
/* Stores the vector at a minus qb into out (x, y and z). */
static __inline__ void vq_sub_aq(void *d, void *a, vu0_q qb) {
    vu0_q qa, qr;
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)a));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)d) : "j"(qr));
}
/* Per-frame update of a homing rocket: steers towards the target with a limited turn rate, moves,
   leaves its trail, tests for hits and explodes. When the target is a local hero, this console
   reports the outcome to the others. */
void rocket_update_mp_us(struct Moby *m) {
    vu0_v4 q0;
    vu0_v4 v10;
    vu0_v4 v20;
    vu0_v4 v30;
    vu0_v4 v40;
    vu0_v4 v50;
    vu0_v4 v60;
    vu0_v4 v70;
    union {
        vu0_v4 v;
        u8 b[16];
    } u80;
    RocketDamageRecord desc;
    union {
        vu0_v4 v;
        u8 b[16];
    } uC0;
    f32 dist;
    s32 track;
    s32 locked;
    s32 forced;
    RocketVars *vars;
    struct Moby *tgt;
    struct Moby *hitobj;
    MpRocketDamageRow *cfg;
    vu0_v4 *dirv;
    f32 gain;
    f32 step;
    f32 maxturn;
    f32 len;
    f32 dot;
    f32 len2;
    f32 range;
    s32 lod;
    s32 hitflag;
    s32 kind;
    s32 i;
    /* hitpos: the 1 that m->bBC gets when the shot ends at a point (2: it hit an object). A local, not
     * the literal, for reload: it lives across calls (39) and is only ever set to 1, so local-alloc.c's
     * update_equiv_regs makes it REG_EQUIV to 1 and global.c leaves it without a register; reload1.c
     * then loads the 1 at each store. At the store in the b6E block v0 (&`coll_result_mp_us`.v20) and v1
     * (the v20 copy) are live, so find_reload_regs takes a0 (order_regs_for_reload, REG_ALLOC_ORDER):
     * a0 joins the spill registers, finish_spills offers it at every insn where it is free, and the
     * round robin of allocate_reload_reg over {v0, v1, a0, vf1, vf2} gives the other reloads retail's
     * registers (with the literal a0 is never a spill register: 13 rows). Precedent for a local
     * holding a stored constant: `hero_hold_layers_update_us`
     * (src/levels/shared/L01_004E8EE0.c, `u8 v = 1; p->active = v; ... v = 0;`, for loop.c). */
    s32 hitpos = 1; /* FAKEMATCH: extra temporary holding the stored 1, so reload picks retail's spill registers */

    vars = *(RocketVars **)&m->pvar;
    tgt = vars->target;
    q0 = m->position;
    gravity_up_at_mp(&m->position, &v10, 1);
    track = 1;
    if (tgt != 0) {
        struct DamageRecord *hp = moby_damage_record_us(tgt);

        if (tgt->state == 0xFE || (tgt->state == 0xFD || (hp != 0 && hp->health <= 0.0f))) {
            vars->target = 0;
            tgt = 0;
        } else {
            v20 = tgt->position;
            if (hp != 0) {
                vec_scale_us((vu0_q *)&v30, (vu0_q *)&tgt->matrix[2], hp->aim_height);
                vec_add_ab(&v20, &v20, &v30);
            }
        }
    }
    locked = 0;
    forced = 0;
    if (vars->unk_64 != -1 && vars->unk_6D == 0 && vars->unk_6F == 0 && vars->state != 2) {
        if (vars->state != 4) track = 0;
    }
    if (tgt != 0 && ((frame_count_mp_us & 3) != 0 || (vars->state == 2 && vars->unk_6D == 0)) && vars->timer < 0x127
        && (s8)tgt->state >= 0 && vars->unk_26 != 0) {
        vu0_q vE0;
        vu0_q vF0;

        v30.x = vars->x;
        v30.y = vars->y;
        v30.z = vars->z;
        v30.w = 0.0f;
        gain = 2.0f;
        step = 0.0187199991f;
        maxturn = 15.0f;
        vec_sub_ba(&v40, &v20, &v30);
        vec_add_ab(&v50, &v20, &v40);
        len = vec_length_us(&v40);
        vF0 = vq_load(&v50);
        vE0 = vq_load(&m->position);
        vq_add_qb(&v60, vF0, &vars->unk_40);
        vq_sub_aq(&v70, &v60, vE0);
        if (vars->unk_64 != -1 && vars->unk_6D == 0) {
            switch (vars->state) {
            case 2:
                gain = -7.0f;
                step = 6.2831855f;
                maxturn = 360.0f;
                track = 1;
                break;
            case 3:
                gain = 7.0f;
                break;
            case 4:
                track = 1;
                gain = 7.0f;
                break;
            }
        }
        dot = vec3_dot_us(&vars->unk_30, &v70);
        len2 = vec_length_us(&v70);
        range = vec_distance_us(&v20, &m->position);
        if (gain < dot && len2 != 0.0f && len != 0.0f) {
            f32 z = m->matrix[0].z;
            f32 d;

            vec3_cross_us(&u80.v, &v70, &vars->unk_30);
            vec_set_length_us(&u80.v, &u80.v, 1.0f);
            d = vec_length_us(&vars->unk_30) * vec_length_us(&v70);
            if (d == 0.0f) {
                m->matrix[0] = vars->unk_30;
            } else {
                f32 a = 1.5707964f - fast_asin_us(dot / d);
                f32 lim = maxturn * DEG_TO_RAD(1.0f);
                f32 h;

                if (lim < a) {
                    a = lim;
                } else if (a < -lim) {
                    a = -lim;
                }
                h = a * 0.5f * vars->turn_scale;
                vec_scale_us((vu0_q *)&u80.v, (vu0_q *)&u80.v, fast_sin_us(h));
                u80.v.w = fast_cos_us(h);
                quat_rotate_vec_us(&m->matrix[0], &vars->unk_30, &u80.v);
            }
            {
                f32 dz = m->matrix[0].z - z;

                if (step < fabs_asm(dz)) {
                    m->matrix[0].z = (0.0f < dz) ? z + step : z - step;
                }
            }
            vec3_cross_us(&m->matrix[1], &m->matrix[0], &v10);
            vec_set_length_us(&m->matrix[1], &m->matrix[1], 1.0f);
            vec3_cross_us(&m->matrix[2], &m->matrix[1], &m->matrix[0]);
            vars->unk_30 = m->matrix[0];
            if (range <= vars->unk_18 && track != 0) {
                if (coll_line_us(&m->position, &v20, 0x12, ((struct MpHero *)vars->owner)->body_moby, 0) == 0) {
                    *(vu0_q *)&coll_result_mp_us.pos = *(vu0_q *)&v20;
                    coll_result_mp_us.surface = -1;
                    locked = 1;
                    coll_result_mp_us.moby = tgt;
                }
            }
        } else if (dot < 0.0f) {
            vars->unk_6E = 1;
            if (vars->unk_64 != 0 && vars->unk_6D != 0 && vars->state == 0) {
                u80.b[2] = vars->team;
                u80.b[0] = vars->unk_64;
                u80.b[1] = 3;
                if (mp_network_state_us.offline == 0) {
                    dme_send_app_us(mp_network_state_us.reliable | 0x80, mp_network_state_us.connection, -1, rocket_status_message_id_mp_us, 3, u80.b);
                }
                vars->state = 3;
            }
        }
        rocket_incoming_check_mp_us(m, &v20, &v40, range);
    } else {
        func_L19_003AFE00(vars->gravity, &vars->unk_30, 0);
        m->matrix[0] = vars->unk_30;
        vec3_cross_us(&m->matrix[1], &m->matrix[0], &v10);
        vec_set_length_us(&m->matrix[1], &m->matrix[1], 1.0f);
        vec3_cross_us(&m->matrix[2], &m->matrix[1], &m->matrix[0]);
    }
    if (tgt != 0) {
        vars->x = v20.x;
        vars->y = v20.y;
        vars->z = v20.z;
    }
    m->matrix[0].w = m->matrix[1].w = m->matrix[2].w = 0.0f;
    vec_scale_us((vu0_q *)&v30, (vu0_q *)&m->matrix[0], vars->unk_18);
    vec_add_ab(&m->position, &m->position, &v30);
    if (m->position.x < 2.0f || 1021.0f < m->position.x || m->position.y < 2.0f || 1021.0f < m->position.y
        || m->position.z < 2.0f || 1021.0f < m->position.z) {
        RemoveMobyFromIndexList(m, rocket_moby_list_mp_us);
        projectile_curve_release(vars->gravity);
        rocket_id_release_mp(m);
        moby_remove_us(m);
        return;
    }
    annihilator_missile_tail_point((u8 *)m, (u8 *)&v40);
    {
        vu0_v4 *trail = (vu0_v4 *)(rocket_trail_history_mp_us + (vars->slot << 6));

        for (i = 3; i > 0; i--) {
            trail[i] = trail[i - 1];
        }
        trail[0] = v40;
    }
    lod = 4;
    v50 = m->position;
    v50.w = 1.0f;
    if (sphere_in_view_mp(&v50, &dist, 96.0f) != -1) {
        if (dist < 1024.0f) {
            lod = 1;
        } else if (dist < 4096.0f) {
            lod = 2;
        } else {
            lod = 3;
        }
    }
    vars->counter++;
    if (lod < 4) {
        if (vars->counter >= 4) {
            draw_callback_add(annihilator_missile_draw_callback, m);
        }
        rocket_trail_fx_mp_us(m, &q0, lod);
    }
    v60 = m->position;
    vec_scale_us((vu0_q *)&v70, (vu0_q *)&v10, -0.25f);
    vec_add_ba(&v70, &m->position, &v70);
    if (coll_line_us(&v60, &v70, 2, 0, 0) != 0) {
        vec_scale_us((vu0_q *)&v60, (vu0_q *)&v10, 0.25f);
        vec_add_ba(&m->position, &coll_result_mp_us.pos, &v60);
    }
    desc.rocket = m;
    hitflag = 0;
    desc.unk_14 = 0x1030001;
    if (hero_weapon_upgraded_mp_us(vars->owner, 4) != 0) {
        cfg = Entry_0054B4B8(Entry_0054B4B8(4)->weapon_id);
    } else {
        cfg = Entry_0054B4B8(4);
    }
    desc.unk_1C = cfg->unk_30;
    desc.unk_20 = 1;
    kind = 0;
    desc.dir = v30;
    vec_set_length_us(&desc.dir, &desc.dir, 1.5f);
    desc.dir.w = 5627.9248f;
    desc.unk_18 = 3;
    desc.unk_19 = 3;
    desc.oclass = *(u16 *)&m->oclass;
    desc.unk_28 = vars->unk_54;
    hitobj = (struct Moby *)((struct MpHero *)vars->owner)->body_moby;
    if (track == 0) {
        kind = 2;
    } else if (vars->state == 3) {
        hitobj = tgt;
    }
    if (locked == 0) {
        s32 r;

        r = Los_0054B4B8(&q0, &m->position, kind, hitobj, (s32)&desc, ((struct MpHero *)vars->owner)->player_index);
        if (r == 0) {
            goto checked;
        }
    }
    hitobj = 0;
    if (locked != 0 && tgt != 0) {
        hitflag = 1;
        damage_queue(tgt, &desc);
    }
    if (coll_result_mp_us.moby != 0) {
        if ((u8 *)coll_result_mp_us.moby != ((struct MpHero *)vars->owner)->body_moby && coll_result_mp_us.moby != vars->launcher) {
            m->class_byte = 2;
            hitobj = m;
            m->position = coll_result_mp_us.pos;
            if (coll_result_mp_us.moby == tgt) {
                hitflag = 1;
            }
        }
    } else if (coll_result_mp_us.surface > 0) {
        m->class_byte = hitpos;
        m->position = coll_result_mp_us.pos;
    }
checked:
    if (m->class_byte == 0 && vars->state == 1) {
        forced = 1;
        m->class_byte = 1;
        *(vu0_q *)&coll_result_mp_us.pos = *(vu0_q *)&m->position;
        coll_result_mp_us.moby = m;
        coll_result_mp_us.surface = -1;
    }
    if (vars->unk_6E != 0 && vars->state == 2) {
        /* Dead store (hitpos is 1 already), for sched1: with a set of hitpos in this block sched1 keeps
         * retail's order here (the v20 copy loaded after the lo_sum of &`coll_result_mp_us`.v20), so
         * local-alloc gives v0/v1/a1/a0 as retail; reload deletes the set (reload1.c deletes the insns
         * that made the equivalence of a pseudo without a register). Without it: 23 rows (21 for the
         * best order of the four statements). Precedents: `shock_blaster_update_us`, `shuttle_fly_path_us`. */
        m->class_byte = hitpos = 1; /* FAKEMATCH: dead store to hitpos (already 1), keeps sched1's order in this block */
        *(vu0_q *)&coll_result_mp_us.pos = *(vu0_q *)&v20;
        coll_result_mp_us.moby = tgt;
        coll_result_mp_us.surface = -1;
    }
    if (m->class_byte != 0) {
        s32 aim;

        if (vars->unk_64 != -1) {
            if (vars->unk_6D != 0) {
                u80.b[0] = vars->unk_64;
                u80.b[2] = vars->team;
                u80.b[1] = hitflag ? 2 : 4;
                if (mp_network_state_us.offline == 0) {
                    dme_send_app_us(mp_network_state_us.reliable | 0xC0, mp_network_state_us.connection, -1, rocket_status_message_id_mp_us, 3, u80.b);
                }
            } else if (vars->team == mp_network_state_us.client) {
                u80.b[0] = vars->unk_64;
                u80.b[2] = vars->team;
                u80.b[1] = 1;
                if (mp_network_state_us.offline == 0) {
                    dme_send_app_us(mp_network_state_us.reliable | 0x80, mp_network_state_us.connection, -1, rocket_status_message_id_mp_us, 3, u80.b);
                }
            }
        }
        moby_play_sound_mp(0, 0, m);
        gravity_up_at_mp(&m->position, &u80.v, 1);
        aim = 1;
        if (coll_result_mp_us.moby != 0 && coll_result_mp_us.surface <= 0) {
            vec_sub_ba(&uC0.v, (u8 *)vars->owner + 0x23A0, &m->position);
            vec_set_length_us(&uC0.v, &uC0.v, 1.0f);
        } else {
            vec_set_length_us(&uC0.v, &coll_result_mp_us.normal, 1.0f);
            if (0.1f <= fabs_asm(vec3_dot_us(&uC0.v, &u80.v))) {
                aim = 0;
            }
        }
        {
            f32 h = 0.0f;

            if (aim != 0) {
                h = raycast_down_height_us(&m->position, 0, 0, 0.5f);
            }
            big_blast_spawn_us(m, &m->position, &uC0.v, lod, h);
        }
        rocket_explode_mp(m, &u80.v, hitobj, forced);
        RemoveMobyFromIndexList(m, rocket_moby_list_mp_us);
        projectile_curve_release(vars->gravity);
        rocket_id_release_mp(m);
        moby_remove_us(m);
        return;
    }
    if (timer_tick_short_us(&vars->timer) != 0 || 90.0f < vec_distance_xy_us(&m->position, &((struct MpHero *)vars->owner)->position)) {
        if (vars->unk_64 != -1 && vars->unk_6D != 0) {
            uC0.b[0] = vars->unk_64;
            uC0.b[2] = vars->team;
            uC0.b[1] = 4;
            if (mp_network_state_us.offline == 0) {
                dme_send_app_us(mp_network_state_us.reliable | 0x80, mp_network_state_us.connection, -1, rocket_status_message_id_mp_us, 3, uC0.b);
            }
        }
        RemoveMobyFromIndexList(m, rocket_moby_list_mp_us);
        projectile_curve_release(vars->gravity);
        rocket_id_release_mp(m);
        moby_remove_us(m);
    }
}
/* localdecomp:end func_L39_0054ABA0 */
