#include "common.h"
#include "structs/enemy.h"
#include "names/levels/data_18.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_18.h"
#include "names/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/globals_vehicles.h"
#include "structs/vehicles_types.h"
#include "structs/particle.h"

/* localdecomp:start func_L18_0033F208 */
extern u8 *vehicle_shot_trail_texture[];
extern s32 hero_moby[];
extern struct CollisionResult collision_result;
extern u8 D_L18_001D6700;
__asm__(".extern D_L18_001D6700, 64");
/* Update of a homing missile: speeds up, turns towards its target, leaves a smoke and ember
   trail, and explodes into pieces when it hits something. It is removed when its timer ends or
   it leaves the world. */
void vehicle_missile_update(struct Moby *moby) {
    extern void approach_float(f32 *, f32, f32);
    extern void vec_set_length(void *, void *, f32);
    extern struct DamageRecord *moby_damage_record(void *);
    extern f32 fast_atan2(f32, f32);
    extern f32 vec_distance_xy(void *, void *);
    extern void angle_approach(f32 *, f32 *, f32, f32, f32, f32, s32);
    extern f32 rand_range(f32, f32);
    extern struct Particle *particle_spawn_ember(void *, void *, s32, s32, u32, s32, f32, f32, f32, f32, f32);
    extern void vec_rotate_by_matrix(void *, void *, void *);
    extern f32 rand_angle(void);
    extern void vec_rotate_axis(void *, void *, void *, f32);
    extern s32 particle_spawn_trailing_spark(void *, void *, u32, u32, s32, s32, f32);
    extern s32 coll_line(void *, void *, s32, s32, s32);
    extern s32 timer_tick(void *);
    extern void moby_remove(void *);
    extern void blast_pieces_spawn(void *, void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
        f32, f32, f32, f32, f32, f32, f32);
    vu0_v4 velocity;
    vu0_v4 tmp;
    vu0_v4 random_vec;
    vu0_v4 spark_velocity;
    vu0_v4 *random_ptr;
    vu0_v4 *pos;
    VehicleMissileVars *vars;
    struct DamageRecord *target;
    f32 yaw, pitch;
    f32 scale;
    struct Particle *particle;
    vars = moby->pvar;
    approach_float(&vars->speed, 1.4000000953674316f, 0.04000000283122063f);
    vec_set_length(&velocity, &moby->matrix[0], vars->speed);
    if (vars->target) {
        target = moby_damage_record(vars->target);
        if (target) {
            tmp = vars->target->position;
            tmp.z += target->aim_height;
            yaw = fast_atan2(tmp.x - moby->position.x, tmp.y - moby->position.y);
            scale = vec_distance_xy(&tmp, &moby->position);
            pitch = fast_atan2(scale, moby->position.z - tmp.z);
            angle_approach(&moby->rotation.z, &vars->yaw_rate, yaw, 0.007679448928683996f, 0.007679448928683996f, 0.06981317698955536f, 0);
            angle_approach(&moby->rotation.y, &vars->pitch_rate, pitch, 0.007679448928683996f, 0.007679448928683996f, 0.06981317698955536f, 0);
        }
    }
    pos = &moby->position;
    *(vu0_q *)&random_vec = 0;
    random_vec.x = rand_range(-1.0f, 1.0f);
    random_vec.y = rand_range(-1.0f, 1.0f);
    random_vec.z = rand_range(-1.0f, 1.0f);
    tmp = random_vec;
    scale = rand_range(0.1f, 0.2f) * 0.020000001415610313f;
    vec_set_length(&tmp, &tmp, scale);
    random_ptr = &random_vec;
    scale = -rand_range(0.0020000000949949026f, 0.020000001415610313f);
    vec_set_length(random_ptr, &velocity, scale);
    vec_add_ab(&tmp, &tmp, &random_vec);
    scale = rand_range(0.0f, 1.0f) * vars->speed;
    vec_set_length(random_ptr, &velocity, scale);
    vec_add_ab(&random_vec, &random_vec, &moby->position);
    particle = particle_spawn_ember(random_ptr, &tmp, 50, 127, 0x606060, 3, 40000.0f, 1000.0f, 1.0f, -0.00019999999494757503f, 0.0f);
    if (particle) {
        particle->texture = vehicle_shot_trail_texture[0][0];
        particle->blend = 0x44;
    }
    particle_spawn_ember(pos, &tmp, 5, 127, 0xB0B0B0, 3, 40000.0f, 1000.0f, 1.0f, -0.00039999998989515007f, 0.0f);
    *(vu0_q *)&spark_velocity = 0;
    spark_velocity.z = 0.02f;
    vec_rotate_by_matrix(&spark_velocity, &spark_velocity, &moby->matrix[0]);
    scale = rand_angle();
    vec_rotate_axis(&spark_velocity, &spark_velocity, &moby->matrix[0], scale);
    particle_spawn_trailing_spark(random_ptr, &spark_velocity, 0x4F007FFF, 0x1FFFFFFF, 4, 1, 20000.0f);
    tmp = moby->position;
    vec_add_ab(&moby->position, &moby->position, &velocity);
    if (moby->position.x < 0.0f || moby->position.y < 0.0f || moby->position.z < 0.0f) {
        moby_remove(moby);
        return;
    }
    if (coll_line(&tmp, &moby->position, 0, hero_moby[0], 0)) {
        if (collision_result.hit) {
            if (collision_result.hit != moby->parent) {
                moby->class_byte = 2;
                moby->position = collision_result.pos;
            }
        } else if (collision_result.count > 0) {
            moby->class_byte = 1;
            moby->position = collision_result.pos;
        }
    } else if (timer_tick(&vars->timer)) {
        moby_remove(moby);
        return;
    }
    if (moby->class_byte) {
        blast_pieces_spawn(moby, &D_L18_001D6700, 0, 0, 3, 16, -1, 0, 0, -1, 0, 0x1010000,
            2.0f, 6.0f, 1.0f, 0.5f, 9.0f, 1.0f, 15.0f);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L18_0033F208 */
