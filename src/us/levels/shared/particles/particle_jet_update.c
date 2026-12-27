#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/particle.h"
#include "common.h"
#include "vu0.h"
extern void particle_free_us(Particle *);

/* localdecomp:start func_L01_0046AB08 */

extern s32 game_mode_current_us;
extern void vec_scale_us(void *, void *, f32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern s32 colour_lerp_forward(s32, s32, f32);
extern s32 timer_tick_short_us(s16 *);

/* Update of the jet puff (particle type 0x4A): sets its size and color from its age, damps its
   velocity and moves it, in the owner moby's frame when it has one and the game mode is 0. Frees
   it when the owner is gone or its timer runs out. */
void particle_jet_update_us(Particle *particle) {
    JetPuffData *data = &particle->data.jet_puff;
    JetPuffConfig *cfg;
    vu0_v4 v0;
    vu0_v4 v10;
    vu0_v4 v20;
    vu0_q qa, qb, qr;

    if (data != 0) {
        cfg = data->config;
        particle->size = (f32)((cfg->start_size * (cfg->total_life - particle->timer)) / cfg->total_life + cfg->end_size) * 1000.0f;
        v0.x = data->velocity[0];
        v0.y = data->velocity[1];
        v0.z = data->velocity[2];
        vec_scale_us(&v0, &v0, 0.980000019f);
        data->velocity[0] = v0.x;
        data->velocity[1] = v0.y;
        data->velocity[2] = v0.z;
        if (game_mode_current_us == 0 && data->owner != 0) {
            if (data->owner->state == 0xFE) {
                goto kill;
            }
            if (data->owner->state != 0xFD) {
                v10.x = data->local_position[0];
                v10.y = data->local_position[1];
                v10.z = data->local_position[2];
                vec_add_ba(&v10, &v10, &v0);
                data->local_position[0] = v10.x;
                data->local_position[1] = v10.y;
                data->local_position[2] = v10.z;
                vec_rotate_by_matrix_us(&v20, &v10, &data->owner->matrix[0].x);
                __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(v20));
                __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(data->owner->position));
            } else {
kill:
                particle_free_us(particle);
                return;
            }
        } else {
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(particle->position));
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(v0));
        }
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
        __asm__("sqc2 %1, %0" : "=m"(particle->position) : "j"(qr));
        particle->spin++;
        particle->color = colour_lerp_forward(cfg->end_color, cfg->start_color, (f32)particle->timer / (f32)cfg->total_life);
        if (timer_tick_short_us(&particle->timer) != 0) {
            particle_free_us(particle);
        }
    }
}
/* localdecomp:end func_L01_0046AB08 */
