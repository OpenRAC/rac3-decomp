#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/gameplay_types.h"

extern s32 rand_int_us(s32, s32);
extern f32 rand_range_us(f32, f32);
extern float rand_angle_us(void);
extern float rand_range_us(float, float);
extern struct Moby *bouncer_bomblet_spawn_us(u8 *, float *, s32, s32, s32);

/* localdecomp:start func_L01_0031E2D8 */

__asm__(".extern D_L01_001DC8E4, 4");
__asm__(".extern D_L01_001DC8E8, 4");
__asm__(".extern D_L01_001DC8F4, 4");
__asm__(".extern D_L01_001DC8F8, 4");
__asm__(".extern D_L01_001DC904, 4");
extern s32 bouncer_bomblet_life_min_us;
extern s32 bouncer_bomblet_life_max_us;
extern f32 bouncer_bomblet_model_scale_us;
extern f32 bouncer_bomblet_heavy_model_scale_us;
extern u16 D_L01_001DC904;
extern struct Moby *moby_spawn_us(s32, s32);
extern f32 rand_angle_us(void);
extern void mat3_from_euler_vu0_us(u8 *matrix, u8 *rotation);
extern void quaternion_from_axis_angle_us(f32 *out, u8 *axis, f32 angle);
extern s32 projectile_curve_acquire(struct Moby *moby, s32 a1, f32 x, f32 y, f32 z);
extern void moby_set_class(struct Moby *moby, s32 class_id);
extern void moby_update_bounds_us(struct Moby *moby);

/*
 * (position, velocity, index, heavy, annihilator): one of the Bouncer's bomblets (class 0xECE), or
 * of the Annihilator's V2-V4 mines (model class 0x1897 at 0.275 of its scale, 0.55 heavy): a life
 * of 240-360 frames and armed after 70 plus its index (NTSC-U keeps the 60 Hz values as they are),
 * at a random roll, spinning 3-6 degrees a frame.
 */
struct Moby *bouncer_bomblet_spawn_us(u8 *pos, f32 *velocity, s32 index, s32 heavy, s32 annihilator)
{
    struct Moby *bomblet = moby_spawn_us(0xECE, 0x80);
    struct BouncerBombletVars *vars;
    f32 spin;

    if (bomblet != 0) {
        s32 opaque = 0xFF;

        bomblet->state = 0;
        bomblet->draw_dist = opaque;
        bomblet->update_dist = opaque;
        vars = bomblet->pvar;
        *(vu0_q *)&bomblet->position = *(vu0_q *)pos;
        *(vu0_q *)&vars->velocity = *(vu0_q *)velocity;
        vars->life = rand_int_us(bouncer_bomblet_life_min_us, bouncer_bomblet_life_max_us);
        bomblet->mode_flags |= 0x100; /* its matrix (+0xC0) drawn as set */
        bomblet->rotation.x = rand_angle_us();
        bomblet->rotation.y = rand_angle_us();
        bomblet->rotation.z = rand_angle_us();
        vars->annihilator = annihilator;
        mat3_from_euler_vu0_us(bomblet->matrix, &bomblet->rotation);
        spin = rand_range_us(DEG_TO_RAD(180.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
        quaternion_from_axis_angle_us(vars->quat, &bomblet->matrix[1], spin);
        vars->heavy = heavy;
        vars->arm_frames = index + D_L01_001DC904;
        /* the moby's scale (+0x2C): x 1.5 heavy, else x 0.75 */
        if (heavy != 0) {
            bomblet->scale = bomblet->scale * bouncer_bomblet_heavy_model_scale_us;
        } else {
            bomblet->scale = bomblet->scale * bouncer_bomblet_model_scale_us;
        }
        vars->trail = projectile_curve_acquire(bomblet, 0, 1.0f, 1.0f, 1.0f);
        if (annihilator != 0) {
            /* the mine's model, scaled from its class's scale (class + 0x24) */
            moby_set_class(bomblet, 0x1897);
            if (heavy != 0) {
                bomblet->scale = bomblet->pclass->scale * 0.55f;
            } else {
                bomblet->scale = bomblet->pclass->scale * 0.275f;
            }
        }
        moby_update_bounds_us(bomblet);
    }
    return bomblet;
}
/* localdecomp:end func_L01_0031E2D8 */
