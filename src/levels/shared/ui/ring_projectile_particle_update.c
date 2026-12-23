#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L03_003B6370 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_003B6370;

typedef struct {
    u8 pad0[0x24];
    s32 kind;
    u8 pad28[0x18];
    f32 size;
} RingProjectileParticleVarsUs;

typedef struct {
    u8 pad0[0x10];
    V4_003B6370 pos;
    u8 state;
    u8 pad21[0x47];
    RingProjectileParticleVarsUs *vars;
} RingProjectileParticleMobyUs;

typedef struct {
    RingProjectileParticleMobyUs *m;
    s32 on;
    s16 life;
    u16 flags;
    u16 padC;
    u16 tint;
    f32 x, y, z;
} RingProjectileParticleSourceUs;

typedef struct {
    u8 pad0[2];
    u8 sound;
    u8 pad3;
    u32 color;
    u8 shade;
    u8 pad9;
    s16 age;
    f32 size;
    V4_003B6370 pos;
} RingProjectileParticleUs;

extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern f32 angle_wrap_front(f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 progress_ease_in(s32, s32, f32);
extern f32 lerp(f32, f32, f32);
extern u8 *D_L03_0021F2D4[];
extern u32 D_L03_001DEA34_003B6370;
__asm__(".extern D_L03_001DEA34_003B6370, 4");
extern f32 D_L03_001DEA30_003B6370;
__asm__(".extern D_L03_001DEA30_003B6370, 4");

/* Particle update for a ring projectile's sparks: places a new particle near the projectile,
   then each frame fades it, grows it for kinds 0, 3 and 6, and moves it along with the
   projectile. */
void ring_projectile_particle_update(RingProjectileParticleUs *particle, RingProjectileParticleSourceUs *source) {
    RingProjectileParticleMobyUs *moby;
    RingProjectileParticleVarsUs *vars;
    s32 on;
    f32 angle;
    f32 radius;
    f32 lo;
    f32 hi;
    s32 life;
    s32 kind;

    if (source == 0) {
        return;
    }
    moby = source->m;
    on = source->on;
    vars = moby->vars;
    if (moby == 0 || on == 0) {
        return;
    }
    if ((u8)(moby->state + 3) < 3 || vars == 0) {
        particle->age = 0;
        return;
    }
    if (source->flags & 1) {
        angle = angle_wrap_front(rand_range(0.0f, 6.2831855f));
        radius = rand_range(0.25f, 0.6f);
        particle->pos = moby->pos;
        particle->pos.x += radius * fast_cos(angle);
        particle->pos.y += radius * fast_cos(angle);
        particle->pos.z += radius * fast_sin(angle);
        source->x = moby->pos.x;
        source->y = moby->pos.y;
        source->z = moby->pos.z;
        kind = vars->kind;
        if (kind == 0 || kind == 3 || kind == 6) {
            particle->color = D_L03_001DEA34_003B6370;
            particle->sound = *D_L03_0021F2D4[0];
            particle->size = 63000.004f;
            particle->age = 30;
        } else {
            particle->color = 0x88028820;
            particle->sound = rand_int(1, 2);
            particle->size = D_L03_001DEA30_003B6370 * 210000.0f;
            particle->age = (rand_int(20, 120) * 5 + 2) / 6;
        }
        vars->size = particle->size;
        particle->color = (particle->color & 0xFFFFFF) | ((s32)((f32)particle->age * 128.0f / (f32)source->life) << 24);
        life = source->life;
        lo = source->tint & 0xFF;
        hi = lo + (f32)life * (f32)(source->tint >> 8) * 0.00390625f;
        particle->shade = (s32)lerp(lo, hi, progress_ease_in(particle->age, life, 0.0f)) % 256;
    }
    particle->color = (particle->color & 0xFFFFFF) | ((s32)((f32)particle->age * 128.0f / (f32)source->life) << 24);
    if (vars != 0) {
        kind = vars->kind;
        if (kind == 0 || kind == 3 || kind == 6) {
            particle->size += (210000.0f - vars->size) / (f32)source->life;
        }
    }
    particle->pos.x += moby->pos.x - source->x;
    source->x = moby->pos.x;
    particle->pos.y += moby->pos.y - source->y;
    source->y = moby->pos.y;
    particle->pos.z += moby->pos.z - source->z;
    source->z = moby->pos.z;
}
/* localdecomp:end func_L03_003B6370 */

/* localdecomp:start func_L03_003B6740 */
#include "vu0.h"

extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern void vec_random_direction_length(void *, f32, f32);
extern u8 *particle_spawn_sparkle(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);

/* Spawns a burst of count pairs of sparkle particles in two colors, flying out from a point in
   random directions and spinning opposite ways. */
void ring_projectile_burst(vu0_v4 *center, s32 count, s32 color1, s32 color2) {
    vu0_v4 origin;
    vu0_v4 velocity;
    vu0_v4 *origin_ptr = &origin;
    f32 size;
    s32 spin;
    s32 i;
    u8 *particle;

    origin = *center;
    for (i = 0; i < count; i++) {
        size = rand_range(1.0f, 2.0f);
        spin = rand_below(2);
        if (spin == 0) spin--;
        vec_random_direction_length(&velocity, 0.05f, 0.25f);
        particle = particle_spawn_sparkle(origin_ptr, 0x11, size * 0.1f, size, color1, 0, spin, &velocity, 0.0028800003f, 0);
        if (particle) particle[9] = 0x74;
        particle = particle_spawn_sparkle(origin_ptr, 0x11, size * 0.07f, size * 0.7f, color2, 1, -spin, &velocity, 0.0028800003f, 0);
        if (particle) particle[9] = 0x74;
    }
}
/* localdecomp:end func_L03_003B6740 */
