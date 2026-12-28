#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/veldin.h"
#include "structs/moby.h"
#include "vu0.h"


/* localdecomp:start func_L01_003D4768 */
extern struct Moby *moby_spawn_us(s32, s32);
extern s32 rand_int_us(s32, s32);
extern f32 rand_angle_us(void);
extern void mat3_from_euler_vu0_us(void *, void *);
extern f32 rand_range_us(f32, f32);
extern void quaternion_from_axis_angle_us(void *, void *, f32);
extern s32 projectile_curve_acquire(void *, s32, f32, f32, f32);
extern void moby_update_bounds_us(void *);
extern u16 D_001DF464_sda;
__asm__(".extern D_001DF464_sda, 2");

/* Spawns a moby (class 0x1C59) at the given position with the given velocity, a random lifetime and
 * random orientation, plus a small random spin around a random axis, and returns it. */
struct Moby *moby_1c59_piece_spawn_us(vu0_q *pos, vu0_q *vel, s32 a2, s32 a3) {
    struct Moby *o = moby_spawn_us(0x1C59, 0x80);
    struct ClassL01_003d4768Vars *vars;
    f32 f;

    if (o != 0) {
        vars = o->pvar;
        o->state = 0;
        o->draw_dist = 0xFF;
        o->update_dist = 0xFF;
        *(vu0_q *)&o->position = *pos;
        *(vu0_q *)&vars->unk_00 = *vel;
        vars->unk_20 = rand_int_us(0x168, 0x1F4);
        o->mode_flags |= 0x100;
        o->rotation.x = rand_angle_us();
        o->rotation.y = rand_angle_us();
        o->rotation.z = rand_angle_us();
        mat3_from_euler_vu0_us(o->matrix, &o->rotation);
        f = rand_range_us(DEG_TO_RAD(150.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(300.0f) * NTSC_FRAME_TIME);
        quaternion_from_axis_angle_us(vars->unk_10, &o->matrix[1], f);
        vars->unk_22 = D_001DF464_sda + a2;
        vars->unk_24 = a3;
        o->scale = o->scale * 0.25f;
        vars->curve = projectile_curve_acquire(o, 0, 1.0f, 1.0f, 1.0f);
        moby_update_bounds_us(o);
    }
    return o;
}
/* localdecomp:end func_L01_003D4768 */
