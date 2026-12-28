#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

/*
 * NTSC-U version of `particle_type_34_spawn_mp`. Constants changed from PAL to NTSC-U: 58 -> 70;
 * 117 -> 140; 0.0349066 -> 0.0290888; 0.139626 -> 0.116355; 0.01 -> 0.00833333; 0.028 ->
 * 0.0233333.
 */
/* localdecomp:start func_L39_005C84F8 */
extern Particle *part_alloc_us(s32);
extern f32 rand_range_mp_us(f32, f32);
extern s32 rand_int_mp_us(s32, s32);
extern f32 surface_height_at_us(void *, s32);
extern f32 func_L39_005B25C8_005C84F8(void);
extern u8 *particle_type_34_texture_mp_us __attribute__((section(".data")));

/* Allocates an effect particle (class 0x22) at a0 with a1 as its start vector, a random size scaled
 * by f12, a random life of 70-140 and random spin rates, and returns it (or 0). */
Particle *particle_type_34_spawn_mp_us(vu0_v4 *a0, f32 *a1, s32 a2, f32 f12, f32 f13) {
    Particle *particle = part_alloc_us(0x22);
    BubbleData *data;
    if (particle != 0) {
        particle->color = a2;
        particle->shape = 0;
        particle->draw_range = 0x44;
        particle->blend = 0x44;
        data = &particle->data.bubble;
        data->wobble_size = rand_range_mp_us(0.75f, 1.25f) * f12;
        particle->size = 5250.0f;
        particle->spin = rand_int_mp_us(-10, 10) - 0x80;
        particle->texture = *particle_type_34_texture_mp_us;
        particle->timer = rand_int_mp_us(0x46, 0x8C);
        if (f13 == -1.0f)
            data->surface_z = surface_height_at_us(a0, 0);
        else
            data->surface_z = f13;
        data->wobble_phase = func_L39_005B25C8_005C84F8();
        data->wobble_speed = rand_range_mp_us(DEG_TO_RAD(100.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(400.0f) * NTSC_FRAME_TIME);
        data->wobble_amplitude = rand_range_mp_us(0.00833333377f, 0.0233333334f);
        data->velocity[0] = a1[0];
        data->velocity[1] = a1[1];
        data->velocity[2] = a1[2];
        particle->position = *a0;
    }
    return particle;
}
/* localdecomp:end func_L39_005C84F8 */
