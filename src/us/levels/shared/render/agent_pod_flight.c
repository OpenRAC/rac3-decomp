#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_render.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L01_0035D2C0 */
extern struct CollResult coll_result_us;

/* Flies an Agents of Doom pod for one frame. Landing in a liquid splashes and ends it; hitting
   something, running out of time or nearly stopping makes it let its agents out. */
void agent_pod_flight_us(struct Moby *pod)
{
    extern void projectile_curve_update(s32, void *, s32);
    extern void projectile_gravity(void *, void *, f32);
    extern s32 coll_sphere_push(void *, s32, void *, f32);
    extern u32 collision_hit_material_us(void);
    extern u8 *fx_ring_spawn_level(void *, s32, f32, f32);
    extern f32 rand_angle_us(void);
    extern f32 rand_range_us(f32, f32);
    extern f32 fast_cos_us(f32);
    extern f32 fast_sin_us(f32);
    extern s32 rand_int_us(s32, s32);
    extern s32 rand_below_us(s32);
    extern void particle_spawn_falling_us(void *, void *, s32, s32);
    extern void moby_set_state(void *, s32, s32);
    extern s32 coll_line_us(void *, void *, s32, void *, s32);
    extern s32 timer_tick_us(void *);
    extern f32 vec_length_us(void *);
    vu0_v4 old, pos, velocity;
    vu0_v4 *velocity_ptr;
    struct AgentPodVars *vars;
    u8 *particle;
    u32 material;
    s32 i, life, kind;
    f32 angle, speed;
    old = pod->position;
    vars = pod->pvar;
    projectile_curve_update(vars->shadow, vars, 0);
    projectile_gravity(&pod->position, vars, 0.00305555575f);
    vec_add_ab(&pod->position, vars, &pod->position);
    if (coll_sphere_push(&pod->position, 16, pod, 0.1f)) {
        material = collision_hit_material_us();
        if (material < 2 || material == 11) {
            qzero(vars);
            vars->landed = 1;
            vars->velocity.z = -0.0250000022f;
            pos.x = pod->position.x;
            pos.y = pod->position.y;
            pos.z = coll_result_us.pos.z;
            particle = fx_ring_spawn_level(&pos, 3, 2.0f, 1.025f);
            if (particle) particle[0x23] = 0x70;
            velocity_ptr = &velocity;
            for (i = 0; i < 16; i++) {
                angle = rand_angle_us();
                speed = rand_range_us(0.0f, 0.0500000045f);
                velocity.x = fast_cos_us(angle) * speed;
                velocity.y = fast_sin_us(angle) * speed;
                velocity.z = rand_range_us(0.0500000045f, 0.108333342f);
                life = rand_int_us(90, 120);
                kind = rand_below_us(2);
                particle_spawn_falling_us(&pos, velocity_ptr, kind, life);
            }
            moby_set_state(pod, 1, -1);
        } else if (coll_result_us.surface > 0) {
            moby_set_state(pod, 2, -1);
        }
    } else if (coll_line_us(&old, &pod->position, 16, pod, 0)) {
        if (collision_hit_material_us() == 0 && vars->velocity.z < 0.0f) {
            qzero(vars);
            vars->landed = 1;
            vars->velocity.z = -0.0250000022f;
            pos.x = pod->position.x;
            pos.y = pod->position.y;
            pos.z = coll_result_us.pos.z;
            particle = fx_ring_spawn_level(&pos, 3, 2.0f, 1.025f);
            if (particle) particle[0x23] = 0x70;
            velocity_ptr = &velocity;
            for (i = 0; i < 16; i++) {
                angle = rand_angle_us();
                speed = rand_range_us(0.0f, 0.0500000045f);
                velocity.x = fast_cos_us(angle) * speed;
                velocity.y = fast_sin_us(angle) * speed;
                velocity.z = rand_range_us(0.0500000045f, 0.108333342f);
                life = rand_int_us(90, 120);
                kind = rand_below_us(2);
                particle_spawn_falling_us(&pos, velocity_ptr, kind, life);
            }
            moby_set_state(pod, 1, -1);
        }
        if (coll_result_us.surface > 0) moby_set_state(pod, 2, -1);
    }
    if (timer_tick_us(&vars->countdown) || vec_length_us(vars) < 0.00833333377f) {
        moby_set_state(pod, 2, -1);
    }
}
/* localdecomp:end func_L01_0035D2C0 */
