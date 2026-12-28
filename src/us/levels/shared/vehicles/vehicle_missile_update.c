#include "common.h"
#include "structs/enemy.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_18.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

#include "vu0.h"
#include "structs/moby.h"
#include "structs/globals_vehicles.h"
#include "structs/vehicles_types.h"

/* localdecomp:start func_L18_0033E9A8 */
extern u8 *vehicle_shot_trail_texture_us[];
extern s32 hero_moby[];
extern struct CollisionResult collision_result_l18_us;
extern u8 D_L18_001D6700_0033E9A8;
__asm__(".extern D_L18_001D6700_0033E9A8, 64");
/* Update of a homing missile: speeds up, turns towards its target, leaves a smoke and ember
   trail, and explodes into pieces when it hits something. It is removed when its timer ends or it
   leaves the world. */
void vehicle_missile_update_us(struct Moby *moby) {
    extern void approach_float_us(f32 *, f32, f32);
    extern void vec_set_length_us(void *, void *, f32);
    extern struct DamageRecord *moby_damage_record_us(void *);
    extern f32 fast_atan2_us(f32, f32);
    extern f32 vec_distance_xy_us(void *, void *);
    extern void angle_approach(f32 *, f32 *, f32, f32, f32, f32, s32);
    extern f32 rand_range_us(f32, f32);
    extern struct Particle *particle_spawn_ember_us(void *, void *, s32, s32, u32, s32, f32, f32, f32, f32, f32);
    extern void vec_rotate_by_matrix_us(void *, void *, void *);
    extern f32 rand_angle_us(void);
    extern void vec_rotate_axis_us(void *, void *, void *, f32);
    extern s32 particle_spawn_trailing_spark(void *, void *, u32, u32, s32, s32, f32);
    extern s32 coll_line_us(void *, void *, s32, s32, s32);
    extern s32 timer_tick_us(void *);
    extern void moby_remove_us(void *);
    extern void blast_pieces_spawn_us(void *, void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
        f32, f32, f32, f32, f32, f32, f32);
    vu0_v4 velocity;
    vu0_v4 v;
    vu0_v4 temp;
    vu0_v4 rotation;
    vu0_v4 *temp_ptr;
    vu0_v4 *pos;
    VehicleMissileVars *vars;
    struct DamageRecord *target;
    f32 yaw, pitch;
    f32 scale;
    struct Particle *particle;
    vars = moby->pvar;
    approach_float_us(&vars->speed, 1.1666667461395264f, 0.02777777798473835f);
    vec_set_length_us(&velocity, &moby->matrix[0], vars->speed);
    if (vars->target) {
        target = moby_damage_record_us(vars->target);
        if (target) {
            v = vars->target->position;
            v.z += target->aim_height;
            yaw = fast_atan2_us(v.x - moby->position.x, v.y - moby->position.y);
            scale = vec_distance_xy_us(&v, &moby->position);
            pitch = fast_atan2_us(scale, moby->position.z - v.z);
            angle_approach(&moby->rotation.z, &vars->yaw_rate, yaw, (DEG_TO_RAD(1100.0f) * NTSC_FRAME_TIME_SQUARED), (DEG_TO_RAD(1100.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(200.0f) * NTSC_FRAME_TIME, 0);
            angle_approach(&moby->rotation.y, &vars->pitch_rate, pitch, (DEG_TO_RAD(1100.0f) * NTSC_FRAME_TIME_SQUARED), (DEG_TO_RAD(1100.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(200.0f) * NTSC_FRAME_TIME, 0);
        }
    }
    pos = &moby->position;
    *(vu0_q *)&temp = 0;
    temp.x = rand_range_us(-1.0f, 1.0f);
    temp.y = rand_range_us(-1.0f, 1.0f);
    temp.z = rand_range_us(-1.0f, 1.0f);
    v = temp;
    scale = rand_range_us(0.1f, 0.2f) * NTSC_FRAME_TIME;
    vec_set_length_us(&v, &v, scale);
    temp_ptr = &temp;
    scale = -rand_range_us(0.0016666668234393f, NTSC_FRAME_TIME);
    vec_set_length_us(temp_ptr, &velocity, scale);
    vec_add_ab(&v, &v, &temp);
    scale = rand_range_us(0.0f, 1.0f) * vars->speed;
    vec_set_length_us(temp_ptr, &velocity, scale);
    vec_add_ab(&temp, &temp, &moby->position);
    particle = particle_spawn_ember_us(temp_ptr, &v, 60, 127, 0x606060, 3, 40000.0f, 1000.0f, 1.0f, -0.00019999999494757503f, 0.0f);
    if (particle) {
        particle->texture = vehicle_shot_trail_texture_us[0][0];
        particle->blend = 0x44;
    }
    particle_spawn_ember_us(pos, &v, 6, 127, 0xB0B0B0, 3, 40000.0f, 1000.0f, 1.0f, -0.00039999998989515007f, 0.0f);
    *(vu0_q *)&rotation = 0;
    rotation.z = 0.02f;
    vec_rotate_by_matrix_us(&rotation, &rotation, &moby->matrix[0]);
    scale = rand_angle_us();
    vec_rotate_axis_us(&rotation, &rotation, &moby->matrix[0], scale);
    particle_spawn_trailing_spark(temp_ptr, &rotation, 0x4F007FFF, 0x1FFFFFFF, 5, 1, 20000.0f);
    v = moby->position;
    vec_add_ab(&moby->position, &moby->position, &velocity);
    if (moby->position.x < 0.0f || moby->position.y < 0.0f || moby->position.z < 0.0f) {
        moby_remove_us(moby);
        return;
    }
    if (coll_line_us(&v, &moby->position, 0, hero_moby[0], 0)) {
        if (collision_result_l18_us.hit) {
            if (collision_result_l18_us.hit != moby->parent) {
                moby->class_byte = 2;
                moby->position = collision_result_l18_us.pos;
            }
        } else if (collision_result_l18_us.count > 0) {
            moby->class_byte = 1;
            moby->position = collision_result_l18_us.pos;
        }
    } else if (timer_tick_us(&vars->timer)) {
        moby_remove_us(moby);
        return;
    }
    if (moby->class_byte) {
        blast_pieces_spawn_us(moby, &D_L18_001D6700_0033E9A8, 0, 0, 3, 16, -1, 0, 0, -1, 0, 0x1010000,
            2.0f, 6.0f, 1.0f, 0.5f, 9.0f, 1.0f, 15.0f);
        moby_remove_us(moby);
    }
}
/* localdecomp:end func_L18_0033E9A8 */
