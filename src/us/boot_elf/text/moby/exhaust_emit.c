#include "common.h"
#include "names/us/boot_elf.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/moby_types.h"

/*
 * NTSC-U version of `exhaust_emit` in src/boot_elf/text/moby/scene_moby_setup.c: type 0x43 ->
 * 0x50, 0.02f -> 1/60.
 */
/* localdecomp:start func_U_003BEA78 */
extern void vec_set_length(s32, s32, f32);
extern void vec3_cross(void *, void *, void *);
extern f32 vec_length(void *);
extern void vec3_scale_in_place(void *, void *, f32);
extern f32 fast_cos(f32);
extern s32 rand_below(s32);
extern f32 rand_range(f32, f32);
extern void *exhaust_particle_spawn(SceneMobySetupView *, f32 *, s32, s32, s32, s32, s32, f32, f32, f32);
/* Emits three exhaust particles around a nozzle, a third of a turn apart in phase, moving along
   the moby's second axis at a tenth of the distance the nozzle moved since the last call. The
   shared phase at phase_ptr then steps back by a random amount. */
void exhaust_emit_boot_us(void *object, void *posp, void *tgtp, s32 *angp) {
    struct Moby *obj = object;
    vu0_v4 *pos = posp;
    vu0_v4 *tgt = tgtp;
    f32 *ang = (f32 *)angp;
    vu0_v4 m0, m10, m20, m30, m40, m50, m60, m70;
    vu0_q x, y;
    f32 one, a, a1, a2, q;
    f32 l;
    one = 1.0f;
    m0 = obj->matrix[0];
    m10 = obj->matrix[1];
    vec_set_length((s32)&m0, (s32)&m0, one);
    q = 0.1f;
    vec_set_length((s32)&m10, (s32)&m10, one);
    vec3_cross(&m20, &m0, &m10);
    m30 = m10;
    __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*tgt));
    __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*pos));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
    __asm__("sqc2 %1, %0" : "=m"(m50) : "j"(x));
    m40 = m50;
    l = vec_length(&m40);
    vec3_scale_in_place(&m50, &m30, l * q);
    a = *ang;
    a1 = a + 2.09439611f;
    a2 = a + 4.18878937f;
    if (3.14159274f < a1) a1 -= 6.28318548f;
    if (3.14159274f < a2) a2 -= 6.28318548f;

    vec_set_length((s32)&m50, (s32)&m0, fast_cos(a) * 0.25f);
    vec_set_length((s32)&m60, (s32)&m20, fast_cos(a) * 0.25f);
    {
        vu0_q x, y;
        __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*pos));
        __asm__("lqc2 %0, %1" : "=j"(y) : "m"(m50));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
        __asm__("sqc2 %1, %0" : "=m"(m70) : "j"(x));
        __asm__("lqc2 %0, %1" : "=j"(x) : "m"(m70));
        __asm__("lqc2 %0, %1" : "=j"(y) : "m"(m60));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
        __asm__("sqc2 %1, %0" : "=m"(m70) : "j"(x));
    }
    exhaust_particle_spawn((SceneMobySetupView *)&m70, (f32 *)&m30, 0x50, 0x808080, rand_below(0xC), 0x40, 0x20,
                  rand_range(0.2f, 0.8f) * 210000.0f, 0.0f, -(rand_range(0.04f, q) * 0.0166666675f));

    vec_set_length((s32)&m50, (s32)&m0, fast_cos(a1) * 0.25f);
    vec_set_length((s32)&m60, (s32)&m20, fast_cos(a1) * 0.25f);
    {
        vu0_q x, y;
        __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*pos));
        __asm__("lqc2 %0, %1" : "=j"(y) : "m"(m50));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
        __asm__("sqc2 %1, %0" : "=m"(m70) : "j"(x));
        __asm__("lqc2 %0, %1" : "=j"(y) : "m"(m70));
        __asm__("lqc2 %0, %1" : "=j"(x) : "m"(m60));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(y) : "j"(y), "j"(x));
        __asm__("sqc2 %1, %0" : "=m"(m70) : "j"(y));
    }
    exhaust_particle_spawn((SceneMobySetupView *)&m70, (f32 *)&m30, 0x50, 0x808080, rand_below(0xC), 0x40, 0x20,
                  rand_range(0.2f, 0.8f) * 210000.0f, 0.0f, -(rand_range(0.04f, q) * 0.0166666675f));

    vec_set_length((s32)&m50, (s32)&m0, fast_cos(a2) * 0.25f);
    vec_set_length((s32)&m60, (s32)&m20, fast_cos(a2) * 0.25f);
    {
        vu0_q x, y;
        __asm__("lqc2 %0, %1" : "=j"(x) : "m"(m50));
        __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*pos));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(y) : "j"(y), "j"(x));
        __asm__("sqc2 %1, %0" : "=m"(m70) : "j"(y));
        __asm__("lqc2 %0, %1" : "=j"(x) : "m"(m70));
        __asm__("lqc2 %0, %1" : "=j"(y) : "m"(m60));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
        __asm__("sqc2 %1, %0" : "=m"(m70) : "j"(x));
    }
    exhaust_particle_spawn((SceneMobySetupView *)&m70, (f32 *)&m30, 0x50, 0x808080, rand_below(0xC), 0x40, 0x20,
                  rand_range(0.2f, 0.8f) * 210000.0f, 0.0f, -(rand_range(0.04f, q) * 0.0166666675f));

    *ang -= rand_range(0.02f, 0.2f);
    if (*ang < -3.14159274f) *ang += 6.28318548f;
}
/* localdecomp:end func_U_003BEA78 */
