#include "common.h"
#include "structs/enemy.h"
#include "names/us/levels/data_01.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_camera.h"
#include "structs/moby.h"
#include "structs/shared_camera_records.h"
#include "vu0.h"
#include "structs/weapon.h"
#include "structs/veldin_records.h"
#include "structs/camera_types.h"
#include "structs/particle.h"
extern struct WeaponRow weapon_table_l01_us[];
extern u8 item_weapon_rows_us[];
extern s32 hero_moby __attribute__((section(".data")));
extern void *carry_platform_us;
extern s32 gravity_cylinder_mode;
extern s32 level_custom_gravity_us;

extern void vec_scale_us(void *, void *, f32);
extern f32 rand_range_us(f32, f32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void moby_remove_us(struct Moby *);
extern void blob_shadow_add(void *, f32);
extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);

/* localdecomp:start func_L01_003D48B8 */
typedef struct {
    vu0_v4 velocity;
    vu0_v4 spin;
    s16 timer;
    s16 cooldown;
    s32 big;
    s32 effect;
} QwackDuckEggVars;
typedef struct {
    /* 0x00 */ s32 w[3];
} EggSweepOptions;
extern EggSweepOptions qwack_duck_egg_sweep_options_us;
extern f32 explosion_debris_scale_max;
__asm__(".extern D_L01_001DF440, 4");
extern f32 qwack_duck_egg_sweep_radius_us;
__asm__(".extern D_L01_001DF44C, 4");
extern f32 qwack_duck_egg_shadow_size_us;
__asm__(".extern D_L01_001DF450, 4");
extern f32 qwack_duck_egg_big_shadow_size_us;
__asm__(".extern D_L01_001DF460, 4");
/* A weapon projectile's update (34 places): in flight it moves, spins and sweeps for collisions,
 * steers toward the nearest enemy when its weapon row's level is 2 or more, and explodes on a hit;
 * at that level it also trails particles every frame. */
