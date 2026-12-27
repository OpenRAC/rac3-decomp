#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
/* localdecomp:start func_L01_00322B80 */
#include "vu0.h"
extern void rand_direction_us(void *, f32, f32);
extern void vec_set_length_us(f32 *, s32, f32);
extern void particle_spawn_ray_us(void *, void *, s32, f32);

/* Spawns the Spitting Hydra's glare: a ray particle just off the muzzle that moves back toward
   it. */
void hydra_glare_spawn_us(f32 *a0) {
    vu0_q v;
    vu0_q w;
    rand_direction_us(&v, 0.025f, 0.15f);
    vec_add_ba(&v, &v, a0);
    vec_sub_ab(&w, a0, &v);
    ((void (*)(void *, void *, f32))vec_set_length_us)(&w, &w, 0.0125000011f);
    particle_spawn_ray_us(&v, &w, 0xF, 1.0f);
}
/* localdecomp:end func_L01_00322B80 */
