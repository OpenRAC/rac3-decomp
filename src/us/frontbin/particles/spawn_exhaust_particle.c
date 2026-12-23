#include "common.h"
#include "names/us/frontbin.h"

/* NTSC-U counterpart of func_003BF988 (src/frontbin/3BF988.c): 1/60.0f per frame for 0.02f, the random count used as it is (no (r * 5 + 2) / 6) */
/* localdecomp:start func_U_003BA490 */
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u128_t q0;
    u128_t q10;
    f32 f20; f32 f24; f32 f28; s32 w2C; s32 w30; s32 w34; s32 w38; s32 w3C; s32 w40; s32 w44; s32 w48; s32 w4C;
} ExhaustParticleSpawnUs;
extern void add_pool_particle(s32, u8 *);
extern void update_particles(s32, s32);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern s32 rand_int(s32, s32);
extern s32 colour_lerp(s32, s32, f32);

void spawn_exhaust_particle_us(s32 a0, u128_t *a1, u128_t *a2) {
    ExhaustParticleSpawnUs p;
    s32 c, r;

    update_particles(a0, 0x502020);
    c = colour_lerp(0x7F2F00, 0x800000, rand_range(0.0f, 1.0f));
    p.w2C = c;
    p.w30 = c;
    c = rand_int(0x1F, 0x3F);
    p.w34 = c;
    p.w38 = c;
    p.f28 = rand_range(0.1f, 0.8f);
    p.q0 = *a1;
    p.q10 = *a2;
    p.f24 = rand_angle();
    p.f20 = rand_range(90.0f, 180.0f) * 0.017453292f * 0.016666668f;
    r = rand_int(150, 180);
    p.w44 = r;
    p.w40 = r;
    p.w4C = 5;
    p.w3C = 1;
    add_pool_particle(a0, (u8 *)&p);
}
/* localdecomp:end func_U_003BA490 */
