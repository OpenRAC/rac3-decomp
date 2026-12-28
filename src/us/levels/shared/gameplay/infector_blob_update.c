#include "common.h"
#include "names/us/levels/data_01.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/vector.h"
#include "structs/hero.h"
#include "structs/weapon.h"
#include "structs/gameplay_types.h"
#include "structs/particle.h"
#include "structs/enemy.h"

/*
 * NTSC-U version of `infector_blob_update` in src/levels/shared/gameplay/gravity_turns_check.c:
 * the sweep uses the bounce factor directly. Gravity and particle steps use the 60 Hz timestep.
 */
/* localdecomp:start func_L01_003DE4F0 */
extern struct DamageRecord *moby_damage_record_us(void *);
extern s32 level_current_us;
extern struct WeaponRow weapon_table_l01_us[];
extern s32 player_bolts_us[];
extern u8 *particle_type_textures_us[];
extern s32 hero_moby[];
typedef struct {
    vu0_v4 pos;
    u8 *owner;
    s32 flags;
    u8 b8;
    u8 b9;
    u16 type;
    f32 scale;
    s32 i10;
} Hit;
extern Vec3f D_L01_001DF5C0_003DE4F0;
extern f32 D_L01_001DF5A4;
__asm__(".extern D_L01_001DF5A4, 4");
extern f32 D_L01_001DF598_003DE4F0;
__asm__(".extern D_L01_001DF598_003DE4F0, 4");
extern f32 D_L01_001DF5A8_003DE4F0;
__asm__(".extern D_L01_001DF5A8_003DE4F0, 4");
extern u8 *ball_touched_mobys_us[];
extern s32 level_custom_gravity_us;
extern s32 gravity_cylinder_mode;
extern s32 D_L01_001DB034;
extern s32 challenge_current_index_us;
extern f32 challenge_mode_bolt_scale_alt_us;
extern f32 challenge_mode_bolt_scale_by_level_us[];
extern u8 kill_bolt_pct_table_us[] __attribute__((section(".sdata")));
extern u8 kill_bolt_pct_table_flagged_us[] __attribute__((section(".sdata")));
extern vu0_v4 coll_hit_point_us_l01;
extern GravityTurnsCheckHelp D_001A7E18_003DE4F0;
extern u8 item_weapon_rows_us[];
extern u8 story_flags_us[];
extern u8 item_xp_us[];
extern u8 moby_kill_counts_us[];

extern struct Hero D_001A4BE0_003DE4F0;



static __inline__ s32 scale_003DE4F0(s32 n) {
    return (f32)n * ((level_current_us == 7 && story_flags_us[0x7B]) ? challenge_mode_bolt_scale_alt_us : challenge_mode_bolt_scale_by_level_us[level_current_us]);
}

static __inline__ void timer_003DE4F0(struct InfectorBlobRecord *q, s32 w, f32 t) {
    struct WeaponRow *row = &weapon_table_l01_us[item_weapon_rows_us[w]];
    q->unk_38 = (s32)(row->damage / q->health * t);
}

static __inline__ void mark_003DE4F0(struct InfectorBlobRecord *q, s32 w) {
    extern void help_show(s32, s32);

    q->infected = 1;
    D_L01_001DB034++;
    if (D_001A7E18_003DE4F0.active == 0 && D_L01_001DB034 >= 6) {
        help_show(0x1518, 0x123);
    }
    timer_003DE4F0(q, w, 600.0f);
}

static __inline__ s32 scaleh_003DE4F0(s32 n) {
    return (f32)n * ((level_current_us == 7 && *(story_flags_us + 0x7B)) ? challenge_mode_bolt_scale_alt_us : challenge_mode_bolt_scale_by_level_us[level_current_us]);
}

