#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/effects/spawn_attached_glow_particle.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void update_attached_glow_particle();
typedef struct { u8 pad[0x34]; u16 h34; u8 pad2[0x2E]; void *x64; u8 pad3[0x42]; s16 hAA; } ShipSceneMoby;
extern void spawn_ship_engine_glows(ShipSceneMoby *p);


typedef int u128_3BA490 __attribute__((mode(TI)));
typedef struct {
    u128_3BA490 a;
    u128_3BA490 b;
    f32 f20, f24, f28;
    s32 x2C, x30, x34, x38, x3C, x40, x44, x48, x4C;
} P_3BA490;
extern void update_particles(s32, s32);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern f32 rand_angle(void);
extern s32 colour_lerp(s32, s32, f32);
typedef int Q_3BA5B8 __attribute__((mode(TI)));
typedef struct { u8 pad[0x10]; Q_3BA5B8 q10; u8 pad20[0x12]; s16 h32; } GlowParticleMoby;
typedef struct {
    GlowParticleMoby *b;
    s32 w4;
    f32 f8;
    u8 bC, bD, bE, bF;
    union { Q_3BA5B8 q; f32 f[4]; } q10;
} Sub_3BA5B8;
typedef struct {
    u8 b0, b1, b2, b3;
    s32 color;
    u8 b8, b9;
    u16 hA;
    f32 size;
    Q_3BA5B8 q10;
    Sub_3BA5B8 s20;
} AttachedGlowParticle;
extern void *part_alloc(s32);
extern s32 rand_below();
extern u8 *glow_particle_texture_ids[];
extern void vec_rotate_by_matrix(void *, void *, void *);
/* localdecomp:start func_003BFAC8 */
/* Spawns a glow particle, optionally attached to a joint of a moby, at the given offset. Returns
   the particle, or 0 if none is free. */
AttachedGlowParticle *spawn_attached_glow_particle(Q_3BA5B8 *pos, GlowParticleMoby *moby, s32 color, f32 size, s32 joint, s32 texture, s32 lifetime, s32 a6, s32 a7, f32 f1, f32 growth, u8 spin_speed, s32 a9) {
    AttachedGlowParticle *particle = part_alloc(0x59);
    Sub_3BA5B8 *attach;
    Q_3BA5B8 t;
    s32 v;
    if (particle) {
        particle->color = color;
        particle->size = size;
        particle->b1 = 0;
        particle->b9 = 0x44;
        particle->b3 = 0x48;
        particle->b8 = rand_below(0xFF);
        particle->b2 = glow_particle_texture_ids[0][texture];
        particle->hA = lifetime;
        attach = &particle->s20;
        attach->b = moby;
        attach->w4 = joint;
        attach->f8 = f1;
        attach->bC = a6;
        attach->bD = spin_speed;
        attach->q10.q = *pos;
        attach->q10.f[3] = growth;
        if (texture == 0) attach->bE = 1;
        attach->bF = a9;
        if (moby) {
            particle->q10 = moby->q10;
            vec_rotate_by_matrix(&t, &attach->q10.q, (u8 *)moby + 0xC0);
            __asm__ __volatile__(
                "lqc2 $vf1, %0\n"
                "lqc2 $vf2, %1\n"
                "vadd.xyz $vf1, $vf1, $vf2\n"
                "sqc2 $vf1, %0\n"
                : "+m"(particle->q10) : "m"(t) : "vf1", "vf2");
            if (a7 > 0) v = a7 >> 5;
            else v = moby->h32 >> 5;
            particle->b9 = v * 16 + 4;
        } else {
            particle->q10 = *pos;
        }
    }
    return particle;
}
/* localdecomp:end func_003BFAC8 */
