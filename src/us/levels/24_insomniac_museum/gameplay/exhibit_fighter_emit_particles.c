#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"
#include "pvars/insomniac_museum.h"

#include "vu0.h"
typedef struct {
    u8 pad0[0x28];
    f32 unk_28;
    u8 pad2C[4];
} S_3A7AA8;
extern S_3A7AA8 D_L24_002B9460_003A6110[];
extern void math_lerp_vec4_us(void *, void *, void *, f32);

/* localdecomp:start func_L24_003A6110 */
extern void moby_joint_matrix_us(void *, s32, void *);
extern void vec_set_length_us(void *, void *, f32);
extern s32 rand_int_us(s32, s32);
extern void particle_spawn_trailing_spark(void *, void *, s32, s32, s32, s32, f32);
extern f32 rand_range_us(f32, f32);
extern void moby_point_position_us(void *, s32, void *);
extern s32 rand_below_us(s32);
extern void particle_spawn_smoke_puff(void *, void *, s32, s32, s32, s32, s32, s32);

/* Per-frame particles of the controllable exhibit: one at joint 0, and at power level 1 or more
   three smoke puffs between points 2 and 1 with that level's colors. */
void exhibit_fighter_emit_particles_us(void *a0, struct ExhibitFighterVars *a1) {
    f32 a[4] __attribute__((aligned(16)));
    f32 b[4] __attribute__((aligned(16)));
    f32 c[4] __attribute__((aligned(16)));
    f32 d[4] __attribute__((aligned(16)));
    f32 e[16] __attribute__((aligned(16)));
    s32 n;
    s32 i;

    qzero(d);
    moby_joint_matrix_us(a0, 0, e);
    *(vu0_q *)a = *(vu0_q *)e;
    vec_set_length_us(a, a, 0.3f);
    vec_add_ab(a, a, &e[12]);
    particle_spawn_trailing_spark(a, d, 0x70000FF, 0x10000FF, rand_int_us(10, 15), 1, 50000.0f);
    if (a1->power_level != 0) {
        n = a1->power_level - 1;
        moby_point_position_us(a0, 2, b);
        moby_point_position_us(a0, 1, c);
        for (i = 0; i < 3; i++) {
            math_lerp_vec4_us(a, c, b, rand_range_us(0.4f, 1.0f));
            qzero(d);
            d[0] = rand_range_us(-0.02f, 0.02f);
            d[1] = rand_range_us(-0.02f, 0.02f);
            if (rand_below_us(5) == 0) {
                vec_set_length_us(d, d, 20.0f);
            }
            d[2] = rand_range_us(0.05f, 0.1f);
            a[2] = a[2] - 0.5f;
            particle_spawn_smoke_puff(a, d, *(s32 *)&D_L24_002B9460_003A6110[n].pad0[0], *(s32 *)&D_L24_002B9460_003A6110[n].pad0[4], *(s32 *)&D_L24_002B9460_003A6110[n].pad0[16], *(s32 *)&D_L24_002B9460_003A6110[n].pad0[8], *(s32 *)&D_L24_002B9460_003A6110[n].pad0[12], 1);
        }
    }
}
/* localdecomp:end func_L24_003A6110 */
