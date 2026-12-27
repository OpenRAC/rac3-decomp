#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "structs/particle.h"
#include "vu0.h"

/* localdecomp:start func_L01_00470C78 */
extern Particle *particle_alloc(s32);
extern s32 rand_below(s32);
extern u8 *hydra_glow_textures[];
extern vu0_v4 camera_position;
extern void vec_set_length(void *, void *, f32);

/* Spawns one part of a burst (particle type 0x5C) just in front of pos toward the camera. It
   waits delay frames, moves with velocity, and changes from start_size toward size over its
   life. roll_mode 0 or 1 sets a fixed roll, 2 a random one. Returns the particle, or 0. */
Particle *particle_spawn_burst(f32 size, f32 start_size, vu0_v4 *pos, s32 life, s32 color, s32 roll_mode, s32 spin, f32 *velocity, s32 delay, s32 texture_entry, s16 grow_frames, s32 carry) {
    Particle *particle = particle_alloc(0x5C);
    BurstData *data;
    f32 *data_velocity;
    vu0_v4 to_camera;
    if (particle != 0) {
        particle->position = *pos;
        particle->position.w = (f32)carry;
        data = &particle->data.burst;
        particle->blend = 0x48;
        particle->draw_range = 0x20;
        particle->color = color;
        particle->shape = 0;
        particle->texture = hydra_glow_textures[0][texture_entry];
        particle->size = size * 210000.0f;
        particle->timer = life;
        if (roll_mode == 0) {
            particle->spin = 0x40;
        } else if (roll_mode == 1) {
            particle->spin = 0x5A;
        } else if (roll_mode == 2) {
            particle->spin = rand_below(0xFF);
        }
        data->end_size = particle->size;
        data->start_size = start_size * 210000.0f;
        data->total_life = life;
        data->spin = spin;
        data->start_alpha = color >> 24;
        data->delay = delay;
        data->grow_frames = grow_frames;
        data_velocity = data->velocity;
        data_velocity[0] = velocity[0];
        data_velocity[1] = velocity[1];
        data_velocity[2] = velocity[2];
        vec_sub_ba(&to_camera, &camera_position, &particle->position);
        vec_set_length(&to_camera, &to_camera, 0.9f);
        vec_add_ab(&particle->position, &particle->position, &to_camera);
    }
    return particle;
}
/* localdecomp:end func_L01_00470C78 */
