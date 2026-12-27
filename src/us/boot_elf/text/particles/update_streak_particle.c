#include "common.h"
#include "names/us/boot_elf.h"
#include "vu0.h"

/*
 * NTSC-U version of `update_streak_particle` in
 * src/boot_elf/text/particles/spawn_streak_particle.c: the per-frame step 0.00392f ->
 * 0.0027222224f (0x3B326750).
 */
/* localdecomp:start func_U_003BF568 */
typedef struct {
    u8 pad0[0x10];
    vu0_v4 unk_10;
    vu0_v4 unk_20;
    vu0_v4 unk_30;
} StreakParticleUs;
extern void particle_free(s32);

/*
 * Moves a streak particle by its velocity and frees it when it leaves the screen or passes its
 * depth limit. Its fall speed grows each frame.
 */
void streak_particle_update_us(StreakParticleUs *p) {
    vu0_v4 *q = &p->unk_30;
    f32 w = q->w;
    vu0_v4 v;
    vu0_q a20, a10, b1, b2, r1, r2;
    if (w < p->unk_10.z || p->unk_10.x < 0.0f || p->unk_10.y < 0.0f || 1024.0f < p->unk_10.x || 1024.0f < p->unk_10.y) {
        particle_free((s32)p);
        return;
    }
    v = *q;
    v.w = 0.0f;
    __asm__("lqc2 %0, %1" : "=j"(a20) : "m"(p->unk_20));
    __asm__("lqc2 %0, %1" : "=j"(b1) : "m"(v));
    __asm__("lqc2 %0, %1" : "=j"(b2) : "m"(v));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(r1) : "j"(a20), "j"(b2));
    __asm__("sqc2 %1, %0" : "=m"(p->unk_20) : "j"(r1));
    __asm__("lqc2 %0, %1" : "=j"(a10) : "m"(p->unk_10));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(r2) : "j"(a10), "j"(b1));
    __asm__("sqc2 %1, %0" : "=m"(p->unk_10) : "j"(r2));
    q->z -= 0.0027222224f;
    q->w = w;
}
/* localdecomp:end func_U_003BF568 */
