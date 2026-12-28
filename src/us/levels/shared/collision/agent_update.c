#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/shared_collision_records.h"
#include "common.h"
#include "version.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/weapon.h"
#include "structs/collision_types.h"
#include "structs/enemy.h"
#include "structs/particle.h"


/* localdecomp:start func_L01_003BD298 */
struct AgentVars;
typedef struct AgentMoby {
    u8 pad0[0x10];
    AgentQuad pos;
    u8 state;
    u8 pad21[2];
    u8 unk_23;
    AgentClassCollision *unk_24;
    u8 pad28[0xC];
    u16 flags;
    u8 pad36[0xA];
    u8 pad40[2];
    u8 anim;
    u8 unk_43;
    u8 pad44[4];
    f32 speed;
    u8 pad4C[0x14];
    u8 unk_60;
    u8 pad61[7];
    struct AgentVars *vars;
    u8 pad6C[0xC];
    u32 unk_78;
    u8 pad7C[0x1C];
    s32 collision;
    u8 pad9C[0xE];
    s16 oclass;
    u8 padAC[0xC];
    s32 parent;
    u8 padBC[4];
    vu0_q unk_C0;
    vu0_q unk_D0;
    vu0_q unk_E0;
    AgentQuad rot;
} AgentMoby;
typedef struct AgentVars {
    u8 pad0[0x30];
    f32 unk_30;
    f32 unk_34;
    f32 unk_38;
    f32 unk_3C;
    f32 unk_40;
    u8 pad44[0x18];
    s32 unk_5C;
    f32 unk_60;
    f32 unk_64;
    s32 unk_68;
    u8 pad6C[0xB4];
    vu0_q pos;
    u8 pad130[4];
    u8 goal[8];
    s32 on_slot;
    AgentMoby *moby;
    s32 life_frames;
    u8 pad148[4];
    f32 saved;
    s32 unk_150;
    u8 pad154[8];
    s16 side_slot;
    u8 pad15E[2];
    AgentQuad unk_160;
    AgentQuad start_position;
    AgentQuad target_position;
    AgentQuad goal2;
    AgentQuad unk_1A0;
    u8 pad1B0[0x10];
    s32 unk_1C0;
    u8 pad1C4[4];
    f32 vel_x;
    f32 drop_z;
    AgentMoby *follow;
    f32 unk_1D4;
    u8 pad1D8[0x128];
    AgentMoby *shot_target;
    u8 goal3[4];
    s32 slot;
    u8 pad30C[4];
    f32 unk_310;
    f32 unk_314;
    u8 pad318[8];
    AgentQuad unk_320;
    u8 rate[0xC];
    s32 timer;
    s32 timer2;
    s32 timer3;
} AgentVars;
extern struct Hero D_001A4BE0_003BD298;
extern s32 agent_slots_us[2];
extern u8 item_weapon_rows_us[];
extern struct WeaponRow weapon_table_l01_us[];
extern vu0_q hero_side_points_us[] __attribute__((section(".sdata")));
extern vu0_v4 D_L01_001E2A40_003BD298[];
extern vu0_v4 coll_hit_point_us_l01;
extern u8 *D_L01_00221134_003BD298[];
extern s32 agent_shared_ammo_us;
extern s32 D_L01_001DFBC0_003BD298;

extern s32 agent_tick_us(void *);
extern s32 level_custom_gravity_get(void);
extern void agent_remove(u8 *);
extern void agent_end(u8 *);
extern void agent_path_find(struct Moby *, f32);
extern void agent_take_goal_if_clear(struct Moby *);
extern s32 func_L01_003C1BA8_003BD298(u8 *);
extern void agent_jets_emit_us(AgentSpawnView *);
extern struct AgentRecord *agent_comet_spawn(void *, s32, void *, void *, s32, s32);
extern s32 coll_line_us(void *, void *, s32, struct Moby *, s32);
extern s32 coll_sphere_push(void *, s32, s32, f32);
extern s32 collision_hit_material_us(void);
extern s32 timer_tick_us(void *);
extern void vec_scale_us(void *, void *, f32);
extern void vec3_cross_us(void *, void *, void *);
extern f32 vec_distance_us(void *, void *);
extern f32 vec_distance_xy_us(void *, void *);
extern f32 vec_distance_squared(void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 fast_atan2_us(f32, f32);
extern void mat4_from_mat3_us(void *, void *);
extern f32 angle_add_us(f32, f32);
extern s32 sphere_frustum_classify_us(void *, f32);
extern f32 moby_anim_frame_number(void *);
extern struct DamageRecord *moby_damage_record_us(void *);
extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);
extern f32 rand_range_us(f32, f32);
extern f32 rand_angle_us(void);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_set_state(u8 *, s32, s32);
extern void raycast_to_gravity_center_us(void *, void *, s32, f32, void *);
extern void func_L01_00445208_003BD298(void *, void *, void *, f32, f32, f32);
extern void approach_eased_us(void *, void *, f32, f32, f32, f32);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern void matrix_to_angles_us(void *, void *);
extern void vec_jitter_us(vu0_q *, f32);
extern s32 anim_frame_reached_us(void *, f32);
extern s32 moby_state_entered(u8 *);
extern void walker_step(void *, void *, f32);
extern void walker_move_by(void *, void *);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void walker_gravity_move_to(void *, void *);
extern s32 walker_frame_move_to(void *, void *);
extern struct Particle *particle_spawn_sparkle(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);
extern void gravity_up(u8 *, u8 *);
extern void vec_copy_unless_flag(void *, void *);
extern void target_mark_draw(void *, void *, s32);
extern s32 hero_ground_carry_check(void);
extern s32 random_next_us(void);

/* Update of an Agents of Doom agent, after its targeting tick. While walking it idles, wanders,
   follows the hero, chases its target and jumps between heights; while on one of the hero's slots
   (from V4) it appears, flies to the slot, hovers there and jumps down. It also counts down the
   agent's lifetime and removes it when it is too far from the hero or on a hazard. */
