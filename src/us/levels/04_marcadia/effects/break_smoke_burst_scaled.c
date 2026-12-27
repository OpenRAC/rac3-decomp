#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

#include "vu0.h"
#include "structs/moby.h"
#include "structs/effects_types.h"
extern SmokeBurstTextureLists particle_type_textures_marcadia_us;
extern void rand_direction_us(void *, f32, f32);
extern f32 rand_range_us(f32, f32);
extern void vec_set_length_us(void *, void *, f32);
extern s32 rand_int_us(s32, s32);
extern struct Particle *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);

/* localdecomp:start func_L04_003EADD8 */
__asm__(".extern D_L04_001DF444, 4");
__asm__(".extern D_L04_001DF448, 4");
__asm__(".extern D_L04_001DF44C, 4");
extern f32 break_smoke_velocity_spread_us;
extern f32 break_smoke_large_speed_us;
extern f32 break_smoke_small_speed_us;
extern s32 rand_below_us(s32);

/* Spawns 15 pairs of particle effects around the given position plus offset, with random velocities
 * scaled by the moby's size field, using colours 0x7F202B31 and 0x7F171F23, and sets their extra
 * bytes from global tables. */
void break_smoke_burst_scaled_us(struct Moby *self, void *pos, void *off) {
    vu0_v4 c;
    vu0_v4 v;
    vu0_v4 w;
    vu0_v4 *pw;
    struct Particle *p;
    f32 s;
    s32 i;

    vec_add_ab(&c, pos, off);
    for (i = 0; i < 15; i++) {
        pw = &w;
        s = self->scale / 0.080859996f;
        rand_direction_us(&v, break_smoke_velocity_spread_us * s * 0.2f, break_smoke_velocity_spread_us * s);
        w = v;
        vec_set_length_us(&w, &w, rand_range_us(s * break_smoke_large_speed_us * 0.5f, s * break_smoke_large_speed_us) * 0.016666668f);
        vec_add_ab(&v, &v, &c);
        p = particle_spawn_spinning_sprite(&v, pw, 0x41, rand_int_us(-2, 2), 0x7F202B31, 0x202B31, 315000.0f, 420000.0f, -1.5f, 0);
        if (p != 0) {
            p->texture = particle_type_textures_marcadia_us.unk_10[0];
            p->blend = rand_below_us(2) != 0 ? 0x48 : 0x44;
        }
        vec_set_length_us(&w, &w, rand_range_us(s * break_smoke_small_speed_us * 0.6f, s * break_smoke_small_speed_us) * 0.016666668f);
        p = particle_spawn_spinning_sprite(&v, &w, 0x2D, rand_int_us(-2, 2), 0x7F171F23, 0x171F23, 42000.0f, 42000.0f, 20.0f, 0);
        if (p != 0) {
            p->texture = particle_type_textures_marcadia_us.unk_170[1];
            p->blend = 0x44;
        }
    }
}
/* localdecomp:end func_L04_003EADD8 */
