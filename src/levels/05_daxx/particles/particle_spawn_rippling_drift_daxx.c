#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L05_0046CA50 */
typedef struct {
    f32 pos[3];
    f32 f0C;
    f32 f10;
    u8 b14;
    u8 b15;
    u8 pad16[6];
    void *fn;
} S_46CA50_Sub;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_46CA50;
typedef struct {
    u8 b0, b1, b2, b3;
    s32 w4;
    u8 b8, b9;
    s16 hA;
    f32 fC;
    V4_46CA50 v10;
    S_46CA50_Sub sub;
} RippleDriftParticle;
extern RippleDriftParticle *particle_alloc(s32 size);
extern s32 rand_below(s32);
extern u8 *rippling_drift_textures_daxx[];
extern void particle_update_rippling_drift(void);
/* Spawns a particle that drifts, grows from size_start to size_end and steps its alpha from
   alpha_start toward alpha_end over its lifetime, which is rounded to whole alpha steps. Returns
   it, or 0. */
RippleDriftParticle *particle_spawn_rippling_drift_daxx(V4_46CA50 *position, f32 *velocity, s32 lifetime, s32 color, s32 spin, s32 alpha_start, s32 alpha_end, s32 texture_index, f32 size_start, f32 size_end, f32 gravity, s32 st) {
    RippleDriftParticle *particle;
    S_46CA50_Sub *motion;
    s32 alpha_change, alpha_step;
    particle = particle_alloc(0x70);
    if (particle) {
        particle->v10 = *position;
        particle->v10.w = (f32)st;
        particle->w4 = (alpha_start << 24) | color;
        particle->b9 = 0x44;
        particle->b3 = 0x48;
        particle->b1 = 0;
        particle->fC = size_start;
        particle->b8 = rand_below(255);
        alpha_change = alpha_end - alpha_start;
        alpha_step = alpha_change / lifetime;
        particle->b2 = rippling_drift_textures_daxx[0][texture_index];
        motion = &particle->sub;
        motion->pos[0] = velocity[0];
        motion->pos[1] = velocity[1];
        motion->pos[2] = velocity[2];
        motion->f0C = gravity;
        motion->b15 = spin;
        if (alpha_step != 0) {
            lifetime = alpha_change / alpha_step;
        }
        motion->b14 = alpha_step;
        motion->f10 = (size_end - size_start) / (f32)lifetime;
        lifetime = abs_asm(lifetime);
        particle->hA = lifetime;
        motion->fn = particle_update_rippling_drift;
    }
    return particle;
}
/* localdecomp:end func_L05_0046CA50 */
