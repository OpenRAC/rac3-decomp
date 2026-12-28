#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/particle.h"
#include "common.h"
#include "vu0.h"

typedef struct OrbitTrailParticle OrbitTrailParticle;
extern void vec_scale_us(void *, void *, f32);
extern s32 timer_tick_short_us(s16 *);
extern void particle_free_us(void *);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);

/* localdecomp:start func_L01_00469EF8 */
extern s32 decrement_packed_countdown(s32 *, s32);
extern void matrix_from_angles_us(void *, void *);
extern void vec4_transform_us(void *, void *, void *);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern f32 angle_add_us(f32, f32);

/* Update of particle type 0x43. A trail piece (mode 0) fades out, following its target if it has
   one. Otherwise it leaves a trail piece each frame, and in mode 1 circles its target on two
   combined orbits. */
void particle_orbit_trail_update_us(Particle *particle)
{
    OrbitTrailData *data;
    extern Particle *particle_spawn_orbit_trail(s32, void *, s32, f32, f32, s32, s32, f32 *);
    Particle *r;
    vu0_v4 A;
    vu0_v4 B;
    vu0_v4 C;
    f32 M[16] __attribute__((aligned(16)));

    data = &particle->data.orbit_trail;
    if (data->mode == 0) {
        if (decrement_packed_countdown(particle->rgba, data->fade_step) != 0) {
            particle_free_us(particle);
            return;
        }
        if (data->target == 0) {
            return;
        }
        A.x = data->velocity[0];
        A.y = data->velocity[1];
        A.z = data->velocity[2];
        vec_scale_us(&A, &A, (f32)data->distance);
        vec_add_ba(&particle->position, &data->target->position, &A);
        return;
    }
    if (timer_tick_short_us(&particle->timer) != 0 || (particle->timer < 10 && decrement_packed_countdown(particle->rgba, 0x10) != 0)) {
        particle_free_us(particle);
        return;
    }
    if (data->mode == 1) {
        particle_spawn_orbit_trail(0, &particle->position, 10, 0.0f, 0.0f, 0, particle->color >> 24, 0);
    } else {
        A.x = data->velocity[0];
        A.y = data->velocity[1];
        A.z = data->velocity[2];
        r = particle_spawn_orbit_trail((s32)data->target, &particle->position, 10, 0.0f, 0.0f, 0, particle->color >> 24, &A.x);
        if (r != 0) {
            r->data.orbit_trail.distance = data->distance;
        }
    }
    if (data->mode == 1) {
        particle->position = data->target->position;
        A.x = fast_cos_us(data->angle) * 2.25f;
        A.y = fast_sin_us(data->angle) * 2.25f;
        A.z = A.x;
        A.x = 0.0f;
        B.x = fast_cos_us(data->wobble_angle) * 0.28f;
        B.y = fast_sin_us(data->wobble_angle) * 0.28f;
        B.z = B.x;
        B.x = 0.0f;
        qzero(&C);
        C.y = data->angle;
        matrix_from_angles_us(M, &C);
        vec4_transform_us(&B, &B, M);
        vec_add_ba(&A, &A, &B);
        vec_rotate_by_matrix_us(&A, &A, &data->target->matrix[0].x);
        vec_add_ba(&particle->position, &particle->position, &A);
        data->angle = angle_add_us(data->angle, DEG_TO_RAD(55.0f) * NTSC_FRAME_TIME);
        data->wobble_angle = angle_add_us(data->wobble_angle, DEG_TO_RAD(250.0f) * NTSC_FRAME_TIME);
    }
}
/* localdecomp:end func_L01_00469EF8 */
