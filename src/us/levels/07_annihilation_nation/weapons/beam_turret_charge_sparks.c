#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_003AEEB8 */
#include "vu0.h"

extern f32 rand_range_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern void moby_point_position_us(void *, s32, void *);
extern s32 rand_int_us(s32, s32);
extern void vec_scale_us(void *, void *, f32);
extern void particle_spawn_moving_ray(void *, void *, s32, f32, f32, f32, f32, s32, s32, s32, s32);

/* Spawns the charge-up sparks: rays starting around joint 1 and flying into it, more of them and
   from farther out as the timer at pvars+0xA0 runs down. */
void beam_turret_charge_sparks_us(struct Moby *obj) {
    vu0_v4 w;
    vu0_v4 q;
    struct BeamTurretVars *vars;
    f32 t;
    f32 scale;
    f32 ang;
    s32 n;
    s32 i;
    s32 s;

    vars = obj->pvar;
    t = 1.0f - (f32)vars->timer / 60.0f;
    n = (s32)(t * 4.0f + 2.0f);
    scale = (t * 0.8f + 0.2f) * 12.0f;
    for (i = 0; i < n; i++) {
        {
            ang = angle_add_us(obj->rotation.z, rand_range_us(-DEG_TO_RAD(45.0f), DEG_TO_RAD(45.0f)));
            dir_from_angles_us(&w, scale, ang, rand_range_us(-DEG_TO_RAD(45.0f), DEG_TO_RAD(45.0f)));
            moby_point_position_us(obj, 1, &q);
            if (vars->timer < rand_int_us(0x14, 0x28)) {
                s = vars->timer;
            } else {
                s = rand_int_us(0x14, 0x28);
            }
            vec_add_ab(&q, &q, &w);
            vec_scale_us(&w, &w, -1.0f / (f32)s);
            particle_spawn_moving_ray(&q, &w, s, 0.15f, 0.75f, 1.2f, 1.0f, 0x8020FF40, 0x40A0FFA0, 0, 0);
        }
    }
}
/* localdecomp:end func_L07_003AEEB8 */
