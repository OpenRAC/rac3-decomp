#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L05_003DCF78 */
typedef int u128_t_003DCF78 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003DCF78;
__asm__(".extern D_L05_001DF1DC_sda, 4");
extern f32 D_L05_001DF1DC_sda;
__asm__(".extern D_L05_001DF1D8_sda, 4");
extern f32 D_L05_001DF1D8_sda;
extern void vec_scale(void *, void *, f32);
extern f32 rand_range(f32, f32);
extern void vec_set_length(void *, void *, f32);
extern s32 rand_int(s32, s32);
extern void moby_particle_spray(void *, void *, f32, void *, s32, s32, f32, f32, f32, f32, s32);

/* Emits two bursts of particles from random points on the moby, thrown against its third axis
   with some scatter, then counts down the remaining bursts at pvars +4 and sets the next delay
   (90 to 180 frames at 60 Hz). */
void burst_jet_emitter_spray(u8 *moby) {
    s32 *pvars;
    V4_003DCF78 base_offset;
    V4_003DCF78 point;
    V4_003DCF78 velocity;
    V4_003DCF78 random_dir;
    f32 size_ratio;
    s32 i;
    s32 count;

    size_ratio = *(f32 *)(moby + 0x2C) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
    pvars = *(s32 **)(moby + 0x68);
    *(u128_t_003DCF78 *)&point = 0;
    point.z = D_L05_001DF1DC_sda;
    base_offset = point;
    vec_scale(&base_offset, &base_offset, size_ratio);
    for (i = 0; i < 2; i++) {
        vec_scale(&velocity, moby + 0xC0, rand_range(-D_L05_001DF1D8_sda, D_L05_001DF1D8_sda) * size_ratio);
        vec_add_ab(&point, &velocity, &base_offset);
        vec_scale(&velocity, moby + 0xD0, rand_range(-0.6f, 0.6f) * size_ratio);
        vec_add_ab(&point, &velocity, &point);
        *(u128_t_003DCF78 *)&random_dir = 0;
        random_dir.x = rand_range(-1.0f, 1.0f);
        random_dir.y = rand_range(-1.0f, 1.0f);
        random_dir.z = rand_range(-2.0f, 0.0f);
        velocity = random_dir;
        vec_scale(&random_dir, moby + 0xE0, -1.0f);
        vec_add_ab(&velocity, &random_dir, &velocity);
        vec_set_length(&velocity, &velocity, rand_range(1.5f, 3.0f) * 0.0200000014f);
        count = rand_int(3, 6);
        moby_particle_spray(moby, &point, 0.0f, &velocity, count, (i & 1) ? 3 : 0, 0.0400000028f, size_ratio, 15.0f, 1.0f, 0);
    }
    pvars[1]--;
    *pvars = (rand_int(0x5A, 0xB4) * 5 + 2) / 6;
}
/* localdecomp:end func_L05_003DCF78 */
