#include "common.h"
#include "names/us/levels/data_01.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/weapon.h"
#include "structs/gameplay_types.h"
#include "structs/enemy.h"

/* localdecomp:start func_L01_0031E488 */
extern s32 level_custom_gravity_us;
extern s32 gravity_cylinder_mode;

extern u8 D_L01_001425C0[];
extern struct WeaponRow weapon_table_l01_us[];
extern s32 carry_platform_us;
extern struct Moby *hero_moby_l01[];
extern void damage_queue(struct Moby *, ShotDamageHeaderView *);
typedef struct {
    vu0_q start, end, velocity;
    u8 *hit;
    BombletSweepOptions *options;
    s32 mode;
    f32 radius, factor0, factor1;
    s32 flags, unknown;
    s32 out90, out94;
    s32 field98;
    s32 pad9C;
} BombletMoveRequest;
typedef struct {
    union {
        f32 lane[4];
        vu0_q q;
    } dir __attribute__((aligned(16)));
    u8 *owner;
    u32 kind;
    u8 type, flag;
    u16 klass;
    f32 power;
    s32 enabled;
} Dmg;
extern BombletSweepOptions bouncer_bomblet_sweep_options_us[];
extern u8 *ball_touched_mobys_us[];
extern f32 bouncer_bomblet_bounce_keep_us, bouncer_bomblet_radius_us, bouncer_bomblet_shadow_size_us, bouncer_bomblet_heavy_radius_us, bouncer_bomblet_heavy_shadow_size_us;
__asm__(".extern D_L01_001DC8E0, 4");
__asm__(".extern D_L01_001DC8EC, 4");
__asm__(".extern D_L01_001DC8F0, 4");
__asm__(".extern D_L01_001DC8FC, 4");
__asm__(".extern D_L01_001DC900, 4");
extern void *explosion_spawn_us(vu0_q *pos, s32 notify, s32 w20, s32 w24, s32 w28, s32 w2C, s16 h32, s16 h30,
                        f32 scale, f32 last, f32 f6C, f32 f68,
                        s16 h18, s16 h1C, s16 h1A, s16 h1E, s16 h16, s16 h3C, s32 w64, s32 owner,
                        s32 u0, s32 u1, s32 u2, s32 u3, s32 u4, s32 u5,
                        s32 w58, s32 w5C, s32 w60, s16 h36);
/* Update of a Bouncer bomblet or Annihilator mine: it bounces under gravity, turns toward the
   nearest enemy within 7 units on a bounce, and explodes when its life ends, it meets a
   destroying surface, or once armed it has something in range. State 2 just removes it. */
