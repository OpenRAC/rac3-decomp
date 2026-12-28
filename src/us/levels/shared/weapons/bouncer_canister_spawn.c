#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L01_0031CF70 */
extern struct Moby *moby_spawn_us(s32, s32);
extern f32 rand_angle_us(void);
extern void mat3_from_euler_vu0_us(void *, void *);
extern f32 rand_range_us(f32, f32);
extern void quaternion_from_axis_angle_us(void *, void *, f32);
extern s32 projectile_curve_acquire(void *, s32, f32, f32, f32);
extern void moby_update_bounds_us(void *);
extern f32 D_001DC8BC_sda;
extern f32 D_001DC8C8_sda;
__asm__(".extern D_001DC8BC_sda, 4");
__asm__(".extern D_001DC8C8_sda, 4");

/* Spawns a class 0xE64 moby at pos with the velocity in its vars, a random rotation and spin, and a
 * scale set by the a2 flag, and returns it (0 if the spawn failed). */
struct Moby *bouncer_canister_spawn_us(vu0_q *pos, vu0_q *vel, s32 a2) {
    struct Moby *o = moby_spawn_us(0xE64, 0x80);
    struct BouncerCanisterVars *vars;
    f32 f;

    if (o != 0) {
        vars = o->pvar;
        o->draw_dist = 0xFF;
        o->state = 0;
        o->update_dist = 0xFF;
        o->mode_flags |= 0x100;
        *(vu0_q *)&o->position = *pos;
        *(vu0_q *)&vars->velocity = *vel;
        vars->heavy = a2;
        vars->unk_28 = 0xF;
        vars->counter = 0;
        o->rotation.x = rand_angle_us();
        o->rotation.y = rand_angle_us();
        o->rotation.z = rand_angle_us();
        mat3_from_euler_vu0_us(o->matrix, &o->rotation);
        f = rand_range_us(DEG_TO_RAD(180.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
        quaternion_from_axis_angle_us(&vars->unk_10, &o->matrix[1], f);
        if (a2 != 0) {
            o->scale = o->scale * D_001DC8C8_sda;
        } else {
            o->scale = o->scale * D_001DC8BC_sda;
        }
        vars->curve = projectile_curve_acquire(o, 0, 1.0f, 1.0f, 1.0f);
        moby_update_bounds_us(o);
    }
    return o;
}
/* localdecomp:end func_L01_0031CF70 */
