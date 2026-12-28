#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

/*
 * NTSC-U version of `annihilator_missile_update` in src/levels/shared/effects/comet_end_fx.c: 1/60
 * s frame times instead of 1/50, the particle lifetime passed unscaled (PAL's (life * 5 + 2) / 6
 * is gone) and NTSC-U's own ranges and sizes. The angle wraps are written as `for` loops: PAL's
 * `while` form gives gcse two more insns, a 793-bucket table instead of 791, and two spill slots
 * (0x1cc/0x1d0) in the other order.
 */
#include "vu0.h"


#include "vu0.h"
extern void moby_play_sound_us(s32, s32, void *);
extern void fe_func_0038CE90(void *, void *, void *);
extern f32 rand_angle_us(void);
extern f32 angle_add_us(f32, f32);
extern s32 fe_func_00382498(s32, s32);
extern void fe_func_0038CE20(f32 *, f32 *, f32);
extern f32 fe_func_0038D160(f32 a, f32 b);
extern f32 vec_distance_xy_us(void *, void *);
#include "vu0.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"
#include "structs/weapon.h"
#include "structs/effects_types.h"
extern vu0_v4 D_L01_001E2A40_00396A20;
extern s32 level_custom_gravity_us;
extern u8 annihilator_missile_trails_us[];
extern u8 D_L01_001E01C0_00396A20[8];

