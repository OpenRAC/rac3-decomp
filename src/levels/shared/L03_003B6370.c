#include "common.h"

/* localdecomp:start func_L03_003B6370 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_003B6370;

typedef struct {
    u8 pad0[0x24];
    s32 kind;
    u8 pad28[0x18];
    f32 size;
} Vars_003B6370;

typedef struct {
    u8 pad0[0x10];
    V4_003B6370 pos;
    u8 state;
    u8 pad21[0x47];
    Vars_003B6370 *vars;
} Moby_003B6370;

typedef struct {
    Moby_003B6370 *m;
    s32 on;
    s16 life;
    u16 flags;
    u16 padC;
    u16 tint;
    f32 x, y, z;
} Src_003B6370;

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
} Dst_003B6370;

extern f32 func_003824E0(f32, f32);
extern s32 func_00382498(s32, s32);
extern f32 func_0038DB48(f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_L03_0034B148(s32, s32, f32);
extern f32 func_003C4088(f32, f32, f32);
extern u8 *D_L03_0021F2D4[];
extern u32 D_L03_001DEA34_003B6370;
__asm__(".extern D_L03_001DEA34_003B6370, 4");
extern f32 D_L03_001DEA30_003B6370;
__asm__(".extern D_L03_001DEA30_003B6370, 4");

/* Particle update for a ring projectile's sparks: places a new particle near the projectile,
   then each frame fades it, grows it for kinds 0, 3 and 6, and moves it along with the
   projectile. */
void func_L03_003B6370(Dst_003B6370 *particle, Src_003B6370 *source) {
    Moby_003B6370 *moby;
    Vars_003B6370 *vars;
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
        angle = func_0038DB48(func_003824E0(0.0f, 6.2831855f));
        radius = func_003824E0(0.25f, 0.6f);
        particle->pos = moby->pos;
        particle->pos.x += radius * func_0038D098(angle);
        particle->pos.y += radius * func_0038D098(angle);
        particle->pos.z += radius * func_0038D0B0(angle);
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
            particle->sound = func_00382498(1, 2);
            particle->size = D_L03_001DEA30_003B6370 * 210000.0f;
            particle->age = (func_00382498(20, 120) * 5 + 2) / 6;
        }
        vars->size = particle->size;
        particle->color = (particle->color & 0xFFFFFF) | ((s32)((f32)particle->age * 128.0f / (f32)source->life) << 24);
        life = source->life;
        lo = source->tint & 0xFF;
        hi = lo + (f32)life * (f32)(source->tint >> 8) * 0.00390625f;
        particle->shade = (s32)func_003C4088(lo, hi, func_L03_0034B148(particle->age, life, 0.0f)) % 256;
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

extern f32 func_003824E0(f32, f32);
extern s32 func_00382468(s32);
extern void func_L01_00443B88(void *, f32, f32);
extern u8 *func_L01_0046B458(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);

/* Spawns a burst of count pairs of sparkle particles in two colors, flying out from a point in
   random directions and spinning opposite ways. */
void func_L03_003B6740(vu0_v4 *center, s32 count, s32 color1, s32 color2) {
    vu0_v4 origin;
    vu0_v4 velocity;
    vu0_v4 *origin_ptr = &origin;
    f32 size;
    s32 spin;
    s32 i;
    u8 *particle;

    origin = *center;
    for (i = 0; i < count; i++) {
        size = func_003824E0(1.0f, 2.0f);
        spin = func_00382468(2);
        if (spin == 0) spin--;
        func_L01_00443B88(&velocity, 0.05f, 0.25f);
        particle = func_L01_0046B458(origin_ptr, 0x11, size * 0.1f, size, color1, 0, spin, &velocity, 0.0028800003f, 0);
        if (particle) particle[9] = 0x74;
        particle = func_L01_0046B458(origin_ptr, 0x11, size * 0.07f, size * 0.7f, color2, 1, -spin, &velocity, 0.0028800003f, 0);
        if (particle) particle[9] = 0x74;
    }
}
/* localdecomp:end func_L03_003B6740 */
