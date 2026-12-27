#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "vu0.h"
#include "common.h"
#include "structs/shared_gameplay_records.h"
#include "structs/effects_types.h"

/* declared by functions of L06_003506E0.c, which this file was cut from */
extern void megabot_place_turret(void *arg0, struct MegabotVars3 *arg1);

/* localdecomp:start func_L06_00350BB8 */


extern void moby_joint_matrix(void *, s32, Mtx4 *);
extern void copy_matrix_rows3(void *, Mtx4 *);
extern void matrix_to_angles(void *, void *);
extern f32 angle_add(f32, f32);
extern void mat3_from_euler_vu0(void *, void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0xF8];
    /* 0xF8 */ f32 angle;
} MegabotVars3Part;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} MegabotVars3PartView;



/* Moves the turret part moby (pvar +0x260) onto the Megabot's joint 0, with the joint's
   orientation, turned further by the turret yaw at pvar +0x370. */
void megabot_place_turret(void *moby, struct MegabotVars3 *pvars) {
    Mtx4 joint_matrix;

    moby_joint_matrix(moby, 0, &joint_matrix);
    *(Vec4 *)&((MegabotVars3PartView *)pvars->part)->unk_10 = joint_matrix.m[3];
    copy_matrix_rows3((u8 *)pvars->part + 192, &joint_matrix);
    matrix_to_angles((u8 *)pvars->part + 192, (u8 *)pvars->part + 240);
    if (pvars->angle != 0.0f) {
        ((MegabotVars3Part *)pvars->part)->angle = angle_add(((MegabotVars3Part *)pvars->part)->angle, pvars->angle);
        mat3_from_euler_vu0((u8 *)pvars->part + 192, (u8 *)pvars->part + 240);
    }
}
/* localdecomp:end func_L06_00350BB8 */