/* localdecomp:start func_L01_00396A20 */
extern struct CollResult coll_result_us;
extern struct Moby *hero_moby[];
extern s32 hero_camera_mode_us[];
extern u8 item_weapon_rows_us[];
extern struct WeaponRow weapon_table_l01_us[];
extern u8 camera_transform_us[];
extern MissileCameraView D_L01_001E2AC0_00396A20[];
extern s32 current_view_index_us;
extern u8 *particle_type_textures_us[];
extern u8 zero_vector_us_l01[8];
extern u8 hero_position_us[];
extern void gravity_direction_us(void *, void *, s32);
extern void blob_shadow_add(void *, f32);
extern s32 hero_ground_carry_check(void);
extern void vec_copy_unless_flag(void *, void *);
extern f32 *fe_func_00382348_00397E98(void *);
extern f32 vec_length_us(void *);
extern f32 fe_func_0038CE68(void *, void *);
extern f32 fast_asin_us(f32);
extern f32 fast_sin_us(f32);
extern f32 fast_cos_us(f32);
extern void fe_func_0038CF68_00397E98(void *, void *, f32);
extern void quaternion_from_axis_angle_us(void *, void *, f32);
extern void quat_rotate_vec_us(void *, void *, void *);
extern f32 vec_distance_us(void *, void *);
extern s32 fe_func_003D3CB0_00397E98(void *, void *, s32, void *, void *);
extern void projectile_curve_update(s32, void *, s32);
extern void annihilator_missile_tail_point(u8 *a0, u8 *a1);
extern void draw_callback_add(void *, void *);
extern void annihilator_missile_draw_callback(u8 *a0);
extern void annihilator_missile_trail_us();
extern void damage_queue(void *, void *);
extern s32 explosion_spawn_us(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern f32 fe_func_0038D160(f32, f32);
extern f32 rand_range_signed_us(f32, f32);
extern f32 rand_range_us(f32, f32);
extern u8 *small_missile_spawn_us(void *, void *, u8, u8, u8, u8, u16, f32, f32, f32, f32, void *, s32, s32);
extern void fe_func_00382760(void *, f32, f32, f32);
extern void debris_spawn_us(void *, void *, s32, s32, s32, u32, s32, s32, s32, s32, f32, f32);
extern struct Particle *particle_spawn_sprite_us(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern s32 fe_func_00382468(s32);
extern void raycast_down_height_us(void *, s32, s32, f32);
extern void gravity_up(void *, void *);
extern struct Particle *particle_spawn_sparkle(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);
extern void particle_spawn_burst(void *, s32, f32, f32, s32, s32, s32, void *, s32, s32, s32, s32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern u8 *bouncer_bomblet_spawn_us(u8 *, float *, s32, s32, s32);
extern void annihilator_missile_blast();
extern void RemoveMobyFromIndexList(void *, void *);
extern void projectile_curve_release(s32);
extern void moby_remove_us(void *);
extern s32 timer_tick_short_us(void *);

/* Per-frame update of an Annihilator missile: turns it toward its target, moves it, records its
   trail, line-tests the step and, on a hit, explodes it according to the weapon's upgrade level
   (level 4 and up also scatters small missiles and debris). It is removed without a blast when it
   leaves the map or is flagged 3, and when its timer runs out or it is too far from the hero. */
void annihilator_missile_update_us(struct Moby *m) {
    MissileVars *vars;
    struct Moby *target;
    vu0_v4 old;
    vu0_v4 up;
    vu0_v4 aim;
    vu0_v4 vel;
    vu0_v4 to_aim;
    vu0_v4 to_me;
    vu0_v4 axis;
    vu0_v4 side;
    vu0_v4 rot;
    MissileDamage hit;
    vu0_v4 v150;
    vu0_v4 v160;
    vu0_v4 mat[3];
    vu0_v4 at;
    vu0_v4 dir;
    struct Moby *owner;
    s32 found;
    s32 level;
    vu0_v4 *trail;
    f32 *info;
    f32 len_aim, len_me, a, t;
    s32 i;
    s32 j, k;
    struct Particle *p;
    s32 n;
    f32 heading;

    vars = m->pvar;
    target = vars->moby;
    old = m->position;
    owner = 0;
    gravity_direction_us(&m->position, &up, 1);
    blob_shadow_add(m, 0.75f);
    if (hero_ground_carry_check() != 0) {
        vec_copy_unless_flag(&m->position, &m->position);
    }
    if (target != 0) {
        info = fe_func_00382348_00397E98(target);
        if (target->state == 0xFE) {
            goto lost;
        } else if (target->state == 0xFD) {
            goto lost;
        } else if (info != 0 && info[0] <= 0.0f) {
        lost:
            vars->moby = 0;
            target = 0;
        } else {
            aim = target->position;
            if (info != 0) {
                fe_func_0038CE20((f32 *)&vel, (f32 *)&target->matrix[2], info[4]);
                vec_add_ab(&aim, &aim, &vel);
            }
        }
    }
    found = 0;
    if (target != 0 && vars->timer < 0x127 && (s8)target->state >= 0 && vars->armed != 0) {
        vel.x = vars->target[0];
        vel.y = vars->target[1];
        vel.z = vars->target[2];
        vel.w = 0.0f;
        vec_sub_ba(&to_aim, &aim, &vel);
        len_aim = vec_length_us(&to_aim);
        vec_sub_ba(&to_me, &m->position, &aim);
        len_me = vec_length_us(&to_me);
        if (len_me != 0.0f && len_aim != 0.0f) {
            a = DEG_TO_RAD(90.0f) - fast_asin_us(fe_func_0038CE68(&to_me, &to_aim) / (len_me * len_aim));
            fe_func_0038CE90(&axis, &to_aim, &to_me);
            fe_func_0038CE90(&side, &to_aim, &axis);
            if (fe_func_0038CE68(&to_me, &side) < 0.0f) {
                a = -a;
            }
            t = a;
            a = len_aim / vars->speed;
            a *= fast_sin_us(t);
            if (100.0f < fabs_asm(a)) {
                a = 0.0f;
            }
            for (; 1.0f < a; a -= 1.0f) {
            }
            for (; a < -1.0f; a += 1.0f) {
            }
            a = fast_asin_us(a);
            fe_func_0038CE20((f32 *)&to_me, (f32 *)&to_me, -1.0f);
            fe_func_0038CF68_00397E98(&to_me, &to_me, 1.0f);
            if (1e-05f < fabs_asm(a)) {
                fe_func_0038CF68_00397E98(&rot, &axis, 1.0f);
                quaternion_from_axis_angle_us(&rot, &rot, a);
                quat_rotate_vec_us(&m->matrix[0], &to_me, &rot);
                fe_func_0038CE90(&m->matrix[1], &m->matrix[0], &up);
                fe_func_0038CF68_00397E98(&m->matrix[1], &m->matrix[1], 1.0f);
                fe_func_0038CE90(&m->matrix[2], &m->matrix[1], &m->matrix[0]);
                vars->dir = m->matrix[0];
            }
            if (vec_distance_us(&aim, &m->position) <= vars->speed
                && fe_func_003D3CB0_00397E98(&m->position, &aim, 0x12, hero_moby[0], 0) == 0) {
                *(vu0_q *)&coll_result_us.pos = *(vu0_q *)&aim;
                coll_result_us.surface = -1;
                found = 1;
                coll_result_us.moby = target;
            }
        }
    } else if (level_custom_gravity_us == 0 || hero_camera_mode_us[0] <= 0) {
        projectile_curve_update(vars->sound, &vars->dir, 0);
        m->matrix[0] = vars->dir;
        fe_func_0038CE90(&m->matrix[1], &m->matrix[0], &up);
        fe_func_0038CF68_00397E98(&m->matrix[1], &m->matrix[1], 1.0f);
        fe_func_0038CE90(&m->matrix[2], &m->matrix[1], &m->matrix[0]);
    }
    if (target != 0) {
        vars->target[0] = aim.x;
        vars->target[1] = aim.y;
        vars->target[2] = aim.z;
    }
    m->matrix[0].w = m->matrix[1].w = m->matrix[2].w = 0.0f;
    fe_func_0038CE20((f32 *)&vel, (f32 *)&m->matrix[0], vars->speed);
    vec_add_ab(&m->position, &m->position, &vel);
    if (target != 0 && target->oclass == 0xCEA) {
        vec_sub_ba(&to_aim, &aim, &m->position);
        if (fe_func_0038CE68(&to_aim, &m->matrix[0]) < 0.0f) {
            vars->moby = 0;
            target = 0;
            found = 0;
        }
    }
    if (m->position.x < 2.0f || 1021.0f < m->position.x
        || m->position.y < 2.0f || 1021.0f < m->position.y
        || m->position.z < 2.0f || 1021.0f < m->position.z
        || m->class_byte == 3) {
        goto kill;
    }
    annihilator_missile_tail_point((u8 *)m, (u8 *)&to_aim);
    trail = (vu0_v4 *)(annihilator_missile_trails_us + vars->trail * 64);
    {
        s32 j;
        for (j = 3; j > 0; j--) {
            trail[j] = trail[j - 1];
        }
    }
    trail[0] = to_aim;
    if (++vars->frames > 3) {
        draw_callback_add(annihilator_missile_draw_callback, m);
    }
    annihilator_missile_trail_us(m, &old);
    to_me = m->position;
    fe_func_0038CE20((f32 *)&axis, (f32 *)&up, -0.25f);
    vec_add_ab(&axis, &m->position, &axis);
    if (fe_func_003D3CB0_00397E98(&to_me, &axis, 2, 0, 0) != 0) {
        fe_func_0038CE20((f32 *)&to_me, (f32 *)&up, 0.25f);
        vec_add_ab(&m->position, &coll_result_us.pos, &to_me);
    }
    hit.flags = 0x1130000;
    hit.vel = vel;
    hit.moby = m;
    hit.damage = (weapon_table_l01_us + item_weapon_rows_us[0x3F])->damage;
    hit.unk_20 = 1;
    fe_func_0038CF68_00397E98(&hit.vel, &hit.vel, 1.5f);
    hit.vel.w = 5627.925f;
    hit.unk_18 = 3;
    hit.unk_19 = 1;
    hit.oclass = m->oclass;
    level = (weapon_table_l01_us + item_weapon_rows_us[0x3F])->level;
    if (found == 0) {
        if (fe_func_003D3CB0_00397E98(&old, &m->position, 0, hero_moby[0], &hit) == 0) {
            goto no_hit;
        }
    } else if (target != 0) {
        damage_queue(target, &hit);
    }
    if (coll_result_us.moby != 0) {
        if (coll_result_us.moby != hero_moby[0] && coll_result_us.moby != (struct Moby *)vars->owner) {
            owner = m;
            m->class_byte = 2;
            m->position = coll_result_us.pos;
        }
    } else if (coll_result_us.surface > 0) {
        m->class_byte = 1;
        m->position = coll_result_us.pos;
    }
    if (level >= 4) {
        fe_func_0038CF68_00397E98(&rot, &coll_result_us.normal, 1.0f);
        vec_add_ab(&side, &coll_result_us.pos, &rot);
        explosion_spawn_us(&side, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, 1.5f, 0.0f, 0.0f, 2.0f,
                          level_custom_gravity_us == 0, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7,
                          0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        heading = fe_func_0038D160((D_L01_001E2AC0_00396A20 + current_view_index_us)->x - m->position.x,
                                (D_L01_001E2AC0_00396A20 + current_view_index_us)->y - m->position.y);
        for (j = 6; j >= 0; j--) {
            f32 a, r, s, u;
            struct WeaponRow *w;
            a = angle_add_us(heading, rand_range_signed_us(0.0f, DEG_TO_RAD(80.0f)));
            v150.x = fast_cos_us(a) * rand_range_us(0.1f, 0.2f);
            v150.y = fast_sin_us(a) * rand_range_us(0.1f, 0.2f);
            v150.z = 0.0f;
            v150.z = rand_range_us(-0.5f, 8.0f) * NTSC_FRAME_TIME;
            side.x += rand_range_us(-0.4f, 0.4f);
            side.y += rand_range_us(-0.4f, 0.4f);
            side.z += rand_range_us(-0.4f, 0.4f);
            r = rand_range_us(1.0f, 3.0f);
            s = rand_range_us(15.0f, 20.0f);
            u = rand_range_us(0.7f, 0.9f);
            w = weapon_table_l01_us + item_weapon_rows_us[0x3F];
            small_missile_spawn_us(&side, &v150, 0x32, 0x64, 1, 0, 0x12C, r, s, u, w->damage * 0.2f, m, 1, 0);
        }
        for (j = 0; j < 2; j++) {
            f32 r, s;
            r = rand_range_us(DEG_TO_RAD(5.0f), DEG_TO_RAD(30.0f));
            s = rand_angle_us();
            fe_func_00382760(&v150, rand_range_us(8.0f, 15.0f) * NTSC_FRAME_TIME, s, r);
            debris_spawn_us(&m->position, &v150, fe_func_00382498(0x64, 0x82), 2, 1, 0x80404040, 0, 1, 0x32, 0x78, 2.5f, 14.6f);
        }
        for (k = 14; k >= 0; k--) {
            f32 a, u, z;
            s32 n;
            n = (s32)rand_range_signed_us(2.0f, 6.0f);
            v150.x = m->position.x + rand_range_us(-0.2f, 0.2f);
            v150.y = m->position.y + rand_range_us(-0.2f, 0.2f);
            v150.z = m->position.z + rand_range_us(-0.2f, 0.2f);
            z = rand_range_us(0.175f, 0.35f);
            u = rand_range_us(7.0f, 10.0f);
            a = angle_add_us(heading, rand_range_signed_us(0.0f, DEG_TO_RAD(80.0f)));
            u *= NTSC_FRAME_TIME;
            v160.x = fast_cos_us(a) * u;
            v160.y = fast_sin_us(a) * u;
            v160.z = 0.0f;
            v160.z = rand_range_us(0.0f, 12.0f) * NTSC_FRAME_TIME;
            p = particle_spawn_sprite_us(&v150, &v160, fe_func_00382498(0x5A, 0x96), 0x273538, n, 0x7F, 0x7F, z * 210000.0f, z * 210000.0f, 0.0040555559f, 1);
            if (p != 0) {
                p->texture = particle_type_textures_us[97][fe_func_00382468(3) + 10];
                p->blend = 0x44;
            }
        }
    }
no_hit:
    if (m->class_byte != 0) {
        if ((weapon_table_l01_us + item_weapon_rows_us[0x3F])->level >= 4) {
            moby_play_sound_us(1, 0, m);
        } else {
            moby_play_sound_us(0, 0, m);
        }
        gravity_direction_us(&m->position, &v150, 1);
        n = 1;
        if (coll_result_us.moby != 0 && coll_result_us.surface <= 0) {
            vec_sub_ab(&v160, &D_L01_001E2A40_00396A20, &m->position);
            fe_func_0038CF68_00397E98(&v160, &v160, 1.0f);
        } else {
            fe_func_0038CF68_00397E98(&v160, &coll_result_us.normal, 1.0f);
            if (0.1f <= fabs_asm(fe_func_0038CE68(&v160, &v150))) {
                n = 0;
            }
        }
        if (n != 0) {
            raycast_down_height_us(&m->position, 0, 0, 0.5f);
        }
        gravity_up(&m->position, &mat[2]);
        side.y = side.x = mat[2].z;
        side.z = -(mat[2].x + mat[2].y);
        fe_func_0038CF68_00397E98(&mat[0], &side, 1.0f);
        fe_func_0038CE90(&mat[1], &mat[0], &mat[2]);
        mat[0].w = mat[1].w = mat[2].w = 0.0f;
        if (level == 0) {
            explosion_spawn_us(&m->position, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 0.6f, 0.0f, 0.0f, 2.0f,
                              0, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7,
                              0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        } else if (level == 1) {
            explosion_spawn_us(&m->position, 1, 0x19, 0x14, 0x14, 0x14, 0x23, 2, 1.0f, 0.0f, 0.0f, 2.0f,
                              0, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7,
                              0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            vec_sub_ba(&rot, &camera_transform_us, &m->position);
            fe_func_0038CF68_00397E98(&rot, &rot, 0.5f);
            vec_add_ab(&at, &m->position, &rot);
            particle_spawn_sparkle(&at, 0x1C, 10.5f, 0.1f, 0xBFFF4020, 2, 1, zero_vector_us_l01, 0.0f, 1);
            particle_spawn_sparkle(&at, 0x1C, 7.5f, 0.1f, 0xBFFF8040, 2, -1, zero_vector_us_l01, 0.0f, 1);
            particle_spawn_sparkle(&at, 0x1C, 5.25f, 0.1f, 0xC0FF8080, 2, 1, zero_vector_us_l01, 0.0f, 1);
            particle_spawn_sparkle(&at, 0x1C, 3.75f, 0.1f, 0xB0FF8080, 2, -1, zero_vector_us_l01, 0.0f, 1);
            particle_spawn_burst(&at, 0x28, 3.6f, 1.4f, 0x46787878, 2, 2, zero_vector_us_l01, 0, 2, 6, 1);
            particle_spawn_burst(&at, 0x28, 6.8f, 1.4f, 0x46787878, 2, -1, zero_vector_us_l01, 1, 2, 6, 1);
            particle_spawn_burst(&at, 0x28, 8.0f, 3.0f, 0x2D787878, 2, 1, zero_vector_us_l01, 1, 2, 6, 1);
            for (i = 0; i < 4; i++) {
                f32 r, s;
                struct Moby *q;
                r = rand_angle_us();
                s = rand_range_us(DEG_TO_RAD(50.0f), DEG_TO_RAD(90.0f));
                fe_func_00382760(&dir, rand_range_us(4.0f, 9.0f) * NTSC_FRAME_TIME, r, s);
                dir.w = 0.0f;
                vec_rotate_by_matrix_us(&dir, &dir, mat);
                q = (struct Moby *)bouncer_bomblet_spawn_us((u8 *)&m->position, (f32 *)&dir, i, 0, 1);
                if (q != 0) {
                    q->parent = m->parent;
                }
            }
        } else if (level == 2) {
            explosion_spawn_us(&m->position, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 1.0f, 0.0f, 0.0f, 2.0f,
                              0, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7,
                              0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            vec_sub_ba(&rot, &camera_transform_us, &m->position);
            fe_func_0038CF68_00397E98(&rot, &rot, 0.5f);
            vec_add_ab(&at, &m->position, &rot);
            particle_spawn_sparkle(&at, 0x1C, 10.5f, 0.1f, 0xBFFF4020, 2, 1, zero_vector_us_l01, 0.0f, 1);
            particle_spawn_sparkle(&at, 0x1C, 7.5f, 0.1f, 0xBFFF8040, 2, -1, zero_vector_us_l01, 0.0f, 1);
            particle_spawn_sparkle(&at, 0x1C, 5.25f, 0.1f, 0xC0FF8080, 2, 1, zero_vector_us_l01, 0.0f, 1);
            particle_spawn_sparkle(&at, 0x1C, 3.75f, 0.1f, 0xB0FF8080, 2, -1, zero_vector_us_l01, 0.0f, 1);
            particle_spawn_burst(&at, 0x28, 3.6f, 1.4f, 0x46787878, 2, 2, zero_vector_us_l01, 0, 2, 6, 1);
            particle_spawn_burst(&at, 0x28, 6.8f, 1.4f, 0x46787878, 2, -1, zero_vector_us_l01, 1, 2, 6, 1);
            particle_spawn_burst(&at, 0x28, 8.0f, 3.0f, 0x2D787878, 2, 1, zero_vector_us_l01, 1, 2, 6, 1);
            for (i = 0; i < 6; i++) {
                f32 r, s;
                struct Moby *q;
                r = rand_angle_us();
                s = rand_range_us(DEG_TO_RAD(50.0f), DEG_TO_RAD(90.0f));
                fe_func_00382760(&dir, rand_range_us(4.0f, 9.0f) * NTSC_FRAME_TIME, r, s);
                dir.w = 0.0f;
                vec_rotate_by_matrix_us(&dir, &dir, mat);
                q = (struct Moby *)bouncer_bomblet_spawn_us((u8 *)&m->position, (f32 *)&dir, i, 0, 1);
                if (q != 0) {
                    q->parent = m->parent;
                }
            }
        } else if (level == 3) {
            explosion_spawn_us(&m->position, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 1.0f, 0.0f, 0.0f, 2.0f,
                              0, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7,
                              0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            vec_sub_ba(&rot, &camera_transform_us, &m->position);
            fe_func_0038CF68_00397E98(&rot, &rot, 0.5f);
            vec_add_ab(&at, &m->position, &rot);
            particle_spawn_sparkle(&at, 0x1C, 10.5f, 0.1f, 0xBFFF4020, 2, 1, zero_vector_us_l01, 0.0f, 1);
            particle_spawn_sparkle(&at, 0x1C, 7.5f, 0.1f, 0xBFFF8040, 2, -1, zero_vector_us_l01, 0.0f, 1);
            particle_spawn_sparkle(&at, 0x1C, 5.25f, 0.1f, 0xC0FF8080, 2, 1, zero_vector_us_l01, 0.0f, 1);
            particle_spawn_sparkle(&at, 0x1C, 3.75f, 0.1f, 0xB0FF8080, 2, -1, zero_vector_us_l01, 0.0f, 1);
            particle_spawn_burst(&at, 0x28, 3.6f, 1.4f, 0x46787878, 2, 2, zero_vector_us_l01, 0, 2, 6, 1);
            particle_spawn_burst(&at, 0x28, 6.8f, 1.4f, 0x46787878, 2, -1, zero_vector_us_l01, 1, 2, 6, 1);
            particle_spawn_burst(&at, 0x28, 8.0f, 3.0f, 0x2D787878, 2, 1, zero_vector_us_l01, 1, 2, 6, 1);
            for (i = 0; i < 6; i++) {
                f32 r, s;
                struct Moby *q;
                r = rand_angle_us();
                s = rand_range_us(DEG_TO_RAD(40.0f), DEG_TO_RAD(75.0f));
                fe_func_00382760(&dir, rand_range_us(4.0f, 12.0f) * NTSC_FRAME_TIME, r, s);
                dir.w = 0.0f;
                vec_rotate_by_matrix_us(&dir, &dir, mat);
                q = (struct Moby *)bouncer_bomblet_spawn_us((u8 *)&m->position, (f32 *)&dir, i, 1, 1);
                if (q != 0) {
                    q->parent = m->parent;
                }
            }
        }
            annihilator_missile_blast(m, &v150, owner);
kill:
            RemoveMobyFromIndexList(m, D_L01_001E01C0_00396A20);
            projectile_curve_release(vars->sound);
            moby_remove_us(m);
    } else if (timer_tick_short_us(&vars->timer) != 0 || 75.0f < vec_distance_xy_us(&m->position, hero_position_us)) {
        RemoveMobyFromIndexList(m, D_L01_001E01C0_00396A20);
        projectile_curve_release(vars->sound);
        moby_remove_us(m);
    }
}
/* localdecomp:end func_L01_00396A20 */