void qwack_duck_egg_update_us(struct Moby *self) {
    extern void gravity_direction_us(void *, void *, s32);
    extern void vec_copy_unless_flag(void *, void *);
    extern void projectile_curve_update(s32, void *, s32);
    extern f32 vec_length_us(void *);
    extern void vec_set_length_us(void *, void *, f32);
    extern void projectile_gravity(void *, void *, f32);
    extern s32 shot_bounce_resolve(EggSweepQuery *, s32);
    extern s32 material_class(s32);
    extern void quat_rotate_vec_us(void *, void *, void *);
    extern struct DamageRecord *moby_damage_record_us(void *);
    extern s32 moby_is_class_500_to_540_us(void *);
    extern f32 vec_distance_us(void *, void *);
    extern f32 vec3_dot_us(void *, void *);
    extern void vec3_cross_us(void *, void *, void *);
    extern f32 rand_range_signed_us(f32, f32);
    extern void quaternion_from_axis_angle_us(void *, void *, f32);
    extern s32 timer_tick_short_us(void *);
    extern void damage_queue(void *, void *);
    extern void projectile_curve_release(s32);
    extern void gravity_up(void *, void *);
    extern s32 ball_damage_us(void *, s32, void *, s32, f32);
    extern struct Particle *particle_spawn_sprite_us(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern struct Particle *particle_spawn_smoke_us(void *, s32, void *, u32, s32, f32, f32, f32, f32);
    extern void *explosion_spawn_us(vu0_q *pos, s32 notify, s32 w20, s32 w24, s32 w28, s32 w2C, s16 h32, s16 h30,
                        f32 scale, f32 last, f32 f6C, f32 f68,
                        s16 h18, s16 h1C, s16 h1A, s16 h1E, s16 h16, s16 h3C, s32 w64, s32 owner,
                        s32 u0, s32 u1, s32 u2, s32 u3, s32 u4, s32 u5,
                        s32 w58, s32 w5C, s32 w60, s16 h36);
    extern u8 *ball_touched_mobys_us[];
    extern u8 *particle_type_textures_us[];
    vu0_v4 dir;
    vu0_v4 pos;
    struct QwackDuckEggVars *vars = self->pvar;

    gravity_direction_us(&self->position, &dir, 1);
    vec_copy_unless_flag(&self->position, &self->position);
    if (self->state == 0) {
        {
            EggSweepOptions options;
            EggSweepQuery move;
            s32 hits, surface, collided;
            f32 radius;

            pos = self->position;
            vec_add_ab(&self->position, &self->position, &vars->velocity);
            projectile_curve_update(vars->curve_slot, vars, 0);
            vec_set_length_us(&vars->velocity, &vars->velocity, vec_length_us(&vars->velocity) * 0.995f);
            projectile_gravity(&self->position, &vars->velocity, 0.004055556f);
            options = qwack_duck_egg_sweep_options_us;
            move.start = *(vu0_q *)&pos;
            move.end = *(vu0_q *)&self->position;
            move.velocity = *(vu0_q *)&vars->velocity;
            move.options = options.w;
            move.mode = 3;
            move.radius = qwack_duck_egg_sweep_radius_us;
            move.factor0 = explosion_debris_scale_max;
            move.factor1 = 1.5f;
            move.unk_5C = 0.09f;
            move.hit = self;
            move.flags = 0;
            move.unknown = 0;
            move.unk_58 = 1;
            move.unk_50 = 1;
            hits = shot_bounce_resolve(&move, -1);
            surface = material_class(move.material);
            *(vu0_q *)&self->position = move.end;
            *(vu0_q *)&vars->velocity = move.velocity;
            quat_rotate_vec_us(self->matrix, self->matrix, vars->quat);
            quat_rotate_vec_us(&self->matrix[1], &self->matrix[1], vars->quat);
            quat_rotate_vec_us(&self->matrix[2], &self->matrix[2], vars->quat);
            if (hits > 0) {
                if ((weapon_table_l01_us + item_weapon_rows_us[0x8F])->level >= 2) {
                    s32 n = ball_damage_us(&self->position, 1, (void *)hero_moby, 0, 7.0f);
                    s32 best = -1;
                    if (n != 0) {
                        f32 nearest = 10000.0f;
                        s32 i;
                        for (i = 0; i < n; i++) {
                            struct Moby *t = ball_touched_mobys_us[i];
                            struct DamageRecord *h;
                            if (t->in_view != 0 && !moby_is_class_500_to_540_us(t) && (h = moby_damage_record_us(t)) != 0 &&
                                ((h->health <= 0.0f) == 0) && t != 0 && t->pclass != 0 &&
                                t->pclass->kind == 5) {
                                f32 d = vec_distance_us(&t->position, &self->position);
                                if (d < nearest) {
                                    nearest = d;
                                    best = i;
                                }
                            }
                        }
                        if (best >= 0) {
                            struct Moby *t = ball_touched_mobys_us[best];
                            struct DamageRecord *h = moby_damage_record_us(t);
                            vu0_v4 axis, turn, side, to, part, aim;
                            f32 len;
                            axis = t->position;
                            if (level_custom_gravity_us) {
                                vec_scale_us(&turn, &t->matrix[2], h->aim_height);
                                vec_add_ab(&axis, &axis, &turn);
                            } else {
                                axis.z += h->aim_height;
                            }
                            vec_scale_us(&turn, &dir, vec3_dot_us(&dir, &vars->velocity));
                            vec_sub_ab(&side, &vars->velocity, &turn);
                            len = vec_length_us(&side);
                            if (len != 0.0f) {
                                f32 dot;
                                vec_sub_ba(&to, &axis, &self->position);
                                dot = vec3_dot_us(&to, &dir);
                                vec_scale_us(&part, &dir, dot);
                                vec_sub_ab(&aim, &to, &part);
                                if (len < 0.06666667f) {
                                    len = 0.06666667f;
                                }
                                vec_set_length_us(&aim, &aim, len);
                                vec_add_ab(&vars->velocity, &aim, &turn);
                            }
                        }
                    }
                }
                {
                vu0_v4 axis, turn;
                f32 angle, speed;
                axis = vars->velocity;
                axis.z = 0.0f;
                vec3_cross_us(&axis, &axis, &dir);
                vec_set_length_us(&axis, &axis, 1.0f);
                angle = rand_range_signed_us(0.0f, DEG_TO_RAD(30.0f));
                if (fabs_asm(angle) < 1e-05f) {
                    quaternion_from_axis_angle_us(&turn, &dir, angle);
                    quat_rotate_vec_us(&axis, &axis, &turn);
                }
                speed = ((f32)vars->fuse_timer + 1.0f) * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME;
                quaternion_from_axis_angle_us(vars->quat, &axis, rand_range_us(speed, speed));
                moby_play_sound_us(0, 0, self);
                if (vec_length_us(&vars->velocity) <= 0.008333334f) {
                    vars->fuse_timer = 0;
                }
                }
            }
            {
                EggHitDamage hit;
                hit.owner = self;
                hit.flags = 0x01030000;
                hit.unk_20 = 1;
                collided = 0;
                hit.damage = ((struct WeaponRow *)(weapon_table_l01_us + item_weapon_rows_us[0x8F]))->damage;
                hit.dir = vars->velocity;
                vec_set_length_us(&hit.dir, &hit.dir, 1.0f);
                hit.kind = 3;
                hit.dir.w = 5627.925f;
                hit.count = 1;
                hit.oclass = self->oclass;
                radius = 2.0f;
                if (vars->big) {
                    radius = 8.0f;
                }
                if (timer_tick_short_us(&vars->fuse_timer) || (hits > 0 && (u32)(surface - 1) < 2)) {
                    collided = 1;
                } else if (vars->arm_timer == 0) {
                    s32 n = ball_damage_us(&self->position, 1, (void *)hero_moby, 0, radius);
                    s32 i;
                    for (i = 0; i < n; i++) {
                        struct Moby *t = ball_touched_mobys_us[i];
                        struct DamageRecord *h = moby_damage_record_us(t);
                        if (moby_is_class_500_to_540_us(t) || (h != 0 && 0.0f < h->health && h->hit_delay == 0)) {
                            s16 c = t->oclass;
                            if (c != 0x189B && c != 0x1BC3) {
                                damage_queue(t, &hit);
                                collided = 1;
                                break;
                            }
                        }
                    }
                } else {
                    if (--vars->arm_timer < 0) {
                        vars->arm_timer = 0;
                    }
                }
                if (collided) {
                    moby_play_sound_us(1, 0, self);
                    explosion_spawn_us(&self->position, 0, 5, 5, 5, 10, 0, 3, 0.3f, 0.0f, 0.0f, 0.0f,
                                      0, 0, 0, 0, 0, 0, 0x10000, (s32)carry_platform_us, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                                      0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                    projectile_curve_release(vars->curve_slot);
                    moby_remove_us(self);
                    return;
                }
            }
        }
    }
    {
        f32 scale = qwack_duck_egg_shadow_size_us;
        if (vars->big) {
            scale = qwack_duck_egg_big_shadow_size_us;
        }
        if (!level_custom_gravity_us && !gravity_cylinder_mode) {
            blob_shadow_add(self, scale);
        }
    }
    if ((weapon_table_l01_us + item_weapon_rows_us[0x8F])->level >= 2) {
        vu0_v4 vel;
        struct Particle *p;
        s32 i;
        for (i = 0; i < 1; i++) {
            u32 color;
            struct Particle *q;
            pos = self->position;
            pos.x += rand_range_us(-0.02f, 0.02f);
            pos.y += rand_range_us(-0.02f, 0.02f);
            pos.z += rand_range_us(-0.02f, 0.02f);
            gravity_up(&self->position, &vel);
            vec_scale_us(&vel, &vel, rand_range_us(0.4f, 1.0f) * NTSC_FRAME_TIME);
            if (rand_below_us(4)) {
                color = rand_int_us(0x40, 0x64) | 0x5F404000;
            } else {
                /* BUG: the limits are the wrong way round, so this gives 150 to 198. */
                color = (rand_int_us(0x96, 0x64) << 16) | 0x5F002C2C;
            }
            q = particle_spawn_sprite_us(&pos, &vel, rand_int_us(10, 15), color, 1, 0x4F, 0,
                                  58800.0f, 27299.998f, 0.0f, 0);
            if (q != 0) {
                q->texture = *particle_type_textures_us[0x5B];
            }
        }
        gravity_up(&self->position, &vel);
        vec_scale_us(&vel, &vel, rand_range_us(0.4f, 1.0f) * NTSC_FRAME_TIME);
        pos.x += rand_range_us(-0.02f, 0.02f);
        pos.y += rand_range_us(-0.02f, 0.02f);
        pos.z += rand_range_us(-0.02f, 0.02f);
        {
            s32 count = rand_below_us(5) + 1;
            f32 size = rand_range_us(0.25f, 0.4f) * 210000.0f;
            p = particle_spawn_smoke_us(&pos, count, &vel, rand_int_us(0x40, 0x50) | 0x404000, 0, 0.0f, 0.99f, 0.995f, size);
        }
        if (p != 0) {
            p->blend = rand_below_us(2) ? 0x44 : 0x48;
            p->timer = 3;
        }
    }
}
/* localdecomp:end func_L01_003D48B8 */
