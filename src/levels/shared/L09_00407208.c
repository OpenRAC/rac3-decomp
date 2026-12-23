#include "common.h"

typedef struct {
    u8 pad0[0x20];
    u8 *a20[4];
    u8 pad30[0x10];
    s32 a40[4];
    s32 a50[4];
    u8 pad60[0x40];
    f32 aA0[4];
    u8 padB0[0x30];
    f32 aE0[4];
    s32 aF0[4];
} I_00407208;
typedef struct {
    u8 pad0[0x240];
    u8 *a240;
    u8 *a244;
    u8 pad248[0x218];
} P_00407208;

/* localdecomp:start func_L09_00407208 */
#include "vu0.h"

__asm__(".extern D_L09_001DF884, 16");
extern u8 *D_L09_001DF884;

extern P_00407208 D_L09_001E2B80[];
extern vu0_v4 D_L09_002BBD10[];
extern vu0_v4 D_L09_002BBD00[];
extern u8 D_L09_001E98C0[];
extern f32 D_L09_001DF794;
__asm__(".extern D_L09_001DF790, 8");
extern f32 D_L09_001DF790[] __attribute__((section(".sdata")));
extern f32 func_0038CEA8(void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038D028(void *, void *, void *);
extern void func_0038D000(void *, void *, void *);
extern u8 *func_00382348(void *);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_L01_003FB640(void *, s32, u8 *, f32);
extern f32 func_0038CED8(void *);
extern void func_0038CE90(void *, void *, void *);

/* Sets up the vehicle camera: reads the followed vehicle's class to choose the follow offset and
   look height, places the camera behind it clear of walls, and aims it. */
void func_L09_00407208(u8 *camera) {
    s32 player;
    P_00407208 *view;
    u8 *cam_data;
    I_00407208 *cam_table;
    u8 *offset;
    u8 *target;
    u8 *record;
    u8 *hit;
    u8 *target_up;
    u8 *vehicle;
    s32 type;
    f32 *look_height;
    vu0_v4 basis[4];
    vu0_v4 delta;
    vu0_v4 eye;
    vu0_v4 up;

    player = *(s32 *)(camera + 0x94);
    *(vu0_q *)&up = 0;
    up.z = 1.0f;
    up.w = 1.0f;
    view = &D_L09_001E2B80[player];
    cam_data = *(u8 **)(camera + 0x70);
    look_height = (f32 *)(cam_data + 0x90);
    cam_table = *(I_00407208 **)(D_L09_001DF884 + *(s16 *)(camera + 0x84) * 0x20 + 0x1C);
    *(s32 *)(cam_data + 0x94) = 0;
    *(s32 *)(cam_data + 0x98) = 0;
    cam_table->aA0[player] = 90.0f;
    offset = cam_data + 0x70;
    qzero(cam_data + 0x70);
    *(f32 *)(offset + 0x10) = 0.0f;
    *look_height = 0.0f;
    vehicle = view->a244;
    if (vehicle != 0) {
        target = vehicle;
        cam_table->a20[player] = target;
        type = *(s16 *)(target + 0xAA);
        if (type == 0x107E) {
            u8 *vars = *(u8 **)(target + 0x68);
            *(vu0_v4 *)&up = *(vu0_v4 *)(vars + 0x3C0);
            *(vu0_v4 *)(cam_data + 0x70) = D_L09_002BBD10[0];
            func_0038D000(offset, offset, vars + 0x2D0);
            *look_height = D_L09_001DF794;
            *(f32 *)(offset + 0x10) = func_0038CEA8(offset);
        } else if (type == 0x1A17) {
            cam_table->a20[player] = target;
            *(f32 *)(cam_data + 0x70) = 7.0f;
            *(s32 *)(offset + 4) = 0;
            *(f32 *)(offset + 8) = 2.5f;
            *(f32 *)(offset + 0xC) = 1.0f;
            *look_height = 1.8f;
            *(f32 *)(offset + 0x10) = func_0038CEA8(offset);
        } else if (type == 0x107C) {
            u8 *vars = *(u8 **)(target + 0x68);
            cam_table->a20[player] = target;
            *(vu0_v4 *)(cam_data + 0x70) = D_L09_002BBD00[*(s16 *)(*(u8 **)(vars + 0x6D0) + 0x124)];
            *look_height = D_L09_001DF790[*(s16 *)(*(u8 **)(vars + 0x6D0) + 0x124)];
            *(f32 *)(offset + 0x10) = func_0038CEA8(offset);
        }
    } else {
        target = view->a240;
    }
    func_0038CE20(&basis[0], target + 0xC0, -1.0f);
    func_0038CE20(&basis[1], target + 0xD0, -1.0f);
    target_up = target + 0xE0;
    basis[2] = *(vu0_v4 *)target_up;
    basis[3] = *(vu0_v4 *)(target + 0x10);
    cam_table->aE0[player] = *(f32 *)(target + 0x18);
    cam_table->aF0[player] = 0;
    func_0038D028(camera + 0x30, offset, basis);
    qzero(&eye);
    record = func_00382348(target);
    if (record != 0) {
        func_0038CE20(&eye, target_up, *(f32 *)(record + 0x10));
    }
    vec_add_ab(&eye, &eye, target + 0x10);
    if (func_003D3CB0(&eye, camera + 0x30, 4, 0, 0) != 0) {
        hit = D_L09_001E98C0;
        if (*(u8 **)(hit + 0x18) == 0 || *(s16 *)(*(u8 **)(hit + 0x18) + 0xAA) == 0x1AD6) {
            vec_sub_ba(&delta, &eye, hit + 0x20);
            func_0038CF68(&up, &delta, 0.02f);
            vec_add_ab(camera + 0x30, hit + 0x20, &up);
        }
    }
    if (func_L01_003FB640(camera + 0x30, 4, 0, 0.15f) != 0) {
        u8 *push_hit = D_L09_001E98C0;
        if (*(u8 **)(push_hit + 0x18) == 0 || *(s16 *)(*(u8 **)(push_hit + 0x18) + 0xAA) == 0x1AD6) {
            *(vu0_v4 *)(camera + 0x30) = *(vu0_v4 *)(push_hit + 0x30);
        }
    }
    vec_sub_ba(offset, camera + 0x30, target + 0x10);
    *(f32 *)(offset + 0x10) = func_0038CED8(offset);
    delta = *(vu0_v4 *)(target + 0x10);
    delta.z = delta.z + *look_height;
    vec_sub_ba(camera, &delta, camera + 0x30);
    func_0038CF68(camera, camera, 1.0f);
    func_0038CE90(camera + 0x10, camera, &up);
    func_0038CF68(camera + 0x10, camera + 0x10, 1.0f);
    func_0038CE90(camera + 0x20, camera + 0x10, camera);
    cam_table->a40[player] = 0;
    cam_table->a50[player] = 0;
}
/* localdecomp:end func_L09_00407208 */

/* localdecomp:start func_L09_00407618 */
extern void func_L09_00407208(u8 *);
/* Initializes the vehicle camera and clears its halfword at +0x7E. */
void func_L09_00407618(u8 *camera) {
    func_L09_00407208(camera);
    *(s16 *)(camera + 0x7E) = 0;
}
/* localdecomp:end func_L09_00407618 */
