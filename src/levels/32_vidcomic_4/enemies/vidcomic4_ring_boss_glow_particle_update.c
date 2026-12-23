#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L32_003A0370 */
#include "vu0.h"

extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern s32 rand_color_between(s32, s32);
extern f32 progress_ease_in(s32, s32, f32);
extern void moby_point_position(void *, s32, void *);
extern void vec_scale(void *, void *, f32);
extern s32 colour_lerp(f32, s32, s32);
extern f32 lerp(f32, f32, f32);
extern s32 ring_glow_particle_color_a;
extern s32 ring_glow_particle_color_b;
extern f32 ring_glow_particle_size_min;
extern f32 ring_glow_particle_size_max;
extern f32 ring_glow_particle_color_ease;
extern s32 ring_glow_particle_end_color;
extern f32 ring_glow_particle_end_size;
extern s32 ring_spin_up_frames;
extern s32 ring_wind_up_frames;

__asm__(".extern D_L32_001DE70C, 4");
__asm__(".extern D_L32_001DE710, 4");
__asm__(".extern D_L32_001DE728, 4");
__asm__(".extern D_L32_001DE724, 4");
__asm__(".extern D_L32_001DE714, 4");
__asm__(".extern D_L32_001DE708, 4");
__asm__(".extern D_L32_001DE720, 4");
__asm__(".extern D_L32_001DE6DC, 4");
__asm__(".extern D_L32_001DE6E8, 4");

typedef struct {
    u8 pad0[0x78];
    s32 f78;
    u8 pad7C[0x200 - 0x7C];
    void *orbiters[7];
    s32 ring_state;
} RingGlowOwnerPvars;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[0x68 - 0x20];
    RingGlowOwnerPvars *vars;
} RingGlowParticleOwner;

typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 f8;
    s16 fA;
    f32 size;
    vu0_q pos;
} RingGlowParticle;

/* Particle update for the ring boss: a new particle is tied to one of the six orbiters or to the
   boss itself, then each frame it is placed there with a color and size that change as it ages. */
void vidcomic4_ring_boss_glow_particle_update(RingGlowParticle *particle, u8 *data) {
    RingGlowParticleOwner *moby;
    RingGlowOwnerPvars *vars;
    f32 age;
    f32 size;
    s32 active;
    vu0_v4 joint_a;
    vu0_v4 joint_b;

    if (data == 0) {
        return;
    }
    moby = *(RingGlowParticleOwner **)(data + 0x0);
    active = *(s32 *)(data + 0x4);
    vars = moby->vars;
    if (moby == 0 || active == 0) {
        return;
    }
    if (*(u16 *)(data + 0xA) & 1) {
        if ((u32)(vars->ring_state - 2) < 2 && rand_range(0.0f, 1.0f) < 0.5f) {
            *(s16 *)(data + 0xC) = 6;
        } else {
            *(s16 *)(data + 0xC) = rand_int(0, 5);
        }
        *(s32 *)(data + 0x18) = rand_color_between(ring_glow_particle_color_a, ring_glow_particle_color_b);
        *(f32 *)(data + 0x1C) = rand_range(ring_glow_particle_size_min, ring_glow_particle_size_max);
    }
    if (vars->orbiters[*(s16 *)(data + 0xC)] == 0) {
        return;
    }
    age = progress_ease_in(particle->fA, *(s16 *)(data + 0x8), 0.0f);
    if (*(s16 *)(data + 0xC) == 6) {
        particle->pos = moby->pos;
    } else {
        moby_point_position(vars->orbiters[*(s16 *)(data + 0xC)], 0, &joint_a);
        moby_point_position(vars->orbiters[*(s16 *)(data + 0xC)], 1, &joint_b);
        vec_add_ab(&particle->pos, &joint_a, &joint_b);
        vec_scale(&particle->pos, &particle->pos, 0.5f);
    }
    particle->f4 = colour_lerp(progress_ease_in(particle->fA, *(s16 *)(data + 0x8), ring_glow_particle_color_ease), *(s32 *)(data + 0x18), ring_glow_particle_end_color);
    particle->f8 = *(u8 *)(data + 0xE);
    size = lerp(*(f32 *)(data + 0x1C), ring_glow_particle_end_size, age);
    particle->size = size;
    if (vars->ring_state == 0 && *(s16 *)(data + 0xC) == 6) {
        particle->size = size * ((1.0f - (f32)vars->f78 / (f32)ring_spin_up_frames) * 0.5f);
    }
    if (vars->ring_state == 3 && *(s16 *)(data + 0xC) == 6) {
        particle->size = particle->size * ((1.0f - (f32)vars->f78 / (f32)ring_wind_up_frames) * 0.5f + 0.5f);
    }
}
/* localdecomp:end func_L32_003A0370 */
