#include "common.h"

/* localdecomp:start func_L39_00572490 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x20];
    u8 *target[4];
    u8 pad30[0x30];
    f32 a60[4];
    f32 a70[4];
    f32 a80[4];
    f32 a90[4];
    f32 aA0[4];
    u8 padB0[0x10];
    f32 aC0[4];
    u8 padD0[0x10];
    f32 aE0[4];
    f32 aF0[4];
    s32 a100[4];
} Cam_00572490;

typedef struct {
    u8 pad0[0x1C];
    Cam_00572490 *cam;
} Row_00572490;

/* an alias: func_L39_00572B08 below declares D_L39_0024B850 with its own row type */
__asm__(".extern D_L39_0024B850_00572490, 16");
extern Row_00572490 *D_L39_0024B850_00572490;
extern vu0_v4 D_L39_00474840[];
extern u8 D_L39_0025F740[];
__asm__(".extern D_L39_0024B760, 8");
extern f32 D_L39_0024B760[] __attribute__((section(".sdata")));
extern u8 *func_L39_0061BF38(s32);
extern u8 *func_L39_00668620(u8 *);
extern void func_L01_004482A0(f32 *, f32 *, f32, f32, f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038D028(void *, void *, void *);
extern void func_0038CDF8(f32 *, f32 *, f32 *, f32);
extern u8 *func_00382348(void *);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern s32 func_L01_003FB640(void *, s32, u8 *, f32);

/* Per-frame position of the vehicle camera: takes the offset for the target's type (tilted or
   adjusted for some vehicle classes), eases towards it in the target's frame and keeps the
   camera out of walls. */
void func_L39_00572490(u8 *camera_object)
{
    vu0_v4 offset;
    vu0_v4 focus;
    vu0_v4 up;
    vu0_v4 pos;
    vu0_v4 prev_position;
    vu0_v4 d;
    vu0_v4 basis[4];
    vu0_v4 to_goal;
    vu0_v4 push;
    Cam_00572490 *pvars;
    s32 player;
    s32 smooth_height;
    s32 hit;
    u8 *hero;
    u8 *target;
    u8 *target_moby;
    u8 *vehicle_info;
    u8 *camera_data;
    u8 *vehicle_vars;
    u8 *damage_record;
    u8 *coll_result;
    u8 *eased_offset;
    f32 offset_pitch;
    f32 pull_back;
    f32 extra_height;

    player = *(s32 *)(camera_object + 0x94);
    smooth_height = 0;
    pvars = D_L39_0024B850_00572490[*(s16 *)(camera_object + 0x84)].cam;
    offset_pitch = 0.0f;
    pull_back = 0.0f;
    extra_height = 0.0f;
    *(vu0_q *)&up = 0;
    up.z = 1.0f;
    up.w = 1.0f;
    hero = func_L39_0061BF38(player);
    qzero(&offset);
    target = pvars->target[player];
    if (target != 0) {
        target_moby = target;
        vehicle_info = func_L39_00668620(target_moby);
        offset = D_L39_00474840[*(s16 *)(vehicle_info + 0x2FC)];
        if (*(s16 *)(target_moby + 0xAA) == 0x107E) {
            u8 *veh = *(u8 **)(target_moby + 0x68);

            offset_pitch = *(f32 *)(veh + 0x350);
            up = *(vu0_v4 *)(veh + 0x3C0);
        } else if (*(s16 *)(target_moby + 0xAA) == 0x107C || *(s16 *)(target_moby + 0xAA) == 0x1A17) {
            f32 a = 0.0f;
            f32 b = 0.0f;

            vehicle_vars = *(u8 **)(*(u8 **)(vehicle_info + 0x2D0) + 0x68);
            smooth_height = 1;
            if (*(s16 *)(target_moby + 0xAA) == 0x1A17) {
                offset.x = 7.0f;
                offset.y = 0.0f;
                offset.z = 2.5f;
                offset.w = 1.0f;
            } else {
                offset = D_L39_00474840[*(s16 *)(vehicle_info + 0x2FC)];
            }
            if (*(u8 *)(vehicle_info + 0x300) != 0) {
                a = 15.0f;
                b = 1.5f;
            }
            func_L01_004482A0(&pvars->a60[player], &pvars->a70[player], a, 0.0020943952f, 0.027925269f, 0.0f);
            func_L01_004482A0(&pvars->a80[player], &pvars->a90[player], b, 0.00504f, 0.14400001f, 0.0f);
            pull_back = pvars->a80[player];
            offset_pitch = pvars->a60[player] * 0.017453292f;
            pvars->a100[player]++;
            if (*(u8 *)(vehicle_vars + 0x713) == 0 &&
                *(f32 *)(*(u8 **)(vehicle_vars + 0x720) + 0xC) * 0.020000001f < *(f32 *)(vehicle_info + 0x310) &&
                pvars->a100[player] < 42) {
                if (*(u8 *)(vehicle_info + 0x300) != 0) {
                    pvars->aC0[player] = -1.25f;
                } else {
                    pvars->aC0[player] = -0.5f;
                }
            } else {
                pvars->aC0[player] = -1.5f;
            }
            if (pvars->aA0[player] == D_L39_0024B760[0]) {
                pvars->a100[player] = 0;
            }
            extra_height = pvars->aC0[player];
        }
    } else {
        target_moby = *(u8 **)(hero + 0x2524);
    }
    pos = *(vu0_v4 *)(target_moby + 0x10);
    if (smooth_height != 0) {
        func_L01_004482A0(&pvars->aE0[*(s32 *)(camera_object + 0x94)], &pvars->aF0[*(s32 *)(camera_object + 0x94)], pos.z, 0.16000001f, 0.060000002f, 0.0f);
        pos.z = pvars->aE0[*(s32 *)(camera_object + 0x94)];
    } else {
        pvars->aE0[*(s32 *)(camera_object + 0x94)] = pos.z;
    }
    offset.x = offset.x + (pull_back + extra_height);
    camera_data = *(u8 **)(camera_object + 0x70);
    eased_offset = camera_data + 0x70;
    prev_position = *(vu0_v4 *)(camera_object + 0x30);
    if (offset_pitch != 0.0f) {
        f32 s = func_0038D0B0(offset_pitch);
        f32 c = func_0038D098(offset_pitch);
        d = offset;
        offset.x = c * d.x - s * d.z;
        offset.y = d.y;
        offset.z = s * d.x + c * d.z;
    }
    func_0038CE20(&basis[0], target_moby + 0xC0, -1.0f);
    basis[3] = pos;
    basis[2] = up;
    func_0038CE90(&basis[1], &basis[0], &up);
    func_0038CF68(&basis[1], &basis[1], 1.0f);
    func_0038CE90(&basis[0], &basis[2], &basis[1]);
    func_0038D028(&d, &offset, basis);
    vec_sub_ab(&to_goal, &d, &pos);
    func_0038CDF8((f32 *)eased_offset, (f32 *)eased_offset, (f32 *)&to_goal, 0.045f);
    up = *(vu0_v4 *)(camera_data + 0x70);
    vec_add_ab(camera_object + 0x30, &pos, &up);
    qzero(&focus);
    damage_record = func_00382348(target_moby);
    if (damage_record != 0) {
        func_0038CE20(&focus, target_moby + 0xE0, *(f32 *)(damage_record + 0x10));
    }
    vec_add_ab(&focus, &focus, &pos);
    hit = 0;
    if (func_003D3CB0(&focus, camera_object + 0x30, 4, target_moby, 0) != 0) {
        coll_result = D_L39_0025F740;
        if (*(u8 **)(coll_result + 0x18) == 0 || *(s16 *)(*(u8 **)(coll_result + 0x18) + 0xAA) == 0x1AD6) {
            vec_sub_ba(&d, &focus, coll_result + 0x20);
            hit = 1;
            func_0038CF68(&up, &d, 0.02f);
            vec_add_ab(camera_object + 0x30, coll_result + 0x20, &up);
        }
    }
    if (hit == 0 && func_003D3CB0(&prev_position, camera_object + 0x30, 4, 0, 0) != 0) {
        coll_result = D_L39_0025F740;
        if (*(u8 **)(coll_result + 0x18) == 0 || *(s16 *)(*(u8 **)(coll_result + 0x18) + 0xAA) == 0x1AD6) {
            vec_sub_ba(&d, &prev_position, coll_result + 0x20);
            func_0038CF68(&up, &d, 0.02f);
            vec_add_ab(camera_object + 0x30, coll_result + 0x20, &up);
        }
    }
    if (func_L01_003FB640(camera_object + 0x30, 4, 0, 0.25f) != 0) {
        u8 *sphere_result = D_L39_0025F740;

        if (*(u8 **)(sphere_result + 0x18) == 0) {
            *(vu0_v4 *)(camera_object + 0x30) = *(vu0_v4 *)(sphere_result + 0x30);
        }
        if (*(u8 **)(sphere_result + 0x18) != 0 && *(s16 *)(*(u8 **)(sphere_result + 0x18) + 0xAA) == 0x1AD6) {
            func_0038CF68(&push, sphere_result + 0x40, 1.0f);
            func_0038CE20(&push, &push, 0.25f);
            vec_add_ab(camera_object + 0x30, camera_object + 0x30, &push);
        }
    }
}
/* localdecomp:end func_L39_00572490 */

/* localdecomp:start func_L39_00572B08 */
#include "vu0.h"

typedef int u128_00572B08 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00572B08;

typedef struct {
    u8 pad0[0x20];
    u8 *target[4];
    u8 pad30[0x10];
    f32 side[4];
    f32 side_velocity[4];
    u8 pad60[0x40];
    f32 fov_degrees[4];
    f32 fB0[4];
    u8 padC0[0x20];
    f32 target_z[4];
} Cam_00572B08;

typedef struct {
    u8 pad0[0x1C];
    Cam_00572B08 *cam;
} Row_00572B08;

__asm__(".extern D_L39_0024B850, 16");
extern Row_00572B08 *D_L39_0024B850;
typedef struct {
    u8 pad0[0xA4];
    u8 bA4[4];
} G_00572B08;

extern G_00572B08 D_001A5810;
extern s32 D_001A5930[][8];
__asm__(".extern D_L39_0024B760, 8");
extern f32 D_L39_0024B760[] __attribute__((section(".sdata")));
extern u8 *func_L39_0061BF38(s32);
extern u8 *func_L39_00668620(u8 *);
extern void func_L01_004482A0(f32 *, f32 *, f32, f32, f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_003C4138(f32 *, f32, f32);
extern void func_00382810(s32, s32, s32, f32, f32, f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);

/* Per-frame aim of the vehicle camera: sets the field of view for the target's type, picks a
   side offset (from the right stick, honoring the invert option, on one vehicle class) and
   points the camera at the target from its current position. */
void func_L39_00572B08(u8 *camera_object)
{
    V_00572B08 side_offset;
    V_00572B08 aim_point;
    V_00572B08 up;
    V_00572B08 height_axis;
    V_00572B08 t40;
    V_00572B08 t50;
    s32 vertical_height;
    s32 player;
    Cam_00572B08 *pvars;
    u8 *hero;
    u8 *target;
    u8 *target_moby;
    u8 *vehicle_info;
    u8 *vehicle_vars;
    f32 *height;
    f32 fov;

    player = *(s32 *)(camera_object + 0x94);
    vertical_height = 1;
    pvars = D_L39_0024B850[*(s16 *)(camera_object + 0x84)].cam;
    fov = 80.0f;
    hero = func_L39_0061BF38(player);
    qzero(&side_offset);
    *(u128_00572B08 *)&up = 0;
    *(u128_00572B08 *)&height_axis = 0;
    up.z = 1.0f;
    up.w = 1.0f;
    height_axis.z = 1.0f;
    height_axis.w = 1.0f;
    height = (f32 *)(*(u8 **)(camera_object + 0x70) + 0x90);
    target = pvars->target[player];
    if (target != 0) {
        target_moby = target;
        vehicle_info = func_L39_00668620(target_moby);
        fov = D_L39_0024B760[*(s16 *)(vehicle_info + 0x2FC)];
        if (*(s16 *)(target_moby + 0xAA) == 0x107E) {
            s32 hero_index = *(s32 *)(hero + 0x2544);
            s32 b = D_001A5810.bA4[hero_index];
            f32 sign;
            f32 stick_x;
            f32 side_goal;
            f32 spring_gain;

            vehicle_vars = *(u8 **)(target_moby + 0x68);
            spring_gain = 0.012f;
            sign = 1.0f;
            if (D_001A5930[b][hero_index] != 0) {
                sign = -1.0f;
            }
            if (b == 0) {
                sign = 1.0f;
            }
            stick_x = *(f32 *)(*(u8 **)(hero + 0x2534) + 0x100) * sign;
            if ((f32)*(s16 *)(hero + 0x320) > 0.0f) {
                stick_x = 0.0f;
            }
            *(u128_00572B08 *)&up = *(u128_00572B08 *)(vehicle_vars + 0x3C0);
            if (stick_x > 0.01f) {
                side_goal = -1.4f;
            } else if (stick_x < -0.01f) {
                side_goal = 1.4f;
            } else {
                side_goal = 0.0f;
                spring_gain = 0.009f;
            }
            func_L01_004482A0(&pvars->side[player], &pvars->side_velocity[player], side_goal, spring_gain * 1.44f, 0.57600003f, 0.120000005f);
            if (*(s32 *)(vehicle_vars + 0x3BC) != 0) {
                f32 a = func_0038DAB8(*(f32 *)(target + 0xF8), 1.5707964f);
                side_offset.x = func_0038D098(a) * pvars->side[player];
                side_offset.y = func_0038D0B0(a) * pvars->side[player];
                side_offset.z = 0.0f;
            } else {
                *(u128_00572B08 *)&height_axis = *(u128_00572B08 *)(vehicle_vars + 0x3C0);
                vertical_height = 0;
                func_0038CE20(&side_offset, vehicle_vars + 0x2E0, -pvars->side[player]);
            }
        } else if (*(s16 *)(target_moby + 0xAA) == 0x107C || *(s16 *)(target_moby + 0xAA) == 0x1A17) {
            if (*(f32 *)(*(u8 **)(*(u8 **)(*(u8 **)(vehicle_info + 0x2D0) + 0x68) + 0x720) + 0xC) * 0.020000001f < *(f32 *)(vehicle_info + 0x310) &&
                pvars->fB0[player] <= *(f32 *)(vehicle_info + 0x310)) {
                func_003C4138(&pvars->fov_degrees[player], 97.0f, 0.34906587f);
            } else {
                func_003C4138(&pvars->fov_degrees[player], D_L39_0024B760[0], 0.10471976f);
            }
            fov = pvars->fov_degrees[player];
            pvars->fB0[player] = *(f32 *)(vehicle_info + 0x310);
        }
    } else {
        target_moby = *(u8 **)(hero + 0x2524);
    }
    func_00382810(*(s32 *)(camera_object + 0x94), 0, 0, fov * 0.017453292f, 0.005f, 0.2f, 0.0f);
    t40 = *(V_00572B08 *)(target_moby + 0x10);
    t40.z = pvars->target_z[*(s32 *)(camera_object + 0x94)];
    aim_point = t40;
    if (vertical_height != 0) {
        aim_point.z += *height;
    } else {
        func_0038CE20(&t50, &height_axis, *height);
        vec_add_ab(&aim_point, &aim_point, &t50);
    }
    vec_add_ba(&aim_point, &aim_point, &side_offset);
    vec_sub_ba(camera_object, &aim_point, camera_object + 0x30);
    func_0038CF68(camera_object, camera_object, 1.0f);
    func_0038CE90(camera_object + 0x10, camera_object, &up);
    func_0038CF68(camera_object + 0x10, camera_object + 0x10, 1.0f);
    func_0038CE90(camera_object + 0x20, camera_object + 0x10, camera_object);
}
/* localdecomp:end func_L39_00572B08 */
