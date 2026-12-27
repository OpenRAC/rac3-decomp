#include "common.h"
#include "names/frontbin.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/effects_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */


extern void *part_alloc(s32);
extern s32 rand_below();
extern u8 *glow_particle_texture_ids[];
extern void vec_rotate_by_matrix(void *, void *, void *);
/* localdecomp:start func_003BFAC8 */
/* Spawns a glow particle, optionally attached to a joint of a moby, at the given offset. Returns
   the particle, or 0 if none is free. */
AttachedGlowParticle *spawn_attached_glow_particle(vu0_q *pos, struct Moby *moby, s32 color, f32 size, s32 joint, s32 texture, s32 lifetime, s32 a6, s32 a7, f32 f1, f32 growth, u8 spin_speed, s32 a9) {
    AttachedGlowParticle *particle = part_alloc(0x59);
    SpawnAttachedGlowParticleView *attach;
    vu0_q t;
    s32 v;
    if (particle) {
        particle->color = color;
        particle->size = size;
        particle->unk_01 = 0;
        particle->unk_09 = 0x44;
        particle->unk_03 = 0x48;
        particle->unk_08 = rand_below(0xFF);
        particle->unk_02 = glow_particle_texture_ids[0][texture];
        particle->lifetime = lifetime;
        attach = &particle->attach;
        attach->b = moby;
        attach->joint = joint;
        attach->unk_08 = f1;
        attach->unk_0C = a6;
        attach->spin_speed = spin_speed;
        attach->unk_10.q = *pos;
        attach->unk_10.f[3] = growth;
        if (texture == 0) attach->unk_0E = 1;
        attach->unk_0F = a9;
        if (moby) {
            particle->unk_10 = *(vu0_q *)&moby->position;
            vec_rotate_by_matrix(&t, &attach->unk_10.q, moby->matrix);
            __asm__ __volatile__(
                "lqc2 $vf1, %0\n"
                "lqc2 $vf2, %1\n"
                "vadd.xyz $vf1, $vf1, $vf2\n"
                "sqc2 $vf1, %0\n"
                : "+m"(particle->unk_10) : "m"(t) : "vf1", "vf2");
            if (a7 > 0) v = a7 >> 5;
            else v = moby->draw_dist >> 5;
            particle->unk_09 = v * 16 + 4;
        } else {
            particle->unk_10 = *pos;
        }
    }
    return particle;
}
/* localdecomp:end func_003BFAC8 */
