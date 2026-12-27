#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/particles/particle_spawn_type_56.h"
#include "structs/particle.h"
#include "vu0.h"

/* localdecomp:start func_L05_00468EA8 */
extern Particle *particle_alloc(s32);
extern s32 random_next(void);
extern f32 rand_range(f32, f32);
extern s32 colour_lerp_forward(s32, s32, f32);
extern void vec_scale(void *, void *, f32);
extern u8 *particle_type_56_texture[];

typedef struct {
    s32 *col;
    s16 *size;
    s16 *life;
    s32 pad0C;
    s32 unk_10;
    f32 unk_14;
} ParticleType56Spec;

/* Spawns a type 0x56 particle described by a spec: random color and size from its ranges, a
   random head start along the direction and a velocity scaled by that. flag picks blend 0x48
   over 0x44. Returns the particle, or 0. */
Particle *particle_spawn_type_56(void *position, void *direction, ParticleType56Spec *spec, s32 blend_flag, s32 user_value) {
    Particle *particle;
    KeyframeData *data;
    vu0_v4 offset;
    f32 fraction;
    f32 mix;
    s32 lifetime;
    particle = particle_alloc(0x56);
    if (particle != 0) {
        particle->draw_range = 0xA0;
        particle->blend = blend_flag != 0 ? 0x48 : 0x44;
        particle->shape = 0;
        particle->texture = **particle_type_56_texture;
        particle->spin = random_next();
        fraction = rand_range(0.0f, 1.0f);
        mix = fraction / (f32)(spec->life[1] - spec->life[0]);
        particle->color = colour_lerp_forward(spec->col[0], spec->col[1], mix);
        particle->size = ((f32)spec->size[0] + mix * (f32)(spec->size[1] - spec->size[0])) * 1000.0f;
        vec_scale(&offset, direction, fraction);
        vec_add_ab(&particle->position, position, &offset);
        lifetime = spec->unk_10 - (fraction > 0.5f);
        particle->timer = lifetime;
        data = &particle->data.keyframe;
        vec_scale(&data->velocity, direction, fraction * spec->unk_14);
        data->spin = user_value;
        data->keyframes = spec;
        data->key = 0;
    }
    return particle;
}
/* localdecomp:end func_L05_00468EA8 */
