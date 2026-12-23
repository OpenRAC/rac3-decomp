#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L01_0030D0D8 */
typedef struct {
    f32 v[4];
    s32 w16;
    f32 f20;
    s32 w24;
    s32 w28;
    f32 f32_;
    s32 w36;
    f32 f40;
    f32 f44;
} CoilLightningRay;
extern CoilLightningRay *coil_lightning_rays;
__asm__(".extern D_L01_001E1720, 16");
/* Advances the lightning rays of one owner: scrolls their texture, and when a ray's time is up
   gives it a new random direction, life, spin sign and length. */
void coil_rays_update(s32 owner) {
    extern f32 rand_range(f32, f32);
    extern s32 timer_tick(void *);
    extern s32 rand_int(s32, s32);
    extern s32 func_0013D3E0(void);
    extern void vec_set_length(CoilLightningRay *, CoilLightningRay *, f32);
    CoilLightningRay *ray;
    s32 i, frames;
    for (i = 0; i < 64; i++) {
        ray = (CoilLightningRay *)(i * 48 + (s32)coil_lightning_rays);
        if (ray->w16 != owner) continue;
        ray->f32_ -= rand_range(0.01f, 0.075f);
        if (ray->f32_ <= -8.0f) {
            ray->f32_ += 8.0f;
        }
        if (timer_tick(&ray->w24)) {
            ray->v[0] = rand_range(-1.0f, 1.0f);
            ray->v[1] = rand_range(-1.0f, 1.0f);
            ray->v[2] = rand_range(-1.0f, 1.0f);
            ray->w36 = 0;
            frames = rand_int(20, 50);
            ray->w24 = frames;
            ray->w28 = frames;
            ray->f40 = (func_0013D3E0() & 1) ? -1.0f : 1.0f;
            ray->f44 = 1.0f;
            vec_set_length(ray, ray, 1.0f);
            ray->f20 = rand_range(0.7f, 0.9f);
        }
    }
}
/* localdecomp:end func_L01_0030D0D8 */
