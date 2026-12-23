#include "common.h"

/* localdecomp:start func_L39_005720D8 */
#include "vu0.h"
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
} I_005720D8;
__asm__(".extern D_L39_0024B850, 16");
extern u8 *D_L39_0024B850;
extern vu0_v4 D_L39_00474840[];
extern u8 D_L39_0025F740[];
__asm__(".extern D_L39_0024B778, 8");
extern f32 D_L39_0024B778[] __attribute__((section(".sdata")));
extern u8 *func_L39_0061BF38(s32);
extern f32 func_0038CEA8(void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038D028(void *, void *, void *);
extern u8 *func_00382348(void *);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_L01_003FB640(void *, s32, u8 *, f32);
extern f32 func_0038CED8(void *);
extern void func_0038CE90(void *, void *, void *);

/* Sets up a camera that tracks a moby: the thing the hero is riding or controlling (probably a
   vehicle), or else the hero's own. Places it at an offset in that moby's frame, pushes it out
   of walls and aims it at the moby. */
void func_L39_005720D8(u8 *camera_object) {
    s32 player;
    u8 *hero;
    u8 *camera_data;
    I_005720D8 *pvars;
    u8 *offset;
    u8 *target;
    u8 *damage_record;
    u8 *coll_result;
    u8 *target_up;
    f32 *height;
    vu0_v4 basis[4];
    vu0_v4 delta;
    vu0_v4 focus;
    vu0_v4 up;

    player = *(s32 *)(camera_object + 0x94);
    *(vu0_q *)&up = 0;
    up.z = 1.0f;
    up.w = 1.0f;
    hero = func_L39_0061BF38(player);
    camera_data = *(u8 **)(camera_object + 0x70);
    height = (f32 *)(camera_data + 0x90);
    pvars = *(I_005720D8 **)(D_L39_0024B850 + *(s16 *)(camera_object + 0x84) * 0x20 + 0x1C);
    *(s32 *)(camera_data + 0x94) = 0;
    *(s32 *)(camera_data + 0x98) = 0;
    pvars->aA0[player] = 90.0f;
    offset = camera_data + 0x70;
    if (*(u8 **)(hero + 0x2528) != 0) {
        target = *(u8 **)(*(u8 **)(hero + 0x2528) + 0x2D0);
        pvars->a20[player] = target;
        *(vu0_v4 *)(camera_data + 0x70) = D_L39_00474840[*(s16 *)(*(u8 **)(hero + 0x2528) + 0x2FC)];
        *height = D_L39_0024B778[*(s16 *)(*(u8 **)(hero + 0x2528) + 0x2FC)];
        *(f32 *)(offset + 0x10) = func_0038CEA8(offset);
    } else {
        qzero(camera_data + 0x70);
        *(f32 *)(offset + 0x10) = 0.0f;
        *height = 0.0f;
        target = *(u8 **)(hero + 0x2524);
    }
    func_0038CE20(&basis[0], target + 0xC0, -1.0f);
    func_0038CE20(&basis[1], target + 0xD0, -1.0f);
    target_up = target + 0xE0;
    basis[2] = *(vu0_v4 *)target_up;
    basis[3] = *(vu0_v4 *)(target + 0x10);
    pvars->aE0[player] = *(f32 *)(target + 0x18);
    pvars->aF0[player] = 0;
    func_0038D028(camera_object + 0x30, offset, basis);
    qzero(&focus);
    damage_record = func_00382348(target);
    if (damage_record != 0) {
        func_0038CE20(&focus, target_up, *(f32 *)(damage_record + 0x10));
    }
    vec_add_ab(&focus, &focus, target + 0x10);
    if (func_003D3CB0(&focus, camera_object + 0x30, 4, 0, 0) != 0) {
        coll_result = D_L39_0025F740;
        if (*(u8 **)(coll_result + 0x18) == 0 || *(s16 *)(*(u8 **)(coll_result + 0x18) + 0xAA) == 0x1AD6) {
            vec_sub_ba(&delta, &focus, coll_result + 0x20);
            func_0038CF68(&up, &delta, 0.02f);
            vec_add_ab(camera_object + 0x30, coll_result + 0x20, &up);
        }
    }
    if (func_L01_003FB640(camera_object + 0x30, 4, 0, 0.15f) != 0) {
        u8 *sphere_result = D_L39_0025F740;
        if (*(u8 **)(sphere_result + 0x18) == 0 || *(s16 *)(*(u8 **)(sphere_result + 0x18) + 0xAA) == 0x1AD6) {
            *(vu0_v4 *)(camera_object + 0x30) = *(vu0_v4 *)(sphere_result + 0x30);
        }
    }
    vec_sub_ba(offset, camera_object + 0x30, target + 0x10);
    *(f32 *)(offset + 0x10) = func_0038CED8(offset);
    delta = *(vu0_v4 *)(target + 0x10);
    delta.z = delta.z + *height;
    vec_sub_ba(camera_object, &delta, camera_object + 0x30);
    func_0038CF68(camera_object, camera_object, 1.0f);
    func_0038CE90(camera_object + 0x10, camera_object, &up);
    func_0038CF68(camera_object + 0x10, camera_object + 0x10, 1.0f);
    func_0038CE90(camera_object + 0x20, camera_object + 0x10, camera_object);
    pvars->a40[player] = 0;
    pvars->a50[player] = 0;
}
/* localdecomp:end func_L39_005720D8 */
