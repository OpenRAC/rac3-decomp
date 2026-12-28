#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/particle.h"

#include "vu0.h"
extern Particle *particle_alloc(s32);
extern f32 rand_range_us(f32 low, f32 high);

/* localdecomp:start func_L01_00465020 */
extern struct Hero hero_us;
extern u8 *D_L01_002211A0_00465020[];
/* A type 0x22 particle, a bubble rising from position at velocity; surface_z is where it pops (-1
   for the hero's water height, or his z + 0.4 in state 0x30). */
Particle *particle_spawn_bubble_us(vu0_v4 *pos, f32 *velocity, s32 color, f32 size, f32 ground) {
    extern Particle *particle_alloc(s32);
    extern f32 rand_range_us(f32, f32);
    extern s32 rand_int_us(s32, s32);
    extern f32 rand_angle_us(void);
    Particle *particle = particle_alloc(0x22);
    BubbleData *data;
    if (particle) {
        particle->color = color;
        particle->shape = 0;
        data = &particle->data.bubble;
        particle->draw_range = 0x44;
        particle->blend = 0x44;
        data->wobble_size = rand_range_us(0.75f, 1.25f) * size;
        particle->size = 5250.0f;
        particle->spin = rand_int_us(-10, 10) + 128;
        particle->texture = *D_L01_002211A0_00465020[0];
        particle->timer = rand_int_us(70, 140);
        if (ground == -1.0f) {
            if (hero_us.state == 0x30) data->surface_z = hero_us.pos.z + 0.4f;
            else data->surface_z = hero_us.water_height;
        } else data->surface_z = ground;
        data->wobble_phase = rand_angle_us();
        data->wobble_speed = rand_range_us(DEG_TO_RAD(100.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(400.0f) * NTSC_FRAME_TIME);
        data->wobble_amplitude = rand_range_us(0.008333333767950535f, 0.023333333432674408f);
        data->velocity[0] = velocity[0];
        data->velocity[1] = velocity[1];
        data->velocity[2] = velocity[2];
        particle->position = *pos;
    }
    return particle;
}
/* localdecomp:end func_L01_00465020 */
