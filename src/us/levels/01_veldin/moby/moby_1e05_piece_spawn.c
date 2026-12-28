#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/veldin.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L01_003DE3A8 */


extern struct Moby *moby_spawn_us(s32 class, s32 vars_size);
extern s32 rand_int_us(s32 low, s32 high);
extern f32 rand_angle_us(void);
extern f32 rand_range_us(f32 low, f32 high);
extern void mat3_from_euler_vu0_us(void *dst, void *angles);
extern void quaternion_from_axis_angle_us(void *dst, void *src, f32 amount);
extern s32 projectile_curve_acquire(struct Moby *moby, s32 a1, f32 x, f32 y, f32 z);
extern void moby_update_bounds_us(struct Moby *moby);

/* Spawns a class 0x1E05 moby at pos with a direction in its vars, a random rotation and spin, a
 * 300-500 frame life and a scale of 0.25-0.3 times its class scale; returns it. */
struct Moby *moby_1e05_piece_spawn_us(vu0_q *pos, vu0_q *dir) {
    struct Moby *moby = moby_spawn_us(0x1E05, 0x80);
    struct ClassL01_003de3a8Vars *vars;
    f32 r;

    if (moby != 0) {
        moby->draw_dist = 0xFF;
        moby->update_dist = 0xFF;
        moby->state = 0;
        vars = moby->pvar;
        *(vu0_q *)&moby->position = *pos;
        *(vu0_q *)&vars->unk_00 = *dir;
        vars->unk_20 = rand_int_us(300, 500);
        moby->mode_flags |= 0x100;
        moby->rotation.x = rand_angle_us();
        moby->rotation.y = rand_angle_us();
        moby->rotation.z = rand_angle_us();
        moby->opacity = 0x40;
        mat3_from_euler_vu0_us(moby->matrix, &moby->rotation);
        r = rand_range_us(DEG_TO_RAD(150.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(300.0f) * NTSC_FRAME_TIME);
        quaternion_from_axis_angle_us(vars->unk_10, &moby->matrix[1], r);
        r = rand_range_us(0.25f, 0.3f);
        moby->scale = moby->pclass->scale * r;
        vars->curve = projectile_curve_acquire(moby, 0, 1.0f, 1.0f, 1.0f);
        moby_update_bounds_us(moby);
    }
    return moby;
}
/* localdecomp:end func_L01_003DE3A8 */
