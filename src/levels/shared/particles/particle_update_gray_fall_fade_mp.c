#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/particle.h"

/* localdecomp:start func_L39_005D5558 */
#include "vu0.h"

extern void vec_copy_unless_flag_mp(void *, void *);
extern s32 colour_lerp(f32, s32, s32);
extern int timer_tick_short(void *);
extern void particle_free(void *);

/* Updates a type 126 particle in three stages: it shifts between two grays, then falls until it
   reaches its floor height, then fades out and is freed. */
void particle_update_gray_fall_fade_mp(Particle *particle)
{
    DebrisData *data = &particle->data.debris;

    vec_copy_unless_flag_mp(&particle->position, &particle->position);
    if (data->state == 0) {
        particle->color = colour_lerp(particle->timer * data->inverse_life, 0x7F232323, 0x7F373737);
    } else if (data->state == 1) {
        if (particle->position.z > data->floor_z) {
            vec_add_ab(&particle->position, &particle->position, &data->velocity);
            data->velocity.z -= data->velocity.w;
        }
    } else if (data->state == 2) {
        particle->color = colour_lerp(particle->timer * data->inverse_life, 0x232323, 0x7F232323);
    }
    /* BUG: each test ticks the timer again, so it runs down up to three times a frame. */
    if (timer_tick_short(&particle->timer) && data->state == 0) {
        data->state = 1;
        particle->timer = 0xFA;
    } else if (timer_tick_short(&particle->timer) && data->state == 1) {
        data->state = 2;
        particle->timer = 0x7D;
        data->inverse_life = 0.008f;
    } else if (timer_tick_short(&particle->timer) && data->state == 2) {
        particle_free(particle);
    }
}
/* localdecomp:end func_L39_005D5558 */