static __inline__ void boltsh_003DE4F0(struct Boltsh003DE4F0Record *o, s32 w) {
    extern s32 moby_bolt_pct(u8 *, s32, s32);
    extern s32 challenge_mode_active(void);
    s32 bolts;
    s32 bonus = (player_bolts_us[14] + 49) / 50;
    s32 bits = moby_kill_counts_us[(o->uid >> 1) + (level_current_us << 10)];

    if (((o->uid & 1) ? bits >> 4 : bits) & 8) {
        bolts = moby_bolt_pct(kill_bolt_pct_table_flagged_us, o->unk_B6, o->uid);
    } else {
        bolts = moby_bolt_pct(kill_bolt_pct_table_us, o->unk_B6, o->uid);
    }
    bolts <<= D_001A4BE0_003DE4F0.bolt_mult_exp;
    if (challenge_mode_active() != 0) {
        bolts = scaleh_003DE4F0(bolts);
    }
    ((s32 *)item_xp_us)[w] += bolts + bonus;
}

static __inline__ void bolts_003DE4F0(struct Bolts003DE4F0Record *o, s32 w) {
    extern s32 moby_bolt_pct(u8 *, s32, s32);
    extern s32 challenge_mode_active(void);
    s32 bolts;
    s32 bonus = (player_bolts_us[14] + 49) / 50;
    u16 id = o->uid;
    s32 bits = moby_kill_counts_us[((s16)id >> 1) + (level_current_us << 10)];

    if (((id & 1) ? bits >> 4 : bits) & 8) {
        bolts = moby_bolt_pct(kill_bolt_pct_table_flagged_us, o->unk_B6, o->uid);
    } else {
        bolts = moby_bolt_pct(kill_bolt_pct_table_us, o->unk_B6, o->uid);
    }
    bolts <<= D_001A4BE0_003DE4F0.bolt_mult_exp;
    if (challenge_mode_active() != 0) {
        bolts = scale_003DE4F0(bolts);
    }
    ((s32 *)item_xp_us)[w] += bolts + bonus;
}

static __inline__ void reward_003DE4F0(struct InfectorBlobRecord *q, struct Moby *o, s32 w) {
    extern s32 challenge_kill_bolts(void);
    s32 mode;

    if (q->unk_35 != 0) {
        return;
    }
    if (o->oclass == 0x19DF || o->oclass == 0x19F1 || o->oclass == 0x1BC5 ||
        o->oclass == 0x1A18 || o->oclass == 0x1A1C || o->oclass == 0x1A1F ||
        o->oclass == 0x1A13 || o->oclass == 0x1666 || o->oclass == 0x1AFD ||
        o->oclass == 0x1A0A || o->oclass == 0x16CB || o->oclass == 0x1BD9) {
        return;
    }
    mode = challenge_current_index_us;
    if ((u32)mode < 41) {
        if (mode != 9) {
            ((s32 *)item_xp_us)[w] += challenge_kill_bolts();
        }
        return;
    }
    if (mode == 9) {
        return;
    }
    boltsh_003DE4F0(o, w);
}

static __inline__ void rewardk_003DE4F0(struct InfectorBlobRecord *q, struct Moby *o, s32 i, s32 w) {
    extern s32 challenge_kill_bolts(void);
    s32 mode;

    if (q->unk_35 != 0) {
        return;
    }
    if (o->oclass == 0x19DF || o->oclass == 0x19F1 || o->oclass == 0x1BC5 ||
        o->oclass == 0x1A18 || o->oclass == 0x1A1C || o->oclass == 0x1A1F ||
        o->oclass == 0x1A13 || o->oclass == 0x1666 || o->oclass == 0x1AFD ||
        o->oclass == 0x1A0A || o->oclass == 0x16CB || o->oclass == 0x1BD9) {
        return;
    }
    mode = challenge_current_index_us;
    if ((u32)mode < 41) {
        if (mode != 9) {
            ((s32 *)item_xp_us)[w] += challenge_kill_bolts();
        }
        return;
    }
    if (mode == 9) {
        return;
    }
    bolts_003DE4F0(ball_touched_mobys_us[i], w);
}

/* factor = 1.5f is set before the radius test as in `bouncer_bomblet_update` (L01_0031E788.c):
   the constant pseudo set in another block is moved next to its use by local-alloc and takes $f0
   first. The timer reads the weapon row through a pointer, as the file's `ryno_missile_v2_burst`
   family does. `ball_damage_pushed` returns s32 (its last call's result); the file declares it
   void, so it is called through an alias here. */
