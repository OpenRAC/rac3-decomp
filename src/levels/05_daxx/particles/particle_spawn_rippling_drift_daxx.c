#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L05_0046CA50 */
typedef struct {
    f32 pos[3];
    f32 gravity;
    f32 unk_10;
    u8 alpha_step;
    u8 spin;
    u8 pad16[6];
    void *fn;
} S_46CA50_Sub;
typedef struct {
    u8 unk_00, unk_01, unk_02, unk_03;
    s32 unk_04;
    u8 unk_08, unk_09;
    s16 lifetime;
    f32 size_start;
    vu0_v4 unk_10;
    S_46CA50_Sub sub;
} RippleDriftParticle;
extern RippleDriftParticle *particle_alloc(s32 size);
extern s32 rand_below(s32);
extern u8 *rippling_drift_textures_daxx[];
extern void particle_update_rippling_drift(void);
/* Spawns a particle that drifts, grows from size_start to size_end and steps its alpha from
   alpha_start toward alpha_end over its lifetime, which is rounded to whole alpha steps. Returns
   it, or 0. */
RippleDriftParticle *particle_spawn_rippling_drift_daxx(vu0_v4 *position, f32 *velocity, s32 lifetime, s32 color, s32 spin, s32 alpha_start, s32 alpha_end, s32 texture_index, f32 size_start, f32 size_end, f32 gravity, s32 st) {
    RippleDriftParticle *particle;
    S_46CA50_Sub *motion;
    s32 alpha_change, alpha_step;
    particle = particle_alloc(0x70);
    if (particle) {
        particle->unk_10 = *position;
        particle->unk_10.w = (f32)st;
        particle->unk_04 = (alpha_start << 24) | color;
        particle->unk_09 = 0x44;
        particle->unk_03 = 0x48;
        particle->unk_01 = 0;
        particle->size_start = size_start;
        particle->unk_08 = rand_below(255);
        alpha_change = alpha_end - alpha_start;
        alpha_step = alpha_change / lifetime;
        particle->unk_02 = rippling_drift_textures_daxx[0][texture_index];
        motion = &particle->sub;
        motion->pos[0] = velocity[0];
        motion->pos[1] = velocity[1];
        motion->pos[2] = velocity[2];
        motion->gravity = gravity;
        motion->spin = spin;
        if (alpha_step != 0) {
            lifetime = alpha_change / alpha_step;
        }
        motion->alpha_step = alpha_step;
        motion->unk_10 = (size_end - size_start) / (f32)lifetime;
        lifetime = abs_asm(lifetime);
        particle->lifetime = lifetime;
        motion->fn = particle_update_rippling_drift;
    }
    return particle;
}
/* localdecomp:end func_L05_0046CA50 */