void bouncer_bomblet_update_us(struct Moby *obj) {
    extern void gravity_direction_us(u8 *, f32 *, s32);
    extern s32 hero_ground_carry_check(void);
    extern void vec_copy_unless_flag(u8 *, u8 *);
    extern void projectile_curve_update(s32, void *, s32);
    extern void projectile_gravity(u8 *, void *, f32);
    extern s32 shot_bounce_resolve(BombletMoveRequest *, s32);
    extern s32 material_class(s32);
    extern void quat_rotate_vec_us(void *, void *, void *);
    extern s32 ball_damage_us(void *, s32, void *, void *, f32);
    extern s32 moby_is_class_500_to_540_us(void *);
    extern struct DamageRecord *moby_damage_record_us(void *);
    extern f32 vec_distance_us(void *, void *);
    extern void vec_scale_us(void *, void *, f32);
    extern f32 vec3_dot_us(void *, void *);
    extern f32 vec_length_us(void *);
    extern void vec_set_length_us(void *, void *, f32);
    extern void vec3_cross_us(float *, float *, float *);
    extern f32 rand_range_signed_us(f32, f32);
    extern f32 rand_range_us(f32, f32);
    extern void quaternion_from_axis_angle_us(f32 *, u8 *, f32);
    extern s32 moby_play_sound_us(s32, s32, struct Moby *);
    extern s32 timer_tick_short_us(void *);
    extern void weapon_acid_mod_us(void *, s32, s32);
    extern void projectile_curve_release(s32);
    extern void moby_remove_us(struct Moby *);
    extern void blob_shadow_add(struct Moby *, f32);
    f32 normal[4] __attribute__((aligned(16)));
    f32 old[4] __attribute__((aligned(16)));
    struct BouncerBombletVars *vars = obj->pvar;
    f32 scale;

    gravity_direction_us(&obj->position, normal, 1);
    if (hero_ground_carry_check()) {
        vec_copy_unless_flag(&obj->position, &obj->position);
    }
    switch (obj->state) {
    case 0: {
        BombletSweepOptions opt;
        BombletMoveRequest move;
        s32 res, r, hit, n, i;
        f32 radius;
        f32 range;
        f32 factor;
        *(vu0_q *)old = *(vu0_q *)&obj->position;
        vec_add_ab(&obj->position, &obj->position, &vars->velocity);
        projectile_curve_update(vars->trail, &vars->velocity, 0);
        projectile_gravity(&obj->position, &vars->velocity, 0.00405555591f);
        opt = bouncer_bomblet_sweep_options_us[0];
        factor = 1.5f;
        radius = bouncer_bomblet_radius_us;
        if (vars->heavy != 0) {
            radius = bouncer_bomblet_heavy_radius_us;
        }
        move.start = *(vu0_q *)old;
        move.end = *(vu0_q *)&obj->position;
        move.velocity = *(vu0_q *)&vars->velocity;
        move.hit = obj;
        move.options = &opt;
        move.mode = 3;
        move.radius = radius;
        move.factor0 = bouncer_bomblet_bounce_keep_us;
        move.factor1 = factor;
        move.flags = 0;
        move.unknown = 0;
        move.field98 = 0;
        res = shot_bounce_resolve(&move, -1);
        r = material_class(move.out94);
        *(vu0_q *)&obj->position = move.end;
        *(vu0_q *)&vars->velocity = move.velocity;
        quat_rotate_vec_us(obj->matrix, obj->matrix, vars->quat);
        quat_rotate_vec_us(&obj->matrix[1], &obj->matrix[1], vars->quat);
        quat_rotate_vec_us(&obj->matrix[2], &obj->matrix[2], vars->quat);
        if (res > 0) {
            s32 count, k, idx;
            f32 ang;
            {
                f32 v[4] __attribute__((aligned(16)));
                f32 q[4] __attribute__((aligned(16)));
                f32 a[4] __attribute__((aligned(16)));
                f32 b[4] __attribute__((aligned(16)));
                f32 c[4] __attribute__((aligned(16)));
                f32 e[4] __attribute__((aligned(16)));
                count = ball_damage_us(&obj->position, 1, hero_moby_l01[0], 0, 7.0f);
                idx = -1;
                if (count != 0) {
                    f32 best = 10000.0f;
                    for (k = 0; k < count; k++) {
                        struct Moby *o = ball_touched_mobys_us[k];
                        struct DamageRecord *hp;
                        f32 d;
                        if (o->in_view == 0) continue;
                        if (moby_is_class_500_to_540_us(o) != 0) continue;
                        hp = moby_damage_record_us(o);
                        if (hp == 0) continue;
                        if (hp->health <= 0.0f) continue;
                        if (o == 0) continue;
                        if (o->pclass == 0) continue;
                        if (o->pclass->kind != 5) continue;
                        d = vec_distance_us(&o->position, &obj->position);
                        if (d < best) {
                            best = d;
                            idx = k;
                        }
                    }
                    if (idx >= 0) {
                        struct Moby *o = ball_touched_mobys_us[idx];
                        struct DamageRecord *hp = moby_damage_record_us(o);
                        f32 speed;
                        *(vu0_q *)v = *(vu0_q *)&o->position;
                        if (level_custom_gravity_us != 0) {
                            vec_scale_us(q, &o->matrix[2], hp->aim_height);
                            vec_add_ab(v, v, q);
                        } else {
                            v[2] += hp->aim_height;
                        }
                        vec_scale_us(q, normal, vec3_dot_us(normal, &vars->velocity));
                        vec_sub_ab(a, &vars->velocity, q);
                        speed = vec_length_us(a);
                        if (speed != 0.0f) {
                            f32 dot;
                            vec_sub_ab(b, v, &obj->position);
                            dot = vec3_dot_us(b, normal);
                            vec_scale_us(c, normal, dot);
                            vec_sub_ab(e, b, c);
                            if (speed < 0.0666666701f) speed = 0.0666666701f;
                            vec_set_length_us(e, e, speed);
                            vec_add_ab(&vars->velocity, e, q);
                        }
                    }
                }
                *(vu0_q *)v = *(vu0_q *)&vars->velocity;
                v[2] = 0.0f;
                vec3_cross_us(v, v, normal);
                vec_set_length_us(v, v, 1.0f);
                ang = rand_range_signed_us(0.0f, DEG_TO_RAD(30.0f));
                if (fabs_asm(ang) < 0.00001f) {
                    quaternion_from_axis_angle_us(q, (u8 *)normal, ang);
                    quat_rotate_vec_us(v, v, q);
                }
                quaternion_from_axis_angle_us(vars->quat, (u8 *)v, rand_range_us(DEG_TO_RAD(180.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME));
                moby_play_sound_us(0, 0, obj);
            }
        }
        {
            Dmg dmg;
            dmg.owner = obj;
            dmg.kind = 0x01030000;
            dmg.power = (weapon_table_l01_us + D_L01_001425C0[0x13])->damage;
            if (vars->annihilator != 0) {
                dmg.power = (weapon_table_l01_us + D_L01_001425C0[0x3F])->damage * 0.1f;
            }
            hit = 0;
            dmg.enabled = 1;
            dmg.dir.q = *(vu0_q *)&vars->velocity;
            range = 2.0f;
            vec_set_length_us(dmg.dir.lane, dmg.dir.lane, 1.0f);
            dmg.type = 3;
            dmg.dir.lane[3] = 5627.9248046875f;
            dmg.flag = 1;
            dmg.klass = obj->oclass;
            if (vars->heavy != 0) {
                range = 7.0f;
            }
            if (timer_tick_short_us(&vars->life) || (res > 0 && (r == 1 || r == 2))) {
                hit = 1;
            } else if (vars->arm_frames == 0) {
                n = ball_damage_us(&obj->position, 1, hero_moby_l01[0], 0, range);
                for (i = 0; i < n; i++) {
                    struct Moby *o = ball_touched_mobys_us[i];
                    struct DamageRecord *hp = moby_damage_record_us(o);
                    s32 immune = moby_is_class_500_to_540_us(o);
                    if (immune == 0) {
                        if (hp == 0) continue;
                        if (0.0f < hp->health) {
                        } else {
                            continue;
                        }
                        if (hp->hit_delay != 0) continue;
                    }
                    if (vars->annihilator == 0 && o != 0) {
                        s32 k = o->oclass;
                        if (k == 0x19DF || k == 0x19F1 || k == 0x1BC5 || k == 0x1A18 || k == 0x1A1C ||
                            k == 0x1A1F || k == 0x1A13 || k == 0x1666 || k == 0x1AFD || k == 0x1A0A ||
                            k == 0x16CB || k == 0x1BD9) {
                            dmg.power *= 0.5f;
                        }
                    }
                    damage_queue(o, (ShotDamageHeaderView *)&dmg);
                    hit = 1;
                    if (immune == 0) {
                        if (vars->heavy != 0) {
                            weapon_acid_mod_us(o, 0xA6, (s32)obj->parent);
                        } else {
                            weapon_acid_mod_us(o, 0x13, (s32)obj->parent);
                        }
                    }
                    break;
                }
            } else {
                if (--vars->arm_frames < 0) {
                    vars->arm_frames = 0;
                }
            }
        }
        if (hit) {
            moby_play_sound_us(1, 0, obj);
            scale = 0.6f;
            if (vars->heavy != 0) scale = 1.2f;
            if (vars->annihilator != 0 && vars->heavy != 0) scale = 1.0f;
            explosion_spawn_us(&obj->position, 0, 6, 5, 6, 8, 10, 0, scale, 0.0f, 0.0f, 0.0f,
                0, 0, 0, 0, 0, 0, 0,
                carry_platform_us,
                0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            projectile_curve_release(vars->trail);
            moby_remove_us((struct Moby *)obj);
            return;
        }
        break;
    }
    case 2:
        projectile_curve_release(vars->trail);
        moby_remove_us((struct Moby *)obj);
        return;
    }
    scale = bouncer_bomblet_shadow_size_us;
    if (vars->heavy != 0) {
        scale = bouncer_bomblet_heavy_shadow_size_us;
    }
    if (level_custom_gravity_us == 0 && gravity_cylinder_mode == 0) {
        blob_shadow_add(obj, scale);
    }
}
/* localdecomp:end func_L01_0031E488 */
