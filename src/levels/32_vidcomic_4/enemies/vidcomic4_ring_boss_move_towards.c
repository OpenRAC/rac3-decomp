#include "common.h"
#include "names/levels/data_32.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"
#include "pvars/vidcomic_4.h"
#include "structs/moby.h"
#include "vu0.h"

/* declared by functions of L32_003A0BB8.c, which this file was cut from */
extern f32 ring_radius;

/* localdecomp:start func_L32_003A1BF0 */
extern f32 vidcomic4_ring_boss_max_speed_x;
extern f32 vidcomic4_ring_boss_collision_radius;
__asm__(".extern D_L32_001DE6FC, 4");
__asm__(".extern D_L32_001DE6C8, 4");
__asm__(".extern D_L32_001DE700, 4");
extern u8 zero_vector[] __attribute__((section(".sdata")));
extern f32 vec_length(void *);
extern void approach_eased_speed(void *, f32, f32, f32, f32);
extern s32 sphere_move_collide(void *, void *, void *, void *, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);

/* Moves the ring boss towards a point: splits the speed between the x and z velocity (pvars
   +0x60 and +0x68) by the direction to the target, then moves its sphere with collision. */
void vidcomic4_ring_boss_move_towards(struct Moby *moby, void *target, f32 speed_z, f32 side_scale) {
    vu0_v4 delta;
    struct Vidcomic4RingBossVars *pvars;
    f32 speed_x;

    vec_sub_ab(&delta, target, &moby->position);
    pvars = moby->pvar;
    if (vec_length(&delta) > 0.0f) {
        speed_x = speed_z * __builtin_fabsf(delta.x / vec_length(&delta));
        speed_z = speed_z * __builtin_fabsf(delta.z / vec_length(&delta));
    } else {
        speed_x = speed_z;
    }
    approach_eased_speed(&pvars->velocity, delta.x, speed_x, speed_x, vidcomic4_ring_boss_max_speed_x);
    approach_eased_speed(&pvars->velocity.z, delta.z, speed_z, speed_z, 2.0000002f);
    sphere_move_collide(moby, &moby->position, &pvars->velocity, zero_vector, ring_radius, 0.0f, side_scale,
                      side_scale * vidcomic4_ring_boss_max_speed_x, vidcomic4_ring_boss_collision_radius, 0.0f, 1, 0, 0, 1);
}
/* localdecomp:end func_L32_003A1BF0 */
