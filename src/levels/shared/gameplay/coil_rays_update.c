#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L01_0030D0D8 */
extern struct CoilLightningRays *coil_lightning_rays;
__asm__(".extern D_L01_001E1720, 16");
/* Advances the lightning rays of one owner: scrolls their texture, and when a ray's time is up
   gives it a new random direction, life, spin sign and length. */
void coil_rays_update(s32 owner) {
    extern f32 rand_range(f32, f32);
    extern s32 timer_tick(void *);
    extern s32 rand_int(s32, s32);
    extern s32 random_next(void);
    extern void vec_set_length(struct CoilLightningRays *, struct CoilLightningRays *, f32);
    struct CoilLightningRays *ray;
    s32 i, frames;
    for (i = 0; i < 64; i++) {
        ray = (struct CoilLightningRays *)(i * 48 + (s32)coil_lightning_rays);
        if (ray->owner != owner) continue;
        ray->f32_ -= rand_range(0.01f, 0.075f);
        if (ray->f32_ <= -8.0f) {
            ray->f32_ += 8.0f;
        }
        if (timer_tick(&ray->frames_left)) {
            ray->unk_00 = rand_range(-1.0f, 1.0f);
            ray->unk_04 = rand_range(-1.0f, 1.0f);
            ray->unk_08 = rand_range(-1.0f, 1.0f);
            ray->unk_24 = 0;
            frames = rand_int(20, 50);
            ray->frames_left = frames;
            ray->frames_total = frames;
            ray->unk_28 = (random_next() & 1) ? -1.0f : 1.0f;
            ray->unk_2C = 1.0f;
            vec_set_length(ray, ray, 1.0f);
            ray->length = rand_range(0.7f, 0.9f);
        }
    }
}
/* localdecomp:end func_L01_0030D0D8 */
