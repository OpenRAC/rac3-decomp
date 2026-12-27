#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L31_00349E10 */
#include "vu0.h"
#include "vu0.h"
typedef struct {
    u8 pad0[0x10];
    f32 unk_10;
    u8 pad14[4];
    f32 unk_18;
    u8 pad1C[0x38];
    f32 unk_54;
} VidcomicArcEmitterVars;
typedef struct {
    struct Moby *owner;
    s32 live;
    s16 total;
    u16 unk_0A;
    u8 padC[2];
    u16 unk_0E;
    f32 unk_10;
    f32 unk_14;
} VidcomicArcParticleData;
typedef struct {
    u8 pad0[4];
    s32 color;
    u8 unk_08;
    u8 pad9;
    s16 unk_0A;
    f32 unk_0C;
    f32 unk_10[4];
} VidcomicArcParticle;
__asm__(".extern D_L31_001DD0F8, 4");
__asm__(".extern D_L31_001DD0FC, 4");
__asm__(".extern D_L31_001DD100, 4");
__asm__(".extern D_L31_001DD104, 4");
__asm__(".extern D_L31_001DD108, 4");
__asm__(".extern D_L31_001DD10C, 4");
__asm__(".extern D_L31_001DD110, 4");
__asm__(".extern D_L31_001DD114, 4");
extern f32 vidcomic_arc_particle_spawn_radius;
extern f32 vidcomic_arc_particle_start_size;
extern f32 vidcomic_arc_particle_end_size;
extern f32 vidcomic_arc_particle_drift_factor;
extern f32 vidcomic_arc_particle_edge_fade;
extern f32 vidcomic_arc_particle_roll_rate;
extern s32 vidcomic_arc_particle_center_color;
extern s32 vidcomic_arc_particle_edge_color;
extern f32 rand_range(f32, f32);
extern f32 angle_wrap_front(f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 lerp(f32, f32, f32);
extern s32 colour_lerp(s32, s32, f32);
extern f32 progress_ease_in(s32, s32, f32);
extern void vidcomic_arc_point(void *, f32 *, f32 *, f32);

/* Particle update for the hazard's emitter: a new particle starts at a random spot round the
   hazard and drifts towards an older point of the arc; every tick it moves, fades, spins and
   changes size. */
void vidcomic_arc_particle_update(VidcomicArcParticle *particle, VidcomicArcParticleData *data) {
    struct Moby *owner;
    VidcomicArcEmitterVars *owner_vars;
    f32 offset[4] __attribute__((aligned(16)));
    f32 tail_pos[4] __attribute__((aligned(16)));
    f32 tail_rot[4] __attribute__((aligned(16)));
    f32 zero;
    f32 one;
    f32 angle;
    f32 radius;
    f32 t;
    f32 dx;
    f32 dz;
    f32 lo;
    f32 hi;
    s32 live;

    if (data == 0) {
        return;
    }
    owner = data->owner;
    live = data->live;
    owner_vars = owner->pvar;
    if (owner == 0) {
        return;
    }
    if (live == 0) {
        return;
    }
    if (data->unk_0A & 1) {
        zero = 0.0f;
        one = 1.0f;
        angle = angle_wrap_front(rand_range(zero, 6.2831855f));
        radius = vidcomic_arc_particle_spawn_radius * rand_range(zero, one);
        *(vu0_q *)particle->unk_10 = *(vu0_q *)&owner->position;
        offset[0] = fast_cos(angle) * radius;
        offset[2] = fast_sin(angle) * radius;
        offset[1] = zero;
        vec_add_ab(particle->unk_10, particle->unk_10, offset);
        vidcomic_arc_point(owner, tail_pos, tail_rot, owner_vars->unk_54);
        dx = owner->position.x - tail_pos[0];
        data->unk_10 = dx * vidcomic_arc_particle_drift_factor;
        dz = owner->position.z - tail_pos[2];
        data->unk_14 = dz * vidcomic_arc_particle_drift_factor;
        t = vidcomic_arc_particle_edge_fade * radius;
        t = t / vidcomic_arc_particle_spawn_radius;
        one = one - t;
        data->total = (s32)((f32)data->total * one);
        particle->unk_0A = (s32)((f32)particle->unk_0A * one);
        radius = radius / vidcomic_arc_particle_spawn_radius;
        particle->color = colour_lerp(vidcomic_arc_particle_center_color, vidcomic_arc_particle_edge_color, sqrt_asm(radius));
    }
    particle->unk_10[0] += data->unk_10;
    particle->unk_10[2] += data->unk_14;
    particle->color = (particle->color & 0xFFFFFF) | ((s32)((f32)particle->unk_0A * 128.0f / (f32)data->total) << 24);
    lo = (f32)(data->unk_0E & 0xFF);
    hi = lo + vidcomic_arc_particle_roll_rate * (f32)data->total * (f32)(data->unk_0E >> 8) * 0.00390625f;
    particle->unk_08 = (s32)lerp(lo, hi, progress_ease_in(particle->unk_0A, data->total, 0.0f)) % 256;
    particle->unk_0C = lerp(vidcomic_arc_particle_end_size, vidcomic_arc_particle_start_size, (f32)particle->unk_0A / (f32)data->total);
}
/* localdecomp:end func_L31_00349E10 */
