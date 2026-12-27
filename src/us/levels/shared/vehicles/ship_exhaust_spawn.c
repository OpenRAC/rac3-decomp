#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L01_004A9DE8 */
#include "vu0.h"


extern vu0_q ship_exhaust_offsets_us[];
extern f32 rand_range_us(f32, f32);
extern s32 rand_below_us(s32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern s32 particle_spawn_three_phase_us(void *, void *, void *, s32, s32, s32, s32, s32, s32);

/* Spawns six particles at fixed points of the object, with small random velocities around
   vertical speed `z_speed`; probably the engine exhaust. */
void ship_exhaust_spawn_us(void *a0, f32 z0) {
    struct Moby *o = a0;
    vu0_v4 v10;
    vu0_v4 v20;
    vu0_v4 v30;
    vu0_v4 *pv = &v10;
    vu0_q *row;
    s32 i;

    for (i = 0; i < 6; i++) {
        v10.x = rand_range_us(-0.016666668f, 0.016666668f);
        v10.y = rand_range_us(-0.016666668f, 0.016666668f);
        v10.z = z0 + rand_range_us(-0.004166667f, 0.004166667f);
        v10.w = 0.4f;
        v20 = v10;
        v20.w = 0.6f;
        row = &ship_exhaust_offsets_us[i];
        *(vu0_q *)&v30 = *row;
        vec_rotate_by_matrix_us(&v30, &v30, o->matrix);
        vec_add_ab(&v30, &v30, &o->position);
        particle_spawn_three_phase_us(&v30, pv, &v20, 0x30F0F0F0, 0x14F0F0F0, 4, 4, rand_below_us(4) + 4, 0x17);
    }
}
/* localdecomp:end func_L01_004A9DE8 */
