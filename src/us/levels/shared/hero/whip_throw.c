#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_hero.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern void hero_offset_forward(void *, void *, f32);
extern struct Hero hero_us;
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/globals_camera.h"
#include "structs/hero_types.h"
extern struct CameraTransform camera_transform_us;
extern s32 D_L01_001DBD3C_004F1CE0 __attribute__((section(".sdata")));
extern void initialize_moby_transform_history(void *, void *);
extern void moby_trail_add(void *, s32, s32, f32);

/* localdecomp:start func_L01_004F1CE0 */
#include "vu0.h"
extern s32 D_L01_001DBD3C_004F1CE0;
__asm__(".extern D_L01_001DBD3C_004F1CE0, 4");
/* The Plasma Whip's throw: takes a round and, on the frame the trigger timer is 127, sends out a
   wrench-class moby along the aim for the whip's end to follow. */
void whip_throw_us(void) {
    extern void ammo_use(s32, s32);
    extern s32 hero_aim_from_camera(void);
    extern f32 angle_add_us(f32, f32);
    extern u8 *moby_spawn_us(s32, s32);
    extern void moby_follow_parent(u8 *, struct Moby *);
    extern void moby_sounds_stop(struct Moby *, s32);
    extern void hero_offset_forward(void *, void *, f32);
    extern void dir_from_angles_us(void *, f32, f32, f32);
    extern void mat3_from_euler_vu0_us(void *, void *);
    extern void matrix_multiply_us(void *, void *, void *);
    extern void matrix_to_angles_us(void *, void *);
    extern void initialize_moby_transform_history(void *, void *);
    extern void moby_trail_add(void *, s32, s32, f32);
    vu0_v4 rotation;
    vu0_v4 matrix[3], camera_matrix[3];
    s32 aiming;
    struct WhipThrowVars *vars;
    struct Moby *moby;
    struct WhipThrowVars *effect_vars;
    if (hero_us.item_slots[0].thrown) return;
    ammo_use(-1, 1);
    D_L01_001DBD3C_004F1CE0 = 0;
    if (hero_us.look_cam_mode == 2) aiming = 1; else aiming = 0;
    if (hero_us.state == 1 || hero_us.state == 29) {
        if (hero_us.state_timer >= 21) aiming = 1; else aiming = 0;
    }
    if (aiming && !hero_aim_from_camera()) {
        hero_us.aim_yaw = camera_transform_us.yaw;
        hero_us.aim_pitch = angle_add_us(-camera_transform_us.pitch, 0.12217304855585098f);
    }
    moby = ((struct Hero *)&(*(struct Hero *)&hero_us))->item_slots[0].moby;
    if (((struct Hero *)&(*(struct Hero *)&hero_us))->item_slots[0].item == 127) {
        vars = moby->pvar;
        vars->child = moby_spawn_us(71, 0x80);
        moby_follow_parent(&vars->child->bsphere, moby);
        moby = &vars->child->bsphere;
        moby->collision = 0;
        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(moby, 1);
        hero_us.item_slots[0].thrown = 1;
        moby->state = 10;
        effect_vars = moby->pvar;
        if (((struct Hero *)&(*(struct Hero *)&hero_us))->wall_height < 1.2f && ((struct Hero *)&(*(struct Hero *)&hero_us))->wall_normal_pitch > 0.6632251143455505f && !hero_us.unk_2A4[0])
            effect_vars->unk_76 = 1;
        {
            u8 *dir = &effect_vars->dir;
            qzero(&effect_vars->dir);
            if (!aiming) hero_offset_forward(dir, dir, 1.0f);
            else dir_from_angles_us(dir, 1.0f, hero_us.aim_yaw, hero_us.aim_pitch);
        }
        qzero(&rotation);
        mat3_from_euler_vu0_us(matrix, &rotation);
        if (aiming) {
            rotation.x = camera_transform_us.unk_10;
            rotation.y = camera_transform_us.pitch;
            rotation.z = camera_transform_us.yaw;
            mat3_from_euler_vu0_us(camera_matrix, &rotation);
            matrix_multiply_us(matrix, camera_matrix, matrix);
        } else matrix_multiply_us(matrix, hero_us.body_moby->matrix, matrix);
        matrix_to_angles_us(matrix, &moby->rotation);
        effect_vars->unk_64 = 0;
        effect_vars->unk_60 = 0.383333355f;
        if (((struct Hero *)&(*(struct Hero *)&hero_us))->carried_distance < 0.333333343f) {
            u8 *sound = &hero_us.unk_1B74[364];
            initialize_moby_transform_history(moby, sound);
            moby_trail_add(sound, 48, 3, 0.0f);
            moby_trail_add(sound, 23, 5, 0.0f);
        }
    }
}
/* localdecomp:end func_L01_004F1CE0 */
