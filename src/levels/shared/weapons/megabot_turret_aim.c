#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_06.h"
#include "names/levels/shared.h"
#include "vu0.h"
#include "common.h"

/* localdecomp:start func_L06_00350FD0 */
extern f32 fast_atan2(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern void megabot_place_turret(void *arg0, u8 *arg1);
extern void vec_set_length(void *, void *, f32);
extern f32 vec_length_xy(void *);
extern void vec_scale(void *, void *, f32);
extern void megabot_cannon_aim(u8 *, u8 *, void *, s32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern s32 megabot_cannon_joint_first;
__asm__(".extern D_L06_001DD2D8, 4");
extern s32 megabot_cannon_joint_second[];

/* Turns the turret towards the target. While the turret plays animation 10 or 11 it also aims
   both cannons at a point that sweeps along the ground line through the target as the count at
   +0x35C runs down; otherwise the cannons are relaxed. Returns nonzero once the turret is within
   5 degrees of the target. */
s32 megabot_turret_aim(u8 *moby, u8 *pvars, u8 *target) {
    vu0_v4 to_target;
    vu0_v4 flat_direction;
    vu0_v4 aim_point;
    vu0_v4 offset;
    f32 goal_yaw;
    f32 distance;
    f32 base_offset;
    s32 ticks_left;
    f32 along;

    vec_sub_ab(&to_target, target, moby + 0x10);
    goal_yaw = angle_sub(fast_atan2(to_target.x, to_target.y), *(f32 *)(moby + 0xF8));
    angle_approach(pvars + 0x370, goal_yaw, pvars + 0x374, 0.010053097f,
                      0.010053097f, 0.12566371f, 0);
    megabot_place_turret(moby, pvars);
    if ((u32)((*(u8 **)(pvars + 0x260))[0x43] - 10) < 2) {
        flat_direction = to_target;
        flat_direction.z = 0.0f;
        vec_set_length(&flat_direction, &flat_direction, 1.0f);
        distance = vec_length_xy(&to_target);
        if (distance < 5.5f) {
            base_offset = 0.5f - distance;
        } else {
            base_offset = -5.0f;
        }
        ticks_left = *(s32 *)(pvars + 0x35C);
        if (ticks_left > 0) {
            along = (f32)ticks_left / (f32)*(s32 *)(pvars + 0x38C);
            along = base_offset + (1.0f - along) * 10.0f;
        } else {
            along = base_offset;
        }
        vec_scale(&offset, &flat_direction, along);
        vec_add_ab(&aim_point, &offset, target);
        megabot_cannon_aim(moby, pvars, &aim_point, 0);
        megabot_cannon_aim(moby, pvars, &aim_point, 1);
    } else {
        qzero(pvars + 0x400);
        joint_layer_drive(*(void **)(pvars + 0x260), pvars + 0x3A0, megabot_cannon_joint_first, 0.0432f, 0.43200004f);
        qzero(pvars + 0x480);
        joint_layer_drive(*(void **)(pvars + 0x260), pvars + 0x420, megabot_cannon_joint_second[0], 0.0432f, 0.43200004f);
    }
    return fabs_asm(angle_sub(*(f32 *)(pvars + 0x370), goal_yaw)) < 0.08726646f;
}
/* localdecomp:end func_L06_00350FD0 */

/* localdecomp:start func_L06_00351220 */
extern void megabot_cannons_relax(s32, u8 *);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern f32 angle_sub(f32, f32);
/* Relaxes the cannons and turns the turret yaw back to 0. Returns 1 once it is there (within 5
   degrees, when it is snapped to 0), else 0. */
s32 megabot_turret_center(s32 moby, u8 *pvars) {
    megabot_cannons_relax(moby, pvars);
    if (*(f32 *)(pvars + 0x370) == 0.0f) {
        return 1;
    }
    angle_approach(pvars + 0x370, 0.0f, pvars + 0x374, 0.010053097f, 0.010053097f, 0.12566371f, 0);
    if (fabs_asm(angle_sub(*(f32 *)(pvars + 0x370), 0.0f)) < 0.08726646f) {
        *(f32 *)(pvars + 0x370) = 0.0f;
        *(f32 *)(pvars + 0x374) = 0.0f;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L06_00351220 */

/* localdecomp:start func_L06_003512D0 */
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern s32 megabot_cannon_joint_first;
__asm__(".extern D_L06_001DD2D8, 4");
extern s32 megabot_cannon_joint_second[];
/* Zeroes the target angles of both cannon joint layers and drives them, so the cannons spring
   back to rest. */
void megabot_cannons_relax(s32 moby, u8 *pvars) {
    qzero(pvars + 0x400);
    joint_layer_drive(*(void **)(pvars + 0x260), pvars + 0x3A0, megabot_cannon_joint_first, 0.0432f, 0.43200004f);
    qzero(pvars + 0x480);
    joint_layer_drive(*(void **)(pvars + 0x260), pvars + 0x420, megabot_cannon_joint_second[0], 0.0432f, 0.43200004f);
}
/* localdecomp:end func_L06_003512D0 */

/* localdecomp:start func_L06_00351358 */
/* Sets the scale of the moby, and of its turret part if it has one, to twice the class scale. */
void megabot_double_scale(void *moby, void *pvars) {
    void *turret;

    *(f32 *)((u8 *)moby + 0x2C) = (f32) (2.0f * (*(f32 *)((u8 *)((*(void **)((u8 *)moby + 0x24))) + 0x24)));
    turret = *(void **)((u8 *)pvars + 0x260);
    if (turret != 0) {
        *(f32 *)((u8 *)turret + 0x2C) = (f32) (2.0f * (*(f32 *)((u8 *)((*(void **)((u8 *)turret + 0x24))) + 0x24)));
    }
}
/* localdecomp:end func_L06_00351358 */

/* localdecomp:start func_L06_00351390 */
extern s32 point_in_cuboid(void *, s32, s32);
extern f32 vec_distance_xy(void *a0, void *a1);
extern u8 hero_position[];
/* Returns 1 if the hero is inside the cuboid at pvar +0x264, or the target is within the radius
   at pvar +0x268 (horizontal distance), else 0. */
s32 megabot_should_wake(u8 *moby, s32 pvars) {
    s32 in_cuboid = point_in_cuboid(hero_position, *(s32 *)((u8 *)pvars + 0x264), 0);
    s32 awake = 0;
    if (in_cuboid || vec_distance_xy(moby + 0x10, (u8 *)pvars + 0x220) < *(f32 *)((u8 *)pvars + 0x268)) {
        awake = 1;
    }
    return awake;
}
/* localdecomp:end func_L06_00351390 */

/* localdecomp:start func_L06_00351410 */
extern void spline_measure_segments(s32, s32);
extern f32 vec_distance(void *, void *);
typedef struct { u8 pad[0xC]; f32 f; } __attribute__((aligned(16))) E_00351410;
typedef struct { s32 n; u8 pad[0xC]; E_00351410 e[1]; } MegabotPath;
typedef struct { s32 point_index; f32 val; } MegabotPathMark;
typedef struct {
    u8 pad0[0x274];
    s32 mark_count;
    u8 pad278[0x280 - 0x278];
    MegabotPathMark marks[(0x300 - 0x280) / 8];
    s32 path_index;
    u8 pad304[0x340 - 0x304];
    s32 x340;
    u8 pad344[0x358 - 0x344];
    MegabotPath *path;
} MegabotPathMarkVars;
/* Lists the path points whose fourth word is below -2 or not negative, with their indices and
   values, in the pvars. For a looping path (+0x340) it also stores in the last point the
   distance back to the first. */
void megabot_path_marks(s32 moby, MegabotPathMarkVars *pvars) {
    MegabotPath *path = pvars->path;
    s32 i;
    pvars->mark_count = 0;
    for (i = 0; i < path->n; i++) {
        if (path->e[i].f < -2.0f || 0.0f <= path->e[i].f) {
            pvars->marks[pvars->mark_count].point_index = i;
            pvars->marks[pvars->mark_count].val = path->e[i].f;
            pvars->mark_count++;
        }
    }
    spline_measure_segments(pvars->path_index, 0);
    if (pvars->x340 != 0) {
        path->e[path->n - 1].f = vec_distance(&path->e[path->n - 1], &path->e[0]);
    }
}
/* localdecomp:end func_L06_00351410 */

/* localdecomp:start func_L06_00351508 */
extern f32 rand_range(f32, f32);
extern f32 ground_l04_height_below(void *);
/* Decides between the Megabot's two path moves: returns 1 to use `megabot_choose_mortar_position` instead of
   `megabot_choose_gun_position`. It needs a target, no cooldown at +0x324 and, with check_range set, a
   distance within +0x318..+0x31C; while health is above the fraction at +0x32C and the target is
   in the near half of the range it agrees only with the chance at +0x328. A height query at the
   target must also come out at least 64 above it. */
s32 megabot_mortar_allowed(s32 moby, u8 *pvars, s32 check_range, f32 target_distance) {
    f32 mid_range;
    if (*(s16 *)(pvars + 0x23C) == 0) {
        return 0;
    }
    if (*(s32 *)(pvars + 0x324) > 0) {
        return 0;
    }
    if (check_range != 0) {
        if (target_distance < *(f32 *)(pvars + 0x318)) {
            return 0;
        }
        if (*(f32 *)(pvars + 0x31C) < target_distance) {
            return 0;
        }
    }
    mid_range = *(f32 *)(pvars + 0x314) + (*(f32 *)(pvars + 0x31C) - *(f32 *)(pvars + 0x314)) * 0.5f;
    if (*(f32 *)(pvars + 0x32C) < *(f32 *)(pvars + 0x30) / (f32)*(s16 *)(pvars + 0x34) && target_distance < mid_range) {
        if (*(f32 *)(pvars + 0x328) < rand_range(0.0f, 1.0f)) {
            return 0;
        }
    }
    if (ground_l04_height_below(pvars + 0x220) < *(f32 *)(pvars + 0x228) + 64.0f) {
        return 0;
    }
    return 1;
}
/* localdecomp:end func_L06_00351508 */

/* localdecomp:start func_L06_00351628 */
extern s32 megabot_mortar_jet_joints;
__asm__(".extern D_L06_001DD2F0, 4");
extern s32 megabot_mortar_jet_joint_second[];
extern void moby_point_position(s32, s32, s32);

/* Gets the world positions of two points of the turret part moby (probably the two gun muzzles). */
void megabot_turret_points(s32 moby, u8 *pvars, s32 first_position, s32 second_position) {
    moby_point_position(*(s32 *)(pvars + 0x260), megabot_mortar_jet_joints, first_position);
    moby_point_position(*(s32 *)(pvars + 0x260), megabot_mortar_jet_joint_second[0], second_position);
}
/* localdecomp:end func_L06_00351628 */

/* localdecomp:start func_L06_00351678 */
extern f32 dist2_xy(void *, void *);
extern void timer_tick(void *);

/* Counts down the timer at pvar +0x278 while the target stays close (within 7 units, less or
   more depending on the radius at +0x310), and resets it to 150 frames whenever it is farther
   away. */
void megabot_tick_close_timer(u8 *moby, u8 *pvars) {
    f32 radius = 7.0f;
    f32 range = *(f32 *)(pvars + 784);
    if (range < radius) {
        radius = range;
    } else if (radius < range * 0.5f) {
        radius = range * 0.5f;
    }
    radius = radius * radius;
    if (dist2_xy(moby + 16, pvars + 544) < radius) {
        timer_tick(pvars + 632);
    } else {
        *(int *)(pvars + 632) = 150;
    }
}
/* localdecomp:end func_L06_00351678 */

/* localdecomp:start func_L06_00351718 */
/* Returns 1 when the close-range timer at pvar +0x278 has run out. */
s32 megabot_close_timer_done(s32 moby, void *pvars) {
    return (*(s32 *)((u8 *)pvars + 0x278)) == 0;
}
/* localdecomp:end func_L06_00351718 */

/* localdecomp:start func_L06_00351728 */
typedef int u128_t __attribute__((mode(TI)));
extern f32 vec_distance_xy(void *a0, void *a1);
extern s32 path_project_point(void *a0, s32 a1, void *a2);
extern f32 vec_distance(void *a0, void *a1);
/* Finds the point on the Megabot's path nearest the target (probably) and outputs it with its
   segment and its distance from the target. Without a path it outputs the moby's position,
   segment 0 and the horizontal distance to the target. */
void megabot_nearest_path_point(u8 *moby, u8 *pvars, u128_t *point, s32 *segment, f32 *distance) {
    if (*(s32 *)(pvars + 624) != 0) {
        *point = *(u128_t *)(moby + 16);
        *segment = 0;
        *distance = vec_distance_xy(moby + 16, pvars + 544);
    } else {
        *segment = path_project_point(point, *(s32 *)(pvars + 856), pvars + 544);
        *distance = vec_distance(pvars + 544, point);
    }
}
/* localdecomp:end func_L06_00351728 */

/* localdecomp:start func_L06_003517C0 */
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void megabot_change_walk_anim(u8 *, u8 *, s32);
extern void megabot_set_body_anim(u8 *, u8 *, s32, s32, s32);
/* Switches to animation 5, 0x14 or 0x15 if it is not already playing, setting the matching
   walking speed; 0x15 has a negative one (probably walking backwards). Other values do nothing. */
void megabot_set_walk_anim(u8 *moby, u8 *pvars, s32 sequence) {
    if (moby[0x43] == sequence) {
        return;
    }
    switch (sequence) {
    case 5:
        walker_set_params(moby, 0.006f, 0.20000002f, 0.010053097f, 0.25132743f);
        megabot_change_walk_anim(moby, pvars, 5);
        break;
    case 0x14:
        walker_set_params(moby, 0.0056000003f, 0.10000001f, 0.010053097f, 0.25132743f);
        megabot_set_body_anim(moby, pvars, 0x14, 0, 10);
        break;
    case 0x15:
        walker_set_params(moby, 0.0056000003f, -0.10000001f, 0.010053097f, 0.25132743f);
        megabot_set_body_anim(moby, pvars, 0x15, 0, 10);
        break;
    }
}
/* localdecomp:end func_L06_003517C0 */
