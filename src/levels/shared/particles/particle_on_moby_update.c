#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/particles/particle_on_moby_update.h"
#include "structs/moby.h"
#include "structs/particle.h"
#include "vu0.h"
#include "structs/gameplay_types.h"

extern Particle *particle_alloc(s32 size);

/* localdecomp:start func_L01_004702E0 */

extern s32 timer_tick_short(s16 *);
extern void particle_free(Particle *);
extern void moby_joint_matrix(void *, s32, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 vec3_dot(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern vu0_v4 camera_position;

/* Update of the sprite on a moby (particle type 0x59): keeps it at its offset from the moby or
   joint, fades it by how much the chosen axis faces the camera, applies its size rate and spin,
   and pulls it toward the camera. Frees it with the moby or when a non-negative timer runs out. */
void particle_on_moby_update(Particle *particle)
{
    OnMobyData *data = &particle->data.on_moby;
    struct Moby *moby;
    vu0_v4 vecs[4];
    f32 facing;
    f32 max_alpha = 255.0f;

    if (particle->timer >= 0 && timer_tick_short(&particle->timer) != 0) {
        particle_free(particle);
        return;
    }
    moby = data->moby;
    if (moby != 0) {
        if ((s8)moby->state < 0) {
            particle_free(particle);
            return;
        }
        if (data->joint >= 0) {
            moby_joint_matrix(moby, data->joint, vecs);
            vec_rotate_by_matrix(&particle->position, &data->offset, vecs);
            vec_add_ab(&particle->position, &particle->position, &vecs[3]);
            particle->position.w = 0.0f;
        } else {
            particle->position = moby->position;
            vec_rotate_by_matrix(vecs, &data->offset, moby->matrix);
            vec_add_ab(&particle->position, &particle->position, vecs);
            if (data->view_roll) {
                vec_sub_ba(&vecs[1], &particle->position, &camera_position);
                particle->spin = vec3_dot(&vecs[1], (u8 *)&camera_position + 0x20) * 6.0f;
            }
            if (data->face_mode) {
                switch (data->face_mode) {
                case 1:
                    vec_sub_ba(&vecs[2], &particle->position, &moby->position);
                    vec_set_length(&vecs[2], &vecs[2], 1.0f);
                    break;
                case 2:
                    vecs[2] = moby->matrix[0];
                    break;
                case 3:
                    vecs[2] = moby->matrix[0];
                    vec_neg(&vecs[2], &vecs[2]);
                    break;
                case 4:
                    vecs[2] = moby->matrix[1];
                    break;
                case 5:
                    vecs[2] = moby->matrix[1];
                    vec_neg(&vecs[2], &vecs[2]);
                    break;
                case 6:
                    vecs[2] = moby->matrix[2];
                    break;
                case 7:
                    vecs[2] = moby->matrix[2];
                    vec_neg(&vecs[2], &vecs[2]);
                    break;
                }
                vec_sub_ba(&vecs[1], &particle->position, &camera_position);
                vec_set_length(&vecs[1], &vecs[1], 1.0f);
                facing = -vec3_dot(&vecs[1], &vecs[2]);
                facing = facing * 1.25f + 0.05f;
                if (facing < 0.0f) {
                    particle->color &= 0x5FFFFFF;
                } else {
                    if (facing > 1.0f) {
                        facing = 1.0f;
                    }
                    if (data->scale_alpha) {
                        s32 alpha = (f32)((particle->color & 0xFF000000) >> 24) * facing;
                        particle->color = (particle->color & 0xFFFFFF) | (alpha << 24);
                    } else {
                        s32 alpha = facing * max_alpha;
                        particle->color = (particle->color & 0xFFFFFF) | (alpha << 24);
                    }
                }
            }
        }
    } else {
        particle->position = data->offset;
    }
    particle->size *= data->offset.w;
    particle->spin += data->spin;
    vec_sub_ba(vecs, &camera_position, &particle->position);
    vec_set_length(vecs, vecs, data->camera_pull);
    vec_add_ab(&particle->position, &particle->position, vecs);
}
/* localdecomp:end func_L01_004702E0 */

/* localdecomp:start func_L01_00470668 */

extern u8 *glare_textures[];

/* Spawns a glare (particle type 0x5A), a white two-ended streak flying with the given velocity;
   w is the gravity. It fades out over its last (life - 12) frames. Returns the particle, or 0. */
Particle *particle_spawn_glare(vu0_q *pos, vu0_q *velocity, s32 life, f32 gravity)
{
    Particle *particle = particle_alloc(0x5A);
    vu0_v4 step;
    vu0_v4 *data_velocity;

    if (particle != 0) {
        particle->color = 0x7FFFFFFF;
        particle->tail_color = 0x7FFFFFFF;
        particle->draw_range = 0x22;
        particle->blend = 0x48;
        particle->shape = 3;
        data_velocity = &particle->data.glare.velocity;
        particle->texture = *glare_textures[0];
        *(vu0_q *)data_velocity = *velocity;
        data_velocity->w = gravity;
        *(vu0_q *)&particle->position = *pos;
        vec_set_length(&step, data_velocity, 0.9f);
        vec_sub_ab(&particle->data.glare.tail, pos, &step);
        particle->timer = life;
        particle->position.w = 0.05f;
        particle->data.glare.tail.w = 2.0f;
        particle->spin = particle->timer - 12;
    }
    return particle;
}
/* localdecomp:end func_L01_00470668 */

/* localdecomp:start func_L01_00470770 */

/* Sets d's x, y and z to a + b. */
/*
 * vu0_s: a 128-bit struct with TImode, so its "m" operands are TImode MEMs (dependences tracked
 * per offset). vec_add_ba4yv(): d = a + b as one statement: lqc2 b, lqc2 a, vadd into a's
 * register, sqc2 (vu0_v4 operands).
 */
static __inline__ void vec_add_ba4yv(void *d, void *a, void *b) {
    vu0_q qa, qb;
    __asm__("lqc2 %1, %4\n\tlqc2 %2, %3\n\tvadd.xyz %2, %2, %1\n\tsqc2 %2, %0" : "=m"(*(vu0_v4 *)d), "=&j"(qb), "=&j"(qa) : "m"(*(vu0_v4 *)a), "m"(*(vu0_v4 *)b));
}

/*
 * Sets d's x, y and z to a - b. vec_sub_ba4y(): d = a - b as one statement: lqc2 b, lqc2 a, vsub
 * into a's register, sqc2 (vu0_s operands).
 */
static __inline__ void vec_sub_ba4y(void *d, void *a, void *b) {
    vu0_q qa, qb;
    __asm__("lqc2 %1, %4\n\tlqc2 %2, %3\n\tvsub.xyz %2, %2, %1\n\tsqc2 %2, %0" : "=m"(*(vu0_s *)d), "=&j"(qb), "=&j"(qa) : "m"(*(vu0_s *)a), "m"(*(vu0_s *)b));
}
extern s32 rand_below(s32);
/* Update of the glare (particle type 0x5A): picks one of two textures, moves the head by the
   velocity under gravity, trails the tail 0.9 units behind and fades both ends near the end of
   its life. */
void particle_glare_update(Particle *particle) {
    vu0_v4 old_pos, trail, prev_pos;
    vu0_v4 *velocity = &particle->data.glare.velocity.x;
    s32 alpha;
    if (timer_tick_short(&particle->timer)) {
        particle_free(particle);
        return;
    }
    particle->texture = glare_textures[0][rand_below(2)];
    old_pos = particle->position;
    vec_copy(&prev_pos, &old_pos);
    vec_add_ba4yv(&particle->position, &particle->position, &particle->data.glare.velocity);
    vec_sub_ba4y(&trail, &particle->position, &prev_pos);
    vec_set_length(&trail, &trail, 0.9f);
    vec_sub_ab(&particle->data.glare.tail, &particle->position, &trail);
    particle->data.glare.tail.w = 2.0f;
    velocity->z -= velocity->w;
    if (particle->timer < particle->spin) {
        alpha = (s32)((f32)particle->timer / (f32)particle->spin * 127.0f);
        particle->color = (alpha << 24) | (particle->color & 0xFFFFFF);
        particle->tail_color = (alpha << 24) | (particle->tail_color & 0xFFFFFF);
    }
}
/* localdecomp:end func_L01_00470770 */
