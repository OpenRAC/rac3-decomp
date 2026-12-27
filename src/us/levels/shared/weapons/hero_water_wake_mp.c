#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_006453E8 */
typedef struct {
    u8 pad0[0xA0];
    f32 x;
    f32 y;
    u8 padA8[0xB8 - 0xA8];
    f32 angle;
    u8 padBC[0x2C0 - 0xBC];
    f32 z;
    u8 pad2C4[0x354 - 0x2C4];
    s32 counter;
} S_006453E8;

extern f32 angle_add_us(f32, f32);
extern f32 angle_sub_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 rand_range_mp_us(f32, f32);
extern s32 rand_below_mp_us(s32);
extern void particle_spawn_spinning_puff(f32 *, f32 *, f32 *, f32, f32);

/* Counts calls in self->counter; once it exceeds arg2, spawns two particle effects
 * (`particle_spawn_spinning_puff`) at the sides of its angle plus or minus 45 deg, with random size, mirrored
 * spin, then resets the counter to 0 or a random value from arg1. */
void hero_water_wake_mp_us(S_006453E8 *self, int modulus, int arg2)
{
    f32 v[4] __attribute__((aligned(16)));
    f32 w[4] __attribute__((aligned(16)));
    f32 f;
    f32 r;
    f32 g;
    int n;
    int i;

    n = self->counter + 1;
    self->counter = n;
    if (arg2 < n) {
        for (i = 0; i < 2; i++) {
            if (i == 0)
                f = angle_add_us(self->angle, 0.785398006f);
            else
                f = angle_sub_us(self->angle, 0.785398006f);
            v[0] = fast_cos_us(f) * 0.0100000007f;
            v[1] = fast_sin_us(f) * 0.0100000007f;
            w[0] = self->x + v[0] * 18.0f;
            w[1] = self->y + v[1] * 18.0f;
            w[2] = self->z;
            v[2] = 0.0f;
            v[0] = v[0] - fast_cos_us(self->angle) * 0.0250000022f;
            v[1] = v[1] - fast_sin_us(self->angle) * 0.0250000022f;
            r = rand_range_mp_us(0.4f, 0.5f);
            g = i == 0 ? 2.0f : -2.0f;
            particle_spawn_spinning_puff(w, v, &self->z, r, g);
            if (modulus != 0)
                self->counter = rand_below_mp_us(modulus);
            else
                self->counter = 0;
        }
    }
}
/* localdecomp:end func_L39_006453E8 */