void infector_blob_update_us(struct Moby *m) {
    extern void gravity_direction_us(void *, void *, s32);
    extern s32 hero_ground_carry_check(void);
    extern void vec_copy_unless_flag(void *, void *);
    extern s32 timer_tick_us(void *);
    extern s32 timer_tick_short_us(void *);
    extern void projectile_curve_update(s32, void *, s32);
    extern void projectile_curve_release(s32);
    extern f32 vec_length_us(void *);
    extern void vec_set_length_us(void *, void *, f32);
    extern void vec_scale_us(void *, void *, f32);
    extern f32 vec3_dot_us(void *, void *);
    extern void vec3_cross_us(void *, void *, void *);
    extern f32 vec_distance_us(void *, void *);
    extern void quat_rotate_vec_us(void *, void *, void *);
    extern void projectile_gravity(void *, void *, f32);
    extern void gravity_up(void *, void *);
    extern s32 shot_bounce_resolve(void *, s32);
    extern s32 material_class(s32);
    extern s32 ball_damage_us(void *, s32, f32, void *, s32);
    extern s32 moby_is_class_500_to_540_us(void *);
    extern f32 rand_range_signed_us(f32, f32);
    extern void quaternion_from_axis_angle_us(f32, void *, void *);
    extern f32 rand_range_us(f32, f32);
    extern f32 rand_angle_us(void);
    extern s32 rand_int_us(s32, s32);
    extern s32 rand_below_us(s32);
    extern void rand_direction_us(void *, f32, f32);
    extern f32 fast_cos_us(f32);
    extern f32 fast_sin_us(f32);
    extern s32 moby_play_sound_us(s32, s32, void *);
    extern s32 ball_damage_pushed(void *, void *, s32, f32, f32, f32, s32, s32, s32);
    extern struct Particle *particle_spawn_gas_cloud(void *, u32, u32, f32, f32, s32);
    extern u8 *fx_ring_spawn_level(void *, s32, f32, f32);
    extern void moby_set_colour(void *, s32, s32, s32);
    extern struct Particle *particle_spawn_bubble_us(void *, void *, s32, f32, f32);
    extern void particle_spawn_spark_us(void *, void *, s32, f32, f32);
    extern void moby_remove_us(void *);
    extern void blob_shadow_add(void *, f32);
    extern struct Particle *particle_spawn_sprite_us(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
    extern s32 sphere_frustum_classify_us(void *, f32);
    extern void infector_blob_particles_us(void *);
    extern s32 coll_line_us(void *, void *, s32, void *, s32);
    extern void infector_blob_gas(void *);
    vu0_v4 up;
    vu0_v4 old;
    Vec3f ext;
    InfectorBlobSweep sweep;
    vu0_v4 v90;
    vu0_v4 vA0;
    vu0_v4 vB0;
    vu0_v4 vC0;
    vu0_v4 vD0;
    vu0_v4 vE0;
    struct ClassL01_003de4f0Vars *v = m->pvar;
    s32 hits, kind, i, kill;
    f32 radius, factor;
    struct Particle *p;

    gravity_direction_us(&m->position, &up, 1);
    if (hero_ground_carry_check() != 0) {
        vec_copy_unless_flag(&m->position, &m->position);
    }
    timer_tick_us(&v->timer);
    if (m->state == 0) {
        old = m->position;
        vec_add_ab(&m->position, &m->position, v);
        projectile_curve_update(v->curve, v, 0);
        vec_set_length_us(v, v, vec_length_us(v) * 0.995f);
        projectile_gravity(&m->position, v, 0.004055556f);
        ext = D_L01_001DF5C0_003DE4F0;
        factor = 1.5f;
        radius = D_L01_001DF5A4;
        if (level_current_us == 19) {
            radius *= 3.5f;
        }
        sweep.from = old;
        sweep.position = m->position;
        sweep.vel = v->vel;
        sweep.ext = &ext;
        sweep.n = 3;
        sweep.radius = radius;
        sweep.bounce = D_L01_001DF598_003DE4F0;
        sweep.factor = factor;
        sweep.f8C = 0.09f;
        sweep.owner = m;
        sweep.i78 = 0;
        sweep.i7C = 0;
        sweep.i88 = 1;
        sweep.i80 = 1;
        hits = shot_bounce_resolve(&sweep, -1);
        kind = material_class(sweep.result);
        m->position = sweep.position;
        v->vel = sweep.vel;
        quat_rotate_vec_us(m->matrix, m->matrix, v->axis);
        quat_rotate_vec_us(&m->matrix[1], &m->matrix[1], v->axis);
        quat_rotate_vec_us(&m->matrix[2], &m->matrix[2], v->axis);
        if (hits > 0) {
            s32 n, i, best;
            f32 d, dist, bestd, len;
            struct Moby *o;
            struct DamageRecord *q;
            n = ball_damage_us(&m->position, 1, 5.0f, D_001A4BE0_003DE4F0.body_moby, 0);
            if (n != 0) {
                best = -1;
                bestd = 10000.0f;
                for (i = 0; i < n; i++) {
                    o = ball_touched_mobys_us[i];
                    if (o->in_view == 0) continue;
                    if (moby_is_class_500_to_540_us(o) != 0) continue;
                    q = moby_damage_record_us(o);
                    if (q == 0) continue;
                    if (q->health <= 0.0f) continue;
                    if (o == 0) continue;
                    if (o->pclass == 0) continue;
                    if (o->pclass->kind != 5) continue;
                    if (q->infected == 1) continue;
                    dist = vec_distance_us(&o->position, &m->position);
                    if (dist < bestd) {
                        bestd = dist;
                        best = i;
                    }
                }
                if (best >= 0) {
                    struct Moby *target = ball_touched_mobys_us[best];
                    struct DamageRecord *state = moby_damage_record_us(target);
                    v90 = target->position;
                    if (level_custom_gravity_us != 0) {
                        vec_scale_us(&vA0, &target->matrix[2], state->aim_height);
                        vec_add_ab(&v90, &v90, &vA0);
                    } else {
                        v90.z += state->aim_height;
                    }
                    vec_scale_us(&vA0, &up, vec3_dot_us(&up, v));
                    vec_sub_ab(&vB0, v, &vA0);
                    len = vec_length_us(&vB0);
                    if (len != 0.0f) {
                        f32 dot;
                        vec_sub_ba(&vC0, &v90, &m->position);
                        dot = vec3_dot_us(&vC0, &up);
                        vec_scale_us(&vD0, &up, dot);
                        vec_sub_ab(&vE0, &vC0, &vD0);
                        if (len < 0.06666667f) {
                            len = 0.06666667f;
                        }
                        vec_set_length_us(&vE0, &vE0, len);
                        vec_add_ab(v, &vE0, &vA0);
                    }
                }
            }
            v90 = v->vel;
            v90.z = 0.0f;
            vec3_cross_us(&v90, &v90, &up);
            vec_set_length_us(&v90, &v90, 1.0f);
            d = rand_range_signed_us(0.0f, DEG_TO_RAD(30.0f));
            if (fabs_asm(d) < 1e-05f) {
                quaternion_from_axis_angle_us(d, &vA0, &up);
                quat_rotate_vec_us(&v90, &v90, &vA0);
            }
            {
                f32 spin = ((f32)v->timer2 + 1.0f) * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME;
                quaternion_from_axis_angle_us(rand_range_us(spin, spin), v->axis, &v90);
            }
            if (v->timer <= 0) {
                moby_play_sound_us(0, 0, m);
                v->timer = 7;
            }
            if (vec_length_us(v) <= 0.008333334f) {
                v->timer2 = 0;
            }
        }
        {
            s32 n, i;
            struct Moby *o;
            struct DamageRecord *q;
            ((Hit *)&v90)->owner = m;
            ((Hit *)&v90)->flags = 0x1030000;
            ((Hit *)&v90)->scale = 1.0f;
            ((Hit *)&v90)->i10 = 1;
            ((Hit *)&v90)->pos = v->vel;
            kill = 0;
            vec_set_length_us(&((Hit *)&v90)->pos, &((Hit *)&v90)->pos, 1.0f);
            ((Hit *)&v90)->pos.w = 5627.925f;
            ((Hit *)&v90)->b8 = 3;
            ((Hit *)&v90)->b9 = 1;
            ((Hit *)&v90)->type = m->oclass;
            n = ball_damage_us(&m->position, 1, 1.0f, D_001A4BE0_003DE4F0.body_moby, 0);
            for (i = 0; i < n; i++) {
                o = ball_touched_mobys_us[i];
                q = moby_damage_record_us(o);
                if (moby_is_class_500_to_540_us(o) == 0) {
                    if (q == 0) continue;
                    if (((0.0f < q->health) == 0)) continue;
                    if (q->hit_delay != 0) continue;
                }
                if (o->oclass == 0x189B || o->oclass == 0x1BC3) continue;
                if (o->oclass == 0x1D86) continue;
                if (q->health <= 2.0f && q->infected == 0 && ball_touched_mobys_us[i] != 0 &&
                    ((struct Moby *)ball_touched_mobys_us[i])->pclass != 0 && (*(u8 **)&((struct Moby *)ball_touched_mobys_us[i])->pclass)[0x46] == 5 &&
                    moby_is_class_500_to_540_us(ball_touched_mobys_us[i]) == 0) {
                    mark_003DE4F0(q, 0x37);
                    kill = 0;
                    reward_003DE4F0(q, o, 0x37);
                } else {
                    kill = 1;
                }
                break;
            }
        }
        if (timer_tick_short_us(&v->timer2) != 0 || (hits > 0 && (kind == 1 || kind == 2))) {
            kill = 1;
        }
        if (kill != 0) {
            s32 n, i, j, k;
            struct Moby *o;
            struct DamageRecord *q;
            struct Particle *p;
            moby_play_sound_us(1, 0, m);
            n = ball_damage_us(&m->position, 0, 1.0f, m, 0);
            for (i = 0; i < n; i++) {
                q = moby_damage_record_us(ball_touched_mobys_us[i]);
                if (q == 0) continue;
                if (q->infected != 0) continue;
                if (ball_touched_mobys_us[i] == 0) continue;
                if (((struct Moby *)ball_touched_mobys_us[i])->pclass == 0) continue;
                if ((*(u8 **)&((struct Moby *)ball_touched_mobys_us[i])->pclass)[0x46] != 5) continue;
                if (ball_touched_mobys_us[i] == (u8 *)D_001A4BE0_003DE4F0.body_moby) continue;
                if (((struct Moby *)ball_touched_mobys_us[i])->oclass == 0x188A) continue;
                if (((struct Moby *)ball_touched_mobys_us[i])->oclass == 0x1886) continue;
                if (moby_is_class_500_to_540_us(ball_touched_mobys_us[i]) != 0) continue;
                o = ball_touched_mobys_us[i];
                mark_003DE4F0(q, 0x37);
                rewardk_003DE4F0(q, o, i, 0x37);
            }
            ball_damage_pushed(m, &m->position, 0x8000000, 1.5f, 1.0f, 1.0f, 0, 1, 0);
            if (level_custom_gravity_us == 0 && hero_ground_carry_check() == 0) {
                for (j = 0; j < 2; j++) {
                    f32 a = rand_angle_us();
                    f32 r = rand_range_us(0.0f, 0.6f);
                    f32 b = rand_range_us(0.0f, 1.5f);
                    f32 c = rand_range_us(1.5f, 5.5f);
                    s32 life = rand_int_us(100, 160);
                    vC0.x = fast_cos_us(a) * r;
                    vC0.y = fast_sin_us(a) * r;
                    vC0.z = 0.0f;
                    vec_add_ba(&vC0, &vC0, &m->position);
                    particle_spawn_gas_cloud(&vC0, 0x30305020, 0x182810, b, c, life);
                }
            }
            p = fx_ring_spawn_level(&m->position, 5, rand_range_us(2.0f, 2.5f), 1.04f);
            if (p != 0) {
                moby_set_colour(p, 0x52, 0xD1, 5);
            }
            for (k = 0; k < 1; k++) {
                struct Particle *p;
                gravity_up(&m->position, &vC0);
                vec_set_length_us(&vC0, &vC0, -1.0f);
                vec_add_ba(&vC0, &m->position, &vC0);
                *(vu0_q *)&vE0 = 0;
                vE0.x = rand_range_us(-1.0f, 1.0f);
                vE0.y = rand_range_us(-1.0f, 1.0f);
                vE0.z = rand_range_us(0.5f, 1.0f);
                vD0 = vE0;
                vec_set_length_us(&vD0, &vD0, rand_range_us(0.0033333336f, 0.010000001f));
                p = particle_spawn_bubble_us(&vC0, &vD0, 0x8810D162, rand_range_us(0.05f, 0.15f) * 210000.0f,
                                      D_001A4BE0_003DE4F0.pos.z + 1.0f);
                if (p != 0) {
                    p->blend = 0x44;
                }
            }
            if (rand_below_us(3) == 0) {
                rand_direction_us(&vC0, 0.01f, 0.03f);
                vec_scale_us(&vC0, &vC0, 4.0f);
                particle_spawn_spark_us(&m->position, &vC0, 0x4005A182, -1.0f, -0.008333334f);
            }
            if (level_custom_gravity_us == 0 && hero_ground_carry_check() == 0) {
                for (j = 0; j < 1; j++) {
                    struct Particle *p;
                    f32 a = rand_angle_us();
                    f32 r = rand_range_us(0.0f, 2.5f);
                    f32 b = rand_range_us(0.0f, 1.5f);
                    f32 c = rand_range_us(3.0f, 5.0f);
                    s32 life = rand_int_us(100, 160);
                    vC0.x = fast_cos_us(a) * r;
                    vC0.y = fast_sin_us(a) * r;
                    vC0.z = 0.0f;
                    vec_add_ba(&vC0, &vC0, &m->position);
                    p = particle_spawn_gas_cloud(&vC0, 0x5005D152, 0x5D152, b, c, life);
                    if (p != 0) {
                        p->blend = rand_below_us(3) != 0 ? 0x48 : 0x44;
                    }
                }
            }
            projectile_curve_release(v->curve);
            moby_remove_us(m);
            return;
        }
    }
    {
        f32 scale = D_L01_001DF5A8_003DE4F0;
        if (level_custom_gravity_us == 0 && gravity_cylinder_mode == 0) {
            blob_shadow_add(m, scale);
        }
    }
    for (i = 0; i < 1; i++) {
        old = m->position;
        old.x += rand_range_us(-0.1f, 0.1f);
        old.y += rand_range_us(-0.1f, 0.1f);
        old.z += rand_range_us(-0.1f, 0.1f);
        gravity_up(&m->position, &ext);
        vec_scale_us(&ext, &ext, rand_range_us(0.4f, 1.0f) * NTSC_FRAME_TIME);
        p = particle_spawn_sprite_us(&old, &ext, rand_int_us(10, 15), 0x5A182, 1, 0x4F, 0, 0,
                              58800.0f, 27299.998f, 0.0f);
        if (p != 0) {
            p->blend = rand_below_us(2) != 0 ? 0x44 : 0x48;
            p->texture = *particle_type_textures_us[0x1A4 / 4];
        }
    }
    old = m->position;
    old.w = 0.5f;
    if (sphere_frustum_classify_us(&old, 96.0f) > 0) {
        infector_blob_particles_us(m);
        if (level_custom_gravity_us == 0 && hero_ground_carry_check() == 0 && rand_below_us(3) == 0) {
            gravity_up(&m->position, &ext);
            vec_set_length_us(&ext, &ext, -5.0f);
            vec_add_ab(&ext, &m->position, &ext);
            if (coll_line_us(&m->position, &ext, 6, (u8 *)hero_moby[0], 0) != 0) {
                infector_blob_gas(&coll_hit_point_us_l01);
            }
        }
    }
}
/* localdecomp:end func_L01_003DE4F0 */