void agent_update_us(AgentMoby *m) {
    AgentVars *v = m->vars;
    AgentQuad pos0;
    AgentQuad t;
    AgentQuad t2;

    if (agent_tick_us(m)) {
        agent_remove((u8 *)m);
        return;
    }
    if (v->on_slot == 0) {
        switch (m->state) {
        case 13:
            if (timer_tick_us(&v->timer2) || v->moby == 0) {
                if (m->unk_43 != 3) moby_anim_blend_us(m, 3, 0, 10);
                moby_set_state((u8 *)m, 12, -1);
            } else {
                walker_set_params(m, 0.00120370381f, v->unk_310 * NTSC_FRAME_TIME, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
                target_mark_draw(&pos0, v->moby, 0);
                walker_frame_move_to(m, &pos0);
            }
            break;
        case 17: {
            s32 hit;
            agent_jets_emit_us((AgentSpawnView *)m);
            hit = 0;
            m->speed = 1.0f;
            if (m->anim == 5) {
                if (anim_frame_reached_us(m, 59.0f)) {
                    hit = 1;
                    if (rand_below_us(2)) {
                        if (m->unk_43 != hit) moby_anim_blend_us(m, 1, 0, 4);
                    } else {
                        if (m->unk_43 != 4) moby_anim_blend_us(m, 4, 0, 4);
                    }
                }
            }
            if (m->anim == 4) {
                if (anim_frame_reached_us(m, 30.0f)) {
                    hit = 1;
                    if (rand_below_us(2)) {
                        if (m->unk_43 != hit) moby_anim_blend_us(m, 1, 0, 4);
                    } else {
                        if (m->unk_43 != 5) moby_anim_blend_us(m, 5, 0, 4);
                    }
                }
            }
            if (m->anim == 1) {
                if (anim_frame_reached_us(m, 35.0f)) {
                    hit = 1;
                    if (rand_below_us(2)) {
                        if (m->unk_43 != 5) moby_anim_blend_us(m, 5, 0, 4);
                    } else {
                        if (m->unk_43 != 4) moby_anim_blend_us(m, 4, 0, 4);
                    }
                }
            }
            if (hit) {
                if (1.5f < vec_distance_us(&m->pos, &D_001A4BE0_003BD298.pos)) {
                    if (m->unk_43 != 3) moby_anim_blend_us(m, 3, 0, 10);
                    moby_set_state((u8 *)m, 12, -1);
                    m->speed = 3.0f;
                }
            }
            break;
        }
        case 12:
            m->flags |= 0x100;
            v->unk_34 = 0.25f;
            v->unk_68 |= 4;
            v->unk_64 = 0.5f;
            v->unk_30 = 0.25f;
            v->unk_60 = DEG_TO_RAD(120.0f);
            v->unk_38 = 0.75f;
            v->unk_3C = 1.0f;
            v->unk_5C = 0;
            v->unk_40 = DEG_TO_RAD(360.0f);
            walker_set_params(m, 0.00120370381f, v->unk_310 * NTSC_FRAME_TIME, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
            walker_frame_move_to(m, &D_001A4BE0_003BD298.pos);
            if (vec_distance_us(&m->pos, &D_001A4BE0_003BD298.pos) < 1.75f) {
                if (v->moby == 0) {
                    if (m->unk_43 != 5) moby_anim_blend_us(m, 5, 0, 10);
                    moby_set_state((u8 *)m, 17, -1);
                    m->speed = 0.5f;
                }
            }
            break;
        case 15:
            if (timer_tick_us(&v->timer2) || v->moby == 0) {
                if (m->unk_43 != 3) moby_anim_blend_us(m, 3, 0, 10);
                moby_set_state((u8 *)m, 14, -1);
            } else {
                walker_set_params(m, 0.00361111108f, v->unk_310 * NTSC_FRAME_TIME, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
                target_mark_draw(&pos0, v->moby, 0);
                walker_gravity_move_to(m, &pos0);
                raycast_to_gravity_center_us(&m->pos, &m->pos, 0, 0.5f, 0);
            }
            break;
        case 14: {
            vu0_q *pp;
            m->flags |= 0x100;
            pp = &m->pos.q;
            v->unk_68 |= 1;
#ifdef VERSION_ASIA
            /* Gives up more than 60 units from the centre of the round world. */
            if (vec_distance_squared(pp, &D_001A4BE0_003BD298.gravity_point) > 3600.0f) {
                agent_end((u8 *)m);
                break;
            }
#endif
            walker_set_params(m, 0.00361111108f, v->unk_310 * NTSC_FRAME_TIME, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
            walker_gravity_move_to(m, &D_001A4BE0_003BD298.pos);
            raycast_to_gravity_center_us(pp, pp, 0, 0.5f, 0);
            if (vec_distance_us(pp, &D_001A4BE0_003BD298.pos) < 1.0f) {
                if (m->unk_43 != 5) moby_anim_blend_us(m, 5, 0, 10);
                moby_set_state((u8 *)m, 0, -1);
                m->speed = 0.5f;
            }
            break;
        }
        case 3: {
            s32 mode;
            f32 ang;
            f32 *yp;
            AgentQuad *vp;
            if (D_001A4BE0_003BD298.gravity_boots_on != 0) {
                moby_set_state((u8 *)m, 12, -1);
                break;
            }
            if (level_custom_gravity_get()) {
                moby_set_state((u8 *)m, 14, -1);
                break;
            }
            if (moby_state_entered((u8 *)m)) {
                AgentMoby *p = (struct AgentMoby *)D_001A4BE0_003BD298.body_moby;
                v->follow = p;
                v->goal2.q = p->pos.q;
                v->target_position.q = p->pos.q;
                v->unk_1A0.q = p->pos.q;
                agent_path_find((struct Moby *)m, 12.0f);
                v->start_position.q = m->pos.q;
                walker_set_params(m, 0.00361111108f, v->unk_310 * NTSC_FRAME_TIME, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
            }
            mode = func_L01_003C1BA8_003BD298((u8 *)m);
            if (mode == 0) {
                agent_take_goal_if_clear((struct Moby *)m);
                pos0.q = *(vu0_q *)&D_001A4BE0_003BD298.pos;
                if (vec_distance_xy_us(&v->unk_1A0, &pos0) > 1.0f) {
                    v->target_position.q = v->follow->pos.q;
                    v->unk_1A0.q = v->follow->pos.q;
                    agent_path_find((struct Moby *)m, 12.0f);
                    v->start_position.q = m->pos.q;
                    v->unk_1C0 = 0;
                }
                vp = &v->target_position;
                if (vec_distance_xy_us(&m->pos, vp) < 0.75f) {
                    v->target_position.q = v->follow->pos.q;
                    v->unk_1A0.q = v->follow->pos.q;
                    agent_path_find((struct Moby *)m, 12.0f);
                    v->start_position.q = m->pos.q;
                    v->unk_1C0 = 0;
                }
                if (vec_distance_xy_us(&m->pos, &v->start_position) > 4.0f) {
                    v->target_position.q = v->follow->pos.q;
                    v->unk_1A0.q = v->follow->pos.q;
                    agent_path_find((struct Moby *)m, 12.0f);
                    v->start_position.q = m->pos.q;
                    v->unk_1C0 = 0;
                }
                v->goal2.q = v->follow->pos.q;
                yp = &m->rot.f[2];
                walker_step(m, vp, m->rot.f[2]);
                ang = fast_atan2_us(v->target_position.f[0] - m->pos.f[0], v->target_position.f[1] - m->pos.f[1]);
                angle_approach(yp, ang, v->goal, DEG_TO_RAD(0.5f), DEG_TO_RAD(0.5f), DEG_TO_RAD(30.0f), 0);
            }
            if (vec_distance_xy_us(&m->pos, &D_001A4BE0_003BD298.pos) < rand_range_us(1.0f, 4.0f)) {
                if (m->unk_43 != 5) moby_anim_blend_us(m, 5, 0, 10);
                moby_set_state((u8 *)m, 0, -1);
                m->speed = 0.5f;
            }
            if (mode == 1) {
                if (v->drop_z <= m->pos.f[2] || fabs_asm(m->pos.f[2] - v->drop_z) < 0.5f) {
                    moby_set_state((u8 *)m, 9, -1);
                } else {
                    moby_set_state((u8 *)m, 10, -1);
                }
                if (m->unk_43 != 8) moby_anim_blend_us(m, 8, 0, 8);
            } else if (mode == 2) {
                u8 x;
                if (v->side_slot != -1) agent_slots_us[v->side_slot] = 0;
                x = weapon_table_l01_us[item_weapon_rows_us[87]].level;
                if (x != 0) if (x < 4) {
                    struct AgentRecord *e = agent_comet_spawn(m, v->slot, &m->pos, D_001A4BE0_003BD298.body_moby->matrix, 1, 0);
                    if (e) e->parent = m->parent;
                }
                agent_end((u8 *)m);
            }
            break;
        }
        case 9: {
            f32 d;
            struct DamageRecord *s;
            vu0_q *pp;
            agent_jets_emit_us((AgentSpawnView *)m);
            pp = &m->pos.q;
            pos0.q = m->pos.q;
            if (moby_state_entered((u8 *)m)) {
                v->vel_x = 0;
                v->unk_1D4 = m->pos.f[2];
                v->unk_160.f[2] = v->drop_z;
                v->unk_150 = 0;
            }
            if (v->moby) {
                s = moby_damage_record_us(v->moby);
                if (vec_distance_xy_us(pp, &v->moby->pos) < 2.0f && v->moby && v->moby->state != 0xFE &&
                    v->moby->state != 0xFD && s && *(f32 *)s > 0.0f && !(v->moby->flags & 2) &&
                    v->moby->oclass != 0x1AE6) {
                    u8 x;
                    if (v->side_slot != -1) agent_slots_us[v->side_slot] = 0;
                    x = weapon_table_l01_us[item_weapon_rows_us[87]].level;
                    if (x != 0) if (x < 4) {
                        struct AgentRecord *e = agent_comet_spawn(m, v->slot, pp, D_001A4BE0_003BD298.body_moby->matrix, 1, 0);
                        if (e) e->parent = m->parent;
                    }
                    agent_end((u8 *)m);
                    break;
                }
            }
            d = moby_anim_frame_number(m);
            if ((m->anim == 8 && 7.0f <= d) || (*(long *)&m->pad40 & 0xFFFF0000) == 0x07FF0000 ||
                m->anim == 6 || (m->anim == 7 && d <= 28.0f)) {
                if (m->pos.f[2] != v->drop_z) {
                    f32 k = 0.166666672f;
                    t.f[0] = fast_cos_us(m->rot.f[2]) * k;
                    t.f[1] = fast_sin_us(m->rot.f[2]) * k;
                    t.f[2] = 0;
                    vec_add_ab(&pos0, &pos0, &t);
                }
            }
            if (m->unk_43 == 6) {
                if (fabs_asm(v->drop_z - m->pos.f[2]) <= 1.35000002f) {
                    if (m->anim == 6) moby_anim_blend_us(m, 7, 0, 0);
                    else moby_anim_blend_us(m, 7, 0, 8);
                } else if (m->anim != 6) {
                    approach_eased_us(&pos0.f[2], &v->vel_x, v->drop_z, 0.00138888892f, 0.00277777785f, 0.0666666701f);
                } else {
                    approach_eased_us(&pos0.f[2], &v->vel_x, v->drop_z, 0.0111111114f, 0.027777778f, 0.633333385f);
                }
            }
            if ((*(long *)&m->pad40 & 0xFFFF0000) == 0x08080000) {
                if (7.0f <= moby_anim_frame_number(m) && m->anim == m->unk_43) {
                    approach_eased_us(&pos0.f[2], &v->vel_x, v->unk_1D4 + 1.35000002f, 0.0194444451f, 0.00555555569f, 0.5f);
                }
                if (m->unk_60 & 2) {
                    v->vel_x = 0;
                    if (m->unk_43 != 6) moby_anim_blend_us(m, 6, 0, 15);
                }
            }
            if (m->anim == 7) {
                if (moby_anim_frame_number(m) <= 28.0f) {
                    approach_eased_us(&pos0.f[2], &v->vel_x, v->drop_z, 0.00833333377f, 0.027777778f, 0.125f);
                }
                if (m->unk_60 & 2) {
                    if (m->unk_43 != 3) moby_anim_blend_us(m, 3, 0, 10);
                    moby_set_state((u8 *)m, 3, -1);
                }
            }
            if (m->unk_43 == 7 && m->anim != m->unk_43 && m->anim != 6) {
                approach_eased_us(&pos0.f[2], &v->vel_x, v->drop_z, 0.00138888892f, 0.00833333377f, 0.0666666701f);
            }
            vec_sub_ab(&t, &pos0, &m->pos);
            walker_move_by(m, &t);
            break;
        }
        case 10: {
            f32 d;
            struct DamageRecord *s;
            vu0_q *pp;
            agent_jets_emit_us((AgentSpawnView *)m);
            pp = &m->pos.q;
            pos0.q = m->pos.q;
            if (moby_state_entered((u8 *)m)) {
                v->vel_x = 0;
                v->unk_1D4 = m->pos.f[2];
                v->unk_160.f[2] = v->drop_z;
                v->unk_150 = 0;
            }
            if (v->moby) {
                s = moby_damage_record_us(v->moby);
                if (vec_distance_xy_us(pp, &v->moby->pos) < 2.0f && v->moby && v->moby->state != 0xFE &&
                    v->moby->state != 0xFD && s && *(f32 *)s > 0.0f && !(v->moby->flags & 2) &&
                    v->moby->oclass != 0x1AE6) {
                    u8 x;
                    if (v->side_slot != -1) agent_slots_us[v->side_slot] = 0;
                    x = weapon_table_l01_us[item_weapon_rows_us[87]].level;
                    if (x != 0) if (x < 4) {
                        struct AgentRecord *e = agent_comet_spawn(m, v->slot, pp, D_001A4BE0_003BD298.body_moby->matrix, 1, 0);
                        if (e) e->parent = m->parent;
                    }
                    agent_end((u8 *)m);
                    break;
                }
            }
            d = moby_anim_frame_number(m);
            if ((m->anim == 8 && 7.0f <= d) || (*(long *)&m->pad40 & 0xFFFF0000) == 0x07FF0000 ||
                m->anim == 6 || (m->anim == 7 && d <= 28.0f)) {
                if (m->pos.f[2] != v->drop_z) {
                    f32 k = 0.216666684f;
                    t.f[0] = fast_cos_us(m->rot.f[2]) * k;
                    t.f[1] = fast_sin_us(m->rot.f[2]) * k;
                    t.f[2] = 0;
                    vec_add_ab(&pos0, &m->pos, &t);
                }
            }
            if (m->unk_43 == 6) {
                if (fabs_asm(v->drop_z - m->pos.f[2]) <= 1.0f && v->vel_x <= 0.0f) {
                    if (m->anim == 6) moby_anim_blend_us(m, 7, 0, 0);
                    else moby_anim_blend_us(m, 7, 0, 8);
                } else {
                    u8 a = m->anim;
                    if (a != 6) approach_eased_us(&pos0.f[2], &v->vel_x, v->drop_z, 0.0111111114f, 0.027777778f, 0.633333385f);
                    if (a == 6) approach_eased_us(&pos0.f[2], &v->vel_x, v->drop_z, 0.0111111114f, 0.027777778f, 0.633333385f);
                }
            }
            if ((*(long *)&m->pad40 & 0xFFFF0000) == 0x08080000) {
                if (7.0f <= moby_anim_frame_number(m) && m->anim == m->unk_43) {
                    approach_eased_us(&pos0.f[2], &v->vel_x, v->drop_z + 4.0f, 0.0194444451f, 0.00555555569f, 1.0f);
                }
                if (m->unk_60 & 2) {
                    if (m->unk_43 != 6) moby_anim_blend_us(m, 6, 0, 15);
                }
            }
            if (m->anim == 7) {
                if (moby_anim_frame_number(m) <= 28.0f) {
                    approach_eased_us(&pos0.f[2], &v->vel_x, v->drop_z, 0.0111111114f, 0.027777778f, 0.633333385f);
                }
                if (m->unk_60 & 2) {
                    if (m->unk_43 != 3) moby_anim_blend_us(m, 3, 0, 10);
                    moby_set_state((u8 *)m, 3, -1);
                }
            }
            if (m->unk_43 == 7 && m->anim != m->unk_43 && m->anim != 6) {
                approach_eased_us(&pos0.f[2], &v->vel_x, v->drop_z, 0.0111111114f, 0.027777778f, 0.633333385f);
            }
            vec_sub_ab(&t, &pos0, &m->pos);
            walker_move_by(m, &t);
            break;
        }
        case 0: {
            s32 hit;
            f32 ang;
            f32 *yp;
            vu0_q *pp;
            if (agent_on_gravity_surface((struct Moby *)m)) {
                AgentQuad mtx[4];
                AgentQuad *rot;
                pos0.q = m->unk_E0;
                rot = &m->rot;
                vec_set_length_us(&pos0, &pos0, -1.0f);
                vec_sub_ba(&t, D_L01_001E2A40_003BD298, &m->pos);
                vec_set_length_us(&t, &t, 1.0f);
                vec3_cross_us(&t, &t, &pos0);
                vec3_cross_us(&t2, &t, &pos0);
                m->unk_C0 = t2.q;
                m->unk_D0 = t.q;
                m->unk_E0 = pos0.q;
                m->rot.q = m->pos.q;
                mat4_from_mat3_us(mtx, &m->unk_C0);
                matrix_to_angles_us(mtx, rot);
            }
            agent_jets_emit_us((AgentSpawnView *)m);
            if (v->shot_target && v->shot_target->state != 0xFE && v->shot_target->state != 0xFD) {
                yp = &m->rot.f[2];
                ang = fast_atan2_us(v->shot_target->pos.f[0] - m->pos.f[0], v->shot_target->pos.f[1] - m->pos.f[1]);
                angle_approach(yp, ang, v->goal3, DEG_TO_RAD(0.5f), DEG_TO_RAD(0.5f), DEG_TO_RAD(30.0f), 0);
            }
            hit = 0;
            if (m->anim == 5) {
                if (anim_frame_reached_us(m, 59.0f)) {
                    hit = 1;
                    if (rand_below_us(2)) {
                        if (m->unk_43 != hit) moby_anim_blend_us(m, 1, 0, 4);
                    } else {
                        if (m->unk_43 != 4) moby_anim_blend_us(m, 4, 0, 4);
                    }
                }
            }
            if (m->anim == 4) {
                if (anim_frame_reached_us(m, 30.0f)) {
                    hit = 1;
                    if (rand_below_us(2)) {
                        if (m->unk_43 != hit) moby_anim_blend_us(m, 1, 0, 4);
                    } else {
                        if (m->unk_43 != 5) moby_anim_blend_us(m, 5, 0, 4);
                    }
                }
            }
            if (m->anim == 1) {
                if (anim_frame_reached_us(m, 35.0f)) {
                    hit = 1;
                    if (rand_below_us(2)) {
                        if (m->unk_43 != 5) moby_anim_blend_us(m, 5, 0, 4);
                    } else {
                        if (m->unk_43 != 4) moby_anim_blend_us(m, 4, 0, 4);
                    }
                }
            }
            if (hit) {
                if (!rand_below_us(3) &&
                    (v->shot_target == 0 || v->shot_target->state == 0xFE || v->shot_target->state == 0xFD) &&
                    !agent_on_gravity_surface((struct Moby *)m) && !level_custom_gravity_get()) {
                    if (m->unk_43 != 2) moby_anim_blend_us(m, 2, 0, 17);
                    moby_set_state((u8 *)m, 1, -1);
                }
                if (4.0f < vec_distance_xy_us(&m->pos, &D_001A4BE0_003BD298.pos) &&
                    !agent_on_gravity_surface((struct Moby *)m) && !level_custom_gravity_get()) {
                    if (m->unk_43 != 3) moby_anim_blend_us(m, 3, 0, 10);
                    moby_set_state((u8 *)m, 3, -1);
                    break;
                }
                if (agent_on_gravity_surface((struct Moby *)m) || level_custom_gravity_get()) {
                    if (2.0f < vec_distance_xy_us(&m->pos, &D_001A4BE0_003BD298.pos)) {
                        if (m->unk_43 != 3) moby_anim_blend_us(m, 3, 0, 10);
                        moby_set_state((u8 *)m, 3, -1);
                    }
                }
            }
            break;
        }
        case 1: {
            f32 ang;
            f32 *yp;
            if (moby_state_entered((u8 *)m)) {
                f32 a;
                f32 b;
                v->unk_64 = 0.400000006f;
                walker_set_params(m, 0.000277777785f, 0.00416666688f, DEG_TO_RAD(6.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(60.0f) * NTSC_FRAME_TIME);
                a = rand_angle_us();
                b = rand_range_us(2.0f, 6.0f);
                qzero(&v->unk_160);
                v->unk_160.f[0] = fast_cos_us(a) * b;
                v->unk_160.f[1] = fast_sin_us(a) * b;
                vec_add_ba(&v->unk_160, &v->unk_160, &D_001A4BE0_003BD298.pos);
                v->unk_68 |= 3;
            }
            walker_step(m, &v->unk_160, m->rot.f[2]);
            yp = &m->rot.f[2];
            ang = fast_atan2_us(v->unk_160.f[0] - m->pos.f[0], v->unk_160.f[1] - m->pos.f[1]);
            angle_approach(yp, ang, v->goal, (DEG_TO_RAD(260.0f) * NTSC_FRAME_TIME_SQUARED), (DEG_TO_RAD(260.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(60.0f) * NTSC_FRAME_TIME, 0);
            if (vec_distance_xy_us(&m->pos, &v->unk_160) <= 0.5f) {
                f32 a;
                f32 b;
                a = rand_angle_us();
                b = rand_range_us(2.0f, 6.0f);
                qzero(&v->unk_160);
                v->unk_160.f[0] = fast_cos_us(a) * b;
                v->unk_160.f[1] = fast_sin_us(a) * b;
                vec_add_ab(&v->unk_160, &v->unk_160, &D_001A4BE0_003BD298.pos);
            }
            if (5.5f < vec_distance_xy_us(&m->pos, &D_001A4BE0_003BD298.pos)) {
                if (m->unk_43 != 3) moby_anim_blend_us(m, 3, 0, 10);
                moby_set_state((u8 *)m, 3, -1);
            }
            break;
        }
        case 5: {
            s32 mode;
            f32 ang;
            f32 *yp;
            AgentQuad *vp;
            vu0_q *pp;
            struct DamageRecord *s;
            if (v->shot_target && v->shot_target->state != 0xFE && v->shot_target->state != 0xFD) {
                yp = &m->rot.f[2];
                ang = fast_atan2_us(v->shot_target->pos.f[0] - m->pos.f[0], v->shot_target->pos.f[1] - m->pos.f[1]);
                angle_approach(yp, ang, v->goal3, DEG_TO_RAD(0.5f), DEG_TO_RAD(0.5f), DEG_TO_RAD(30.0f), 0);
            }
            if (moby_state_entered((u8 *)m) && v->moby) {
                AgentMoby *p;
                walker_set_params(m, 0.00361111108f, v->unk_314 * NTSC_FRAME_TIME, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
                p = v->moby;
                v->follow = p;
                v->goal2.q = p->pos.q;
                v->target_position.q = p->pos.q;
                v->unk_1A0.q = p->pos.q;
                agent_path_find((struct Moby *)m, 12.0f);
                v->start_position.q = m->pos.q;
                m->unk_78 = 0x80202080;
            }
            mode = func_L01_003C1BA8_003BD298((u8 *)m);
            if (mode == 0) {
                agent_take_goal_if_clear((struct Moby *)m);
                pos0.q = v->follow->pos.q;
                if (vec_distance_xy_us(&v->unk_1A0, &pos0) > 1.0f ||
                    (v->moby && D_L01_001DFBC0_003BD298 % 5 == 0 && v->moby->oclass == 0x1AB8)) {
                    v->target_position.q = v->follow->pos.q;
                    v->unk_1A0.q = v->follow->pos.q;
                    agent_path_find((struct Moby *)m, 12.0f);
                    v->start_position.q = m->pos.q;
                    v->unk_1C0 = 0;
                }
                pp = &m->pos.q;
                vp = &v->target_position;
                if (vec_distance_xy_us(pp, vp) < 0.75f) {
                    v->target_position.q = v->follow->pos.q;
                    v->unk_1A0.q = v->follow->pos.q;
                    agent_path_find((struct Moby *)m, 12.0f);
                    v->start_position.q = m->pos.q;
                    v->unk_1C0 = 0;
                }
                if (vec_distance_xy_us(pp, &v->start_position) > 4.0f) {
                    v->target_position.q = v->follow->pos.q;
                    v->unk_1A0.q = v->follow->pos.q;
                    agent_path_find((struct Moby *)m, 12.0f);
                    v->start_position.q = m->pos.q;
                    v->unk_1C0 = 0;
                }
                yp = &m->rot.f[2];
                walker_step(m, vp, m->rot.f[2]);
                ang = fast_atan2_us(v->target_position.f[0] - m->pos.f[0], v->target_position.f[1] - m->pos.f[1]);
                angle_approach(yp, ang, v->goal, DEG_TO_RAD(0.5f), DEG_TO_RAD(0.5f), DEG_TO_RAD(30.0f), 0);
            }
            v->goal2.q = v->follow->pos.q;
            if (mode == 1) {
                if (v->drop_z <= m->pos.f[2] || fabs_asm(m->pos.f[2] - v->drop_z) < 0.5f) {
                    moby_set_state((u8 *)m, 9, -1);
                } else {
                    moby_set_state((u8 *)m, 10, -1);
                }
                if (m->unk_43 != 8) moby_anim_blend_us(m, 8, 0, 8);
            } else if (mode == 2) {
                if (m->unk_43 != 5) moby_anim_blend_us(m, 5, 0, 10);
                moby_set_state((u8 *)m, 0, -1);
                m->speed = 0.5f;
                yp = &m->rot.f[2];
                ang = fast_atan2_us(v->goal2.f[0] - m->pos.f[0], v->goal2.f[1] - m->pos.f[1]);
                angle_approach(yp, ang, v->goal, DEG_TO_RAD(0.5f), DEG_TO_RAD(0.5f), DEG_TO_RAD(30.0f), 0);
            }
            if (v->moby) {
                s = moby_damage_record_us(v->moby);
                if (v->moby == 0 || v->moby->state == 0xFE || v->moby->state == 0xFD || (s && *(f32 *)s <= 0.0f)) {
                    moby_set_state((u8 *)m, 3, -1);
                    if (m->unk_43 != 3) moby_anim_blend_us(m, 3, 0, 10);
                }
                walker_step(m, &v->goal2, m->rot.f[2]);
                if (timer_tick_us(&v->timer3) ||
                    (vec_distance_xy_us(&m->pos, &v->moby->pos) < 2.0f && v->moby && v->moby->state != 0xFE &&
                     v->moby->state != 0xFD && !(v->moby->flags & 2) && v->moby->oclass != 0x1AE6)) {
                    u8 x;
                    if (v->side_slot != -1) agent_slots_us[v->side_slot] = 0;
                    x = weapon_table_l01_us[item_weapon_rows_us[87]].level;
                    if (x != 0) if (x < 4) {
                        struct AgentRecord *e = agent_comet_spawn(m, v->slot, &m->pos, D_001A4BE0_003BD298.body_moby->matrix, 1, 0);
                        if (e) e->parent = m->parent;
                    }
                    agent_end((u8 *)m);
                }
            } else {
                moby_set_state((u8 *)m, 3, -1);
                if (m->unk_43 != 3) moby_anim_blend_us(m, 3, 0, 10);
            }
            break;
        }
        case 11:
            agent_jets_emit_us((AgentSpawnView *)m);
            if (fabs_asm(v->unk_320.f[2] - m->pos.f[2]) > 0.200000003f) {
                func_L01_00445208_003BD298(&m->pos, &v->unk_320, v->rate, 0.000555555569f, 0.000555555569f, 0.0666666701f);
                v->unk_68 |= 4;
            } else {
                moby_set_state((u8 *)m, 5, -1);
                v->timer3 = 420;
                moby_anim_blend_us(m, 3, 0, 0);
                v->unk_68 |= 1;
            }
            break;
        }
    } else if (v->on_slot == 1) {
        switch (m->state) {
        case 16:
            if (timer_tick_us(&v->timer) == 0) {
                u32 c;
                s32 r;
                s32 n;
                struct Particle *e;
                pos0.q = m->pos.q;
                t.q = 0;
                vec_jitter_us(&pos0.q, 0.300000012f);
                c = random_next_us() & 0x2F;
                c |= ((random_next_us() + 0x10) & 0x3F) << 8;
                c |= 0x7F0000;
                c |= 0xFF000000;
                r = random_next_us() % 2;
                n = rand_int_us(20, 40);
                e = particle_spawn_sparkle(&pos0, n, rand_range_us(0.349999994f, 0.600000024f), 0.00100000005f, c, 2, r, &t, -0.00124999997f, 0);
                if (e) {
                    e->blend = 0x48;
                    e->texture = D_L01_00221134_003BD298[0x61][rand_below_us(4)];
                }
                m->flags |= 0x200;
                m->unk_23 += 4;
                m->rot.f[2] = angle_add_us(m->rot.f[2], rand_range_us(100.0f, 1440.0f) * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
            } else {
                m->unk_23 = 0x80;
                m->flags &= ~0x200;
                moby_set_state((u8 *)m, 7, -1);
            }
            break;
        case 6: {
            f32 ang;
            f32 *yp;
            m->collision = 0;
            yp = &m->rot.f[2];
            func_L01_00445208_003BD298(&m->pos, &hero_side_points_us[v->side_slot], &v->saved, rand_range_us(2.0f, 3.0f) * 0.000277777785f,
                              rand_range_us(1.0f, 2.0f) * 0.000277777785f, rand_range_us(3.5f, 5.0f) * NTSC_FRAME_TIME);
            ang = fast_atan2_us(D_001A4BE0_003BD298.pos.x - m->pos.f[0], D_001A4BE0_003BD298.pos.y - m->pos.f[1]);
            angle_approach(yp, ang, v->goal3, DEG_TO_RAD(0.5f), DEG_TO_RAD(0.5f), DEG_TO_RAD(30.0f), 0);
            if (vec_distance_xy_us(&m->pos, &hero_side_points_us[v->side_slot]) < 0.100000001f || agent_shared_ammo_us <= 0) {
                moby_set_state((u8 *)m, 7, -1);
            }
            break;
        }
        case 7: {
            f32 d;
            f32 ang;
            f32 *yp;
            m->collision = 0;
            if (level_custom_gravity_get() || agent_on_gravity_surface((struct Moby *)m)) {
                m->flags |= 0x100;
                m->unk_C0 = ((struct AgentMoby *)D_001A4BE0_003BD298.body_moby)->unk_C0;
                m->unk_D0 = ((struct AgentMoby *)D_001A4BE0_003BD298.body_moby)->unk_D0;
                m->unk_E0 = ((struct AgentMoby *)D_001A4BE0_003BD298.body_moby)->unk_E0;
            }
            d = vec_distance_squared(&m->pos, &D_001A4BE0_003BD298.pos);
            if (100.0f < d) {
                func_L01_00445208_003BD298(&m->pos, &hero_side_points_us[v->side_slot], &v->saved, 0.00111111114f, 0.00111111114f, 0.166666672f);
            } else if (40.0f < d && d < 100.0f) {
                f32 saved;
                pos0.q = m->pos.q;
                saved = v->saved;
                func_L01_00445208_003BD298(&pos0, &hero_side_points_us[v->side_slot], &v->saved, 0.00111111114f, 0.00111111114f, 0.166666672f);
                vec_sub_ba(&t, &pos0, &m->pos);
                vec_set_length_us(&t, &t, 0.200000003f);
                vec_add_ab(&t2, &t, &m->pos);
                if (coll_line_us(&m->pos, &t2, 0, (struct Moby *)m, 0)) {
                    v->saved = saved;
                } else {
                    m->pos.q = pos0.q;
                }
            } else {
                f32 saved;
                pos0.q = m->pos.q;
                saved = v->saved;
                func_L01_00445208_003BD298(&pos0, &hero_side_points_us[v->side_slot], &v->saved, rand_range_us(0.5f, 1.0f) * 0.000277777785f,
                                  rand_range_us(0.5f, 1.0f) * 0.000277777785f, rand_range_us(3.0f, 6.0f) * NTSC_FRAME_TIME);
                vec_sub_ba(&t, &pos0, &m->pos);
                vec_set_length_us(&t, &t, 0.200000003f);
                vec_add_ab(&t2, &t, &m->pos);
                if (coll_line_us(&m->pos, &t2, 0, (struct Moby *)m, 0)) {
                    v->saved = saved;
                } else {
                    m->pos.q = pos0.q;
                }
            }
            if (!level_custom_gravity_get() && !agent_on_gravity_surface((struct Moby *)m)) {
                if (v->shot_target && v->shot_target->state != 0xFE && v->shot_target->state != 0xFD) {
                    yp = &m->rot.f[2];
                    ang = fast_atan2_us(v->shot_target->pos.f[0] - m->pos.f[0], v->shot_target->pos.f[1] - m->pos.f[1]);
                    angle_approach(yp, ang, v->goal3, DEG_TO_RAD(0.5f), DEG_TO_RAD(0.5f), DEG_TO_RAD(30.0f), 0);
                } else if (vec_distance_us(&m->pos, &hero_side_points_us[v->side_slot]) < 0.100000001f) {
                    yp = &m->rot.f[2];
                    vec_add_ab(&pos0, &m->pos, &((struct AgentMoby *)D_001A4BE0_003BD298.body_moby)->unk_C0);
                    ang = fast_atan2_us(pos0.f[0] - m->pos.f[0], pos0.f[1] - m->pos.f[1]);
                    angle_approach(yp, ang, v->goal3, (DEG_TO_RAD(800.0f) * NTSC_FRAME_TIME_SQUARED), (DEG_TO_RAD(800.0f) * NTSC_FRAME_TIME_SQUARED), (DEG_TO_RAD(800.0f) * NTSC_FRAME_TIME), 0);
                } else {
                    yp = &m->rot.f[2];
                    ang = fast_atan2_us(((AgentQuad *)hero_side_points_us)[v->side_slot].f[0] - m->pos.f[0],
                                        ((AgentQuad *)hero_side_points_us)[v->side_slot].f[1] - m->pos.f[1]);
                    angle_approach(yp, ang, v->goal3, DEG_TO_RAD(0.5f), DEG_TO_RAD(0.5f), DEG_TO_RAD(30.0f), 0);
                }
            }
            if (agent_shared_ammo_us > 0) break;
            gravity_up((u8 *)&m->pos, (u8 *)&pos0);
            vec_set_length_us(&pos0, &pos0, -10.0f);
            vec_add_ab(&t2, &m->pos, &((struct AgentMoby *)D_001A4BE0_003BD298.body_moby)->unk_C0);
            vec_set_length_us(&t2, &t2, 5.0f);
            vec_add_ba(&t2, &m->pos, &t2);
            vec_add_ab(&t, &pos0, &t2);
            ((struct AgentMoby *)D_001A4BE0_003BD298.body_moby)->collision = 0;
            if (coll_line_us(&m->pos, &t, 0, (struct Moby *)m, 0)) {
                v->pos = *(vu0_q *)&coll_hit_point_us_l01;
            } else {
                v->pos = *(vu0_q *)&D_001A4BE0_003BD298.pos;
            }
            ((struct AgentMoby *)D_001A4BE0_003BD298.body_moby)->collision = ((struct AgentMoby *)D_001A4BE0_003BD298.body_moby)->unk_24->collision;
            if (level_custom_gravity_get() || agent_on_gravity_surface((struct Moby *)m)) {
                m->flags &= ~0x100;
            }
            moby_set_state((u8 *)m, 8, -1);
            agent_slots_us[v->side_slot] = 0;
            break;
        }
        case 8: {
            f32 a;
            f32 b;
            m->collision = m->unk_24->collision;
            if (hero_ground_carry_check()) vec_copy_unless_flag(&v->pos, &v->pos);
            a = rand_range_us(1.0f, 2.0f) * 0.000277777785f;
            b = rand_range_us(1.0f, 2.0f) * 0.000277777785f;
            func_L01_00445208_003BD298(&m->pos, &v->pos, &v->saved, a, b, rand_range_us(3.0f, 4.0f) * NTSC_FRAME_TIME);
            if (vec_distance_us(&m->pos, &v->pos) < 0.100000001f) {
                v->on_slot = 0;
                v->unk_68 |= 1;
                if (D_001A4BE0_003BD298.gravity_boots_on) moby_set_state((u8 *)m, 12, -1);
                else moby_set_state((u8 *)m, 3, -1);
                if (m->unk_43 != 3) moby_anim_blend_us(m, 3, 0, 0);
            }
            break;
        }
        }
    }
    timer_tick_us(&v->life_frames);
    if (v->life_frames < 30) {
        u32 c;
        s32 r;
        s32 n;
        struct Particle *e;
        pos0.q = m->pos.q;
        t.q = 0;
        vec_jitter_us(&pos0.q, 0.300000012f);
        c = random_next_us() & 0x2F;
        c |= ((random_next_us() + 0x10) & 0x3F) << 8;
        c |= 0x7F0000;
        c |= 0xFF000000;
        r = random_next_us() % 2;
        n = rand_int_us(20, 40);
        e = particle_spawn_sparkle(&pos0, n, rand_range_us(0.5f, 0.75f), 0.00100000005f, c, 2, r, &t, -0.00124999997f, 0);
        if (e) {
            e->blend = rand_below_us(4) ? 0x48 : 0x44;
            e->texture = D_L01_00221134_003BD298[0x61][rand_below_us(4)];
        }
        m->flags |= 0x200;
        m->unk_23 -= 4;
        m->rot.f[2] = angle_add_us(m->rot.f[2], rand_range_us(100.0f, 1440.0f) * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
        if (v->life_frames <= 0) agent_remove((u8 *)m);
    }
    {
        f32 d = 0.0f;
        if (D_L01_001DFBC0_003BD298 % 60 == 0) {
            d = vec_distance_squared(&m->pos, &D_001A4BE0_003BD298.pos);
            if (625.0f < d) {
                u8 x;
                if (v->side_slot != -1) agent_slots_us[v->side_slot] = 0;
                x = weapon_table_l01_us[item_weapon_rows_us[87]].level;
                if (x != 0) if (x < 4) {
                    struct AgentRecord *e = agent_comet_spawn(m, v->slot, &m->pos, D_001A4BE0_003BD298.body_moby->matrix, 1, 0);
                    if (e) e->parent = m->parent;
                }
                agent_end((u8 *)m);
            }
            if (coll_sphere_push(&m->pos, 0, (s32)m, 0.100000001f)) {
                if (collision_material_is_hazard(collision_hit_material_us())) {
                    u8 x;
                    if (v->side_slot != -1) agent_slots_us[v->side_slot] = 0;
                    x = weapon_table_l01_us[item_weapon_rows_us[87]].level;
                    if (x != 0) if (x < 4) {
                        struct AgentRecord *e = agent_comet_spawn(m, v->slot, &m->pos, D_001A4BE0_003BD298.body_moby->matrix, 1, 0);
                        if (e) e->parent = m->parent;
                    }
                    agent_end((u8 *)m);
                }
            }
        }
        if (v->on_slot) return;
        if (400.0f < d || 4.0f < fabs_asm(D_001A4BE0_003BD298.pos.z - m->pos.f[2])) {
            if (agent_on_gravity_surface((struct Moby *)m)) return;
            if (level_custom_gravity_get()) return;
            pos0.q = m->pos.q;
            pos0.f[3] = 0.25f;
            if (sphere_frustum_classify_us(&pos0, 64.0f) > 0) return;
            gravity_up((u8 *)D_L01_001E2A40_003BD298, (u8 *)&t);
            vec_scale_us(&t, &t, -10.0f);
            vec_add_ba(&t2, D_L01_001E2A40_003BD298, &t);
            if (coll_line_us(D_L01_001E2A40_003BD298, &t2, 16, (struct Moby *)m, 0)) {
                if (collision_material_is_hazard(collision_hit_material_us())) {
                    agent_remove((u8 *)m);
                } else {
                    AgentQuad t3;
                    AgentQuad t4;
                    t3.q = *(vu0_q *)&coll_hit_point_us_l01;
                    vec_scale_us(&t4, &D_L01_001E2A40_003BD298[2], -1.0f);
                    vec_add_ab(&m->pos, &t3, &t4);
                }
            }
            if (!agent_on_gravity_surface((struct Moby *)m) && !level_custom_gravity_get()) {
                if (m->unk_43 != 2) moby_anim_blend_us(m, 2, 0, 17);
                moby_set_state((u8 *)m, 1, -1);
            } else {
                if (m->unk_43 != 3) moby_anim_blend_us(m, 3, 0, 10);
                moby_set_state((u8 *)m, 3, -1);
            }
        }
    }
}
/* localdecomp:end func_L01_003BD298 */
