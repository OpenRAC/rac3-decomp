#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"
#include "common.h"
#include "vu0.h"
extern u8 func_L01_00440878_00471248(s32, s32);
extern s32 func_L01_00440848_00471248(s32);
extern f32 func_L01_004408C0_00471248(f32, f32);
extern Particle *func_L01_0045E438_00471248(s32);

/* localdecomp:start func_L01_00471248 */
extern u8 *fluttering_scrap_textures_us[];
/* Spawns a type 0x79 particle, a small fluttering scrap at pos with velocity vel that lasts life
   frames (60 Hz), with random size, gravity and spin. Returns it or 0. */
Particle *particle_spawn_fluttering_scrap_us(vu0_v4 *pos, vu0_v4 *vel, s32 life)
{
    extern Particle *func_L01_0045E438_00471248(s32);
    extern s32 func_L01_00440848_00471248(s32);
    extern f32 func_L01_004408C0_00471248(f32, f32);
    extern u8 func_L01_00440878_00471248(s32, s32);
    extern f32 func_L01_00440978_00471248(void);
    Particle *particle = func_L01_0045E438_00471248(121);
    SwayingData *data;
    if (particle != 0) {
        particle->draw_range = 66;
        particle->blend = func_L01_00440848_00471248(4) ? 72 : 68;
        particle->shape = 0;
        data = &particle->data.swaying;
        particle->texture = *fluttering_scrap_textures_us[0];
        particle->size = func_L01_004408C0_00471248(0.05f, 0.15f) * 210000.0f;
        particle->spin = func_L01_00440848_00471248(255);
        particle->timer = (life);
        particle->position = *pos;
        data->velocity = *vel;
        data->velocity.w = func_L01_004408C0_00471248(0.6f, 2.6f) * 0.000277777785f;
        data->double_size = particle->size * 2.0f;
        data->spin = func_L01_00440878_00471248(0, 3);
        data->fade_frames = ((life / 2));
        data->sway_phase = func_L01_00440978_00471248();
    }
    return particle;
}
/* localdecomp:end func_L01_00471248 */
