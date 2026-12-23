#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "vu0.h"
#include "common.h"

/* declared by functions of L06_003506E0.c, which this file was cut from */
extern void megabot_place_turret(void *arg0, u8 *arg1);

/* localdecomp:start func_L06_00350BB8 */
typedef struct {
    f32 v[4];
} __attribute__((aligned(16))) Vec4;

typedef struct {
    Vec4 m[4];
} Mtx4;

extern void moby_joint_matrix(void *, s32, Mtx4 *);
extern void copy_matrix_rows3(void *, Mtx4 *);
extern void matrix_to_angles(void *, void *);
extern f32 angle_add(f32, f32);
extern void mat3_from_euler_vu0(void *, void *);

/* Moves the turret part moby (pvar +0x260) onto the Megabot's joint 0, with the joint's
   orientation, turned further by the turret yaw at pvar +0x370. */
void megabot_place_turret(void *moby, u8 *pvars) {
    Mtx4 joint_matrix;

    moby_joint_matrix(moby, 0, &joint_matrix);
    *(Vec4 *)(*(u8 **)(pvars + 608) + 16) = joint_matrix.m[3];
    copy_matrix_rows3(*(u8 **)(pvars + 608) + 192, &joint_matrix);
    matrix_to_angles(*(u8 **)(pvars + 608) + 192, *(u8 **)(pvars + 608) + 240);
    if (*(f32 *)(pvars + 880) != 0.0f) {
        *(f32 *)(*(u8 **)(pvars + 608) + 248) = angle_add(*(f32 *)(*(u8 **)(pvars + 608) + 248), *(f32 *)(pvars + 880));
        mat3_from_euler_vu0(*(u8 **)(pvars + 608) + 192, *(u8 **)(pvars + 608) + 240);
    }
}
/* localdecomp:end func_L06_00350BB8 */
