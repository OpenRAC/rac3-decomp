#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"
#include "structs/vidcomic_4_records.h"
#include "structs/moby.h"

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
    s32 unk_78;
    u8 pad7C[0x200 - 0x7C];
    void *orbiters[7];
    s32 ring_state;
} RingGlowOwnerPvars;


typedef struct {
    u8 pad0[4];
    s32 color;
    u8 unk_08;
    s16 unk_0A;
    f32 size;
    vu0_q pos;
} RingGlowParticle;

/* Particle update for the ring boss: a new particle is tied to one of the six orbiters or to the
   boss itself, then each frame it is placed there with a color and size that change as it ages. */
void vidcomic4_ring_boss_glow_particle_update(RingGlowParticle *particle, struct Vidcomic4RingBossRecord *data) {
    struct Moby *moby;
    RingGlowOwnerPvars *vars;
    f32 age;
    f32 size;
    s32 active;
    vu0_v4 joint_a;
    vu0_v4 joint_b;

    if (data == 0) {
        return;
    }
    moby = data->moby;
    active = data->active;
    vars = *(RingGlowOwnerPvars **)&moby->pvar;
    if (moby == 0 || active == 0) {
        return;
    }
    if (data->unk_0A & 1) {
        if ((u32)(vars->ring_state - 2) < 2 && rand_range(0.0f, 1.0f) < 0.5f) {
            data->orbiter_index = 6;
        } else {
            data->orbiter_index = rand_int(0, 5);
        }
        *(s32 *)&data->unk_18 = rand_color_between(ring_glow_particle_color_a, ring_glow_particle_color_b);
        data->unk_1C = rand_range(ring_glow_particle_size_min, ring_glow_particle_size_max);
    }
    if (vars->orbiters[data->orbiter_index] == 0) {
        return;
    }
    age = progress_ease_in(particle->unk_0A, data->total, 0.0f);
    if (data->orbiter_index == 6) {
        particle->pos = *(vu0_q *)&moby->position;
    } else {
        moby_point_position(vars->orbiters[data->orbiter_index], 0, &joint_a);
        moby_point_position(vars->orbiters[data->orbiter_index], 1, &joint_b);
        vec_add_ab(&particle->pos, &joint_a, &joint_b);
        vec_scale(&particle->pos, &particle->pos, 0.5f);
    }
    particle->color = colour_lerp(progress_ease_in(particle->unk_0A, data->total, ring_glow_particle_color_ease), data->unk_18, ring_glow_particle_end_color);
    particle->unk_08 = data->unk_0E;
    size = lerp(data->unk_1C, ring_glow_particle_end_size, age);
    particle->size = size;
    if (vars->ring_state == 0 && data->orbiter_index == 6) {
        particle->size = size * ((1.0f - (f32)vars->unk_78 / (f32)ring_spin_up_frames) * 0.5f);
    }
    if (vars->ring_state == 3 && data->orbiter_index == 6) {
        particle->size = particle->size * ((1.0f - (f32)vars->unk_78 / (f32)ring_wind_up_frames) * 0.5f + 0.5f);
    }
}
/* localdecomp:end func_L32_003A0370 */
