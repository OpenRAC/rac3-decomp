#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

/*
 * NTSC-U version of `particle_update_gray_fall_fade_mp`. Constants changed from PAL to NTSC-U: 250
 * -> 300; 125 -> 150; 0.008 -> 0.00666667.
 */
/* localdecomp:start func_L39_005D2FE8 */
#include "vu0.h"

extern void vec_copy_unless_flag_mp(void *, void *);
extern s32 colour_lerp_us(f32, s32, s32);
extern int timer_tick_short_us(void *);
extern void particle_free_us(void *);

/* Updates a type 126 particle in three stages: it shifts between two grays, then falls until it
   reaches its floor height, then fades out and is freed. */
void particle_update_gray_fall_fade_mp_us(Particle *particle)
{
    DebrisData *data = &particle->data.debris;

    vec_copy_unless_flag_mp(&particle->position, &particle->position);
    if (data->state == 0) {
        particle->color = colour_lerp_us(particle->timer * data->inverse_life, 0x7F232323, 0x7F373737);
    } else if (data->state == 1) {
        if (particle->position.z > data->floor_z) {
            vec_add_ab(&particle->position, &particle->position, &data->velocity);
            data->velocity.z -= data->velocity.w;
        }
    } else if (data->state == 2) {
        particle->color = colour_lerp_us(particle->timer * data->inverse_life, 0x232323, 0x7F232323);
    }
    /* BUG: each test ticks the timer again, so it runs down up to three times a frame. */
    if (timer_tick_short_us(&particle->timer) && data->state == 0) {
        data->state = 1;
        particle->timer = 0x12C;
    } else if (timer_tick_short_us(&particle->timer) && data->state == 1) {
        data->state = 2;
        particle->timer = 0x96;
        data->inverse_life = 0.00666666683f;
    } else if (timer_tick_short_us(&particle->timer) && data->state == 2) {
        particle_free_us(particle);
    }
}
/* localdecomp:end func_L39_005D2FE8 */
