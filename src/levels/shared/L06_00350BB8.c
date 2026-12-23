#include "vu0.h"
#include "common.h"

/* declared by functions of L06_003506E0.c, which this file was cut from */
extern void func_L06_00350BB8(void *arg0, u8 *arg1);

/* localdecomp:start func_L06_00350BB8 */
typedef struct {
    f32 v[4];
} __attribute__((aligned(16))) Vec4;

typedef struct {
    Vec4 m[4];
} Mtx4;

extern void func_003C2EC0(void *, s32, Mtx4 *);
extern void func_0038D590(void *, Mtx4 *);
extern void func_003C48A8(void *, void *);
extern f32 func_0038DAB8(f32, f32);
extern void func_0038D308(void *, void *);

/* Moves the turret part moby (pvar +0x260) onto the Megabot's joint 0, with the joint's
   orientation, turned further by the turret yaw at pvar +0x370. */
void func_L06_00350BB8(void *moby, u8 *pvars) {
    Mtx4 joint_matrix;

    func_003C2EC0(moby, 0, &joint_matrix);
    *(Vec4 *)(*(u8 **)(pvars + 608) + 16) = joint_matrix.m[3];
    func_0038D590(*(u8 **)(pvars + 608) + 192, &joint_matrix);
    func_003C48A8(*(u8 **)(pvars + 608) + 192, *(u8 **)(pvars + 608) + 240);
    if (*(f32 *)(pvars + 880) != 0.0f) {
        *(f32 *)(*(u8 **)(pvars + 608) + 248) = func_0038DAB8(*(f32 *)(*(u8 **)(pvars + 608) + 248), *(f32 *)(pvars + 880));
        func_0038D308(*(u8 **)(pvars + 608) + 192, *(u8 **)(pvars + 608) + 240);
    }
}
/* localdecomp:end func_L06_00350BB8 */
