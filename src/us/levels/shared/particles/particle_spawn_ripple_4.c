#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

/* localdecomp:start func_L01_004686D8 */

extern Particle *particle_alloc(s32 id);
extern s32 random_next_us(void);
extern f32 rand_range_us(f32 low, f32 high);
extern f32 rand_angle_us(void);
extern void dir_from_angles_us(void *dst, f32 a, f32 b, f32 c);
extern u8 *D_L01_002211FC[];

/* Allocates particle type 0x3A and fills it from the arguments; for sub-type 2 it gives it a random
 * direction (dir_from_angles), speed, size and alpha. Returns the particle or 0. */
Particle *particle_spawn_fire_vent_us(vu0_v4 *pos, u8 a1, u8 a2, u8 a3, u8 t0, u8 t1, s32 t2, f32 f12, f32 f13) {
    Particle *particle = particle_alloc(0x3A);
    FireVentData *data;
    u8 type;
    s32 v;

    if (particle != 0) {
        particle->position = *pos;
        data = &particle->data.fire_vent;
        particle->draw_range = 0x70;
        particle->blend = 0x44;
        particle->shape = 0;
        particle->texture = D_L01_002211FC[1][random_next_us() & 7];
        particle->size = 21000.0f;
        particle->spin = random_next_us();
        data->kind = a1;
        data->emit_frames = a3;
        data->sparks_per_frame = t0;
        data->attacker = t2;
        data->damage = f12;
        data->warmup_frames = a2;
        data->spark_life = t1;
        type = data->kind;
        switch (type) {
        case 0:
        case 1:
            particle->timer = a2;
            particle->color = 0xFF808080;
            data->state = 0;
            break;
        case 2:
            f12 = rand_range_us(3.0f, 9.0f) * f13;
            f12 = f12 * NTSC_FRAME_TIME;
            f13 = rand_angle_us();
            dir_from_angles_us(&data->velocity, f12, f13, rand_range_us(DEG_TO_RAD(77.0f), DEG_TO_RAD(103.0f)));
            particle->size = 42000.0f;
            v = (random_next_us() & 0x1F) + 0x10;
            data->alpha = v;
            particle->color = (data->alpha << 24) | 0x808080;
            particle->timer = t1;
            data->state = type;
            break;
        }
    }
    return particle;
}
/* localdecomp:end func_L01_004686D8 */
