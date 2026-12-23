#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "vu0.h"

typedef int s128 __attribute__((mode(TI)));

/* localdecomp:start func_L01_00470C78 */
typedef struct {
    f32 end_size;
    f32 start_size;
    s16 life;
    u8 spin;
    u8 alpha;
    f32 velocity[3];
    s32 delay;
    s16 pad1C;
    s16 grow_frames;
} BurstParticleData;
typedef struct {
    u8 b0, b1, model, b3;
    s32 color;
    u8 b8, b9;
    s16 life;
    f32 size;
    vu0_v4 pos;
    BurstParticleData rec;
} BurstParticle;
extern BurstParticle *particle_alloc(s32);
extern s32 rand_below(s32);
extern u8 *hydra_glow_textures[];
extern vu0_v4 camera_position;
extern void vec_set_length(void *, void *, f32);

/* Spawns one part of a burst (particle type 0x5C) just in front of pos toward the camera. It
   waits delay frames, moves with velocity, and changes from start_size toward size over its
   life. roll_mode 0 or 1 sets a fixed roll, 2 a random one. Returns the particle, or 0. */
BurstParticle *particle_spawn_burst(f32 size, f32 start_size, s128 *pos, s32 life, s32 color, s32 roll_mode, s32 spin, f32 *velocity, s32 delay, s32 texture_entry, s16 grow_frames, s32 carry) {
    BurstParticle *particle = particle_alloc(0x5C);
    BurstParticleData *data;
    f32 *data_velocity;
    vu0_v4 to_camera;
    if (particle != 0) {
        *(s128 *)&particle->pos = *pos;
        particle->pos.w = (f32)carry;
        data = &particle->rec;
        particle->b3 = 0x48;
        particle->b9 = 0x20;
        particle->color = color;
        particle->b1 = 0;
        particle->model = hydra_glow_textures[0][texture_entry];
        particle->size = size * 210000.0f;
        particle->life = life;
        if (roll_mode == 0) {
            particle->b8 = 0x40;
        } else if (roll_mode == 1) {
            particle->b8 = 0x5A;
        } else if (roll_mode == 2) {
            particle->b8 = rand_below(0xFF);
        }
        data->end_size = particle->size;
        data->start_size = start_size * 210000.0f;
        data->life = life;
        data->spin = spin;
        data->alpha = color >> 24;
        data->delay = delay;
        data->grow_frames = grow_frames;
        data_velocity = data->velocity;
        data_velocity[0] = velocity[0];
        data_velocity[1] = velocity[1];
        data_velocity[2] = velocity[2];
        vec_sub_ba(&to_camera, &camera_position, &particle->pos);
        vec_set_length(&to_camera, &to_camera, 0.9f);
        vec_add_ab(&particle->pos, &particle->pos, &to_camera);
    }
    return particle;
}
/* localdecomp:end func_L01_00470C78 */
