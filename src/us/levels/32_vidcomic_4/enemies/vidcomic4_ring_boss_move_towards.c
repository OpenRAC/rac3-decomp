#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_32.h"
#include "names/us/levels/shared.h"

#include "vu0.h"
#include "structs/moby.h"
extern f32 D_L32_001DE708_003A0398;

/* localdecomp:start func_L32_003A0398 */
extern f32 vidcomic4_ring_boss_max_speed_x_us;
extern f32 vidcomic4_ring_boss_collision_radius_us;
__asm__(".extern D_L32_001DE73C, 4");
__asm__(".extern D_L32_001DE708_003A0398, 4");
__asm__(".extern D_L32_001DE740, 4");
extern u8 D_L32_001D66B0_003A0398[] __attribute__((section(".sdata")));
extern f32 vec_length_us(void *);
extern void approach_eased_speed_us(void *, f32, f32, f32, f32);
extern s32 sphere_move_collide(void *, void *, void *, void *, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);

/* Moves the ring boss towards a point: splits the speed between the x and z velocity (pvars +0x60
   and +0x68) by the direction to the target, then moves its sphere with collision. */
void vidcomic4_ring_boss_move_towards_us(struct Moby *moby, void *position, f32 r, f32 s) {
    vu0_v4 d;
    u8 *p;
    f32 a;

    vec_sub_ab(&d, position, &moby->position);
    p = moby->pvar;
    if (vec_length_us(&d) > 0.0f) {
        a = r * __builtin_fabsf(d.x / vec_length_us(&d));
        r = r * __builtin_fabsf(d.z / vec_length_us(&d));
    } else {
        a = r;
    }
    approach_eased_speed_us(p + 0x60, d.x, a, a, vidcomic4_ring_boss_max_speed_x_us);
    approach_eased_speed_us(p + 0x68, d.z, r, r, 1.66666675f);
    sphere_move_collide(moby, &moby->position, p + 0x60, D_L32_001D66B0_003A0398, D_L32_001DE708_003A0398, 0.0f, s,
                      s * vidcomic4_ring_boss_max_speed_x_us, vidcomic4_ring_boss_collision_radius_us, 0.0f, 1, 0, 0, 1);
}
/* localdecomp:end func_L32_003A0398 */
