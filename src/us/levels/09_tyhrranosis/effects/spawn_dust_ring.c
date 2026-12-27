#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"
#include "structs/particle.h"

/* localdecomp:start func_L09_003EF778 */
#include "vu0.h"


extern struct ParticleTextureLists particle_texture_lists_tyhrranosis_us;
extern void vec_scale_us(void *, void *, f32);
extern f32 rand_angle_us(void);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 rand_range_us(f32, f32);
extern void rand_direction_us(void *, f32, f32);
extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);
extern struct Particle *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);

/* Spawns ten spinning grey-brown sprites (probably dust or smoke) in a ring around the moby,
   offset along its third matrix axis and scaled with its size. */
void spawn_dust_ring_us(void *arg) {
    struct Moby *self = arg;
    vu0_v4 v;
    vu0_v4 c;
    vu0_v4 w;
    f32 scale;
    s32 i;

    scale = self->scale / self->pclass->scale;
    vec_scale_us(&w, &self->matrix[2], 4.0f);
    for (i = 9; i >= 0; i--) {
        s32 color = 0x7F668A90;
        f32 a = rand_angle_us();
        f32 size = scale * 210000.0f;
        f32 hi, lo, t, sn, len;
        s32 k;
        struct Particle *p;

        sn = fast_cos_us(a);
        hi = scale * 4.0f;
        lo = hi * 0.5f;
        v.x = sn * rand_range_us(lo, hi);
        v.y = fast_sin_us(a) * rand_range_us(lo, hi);
        v.z = rand_range_us(-3.0f, 3.0f) * scale;
        *(s32 *)&v.w = 0;
        vec_add_ab(&v, &self->position, &v);
        vec_add_ab(&v, &w, &v);
        rand_direction_us(&c, 0.0031250002794f, 0.00520833348855f);
        if (rand_below_us(4) != 0) {
            color = 0x7F426066;
        }
        k = rand_int_us(-2, 2);
        len = scale * 2.5f * 210000.0f;
        t = rand_range_us(-0.3f, -1.0f);
        p = particle_spawn_spinning_sprite(&v, &c, 0x46, k, color, 0x426066, size, len, t, 0);
        if (p != 0) {
            p->texture = *particle_texture_lists_tyhrranosis_us.unk_10;
            p->blend = rand_below_us(2) ? 0x48 : 0x44;
        }
    }
}
/* localdecomp:end func_L09_003EF778 */
