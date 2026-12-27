#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_23.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_23.h"
#include "structs/hero.h"
#include "vu0.h"
#include "structs/moby.h"

typedef struct {
    u8 pad0[0xA];
    u8 unk_0A;
    u8 padB[0x10 - 0xB];
    f32 unk_10;
} S_432D60r;

typedef struct {
    u8 pad0[0x46];
    u8 unk_46;
} AimTargetClass;


extern struct Hero hero;
extern vu0_v4 camera_position;
extern struct Moby *aim_search_mobys[];
extern s32 coll_line(void *, void *, s32, void *, s32);
extern S_432D60r *moby_damage_record(void *);
extern f32 fast_atan2(f32, f32);
extern f32 vec_distance_xy(void *, void *);
extern f32 angle_between(f32, f32);
extern f32 vec_distance(void *, void *);
extern f32 vec_length_xy(void *);
extern f32 fast_asin(f32);
extern void dir_from_angles(void *, f32, f32, f32);

/* localdecomp:start func_L23_00432D60 */
/* Finds the moby to auto-aim at from `from` along `aim_dir`. A targetable moby within 7.5 units
   and 60 degrees of the shooter's heading is returned at once; otherwise the nearest one within
   `max_distance`, within `max_angle` of the aim and in line of sight wins. Writes the aim yaw
   and pitch and, for that case, the target's aim height; returns the moby or 0. */
struct Moby *auto_l23_aim_find_target(struct Moby *shooter, vu0_v4 *from, vu0_v4 *aim_dir, f32 *yaw, f32 *pitch, f32 *target_height,
                             f32 max_angle, f32 max_distance) {
    vu0_v4 pos;
    vu0_v4 dir;
    vu0_v4 target_pos;
    vu0_v4 aim_point;
    struct Moby **targets;
    struct Moby *best;
    struct Moby *target;
    S_432D60r *damage_record;
    s32 i;
    f32 target_yaw;
    f32 target_pitch;
    f32 distance;
    f32 aim_error;
    f32 radius;
    f32 radius_angle;
    struct Hero *ratchet;
    vu0_v4 *pos_ptr;
    vu0_v4 *dir_ptr;

    pos_ptr = &pos;
    dir_ptr = &dir;
    *pos_ptr = *from;
    best = 0;
    *dir_ptr = *aim_dir;
    *yaw = fast_atan2(dir_ptr->x, dir_ptr->y);
    *pitch = -fast_atan2(vec_length_xy(dir_ptr), dir_ptr->z);
    ratchet = &hero;
    for (i = 0; (target = (targets = aim_search_mobys)[i]) != 0; i++) {
        if (*(s8 *)&target->state < 0) {
            continue;
        }
        target_pos = target->position;
        damage_record = moby_damage_record(target);
        if (damage_record != 0) {
            target_pos.z += damage_record->unk_10;
        } else {
            target_pos.z += 0.5f;
        }
        if (target == 0 || target->pclass == 0 || ((AimTargetClass *)target->pclass)->unk_46 != 5) {
            continue;
        }
        target_yaw = fast_atan2(target_pos.x - pos_ptr->x, target_pos.y - pos_ptr->y);
        target_pitch = fast_atan2(vec_distance_xy(pos_ptr, &target_pos), target_pos.z - pos_ptr->z);
        distance = vec_distance(pos_ptr, &target_pos);
        if (distance < 7.5f) {
            if (angle_between(shooter->rotation.z, fast_atan2(target->position.x - shooter->position.x, target->position.y - shooter->position.y)) < 1.0471976f) {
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
        dir_from_angles(&aim_point, distance, *yaw, *pitch + ratchet->ground_pitch * 0.5f);
        vec_add_ab(&aim_point, &aim_point, pos_ptr);
        aim_error = fast_asin(vec_distance(&aim_point, &target_pos) / (distance + distance));
        aim_error = aim_error + aim_error;
        if (max_angle < aim_error && damage_record != 0) {
            radius = damage_record->unk_0A * 8;
            radius *= 0.125f;
            radius_angle = fast_asin(radius / distance);
            if (radius < distance) {
                aim_error -= radius_angle;
            }
        }
        if (!(aim_error < max_angle)) {
            continue;
        }
        if (coll_line(&camera_position, &target_pos, 6, shooter, 0) != 0) {
            continue;
        }
        *pitch = -target_pitch;
        best = target;
        max_distance = distance;
        *yaw = target_yaw;
        if (damage_record != 0) {
            *target_height = damage_record->unk_10;
        } else {
            *target_height = 0.5f;
        }
    }
    return best;
}
/* localdecomp:end func_L23_00432D60 */
