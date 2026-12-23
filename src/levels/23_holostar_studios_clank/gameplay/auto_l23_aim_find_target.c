#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0xA];
    u8 xA;
    u8 padB[0x10 - 0xB];
    f32 x10;
} S_432D60r;

typedef struct {
    u8 pad0[0x46];
    u8 x46;
} S_432D60c;

typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    s8 x20;
    u8 pad21[0x24 - 0x21];
    S_432D60c *x24;
    u8 pad28[0xF8 - 0x28];
    f32 xF8;
} S_432D60m;

extern u8 D_001A4BE0[];
extern vu0_v4 D_L23_001E19C0;
extern S_432D60m *D_L23_0021C520[];
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern S_432D60r *func_00382348(void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038CF38(void *, void *);
extern f32 func_0038DBA0(f32, f32);
extern f32 func_0038CF00(void *, void *);
extern f32 func_0038CED8(void *);
extern f32 func_0038D0C8(f32);
extern void func_00382760(void *, f32, f32, f32);

/* localdecomp:start func_L23_00432D60 */
/* Finds the moby to auto-aim at from `from` along `aim_dir`. A targetable moby within 7.5 units
   and 60 degrees of the shooter's heading is returned at once; otherwise the nearest one within
   `max_distance`, within `max_angle` of the aim and in line of sight wins. Writes the aim yaw
   and pitch and, for that case, the target's aim height; returns the moby or 0. */
S_432D60m *func_L23_00432D60(S_432D60m *shooter, vu0_v4 *from, vu0_v4 *aim_dir, f32 *yaw, f32 *pitch, f32 *target_height,
                             f32 max_angle, f32 max_distance) {
    vu0_v4 pos;
    vu0_v4 dir;
    vu0_v4 target_pos;
    vu0_v4 aim_point;
    S_432D60m **targets;
    S_432D60m *best;
    S_432D60m *target;
    S_432D60r *damage_record;
    s32 i;
    f32 target_yaw;
    f32 target_pitch;
    f32 distance;
    f32 aim_error;
    f32 radius;
    f32 radius_angle;
    u8 *hero;
    vu0_v4 *pos_ptr;
    vu0_v4 *dir_ptr;

    pos_ptr = &pos;
    dir_ptr = &dir;
    *pos_ptr = *from;
    best = 0;
    *dir_ptr = *aim_dir;
    *yaw = func_0038D160(dir_ptr->x, dir_ptr->y);
    *pitch = -func_0038D160(func_0038CED8(dir_ptr), dir_ptr->z);
    hero = D_001A4BE0;
    for (i = 0; (target = (targets = D_L23_0021C520)[i]) != 0; i++) {
        if (target->x20 < 0) {
            continue;
        }
        target_pos = target->pos;
        damage_record = func_00382348(target);
        if (damage_record != 0) {
            target_pos.z += damage_record->x10;
        } else {
            target_pos.z += 0.5f;
        }
        if (target == 0 || target->x24 == 0 || target->x24->x46 != 5) {
            continue;
        }
        target_yaw = func_0038D160(target_pos.x - pos_ptr->x, target_pos.y - pos_ptr->y);
        target_pitch = func_0038D160(func_0038CF38(pos_ptr, &target_pos), target_pos.z - pos_ptr->z);
        distance = func_0038CF00(pos_ptr, &target_pos);
        if (distance < 7.5f) {
            if (func_0038DBA0(shooter->xF8, func_0038D160(target->pos.x - shooter->pos.x, target->pos.y - shooter->pos.y)) < 1.0471976f) {
                if (__builtin_fabsf(target_pitch) < 1.0471976f) {
                    *pitch = -target_pitch;
                    *yaw = target_yaw;
                    return target;
                }
            }
        }
        if (max_distance < distance) {
            continue;
        }
        func_00382760(&aim_point, distance, *yaw, *pitch + *(f32 *)(hero + 0x344) * 0.5f);
        vec_add_ab(&aim_point, &aim_point, pos_ptr);
        aim_error = func_0038D0C8(func_0038CF00(&aim_point, &target_pos) / (distance + distance));
        aim_error = aim_error + aim_error;
        if (max_angle < aim_error && damage_record != 0) {
            radius = damage_record->xA * 8;
            radius *= 0.125f;
            radius_angle = func_0038D0C8(radius / distance);
            if (radius < distance) {
                aim_error -= radius_angle;
            }
        }
        if (!(aim_error < max_angle)) {
            continue;
        }
        if (func_003D3CB0(&D_L23_001E19C0, &target_pos, 6, shooter, 0) != 0) {
            continue;
        }
        *pitch = -target_pitch;
        best = target;
        max_distance = distance;
        *yaw = target_yaw;
        if (damage_record != 0) {
            *target_height = damage_record->x10;
        } else {
            *target_height = 0.5f;
        }
    }
    return best;
}
/* localdecomp:end func_L23_00432D60 */
