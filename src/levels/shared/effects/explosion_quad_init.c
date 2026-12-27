#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "structs/shared_effects_records.h"
#include "vu0.h"
#include "structs/globals_effects.h"



/* localdecomp:start func_L01_00313598 */
extern struct ExplosionParticles *explosion_particles;
extern void explosion_sprite_draw_facing_camera(struct ExplosionParticles *a0, f32 f12, s32 a1, s32 a2, f32 f13, s32 a3, s32 t0, f32 f14);

/* Draws every particle belonging to `emitter` as a camera-facing sprite with effect texture 46. */
void explosion_emitter_particles_draw(s32 emitter) {
    s32 i;
    struct ExplosionParticles *particle;
    for (i = 0; i < 320; i++) {
        if ((s32)explosion_particles[i].owner == emitter) {
            particle = &explosion_particles[i];
            explosion_sprite_draw_facing_camera(particle, particle->size, particle->color, particle->alpha, particle->roll, 46, particle->blend_mode, 0.25f);
        }
    }
}
/* localdecomp:end func_L01_00313598 */

/* localdecomp:start func_L01_00313618 */
/* Sets up a textured quad packet: the four corners of a 2 by 2 square in the y-z plane, texture
   coordinates covering the whole image and the default GS register values. Colors and texture
   are left to the caller. */
void explosion_quad_init(struct ExplosionQuadRecord *quad)
{
    quad->unk_80 = 0xFF9000000260;
    quad->unk_70 = 0;
    quad->unk_50 = 0.0f;
    quad->unk_54 = 0.0f;
    quad->unk_58 = 1.0f;
    quad->unk_5C = 0.0f;
    quad->unk_60 = 0.0f;
    quad->unk_64 = 1.0f;
    quad->unk_68 = 1.0f;
    quad->unk_6C = 1.0f;
    quad->unk_08 = -1.0f;
    quad->unk_18 = 1.0f;
    quad->unk_28 = -1.0f;
    quad->unk_38 = 1.0f;
    quad->unk_04 = -1.0f;
    quad->unk_24 = 1.0f;
    quad->unk_34 = 1.0f;
    quad->unk_00 = 0.0f;
    quad->unk_10 = 0.0f;
    quad->unk_20 = 0.0f;
    quad->unk_30 = 0.0f;
    quad->unk_0C = 1.0f;
    quad->unk_1C = 1.0f;
    quad->unk_14 = -1.0f;
    quad->unk_2C = 1.0f;
    quad->unk_3C = 1.0f;
}
/* localdecomp:end func_L01_00313618 */
