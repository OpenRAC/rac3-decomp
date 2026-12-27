#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "vu0.h"
#include "structs/hero_types.h"

extern struct Hero hero_us;

/* localdecomp:start func_L01_004EEC00 */
extern s32 level_current_us; /* the level */
extern HeroJointSprings hero_joint_springs_us;
extern void vec4_transform_us(f32 *out, void *a, void *b);
extern f32 vec_distance_us(void *a, void *b);
extern void hero_waist_spring_set_gains(f32 gain, f32 damping);

/*
 * On a slope, not firing a held gun, the waist leans with the ground's tilt (up to 21 deg; 7 deg
 * with a gun), the neck half of it back, the clavicles against it with a gun not raised; the tail
 * too.
 */
void hero_slope_lean_us(void) {
    HeroSlopeLeanView v; /* the ground's down in his frame, then a spot */
    f32 limit;
    f32 lean;
    f32 tilt;
    f32 tail;
    s32 near;

    if (level_current_us == 21) {
        return;
    }
    if (hero_us.gravity_boots_on != 0 && hero_us.firing_held == 0) {
        v.q = 0;
        v.v.z = -1.0f;
        vec4_transform_us(&v.v.x, &v, &hero_us.unk_10[48]);
        hero_waist_spring_set_gains(0.0130000003f, 0.300000012f);
        limit = 0.366519153f; /* 21 deg */
        if (hero_us.state == 0x72) {
            limit = 0.0872664601f; /* 5 deg */
        } else if (hero_us.state == 0x73 || hero_us.state == 4) {
            limit = 0.191986218f; /* 11 deg */
        }
        if (hero_us.hold_type != 0 && limit > 0.122173049f) {
            limit = 0.122173049f; /* 7 deg with a gun */
        }
        if (hero_us.ground_moby != 0 && limit > 0.157079637f) {
            limit = 0.157079637f; /* 9 deg on a moby */
        }
        if (hero_us.gun_points_up == 0) {
            lean = v.v.x * 0.698131680f; /* 40 deg */
            if (lean > limit) {
                lean = limit;
            } else if (lean < -limit) {
                lean = -limit;
            }
            hero_joint_springs_us.waist.target_y = lean;
            hero_joint_springs_us.neck.target_y = -lean * 0.5f;
            if (hero_us.hold_type != 0) {
                hero_joint_springs_us.other_clavicle.target_y = -lean;
                hero_joint_springs_us.gun_clavicle.target_y = -lean;
            }
        }
        tilt = -v.v.y * 0.698131680f;
        if (tilt > limit) {
            tilt = limit;
        } else if (tilt < -limit) {
            tilt = -limit;
        }
        hero_joint_springs_us.waist.target_x = tilt;
        hero_joint_springs_us.neck.target_x = -tilt * 0.25f;
        tail = -v.v.x * 1.22173047f; /* 70 deg */
        if (tail > 0.994837642f) {
            tail = 0.994837642f; /* 57 deg */
        }
        if (tail < -0.122173049f) {
            tail = -0.122173049f;
        }
        if (v.v.z > 0.850000024f) {
            if (tail < 1.39626336f) {
                tail = 1.39626336f; /* 80 deg */
            }
        } else if (v.v.z > 0.5f) {
            if (tail < 1.22173047f) {
                tail = 1.22173047f;
            }
        }
        tilt = v.v.y * 1.22173047f;
        hero_joint_springs_us.tail[0].target_y = tail * 0.569999993f;
        hero_joint_springs_us.tail[1].target_y = tail * 0.5f;
        hero_joint_springs_us.tail[2].target_y = tail * 0.5f;
        hero_joint_springs_us.tail[3].target_y = tail * 0.349999994f;
        if (tilt > 1.22173047f) {
            tilt = 1.22173047f;
        } else if (tilt < -1.22173047f) {
            tilt = -1.22173047f;
        }
        hero_joint_springs_us.tail[3].target_x = tilt;
        hero_joint_springs_us.tail[0].target_x = tilt * 0.699999988f;
        hero_joint_springs_us.tail[1].target_x = tilt * 0.699999988f;
        hero_joint_springs_us.tail[2].target_x = tilt * 0.699999988f;
    }
    if (hero_us.gravity_mode == 1) {
        v.q = 0;
        v.v.x = 330.0f;
        v.v.y = 245.0f;
        v.v.z = 138.0f;
        near = 0;
        if (vec_distance_us(&hero_us.pos, &v) < 35.0f) {
            near = 1;
        }
        if (hero_us.hold_type != 0 && near) {
            hero_joint_springs_us.gun_clavicle.gain = 0.0500000007f;
            hero_joint_springs_us.gun_clavicle.damping = 0.300000012f;
            hero_joint_springs_us.gun_clavicle.target_y = -0.226892799f;
            hero_joint_springs_us.other_clavicle.gain = 0.0500000007f;
            hero_joint_springs_us.other_clavicle.damping = 0.300000012f;
            hero_joint_springs_us.other_clavicle.target_y = -0.226892799f;
        }
    }
}
/* localdecomp:end func_L01_004EEC00 */
