#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

/*
 * NTSC-U version of `particle_spawn_growing_mp`. Constants changed from PAL to NTSC-U: 0.000496 ->
 * 0.000344444.
 */
/* localdecomp:start func_L39_005C6980 */
/* from rac2-decomp's func_002BDBC0 */
extern Particle *part_alloc_us(s32);
extern s32 mp_rand_us(void);
extern u8 *particle_type_22_textures_mp_us[];

/* Spawns a type 22 particle that starts at a fifth of `size` and is given the per-frame step that
   grows it to `size` over `frames` frames. */
void particle_spawn_growing_mp_us(vu0_v4 *pos, vu0_v4 *dir, s32 color, s32 flags, s32 frames, f32 size) {
    Particle *particle;
    GrowingPuffData *data;
    f32 d;

    particle = part_alloc_us(0x16);
    if (particle != 0) {
        particle->color = color;
        particle->size = size * 0.2f;
        particle->shape = 0;
        particle->draw_range = 0x74;
        particle->blend = 0x44;
        particle->spin = mp_rand_us();
        data = &particle->data.growing_puff;
        particle->texture = *particle_type_22_textures_mp_us[0];
        particle->timer = frames;
        data->total_life = frames;
        d = size - particle->size;
        data->start_color = color;
        data->end_color = flags;
        data->size_step = d / (f32)frames;
        data->velocity = *dir;
        particle->position = *pos;
        data->velocity.w = 0.000344444445f;
    }
}
/* localdecomp:end func_L39_005C6980 */
