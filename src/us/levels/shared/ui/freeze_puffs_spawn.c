#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/shared_ui_records.h"
#include "structs/ui_types.h"

/*
 * NTSC-U version of `freeze_puffs_spawn_l01` in src/levels/shared/ui/death_list_update.c: the
 * effect call passes 150 in place of 125 (60 Hz).
 */
/* localdecomp:start func_L01_00314F28 */
#include "vu0.h"
extern u8 D_L01_001D66B0_00314F28[] __attribute__((section(".sdata")));
extern f32 raycast_down_height_us(u8 *, s32, s32, f32);
extern s32 moby_shadow_shapes_build_to_us(struct DeathListRecord *, s32);
extern void rand_direction_us(f32 *, f32, f32);
extern f32 rand_range_us(f32, f32);
extern s32 rand_below_us(s32);
extern void vec3_lerp_us(f32 *, f32 *, f32 *, f32);
extern void func_L01_00471F78_00314F28(f32 *, u8 *, s32, u8, f32, f32);
/* Spawns, five times over, one particle (texture list `zero_vector`, value 150) at a random point
   of each of the moby's collision spheres and capsules, lit by the light level at the moby. */
void freeze_puffs_spawn_l01_us(struct DeathListRecord *m) {
    ShapeQuadWord a, b, c;
    f32 light = raycast_down_height_us(&m->bounds, 0, 0, 0.5f);
    s32 count = moby_shadow_shapes_build_to_us(m, 0);
    s32 pass, left;
    f32 size;
    ShapeQuadWord *scratch;
    for (pass = 0; pass < 5; pass++) {
        if (count != 0) {
            scratch = (ShapeQuadWord *)0x70000000; /* EE scratchpad results. */
            for (left = 0; left < count; left++, scratch += 2) {
                if (scratch[1].position[3] == 0.0f) {
                    a.q = scratch[0].q;
                    a.position[3] = 1.0f;
                    rand_direction_us(b.position, 0.0f, scratch[0].position[3]);
                    vec_add_ab(&a, &a, &b);
                    size = rand_range_us(0.7f, 1.0f) * scratch[0].position[3];
                    func_L01_00471F78_00314F28(a.position, D_L01_001D66B0_00314F28, 150, rand_below_us(2), size, light);
                } else {
                    a.q = scratch[0].q;
                    b.q = scratch[1].q;
                    a.position[3] = 1.0f;
                    b.position[3] = 1.0f;
                    vec3_lerp_us(c.position, a.position, b.position, rand_range_us(0.0f, 1.0f));
                    c.position[0] += rand_range_us(-scratch[0].position[3] * 0.4f, scratch[0].position[3] * 0.4f);
                    c.position[1] += rand_range_us(-scratch[0].position[3] * 0.4f, scratch[0].position[3] * 0.4f);
                    c.position[2] += rand_range_us(-scratch[0].position[3] * 0.4f, scratch[0].position[3] * 0.4f);
                    size = rand_range_us(0.7f, 1.0f) * scratch[0].position[3];
                    func_L01_00471F78_00314F28(c.position, D_L01_001D66B0_00314F28, 150, rand_below_us(2), size, light);
                }
            }
        }
    }
}
/* localdecomp:end func_L01_00314F28 */
