#include "common.h"
#include "structs/moby.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

/*
 * NTSC-U version of `break_smoke_burst`. Constants changed from PAL to NTSC-U: 0.02 -> 0.0166667;
 * 37 -> 45.
 */
#include "vu0.h"
#include "structs/effects_types.h"

/* localdecomp:start func_L04_003EAAC8 */
extern SmokeBurstTextureLists particle_type_textures_marcadia_us;
extern void rand_direction_us(void *, f32, f32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern f32 rand_range_us(f32, f32);
extern void vec_set_length_us(void *, void *, f32);
extern s32 rand_int_us(s32, s32);
extern struct Particle *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);

/* Spawns 15 random particle pairs (`particle_spawn_spinning_sprite`) around pos plus off, one larger and one
 * smaller, each with random downward-biased velocity rotated by the moby's matrix. */
void break_smoke_burst_us(void *self, void *pos, void *off) {
    vu0_v4 c;
    vu0_v4 v;
    vu0_v4 w;
    vu0_v4 *pv;
    vu0_v4 *pw;
    vu0_v4 *pv2;
    vu0_v4 *pw2;
    struct Particle *p;
    s32 i;

    vec_add_ab(&c, pos, off);
    for (i = 0; i < 15; i++) {
        pv2 = &v;
        pw2 = &w;
        pv = &v;
        pw = &w;
        rand_direction_us(pv2, 0.3f, 1.5f);
        v.y = -fabs_asm(v.y);
        vec_rotate_by_matrix_us(pv2, pv2, ((struct Moby *)self)->matrix);
        w = v;
        vec_set_length_us(pw2, pw2, rand_range_us(0.75f, 1.5f) * 0.0166666675f);
        vec_add_ab(&v, &v, &c);
        p = particle_spawn_spinning_sprite(pv2, pw2, 0x2D, rand_int_us(-2, 2), 0x7F202B31, 0x202B31, 315000.0f, 420000.0f, -1.5f, 0);
        if (p != 0) {
            p->texture = particle_type_textures_marcadia_us.unk_10[0];
        }
        vec_set_length_us(pw, pw, rand_range_us(3.0f, 5.0f) * 0.0166666675f);
        p = particle_spawn_spinning_sprite(pv, pw, 0x2D, rand_int_us(-2, 2), 0x7F171F23, 0x171F23, 42000.0f, 42000.0f, 20.0f, 0);
        if (p != 0) {
            p->texture = particle_type_textures_marcadia_us.unk_170[1];
        }
    }
}
/* localdecomp:end func_L04_003EAAC8 */
