#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

/* localdecomp:start func_L01_0045FD70 */
extern u8 *particle_fading_anim_textures_us[];
extern Particle *particle_alloc(s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
} ParticleTypesInit2Position;


/* Allocates one particle slot and fills it at the given position (raised by 0.2) with a color made
 * from code, fixed size and life 0x1B, and stores code in it. */
void particle_spawn_fading_anim_us(ParticleTypesInit2Position *position, s32 code) {
    Particle *particle = particle_alloc(1);
    if (particle != 0) {
        vu0_q copied;
        position->unk_08 += 0.2f;
        copied = *(vu0_q *)position;
        particle->color = (code << 24) | 0x00907070;
        *(vu0_q *)&particle->position = copied;
        particle->draw_range = 0x42;
        particle->blend = 0x44;
        particle->shape = 0;
        particle->texture = particle_fading_anim_textures_us[0][0];
        particle->size = 63000.004f;
        particle->spin = 0xA0;
        particle->timer = 0x1B;
        particle->data.fading_anim.start_alpha = code;
    }
}
/* localdecomp:end func_L01_0045FD70 */
