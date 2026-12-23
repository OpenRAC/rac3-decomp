#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L30_0034C0E8 */
#include "vu0.h"

extern f32 vidcomic_shot_sparkle_size_min;
__asm__(".extern D_L30_001DD478, 4");
extern f32 vidcomic_shot_sparkle_size_max;
__asm__(".extern D_L30_001DD47C, 4");
extern f32 D_L30_001DD480;
__asm__(".extern D_L30_001DD480, 4");
extern s32 vidcomic_shot_particle_life;
__asm__(".extern D_L30_001DD484, 4");
extern f32 vidcomic_shot_particle_jitter;
__asm__(".extern D_L30_001DD488, 4");
extern f32 vidcomic_shot_particle_size_min;
__asm__(".extern D_L30_001DD48C, 4");
extern f32 vidcomic_shot_particle_size_max;
__asm__(".extern D_L30_001DD490, 4");
extern f32 vidcomic_shot_particle_rate;
__asm__(".extern D_L30_001DD494, 4");
extern s32 vidcomic_shot_particle_texture;
__asm__(".extern D_L30_001DD498, 4");
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
extern s32 colour_lerp(f32, s32, s32);
extern void particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void particle_spawn_sparkle(void *, s32, u32, s32, s32, void *, f32, f32, f32, s32);

/* Emits the shot's trail: sprite particles at the rate accumulated in pvars+0x2C, and on random
   frames a pair of counter-rotating sparkles. */
void vidcomic_shot_emit_particles(char *moby) {
    char *pvars = *(char **)(moby + 0x68);
    vu0_v4 pos;
    vu0_v4 vel;
    f32 f;
    f32 size;
    s32 color;
    s32 spin;

    *(f32 *)(pvars + 0x2C) += vidcomic_shot_particle_rate;
    if (*(f32 *)(pvars + 0x2C) > 1.0f) {
        do {
            f32 jitter = vidcomic_shot_particle_jitter;
            *(f32 *)(pvars + 0x2C) -= 1.0f;
            qzero(&pos);
            pos.x = rand_range(-jitter, jitter);
            pos.z = rand_range(-vidcomic_shot_particle_jitter, vidcomic_shot_particle_jitter);
            vec_add_ba(&pos, &pos, moby + 0x10);
            qzero(&vel);
            color = colour_lerp(rand_range(0.0f, 1.0f), *(s32 *)(pvars + 0x20), *(s32 *)(pvars + 0x24));
            f = rand_range(vidcomic_shot_particle_size_min, vidcomic_shot_particle_size_max);
            particle_spawn_sprite(&pos, &vel, vidcomic_shot_particle_life, color, rand_int(-4, 4), 0x80, 0, f, 0.0f, D_L30_001DD480, vidcomic_shot_particle_texture);
        } while (*(f32 *)(pvars + 0x2C) > 1.0f);
    }
    if (rand_below(2) == 0) {
        size = rand_range(vidcomic_shot_sparkle_size_min, vidcomic_shot_sparkle_size_max);
        spin = rand_below(2);
        if (spin == 0) {
            spin--;
        }
        particle_spawn_sparkle(moby + 0x10, 4, 0x7F7F2020, 0, spin, pvars, size * 0.1f, size, 0.0f, 0);
        particle_spawn_sparkle(moby + 0x10, 4, 0x7F7F7F7F, 1, -spin, pvars, size * 0.07f, size * 0.7f, 0.0f, 0);
    }
}
/* localdecomp:end func_L30_0034C0E8 */
