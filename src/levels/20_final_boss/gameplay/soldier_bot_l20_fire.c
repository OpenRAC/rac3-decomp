#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"
#include "pvars/final_boss.h"
#include "structs/moby.h"

/* declared by functions of L20_003FF170.c, which this file was cut from */
extern void moby_point_position(u8 *a0, s32 a1, u8 *a2);

/* localdecomp:start func_L20_003FF1F8 */
/* from `soldier_bot_fire` (src/levels/shared/gameplay/soldier_bot_face_point.c) */
#include "vu0.h"
extern f32 D_001DF624_sda;
__asm__(".extern D_001DF624_sda, 4");
extern f32 D_001DF62C_sda;
__asm__(".extern D_001DF62C_sda, 4");
extern f32 D_001DF630_sda;
__asm__(".extern D_001DF630_sda, 4");
extern s32 rand_below(s32);
extern s32 soldier_bot_has_line_of_fire(struct Moby *);
extern void vec_random_direction_length(void *, f32, f32);
extern void moby_joint_matrix(void *, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern void projectile_1c33_spawn(void *, void *, void *, void *, f32);
extern void moby_play_sound(s32, s32, void *);

/* Fires a shot from the companion moby's point 0 toward the point at pvars +0x220, with a sound.
   One time in four (and only when `soldier_bot_has_line_of_fire` returns 0) the aim is exact; otherwise a
   random offset is added to it. */
void soldier_bot_l20_fire(struct Moby *moby)
{
    struct SoldierBotVars *pvars;
    vu0_v4 muzzle;
    vu0_v4 velocity;
    vu0_v4 muzzle_offset;
    vu0_v4 aim_point;
    vu0_v4 spread;
    vu0_v4 joint_matrix[4];

    pvars = moby->pvar;
    aim_point = pvars->aim_point;
    if (rand_below(4) == 0 && soldier_bot_has_line_of_fire(moby) == 0) {
        vec_random_direction_length(&spread, D_001DF62C_sda, D_001DF630_sda);
        if (rand_below(2)) {
            spread.x = -spread.x;
        }
        if (rand_below(2)) {
            spread.y = -spread.y;
        }
        vec_add_ab(&aim_point, &aim_point, &spread);
    }
    moby_point_position(&pvars->torso->bsphere, 0, (u8 *)&muzzle);
    moby_joint_matrix(&pvars->torso->bsphere, 0, joint_matrix);
    vec_set_length(&muzzle_offset, joint_matrix, 0.1f);
    vec_add_ab(&muzzle, &muzzle, &muzzle_offset);
    vec_sub_ab(&velocity, &aim_point, &muzzle);
    vec_set_length(&velocity, &velocity, D_001DF624_sda * 0.020000001f);
    projectile_1c33_spawn(moby, pvars->target, &muzzle, &velocity, pvars->damage.damage);
    moby_play_sound(3, 0, moby);
}
/* localdecomp:end func_L20_003FF1F8 */
