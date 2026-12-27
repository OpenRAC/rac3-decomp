#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/particle.h"

/* localdecomp:start func_L39_005CA8B0 */
extern Particle *part_alloc(s32);
extern f32 rand_range_mp(f32, f32);
extern s32 rand_int_mp(s32, s32);
extern f32 surface_height_at(void *, s32);
extern f32 rand_angle_mp(void);
extern u8 *particle_type_34_texture_mp __attribute__((section(".data")));

/* Spawns a type 34 particle with random size, roll, lifetime, angle and speeds. Its data keeps
   the ground height under it, looked up when `ground_z` is -1 (probably debris that falls to the
   ground). */
Particle *particle_type_34_spawn_mp(vu0_v4 *position, f32 *velocity, s32 color, f32 size_scale, f32 ground_z) {
    Particle *particle = part_alloc(0x22);
    BubbleData *data;
    if (particle != 0) {
        particle->color = color;
        particle->shape = 0;
        particle->draw_range = 0x44;
        particle->blend = 0x44;
        data = &particle->data.bubble;
        data->wobble_size = rand_range_mp(0.75f, 1.25f) * size_scale;
        particle->size = 5250.0f;
        particle->spin = rand_int_mp(-10, 10) - 0x80;
        particle->texture = *particle_type_34_texture_mp;
        particle->timer = rand_int_mp(0x3A, 0x75);
        if (ground_z == -1.0f)
            data->surface_z = surface_height_at(position, 0);
        else
            data->surface_z = ground_z;
        data->wobble_phase = rand_angle_mp();
        data->wobble_speed = rand_range_mp(0.0349065885f, 0.139626354f);
        data->wobble_amplitude = rand_range_mp(0.0100000007f, 0.0280000009f);
        data->velocity[0] = velocity[0];
        data->velocity[1] = velocity[1];
        data->velocity[2] = velocity[2];
        particle->position = *position;
    }
    return particle;
}
/* localdecomp:end func_L39_005CA8B0 */
