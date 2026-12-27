#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"
#include "structs/particle.h"


/* localdecomp:start func_L09_003F1600 */
#include "vu0.h"


extern struct ParticleTextureLists particle_texture_lists_tyhrranosis;
extern void vec_scale(void *, void *, f32);
extern f32 rand_angle(void);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 rand_range(f32, f32);
extern void rand_direction(void *, f32, f32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern struct Particle *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);

/* Spawns ten spinning grey-brown sprites (probably dust or smoke) in a ring around the moby,
   offset along its third matrix axis and scaled with its size. */
void spawn_dust_ring(void *target) {
    struct Moby *moby = target;
    vu0_v4 position;
    vu0_v4 velocity;
    vu0_v4 axis_offset;
    f32 scale;
    s32 i;

    scale = moby->scale / moby->pclass->scale;
    vec_scale(&axis_offset, &moby->matrix[2], 4.0f);
    for (i = 9; i >= 0; i--) {
        s32 color = 0x7F668A90;
        f32 angle = rand_angle();
        f32 size = scale * 210000.0f;
        f32 hi, lo, t, sn, len;
        s32 spin;
        struct Particle *particle;

        sn = fast_cos(angle);
        hi = scale * 4.0f;
        lo = hi * 0.5f;
        position.x = sn * rand_range(lo, hi);
        position.y = fast_sin(angle) * rand_range(lo, hi);
        position.z = rand_range(-3.0f, 3.0f) * scale;
        *(s32 *)&position.w = 0;
        vec_add_ab(&position, &moby->position, &position);
        vec_add_ab(&position, &axis_offset, &position);
        rand_direction(&velocity, 0.00375000015f, 0.00625000056f);
        if (rand_below(4) != 0) {
            color = 0x7F426066;
        }
        spin = rand_int(-2, 2);
        len = scale * 2.5f * 210000.0f;
        t = rand_range(-0.3f, -1.0f);
        particle = particle_spawn_spinning_sprite(&position, &velocity, 0x3A, spin, color, 0x426066, size, len, t, 0);
        if (particle != 0) {
            particle->texture = *particle_texture_lists_tyhrranosis.unk_10;
            particle->blend = rand_below(2) ? 0x48 : 0x44;
        }
    }
}
/* localdecomp:end func_L09_003F1600 */
