#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

/*
 * NTSC-U version of `particle_rising_fade_update` in
 * src/levels/shared/particles/particle_spawn_ripple.c. Constants changed from PAL to NTSC-U: 0.002
 * -> 0.00138889.
 */
#include "vu0.h"
extern s32 timer_tick_short_us(s16 *);

/* localdecomp:start func_L01_00467AE8 */
extern void func_00388700(void *, void *, f32);

/* Update of particle type 0x33: damps its velocity while it rises a little faster each frame,
   takes 2 off its alpha, and frees it when the alpha leaves 1 to 0x5F or its timer runs out.
   Otherwise rolls it and eases its size toward 210000. */
void particle_rising_fade_update_us(Particle *particle)
{
    vu0_v4 v;
    vu0_q qa;
    vu0_q qb;
    vu0_q qr;
    u32 x;
    vu0_v4 *q = &particle->data.velocity_only.velocity.x;

    func_00388700(&v, q, 0.95f);
    q->z += 0.00138888892f;
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(particle->position));
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(particle->data.velocity_only.velocity));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(particle->position) : "j"(qr));
    __asm__("sqc2 %1, %0" : "=m"(v) : "j"(qr));
    x = particle->color + 0xFE000000;
    particle->color = x;
    if ((x & 0xFF000000) - 1 > 0x5EFFFFFF || timer_tick_short_us(&particle->timer) != 0) {
        particle_free_us(particle);
    } else {
        f32 f = particle->size;
        particle->spin++;
        particle->size = f + (210000.0f - f) * 0.07f;
    }
}
/* localdecomp:end func_L01_00467AE8 */
