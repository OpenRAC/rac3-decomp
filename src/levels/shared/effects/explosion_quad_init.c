#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

typedef int s128 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x28];
    s32 w28;
} S_311A18m;
typedef struct {
    u8 pad0[0x10];
    s128 q10;
    u8 b20;
    u8 pad21[0x68 - 0x21];
    S_311A18m *p68;
    u8 pad6C[0xAA - 0x6C];
    s16 hAA;
} ExplosionDrawMoby;


/* localdecomp:start func_L01_00313598 */
typedef struct {
    u8 pad0[52];
    f32 roll;
    u8 pad38[72 - 56];
    f32 size;
    u8 pad4C[96 - 76];
    s32 alpha;
    u8 pad64[104 - 100];
    s32 color;
    u8 pad6C[112 - 108];
    s32 blend_mode;
    u8 pad74[124 - 116];
    s32 emitter;
} ExplosionSpriteParticle;
extern ExplosionSpriteParticle *explosion_particles;
extern void explosion_sprite_draw_facing_camera(ExplosionSpriteParticle *a0, f32 f12, s32 a1, s32 a2, f32 f13, s32 a3, s32 t0, f32 f14);

/* Draws every particle belonging to `emitter` as a camera-facing sprite with effect texture 46. */
void explosion_emitter_particles_draw(s32 emitter) {
    s32 i;
    ExplosionSpriteParticle *particle;
    for (i = 0; i < 320; i++) {
        if (explosion_particles[i].emitter == emitter) {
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
void explosion_quad_init(u8 *quad)
{
    *(unsigned long *)(quad + 128) = 0xFF9000000260;
    *(unsigned long *)(quad + 112) = 0;
    *(f32 *)(quad + 80) = 0.0f;
    *(f32 *)(quad + 84) = 0.0f;
    *(f32 *)(quad + 88) = 1.0f;
    *(f32 *)(quad + 92) = 0.0f;
    *(f32 *)(quad + 96) = 0.0f;
    *(f32 *)(quad + 100) = 1.0f;
    *(f32 *)(quad + 104) = 1.0f;
    *(f32 *)(quad + 108) = 1.0f;
    *(f32 *)(quad + 8) = -1.0f;
    *(f32 *)(quad + 24) = 1.0f;
    *(f32 *)(quad + 40) = -1.0f;
    *(f32 *)(quad + 56) = 1.0f;
    *(f32 *)(quad + 4) = -1.0f;
    *(f32 *)(quad + 36) = 1.0f;
    *(f32 *)(quad + 52) = 1.0f;
    *(f32 *)(quad + 0) = 0.0f;
    *(f32 *)(quad + 16) = 0.0f;
    *(f32 *)(quad + 32) = 0.0f;
    *(f32 *)(quad + 48) = 0.0f;
    *(f32 *)(quad + 12) = 1.0f;
    *(f32 *)(quad + 28) = 1.0f;
    *(f32 *)(quad + 20) = -1.0f;
    *(f32 *)(quad + 44) = 1.0f;
    *(f32 *)(quad + 60) = 1.0f;
}
/* localdecomp:end func_L01_00313618 */
