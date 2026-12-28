#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_collision.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
#include "structs/shared_collision_records.h"
#include "structs/sound.h"
#include "structs/hero.h"
#include "structs/weapon.h"
#include "structs/collision_types.h"

extern s32 agent_on_gravity_surface(struct Moby *);
extern s32 coll_sphere_push(void *, s32, s32, f32);
extern u8 *agent_comet_spawn(void *, s32, void *, void *, s32, s32);
extern void moby_set_state(u8 *, s32, s32);
extern void agent_jets_emit_us(AgentSpawnView *);
extern s32 coll_line_us(void *, void *, s32, void *, s32);

/* localdecomp:start func_L01_003C0128 */
extern s32 D_L01_001DFBC0_003C0128;
extern s32 agents_out_count_us;
extern s32 agent_slots_us[2];
extern s32 agent_shared_ammo_us;

extern u8 *D_L01_001EAA98_003C0128[];
extern u8 item_weapon_rows_us[];
extern struct WeaponRow weapon_table_l01_us[];
extern u8 sound_slots_base_us[];
extern struct Hero D_001A4BE0_003C0128;
extern u8 ship_ramp_extend_from_angle[];
extern s32 level_custom_gravity_get(void);
extern void agent_lists_reset(void);
extern void blob_shadow_add(void *, f32);
extern s32 hero_ground_carry_check(void);
extern void vec_copy_unless_flag(void *, void *);
extern void ReleaseDeadOrExpiredSlots(void *);
extern void agent_end(u8 *);
extern u8 *gun_aim_target(void *, void *, f32, f32, f32, void *, s32, s32, s32, f32, f32, s32, void *, s32, s32, s32);
extern u8 *target_search_level(void *, s32, f32, f32, f32, f32);
extern s32 target_claimed_free(void *, void *);
extern void target_claim(void *, void *, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void sound_stop_us(s32);
extern void draw_callback2_add(void *, void *);
extern void agent_glows_draw(AgentSpawnView *);
extern s32 timer_tick_us(void *);
extern void moby_point_position_us(AgentSpawnView *, s32, vu0_q *);
extern void target_mark_draw(void *, void *, s32);
extern f32 rand_range_us(f32, f32);
extern void vec_set_length_us(void *, void *, f32);
extern s32 moby_play_sound_us(s32, s32, u8 *);
extern void *enemy_bullet_spawn(void *, void *, void *, s32, f32);
extern u8 *small_missile_spawn_us(void *, void *, u8, u8, u8, u8, u16, f32, f32, f32, f32, void *, s32, s32);
extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);
extern f32 angle_add_us(f32, f32);
extern f32 fast_sin_us(f32);
extern f32 fast_atan2_us(f32, f32);
extern f32 vec_length_xy_us(void *);
extern s32 sphere_frustum_classify_us(void *, f32);
extern s32 sound_slot_active_for_moby(s32, s32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
/* Per-frame upkeep of an agent: drops a dead or unsuitable target, searches for a new one and
   starts chasing it, fires at the nearest enemy (bullets at V2 to V4, missiles at V5) and poses
   its gun joints. Returns 1 when the agent was ended or has no pvars, so its update should stop.
   */
s32 agent_tick_us(void *moby) {
    struct Moby *m = moby;
    struct AgentTickVars *v = m->pvar;
    struct Moby *t;
    struct Moby *o2;
    struct Moby *ta;
    struct Moby *tb;
    struct MobyClass *p;
    struct AgentRecord *o;
    s32 lvl, st, b, idx, h;
    u8 *gs;
    struct WeaponRow *tbl;
    vu0_v4 q, sc[2], dv, dv2, out70;
    f32 ang;
    if (v == 0) {
        return 1;
    }
    if (D_L01_001DFBC0_003C0128 < 6) {
        agent_lists_reset();
    }
    if (!agent_on_gravity_surface(m) && !level_custom_gravity_get()) {
        blob_shadow_add(m, 0.3f);
    }
    if (hero_ground_carry_check()) {
        agents_out_count_us = 0;
        vec_copy_unless_flag(&m->position, &m->position);
    }
    ReleaseDeadOrExpiredSlots(D_001A4BE0_003C0128.body_moby);
    /* revalidate the stored target and, when it is the shared target, finish it */
    if (&v->target->bsphere != 0) {
        {
        struct Moby *tr = &v->target->bsphere;
        if ((tr->mode_flags & 2) || tr->state == 0xFE || tr->state == 0xFD || tr->in_view == 0 || tr->pclass == 0 || (((u8 *)tr->pclass))[0x46] != 5 || tr->oclass == 0x1A17 || tr->oclass == 0x1B27 || tr->oclass == 0x1AE6 || tr->oclass == 0x107E || tr->oclass == 0x1D87) {
            v->target = 0;
        }
        }
        if (&v->target->bsphere != 0) {
            u8 *pos = &m->position;
            q = *(vu0_v4 *)pos;
            q.z += 0.3f;
            if (coll_sphere_push(&q, 1, (s32)m, 1.0f) && D_L01_001EAA98_003C0128[0] == (u8 *)&v->target->bsphere &&
                ((struct Moby *)D_L01_001EAA98_003C0128[0])->oclass != 0x1A17) {
                h = v->slot;
                if (h != -1) {
                    agent_slots_us[h] = 0;
                }
                if (weapon_table_l01_us[item_weapon_rows_us[0x57]].level != 0) {
                    if (weapon_table_l01_us[item_weapon_rows_us[0x57]].level < 4) {
                        o = agent_comet_spawn(m, v->slot2, pos, D_001A4BE0_003C0128.body_moby->matrix, 1, 0);
                        if (o != 0) {
                            o->parent = m->parent;
                        }
                    }
                }
                agent_end(m);
                return 1;
            }
        }
    }
    st = m->state;
    if (st == 5 || st == 0xF || st == 0xD) {
        goto blockD;
    }
    if (st == 0xB || v->unk_13C != 0) {
        goto blockD;
    }
    /* look for a new target */
    if (level_custom_gravity_get() || agent_on_gravity_surface(m)) {
        *(Blob20 *)sc = *(Blob20 *)ship_ramp_extend_from_angle;
        v->target = gun_aim_target(&m->position, &m->matrix[0], 6.2831855f, 6.2831855f, 20.0f, &out70, 0, 0, 0, 0.0f, 0.0f, 0, sc, 1, -1, 0);
    } else {
        q = m->position;
        v->target = target_search_level(&q, 1, DEG_TO_RAD(20.0f), 30.0f, -1.0f, DEG_TO_RAD(5.0f));
    }
    t = &v->target->bsphere;
    if (t == 0) {
        goto blockE;
    }
    p = t->pclass;
    if (p == 0 || p->kind != 5) {
        goto blockD;
    }
    if (!target_claimed_free(D_001A4BE0_003C0128.body_moby, t)) {
        goto blockD;
    }
    t = &v->target->bsphere;
    if (t->mode_flags & 2) {
        goto blockD;
    }
    if (t == 0) {
        goto blockE;
    }
    if (t->state == 0xFE) {
        goto blockD;
    }
    if (t->state == 0xFD || m->state == 0xA || m->state == 9 || m->state == 0xB) {
        goto blockD;
    }
    if (t->oclass == 0x18AD) {
        goto blockD;
    }
    target_claim(D_001A4BE0_003C0128.body_moby, t, 60);
    v->bsphere = &v->target->bsphere;
    if (level_custom_gravity_get()) {
        moby_set_state(m, 0xF, -1);
        v->unk_340 = 300;
    } else if (agent_on_gravity_surface(m)) {
        moby_set_state(m, 0xD, -1);
        v->unk_340 = 300;
    } else {
        moby_set_state(m, 5, -1);
        v->unk_344 = 420;
    }
    moby_anim_blend_us(m, 3, 0, 10);
    m->anim_speed = 3.0f;
blockD:
    {
    struct Moby *tt = &v->target->bsphere;
    if (tt != 0 && ((tt->mode_flags & 2) || tt->state == 0xFE || tt->state == 0xFD || tt->in_view == 0 || tt->pclass == 0 || (((u8 *)tt->pclass))[0x46] != 5 || tt->oclass == 0x1A17 || tt->oclass == 0x1B27 || tt->oclass == 0x1AE6 || tt->oclass == 0x107E || tt->oclass == 0x1D87)) {
        v->target = 0;
    }
    }
blockE:
    if (v->unk_13C == 0) {
        if (m->prev_seq == 2 || m->state == 0) {
            m->anim_speed = 1.0f;
        } else {
            m->anim_speed = 2.0f;
        }
        idx = v->unk_318;
        if (idx != -1) {
            struct SoundSlot *e = sound_slots_base_us + idx * 128;
            if (e->owner == m && e->state != 0) {
                sound_stop_us(idx);
            }
        }
        v->unk_318 = -1;
    }
    draw_callback2_add(agent_glows_draw, m);
    gs = item_weapon_rows_us;
    tbl = weapon_table_l01_us;
    lvl = tbl[gs[0x57]].level;
    if ((u32)(lvl - 1) < 3 && ((s16)v->unk_15E > 0 || agent_shared_ammo_us > 0)) {
        q = m->position;
        v->unk_300 = target_search_level(&q, 1, DEG_TO_RAD(90.0f), 25.0f, -1.0f, -1.0f);
        ta = (u8 *)&v->unk_300->bsphere;
        if (ta == 0 || !timer_tick_us(&v->timer)) {
            goto blockF;
        }
        ta = (u8 *)&v->unk_300->bsphere;
        if (ta == 0 || ta->pclass == 0 || (((u8 *)ta->pclass))[0x46] != 5 || (ta->mode_flags & 2) || ta->state == 0xFE || ta->state == 0xFD || m->state == 6 || ta->oclass == 0x1A17 || ta->oclass == 0x1AE6 || ta->oclass == 0x107E || ta->oclass == 0x1D87) {
            goto blockF;
        }
        moby_point_position_us((AgentSpawnView *)m, 8, (vu0_q *)&q);
        sc[0] = v->unk_300->position;
        target_mark_draw(&sc[0], &v->unk_300->bsphere, 0);
        sc[0].x += rand_range_us(-0.05f, 0.05f);
        sc[0].y += rand_range_us(-0.05f, 0.05f);
        sc[0].z += rand_range_us(-0.05f, 0.05f);
        m->collision = 0;
        if (coll_line_us(&q, &sc[0], 0, &v->unk_300->bsphere, 0) == 0) {
            vec_sub_ab(&dv, &sc[0], &q);
            vec_set_length_us(&dv, &dv, 0.41666669f);
            moby_play_sound_us(7, 0, m);
            o = enemy_bullet_spawn(m, &q, &dv, 0x10000, tbl[gs[0x57]].damage * 0.0299999993f);
            if (o != 0) {
                o->parent = m->parent;
            }
            if (lvl >= 3) {
                agent_shared_ammo_us = agent_shared_ammo_us - 1;
            } else {
                v->unk_15E = v->unk_15E - 1;
            }
            if (lvl == 1) {
                v->timer = 30;
            } else if (lvl == 2) {
                v->timer = 15;
            } else if (lvl == 3) {
                v->timer = 15;
            }
        }
        m->collision = m->pclass->collision;
    } else if (lvl >= 4 && agent_shared_ammo_us > 0 && m->state == 7) {
        f32 r1, r2, r3;
        q = m->position;
        v->unk_300 = target_search_level(&q, 1, DEG_TO_RAD(90.0f), 25.0f, -1.0f, -1.0f);
        tb = (u8 *)&v->unk_300->bsphere;
        if (tb == 0 || !timer_tick_us(&v->timer)) {
            goto blockF;
        }
        tb = (u8 *)&v->unk_300->bsphere;
        if (tb == 0 || tb->pclass == 0 || (((u8 *)tb->pclass))[0x46] != 5 || (tb->mode_flags & 2) || tb->state == 0xFE || tb->state == 0xFD || m->state == 6 || tb->oclass == 0x1A17 || tb->oclass == 0x1AE6 || tb->oclass == 0x107E || tb->oclass == 0x1D87) {
            goto blockF;
        }
        moby_point_position_us((AgentSpawnView *)m, 6, (vu0_q *)&q);
        moby_point_position_us((AgentSpawnView *)m, 7, (vu0_q *)&sc[0]);
        sc[1] = v->unk_300->position;
        target_mark_draw(&sc[1], &v->unk_300->bsphere, 0);
        m->collision = 0;
        if (coll_line_us(&q, &sc[1], 0, &v->unk_300->bsphere, 0) == 0) {
            vec_sub_ab(&dv2, &sc[1], &q);
            vec_set_length_us(&dv2, &dv2, 0.41666669f);
            moby_play_sound_us(8, 0, m);
            if (rand_below_us(2)) {
                vu0_v4 *base = &q;
                r1 = rand_range_us(1.0f, 3.0f);
                r2 = rand_range_us(12.0f, 17.0f);
                r3 = rand_range_us(0.5f, 0.9f);
                o2 = small_missile_spawn_us(base, &dv2, 0x32, 0x64, 1, 0, 0xFA, r1, r2, r3, (weapon_table_l01_us + item_weapon_rows_us[0x57])->damage * 0.25f, &v->unk_300->bsphere, 0, 1);
                if (o2 != 0) {
                    o2->parent = m;
                }
            } else {
                r1 = rand_range_us(1.0f, 3.0f);
                r2 = rand_range_us(12.0f, 17.0f);
                r3 = rand_range_us(0.5f, 0.9f);
                o2 = small_missile_spawn_us(&sc[0], &dv2, 0x32, 0x64, 1, 0, 0xFA, r1, r2, r3, (weapon_table_l01_us + item_weapon_rows_us[0x57])->damage * 0.25f, &v->unk_300->bsphere, 0, 1);
                if (o2 != 0) {
                    o2->parent = m;
                }
            }
            agent_shared_ammo_us = agent_shared_ammo_us - 1;
            v->timer = rand_int_us(0x50, 0x78);
        }
        m->collision = m->pclass->collision;
    }
blockF:
    if (v->unk_13C == 1) {
        f32 f;
        v->angle2 = angle_add_us(v->angle2, v->angle);
        f = fast_sin_us(v->angle2);
        f = f * rand_range_us(0.00249999994f, 0.00749999983f);
        m->position.z = m->position.z + f;
        q = m->position;
        q.w = 1.0f;
        if (sphere_frustum_classify_us(&q, 100.0f) != -1) {
            agent_jets_emit_us((AgentSpawnView *)m);
        }
        if (sound_slot_active_for_moby((s32)m, v->unk_318) == 0) {
            v->unk_318 = moby_play_sound_us(9, 4, m);
        }
    }
    if (lvl >= 4) {
        b = m->cur_seq;
        if (b == 2) {
            q = m->matrix[0];
            *(s32 *)&v->target2.x = 0;
            v->target2.y = -fast_atan2_us(vec_length_xy_us(&q), q.z) + -DEG_TO_RAD(80.0f);
            *(s32 *)&v->target2.z = 0;
            *(s32 *)&v->target2.w = 0;
            v->layer.target = v->target2;
        } else if (b == 3) {
            q = m->matrix[0];
            *(s32 *)&v->target2.x = 0;
            v->target2.y = -fast_atan2_us(vec_length_xy_us(&q), q.z) + -DEG_TO_RAD(55.0f);
            *(s32 *)&v->target2.z = 0;
            *(s32 *)&v->target2.w = 0;
            v->layer.target = v->target2;
        }
        {
            f32 k1 = 0.01f, k2 = 0.02f;
            v->unk_270 = 0.45f;
            v->layer.factor = 0.45f;
            joint_layer_drive(m, v->layer2, 4, k1, k2);
            joint_layer_drive(m, &v->layer, 5, k1, k2);
        }
        return 0;
    }
    if ((u32)(lvl - 1) < 3) {
        b = m->cur_seq;
        if (b == 2) {
            q = m->matrix[0];
            *(s32 *)&v->target2.x = 0;
            v->target2.y = -fast_atan2_us(vec_length_xy_us(&q), q.z) + -DEG_TO_RAD(80.0f);
            *(s32 *)&v->target2.z = 0;
            *(s32 *)&v->target2.w = 0;
        } else if (b == 3) {
            q = m->matrix[0];
            *(s32 *)&v->target2.x = 0;
            v->target2.y = -fast_atan2_us(vec_length_xy_us(&q), q.z) + -DEG_TO_RAD(55.0f);
            *(s32 *)&v->target2.z = 0;
            *(s32 *)&v->target2.w = 0;
        }
        v->unk_270 = 1.0f;
        joint_layer_drive(m, v->layer2, 9, 0.01f, 0.02f);
    }
    return 0;
}
/* localdecomp:end func_L01_003C0128 */
