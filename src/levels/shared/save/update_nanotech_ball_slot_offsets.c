#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/variants/levels/shared/save/update_nanotech_ball_slot_offsets.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
typedef int s128 __attribute__((mode(TI)));

/* localdecomp:start func_L01_00302048 */
extern char nanotech_orbit_offsets[];
extern char nanotech_orbit_axes[];
__asm__(".extern D_L01_001DC460, 4");
extern f32 nanotech_orbit_angle_step;
__asm__(".extern D_L01_001DC488, 4");
extern f32 nanotech_orbit_radius;
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void vec_set_length(void *, void *, f32);

/* Turns each of the eight shared nanotech orb offsets a step about its own axis and resets its
   length to the orb radius. */
void func_L01_00302048(void) {
    s32 i;

    for (i = 0; i < 8; i++) {
        char *entry = nanotech_orbit_offsets + i * 16;
        vec_rotate_axis(entry, entry, nanotech_orbit_axes + i * 16, nanotech_orbit_angle_step);
        vec_set_length(entry, entry, nanotech_orbit_radius);
    }
}
/* localdecomp:end func_L01_00302048 */
