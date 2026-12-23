#include "common.h"

/* localdecomp:start func_L39_005FC4C0 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_005FC4C0;
typedef struct {
    V_005FC4C0 pos;
    u8 pad10[0x380 - 0x10];
    V_005FC4C0 rows[3];
} Cam_005FC4C0;
typedef struct {
    V_005FC4C0 pos;
    V_005FC4C0 rot;
} Ent_005FC4C0;
typedef struct {
    u8 pad0[0x38];
    s32 idx;
    u8 pad3C[0x64 - 0x3C];
    u8 *arr;
} Mgr_005FC4C0;
typedef struct {
    u8 pad0[0xB0];
    f32 fB0;
} View_005FC4C0;
extern Mgr_005FC4C0 D_L39_0025CEC0;
extern View_005FC4C0 D_L39_0025D6C0;
extern u8 D_L39_002412F1;
extern f32 D_L39_00242998;
extern f32 D_L39_0024299C;
extern Cam_005FC4C0 D_L39_0024DE80;
extern V_005FC4C0 D_L39_0024DEA0[];
extern void func_L39_005872D8(void);
extern void func_0013D5C0(V_005FC4C0 *);
extern void func_0013D708(V_005FC4C0 *, V_005FC4C0 *, f32);
extern void func_0013D7B0(V_005FC4C0 *, V_005FC4C0 *, f32);
extern void func_0013D660(V_005FC4C0 *, V_005FC4C0 *, f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_00384260(s32, void *, s32);
extern void func_L39_0057B060(s32);

/* Sets the camera from the current 32-byte keyframe of the cutscene (position, Euler rotation,
   field of view), applying screen shake, and returns the keyframe's byte at +0xC, which is
   probably a camera cut flag. */
s32 func_L39_005FC4C0(void) {
    V_005FC4C0 matrix[4];
    V_005FC4C0 shake_offset;
    u8 *keyframe;
    V_005FC4C0 *rot;
    s32 cut;
    f32 fov;

    keyframe = D_L39_0025CEC0.arr + D_L39_0025CEC0.idx * 32;
    rot = (V_005FC4C0 *)(keyframe + 0x10);
    cut = keyframe[0xC];
    fov = rot->w;
    D_L39_0025D6C0.fB0 = fov;
    if (D_L39_002412F1 != 0) {
        D_L39_0025D6C0.fB0 = fov * D_L39_00242998;
    }
    func_L39_005872D8();
    D_L39_0024DE80.pos = *(V_005FC4C0 *)keyframe;
    func_0013D5C0(matrix);
    func_0013D708(matrix, matrix, rot->x);
    func_0013D7B0(matrix, matrix, rot->y);
    func_0013D660(matrix, matrix, rot->z);
    D_L39_0024DE80.rows[0].x = -matrix[2].x;
    D_L39_0024DE80.rows[1].x = -matrix[0].x;
    D_L39_0024DE80.rows[2].x = matrix[1].x;
    D_L39_0024DE80.rows[0].y = -matrix[2].y;
    D_L39_0024DE80.rows[1].y = -matrix[0].y;
    D_L39_0024DE80.rows[2].y = matrix[1].y;
    D_L39_0024DE80.rows[0].z = -matrix[2].z;
    D_L39_0024DE80.rows[1].z = -matrix[0].z;
    D_L39_0024DE80.rows[2].z = matrix[1].z;
    if (D_L39_002412F1 != 0 && D_L39_0024299C != 0.0f) {
        shake_offset = D_L39_0024DE80.rows[0];
        func_0038CF68(&shake_offset, &shake_offset, D_L39_0024299C);
        __asm__ __volatile__(
            "lqc2 $vf1, %0\n"
            "lqc2 $vf2, %1\n"
            "vsub.xyz $vf1, $vf1, $vf2\n"
            "sqc2 $vf1, %0\n"
            : "+m"(D_L39_0024DE80.pos) : "m"(shake_offset));
    }
    func_00384260(0, &D_L39_0024DEA0[0], 0);
    func_00384260(0, &D_L39_0024DEA0[1], 1);
    func_00384260(0, &D_L39_0024DEA0[2], 2);
    func_L39_0057B060(0);
    return cut;
}
/* localdecomp:end func_L39_005FC4C0 */
