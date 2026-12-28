#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/hero_types.h"

extern struct Hero hero_us;
extern HeroJointSprings hero_joint_springs_us;
extern void hero_waist_spring_set_gains(f32 gain, f32 damping);

/* localdecomp:start func_L01_004EF060 */
#include "vu0.h"

extern void hero_root_spring_set_gains(f32 a, f32 b);
extern void hero_chest_spring_set_gains(f32 a, f32 b);
extern void hero_neck_spring_set_gains(f32 a, f32 b);
extern f32 angle_sub_us(f32 a, f32 b);
extern f32 angle_add_us(f32 a, f32 b);
extern f32 fast_sin_us(f32 a);
extern f32 fast_cos_us(f32 a);
extern f32 approach_float_us(f32 *, f32, f32);
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern f32 func_L01_004F1018_004EF060(void *a0, void *a1);

/*
 * Procedural joint offsets on top of the animation. Sideways strafing turns the root by the
 * strafe's angle to the hero's yaw; the walk, the glide and the jumps lean the body by the turn
 * and the yaw rate.
 */
void hero_body_twist_us(void)
{

    if (hero_us.lockon_strafing != 0 || (hero_us.look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, 0) != 0)) {
        if (0.150000006f < hero_us.stick_mag && hero_us.state != 0x0B && hero_us.state != 0x66 && hero_us.state != 0x69
            && hero_us.lockon_strafe_back == 0) {
            /* sideways strafe: the root turns to the strafe heading, minus the hero's yaw */
            f32 lean;

            hero_joint_springs_us.root.gain = 0.037f;
            hero_joint_springs_us.waist.gain = 0.025f;
            hero_joint_springs_us.root.damping = 0.27f;
            hero_joint_springs_us.waist.damping = 0.27f;
            if (hero_us.gravity_mode != 0) {
                lean = func_L01_004F1018_004EF060(&hero_us.lockon_strafe_heading_vec.x, 0);
            } else {
                lean = angle_sub_us(hero_us.lockon_strafe_heading, hero_us.rot.z);
            }
            hero_joint_springs_us.root.target_z = lean;
            hero_joint_springs_us.waist.target_z = -lean;
            return;
        }
    }

    if (hero_us.state == 2) {
        f32 damping = 0.200000003f;
        f32 gain = 0.0399999991f;
        hero_root_spring_set_gains(gain, damping);
        hero_waist_spring_set_gains(gain, damping);
        hero_chest_spring_set_gains(gain, damping);
        hero_neck_spring_set_gains(0.0199999996f, damping);
        if (hero_us.substate == 1) {
            f32 lean;
            f32 c;

            lean = hero_us.yaw_rate * 17.0f;
            if (1.39999998f < lean) {
                lean = 1.39999998f;
            } else if (lean < -1.39999998f) {
                lean = -1.39999998f;
            }
            {
                f32 lim = fabs_asm(hero_us.turn_left);
                if (lim * 3.0f < lean) {
                    lean = lim * 3.0f;
                } else {
                    lim = -lim;
                    if (lean < lim * 3.0f) {
                        lean = lim * 3.0f;
                    }
                }
            }
            if (hero_us.skid != 0) {
                if (1.10000002f < lean) {
                    lean = 1.10000002f;
                } else if (lean < -1.10000002f) {
                    lean = -1.10000002f;
                }
                hero_waist_spring_set_gains(0.055f, 0.3f);
                hero_neck_spring_set_gains(0.07f, 0.3f);
                {
                    f32 lim = fabs_asm(hero_us.turn_left);
                    if (lim < lean) {
                        lean = lim;
                    } else if (lean < -lim) {
                        lean = -lim;
                    }
                }
            }
            c = -lean;
            hero_joint_springs_us.root.target_x = c * 0.109999999f;
            if (hero_us.skid != 0) {
                hero_joint_springs_us.root.target_x = hero_joint_springs_us.root.target_x * 0.25f;
            }
            {
                f32 speed = hero_us.speed_own_b / 0.095f;
                if (1.0f < speed) {
                    speed = 1.0f;
                }
                if (speed < 0.0f) {
                    speed = 0.0f;
                }
                hero_joint_springs_us.root.target_x = hero_joint_springs_us.root.target_x * speed;
            }
            hero_joint_springs_us.waist.target_z = lean * 0.310000002f;
            if (hero_us.skid != 0) {
                hero_joint_springs_us.waist.target_z = 0.0f;
            }
            {
            f32 a = fabs_asm(lean);
            hero_joint_springs_us.chest.target_x = lean * -0.150000006f;
            hero_joint_springs_us.neck.target_y = a * -0.150000006f;
            hero_joint_springs_us.tail[0].target_z = c * 0.349999994f;
            hero_joint_springs_us.neck.target_z = lean * 0.699999988f;
            hero_joint_springs_us.tail[1].target_z = c * 0.300000012f;
            hero_joint_springs_us.neck.target_x = a * 0.159999996f;
            hero_joint_springs_us.tail[1].target_y = a * 0.200000003f;
            hero_joint_springs_us.tail[2].target_z = c * 0.300000012f;
            hero_joint_springs_us.tail[0].target_y = a * 0.349999994f;
            hero_joint_springs_us.tail[3].target_z = c * 0.300000012f;
            }
            return;
        }
        {
        f32 turn_copy = hero_us.turn_left;
        f32 step;
        f32 c;

        if (hero_us.stick_mag < 0.800000012f && hero_us.state_timer < 40) {
            step = (f32)(40 - hero_us.state_timer) * DEG_TO_RAD(5.0f);
            approach_float_us(&turn_copy, 0.0f, step);
        }
        c = turn_copy * 0.5f;
        if (0.800000012f < c) {
            c = 0.800000012f;
        } else if (c < -0.800000012f) {
            c = -0.800000012f;
        }
        c = c * fabs_asm(c) * 1.25f;
        hero_joint_springs_us.waist.target_z = c;
        hero_joint_springs_us.neck.target_z = c;
        hero_joint_springs_us.neck.target_y = fabs_asm(c) * 0.25f;
        hero_joint_springs_us.tail[0].target_z = -c * 0.349999994f;
        hero_joint_springs_us.tail[1].target_z = -c * 0.300000012f;
        hero_joint_springs_us.tail[2].target_z = -c * 0.300000012f;
        hero_joint_springs_us.tail[3].target_z = -c * 0.300000012f;
        }
        return;
    }

    if (hero_us.state == 8) {
        f32 c;
        f32 a;

        hero_root_spring_set_gains(0.00800000038f, 0.0799999982f);
        hero_waist_spring_set_gains(0.0149999997f, 0.0799999982f);
        hero_chest_spring_set_gains(0.0149999997f, 0.0799999982f);
        hero_neck_spring_set_gains(0.00800000038f, 0.100000001f);
        c = hero_us.turn_left * 1.60000002f;
        if (1.25f < c) {
            c = 1.25f;
        } else if (c < -1.25f) {
            c = -1.25f;
        }
        hero_joint_springs_us.root.target_x = -c * 0.519999981f;
        if (0.280000001f < hero_joint_springs_us.root.target_x) {
            hero_joint_springs_us.root.target_x = 0.280000001f;
        } else if (hero_joint_springs_us.root.target_x < -0.280000001f) {
            hero_joint_springs_us.root.target_x = -0.280000001f;
        }
        hero_joint_springs_us.neck.target_z = c * 1.20000005f;
        hero_joint_springs_us.waist.target_z = c * 0.579999983f;
        hero_joint_springs_us.chest.target_x = c * -0.280000001f;
        if (0.600000024f < hero_joint_springs_us.neck.target_z) {
            hero_joint_springs_us.neck.target_z = 0.600000024f;
        } else if (hero_joint_springs_us.neck.target_z < -0.600000024f) {
            hero_joint_springs_us.neck.target_z = -0.600000024f;
        }
        hero_joint_springs_us.neck.target_y = fabs_asm(c) * 0.200000003f;
        if (0.200000003f < hero_joint_springs_us.neck.target_y) {
            hero_joint_springs_us.neck.target_y = 0.200000003f;
        } else if (hero_joint_springs_us.neck.target_y < -0.200000003f) {
            hero_joint_springs_us.neck.target_y = -0.200000003f;
        }
        hero_joint_springs_us.neck.target_x = fabs_asm(c) * 0.159999996f;
        hero_joint_springs_us.tail[0].target_z = -c * 0.349999994f;
        hero_joint_springs_us.tail[1].target_z = -c * 0.300000012f;
        hero_joint_springs_us.tail[2].target_z = -c * 0.300000012f;
        hero_joint_springs_us.tail[3].target_z = -c * 0.300000012f;
        return;
    }

    if (hero_us.state == 0x87) {
        f32 c;
        f32 a;
        f32 step;
        hero_root_spring_set_gains(0.0170000009f, 0.330000013f);
        hero_waist_spring_set_gains(0.0149999997f, 0.25f);
        hero_chest_spring_set_gains(0.0149999997f, 0.25f);
        hero_neck_spring_set_gains(0.00800000038f, 0.25f);
        c = hero_us.turn_left * 0.699999988f;
        if (1.20000005f < c) {
            c = 1.20000005f;
        } else if (c < -1.20000005f) {
            c = -1.20000005f;
        }
        hero_joint_springs_us.root.target_x = -c * 0.519999981f;
        if (0.280000001f < hero_joint_springs_us.root.target_x) {
            hero_joint_springs_us.root.target_x = 0.280000001f;
        } else if (hero_joint_springs_us.root.target_x < -0.280000001f) {
            hero_joint_springs_us.root.target_x = -0.280000001f;
        }
        hero_joint_springs_us.neck.target_z = c * 1.20000005f;
        hero_joint_springs_us.waist.target_z = c * 0.579999983f;
        hero_joint_springs_us.chest.target_x = c * -0.280000001f;
        if (0.600000024f < hero_joint_springs_us.neck.target_z) {
            hero_joint_springs_us.neck.target_z = 0.600000024f;
        } else if (hero_joint_springs_us.neck.target_z < -0.600000024f) {
            hero_joint_springs_us.neck.target_z = -0.600000024f;
        }
        hero_joint_springs_us.neck.target_x = fabs_asm(c) * 0.159999996f;
        hero_joint_springs_us.root.target_y = angle_add_us(hero_joint_springs_us.root.target_y, -DEG_TO_RAD(7.0f));
        if (0.100000001f < hero_us.stick_mag) {
            a = angle_sub_us(hero_us.move_angle, hero_us.rot.z);
            step = hero_us.stick_mag * DEG_TO_RAD(35.0f);
            hero_joint_springs_us.root.target_x = -fast_sin_us(a) * step;
            hero_joint_springs_us.root.target_y = angle_add_us(hero_joint_springs_us.root.target_y, fast_cos_us(a) * step);
            if (DEG_TO_RAD(27.0f) < hero_joint_springs_us.root.target_x) {
                hero_joint_springs_us.root.target_x = DEG_TO_RAD(27.0f);
            } else if (hero_joint_springs_us.root.target_x < -DEG_TO_RAD(27.0f)) {
                hero_joint_springs_us.root.target_x = -DEG_TO_RAD(27.0f);
            }
            if (DEG_TO_RAD(27.0f) < hero_joint_springs_us.root.target_y) {
                hero_joint_springs_us.root.target_y = DEG_TO_RAD(27.0f);
            } else if (hero_joint_springs_us.root.target_y < -DEG_TO_RAD(27.0f)) {
                hero_joint_springs_us.root.target_y = -DEG_TO_RAD(27.0f);
            }
        }
        hero_joint_springs_us.other_clavicle.gain = 0.0250000004f;
        hero_joint_springs_us.other_clavicle.damping = 0.370000005f;
        hero_joint_springs_us.gun_clavicle.gain = 0.0250000004f;
        hero_joint_springs_us.gun_clavicle.damping = 0.370000005f;
        {
            f32 lean;
            s32 arm_one = 1;
            s32 arm_two = 1;
            if (hero_us.hold_type == 1) {
                arm_two = 0;
            } else if (hero_us.hold_type == 2) {
                arm_one = 0;
                arm_two = 0;
            }
            lean = angle_add_us(hero_us.vel.z * 5.0f, DEG_TO_RAD(17.0f));
            if (arm_one != 0) {
                hero_joint_springs_us.other_clavicle.target_z = -DEG_TO_RAD(20.0f);
                hero_joint_springs_us.other_clavicle.target_x = -lean;
                if (DEG_TO_RAD(35.0f) < -lean) {
                    hero_joint_springs_us.other_clavicle.target_x = DEG_TO_RAD(35.0f);
                } else if (-lean < -DEG_TO_RAD(35.0f)) {
                    hero_joint_springs_us.other_clavicle.target_x = -DEG_TO_RAD(35.0f);
                }
            }
            if (arm_two != 0) {
                hero_joint_springs_us.gun_clavicle.target_x = lean;
                hero_joint_springs_us.gun_clavicle.target_z = DEG_TO_RAD(20.0f);
                if (DEG_TO_RAD(35.0f) < lean) {
                    hero_joint_springs_us.gun_clavicle.target_x = DEG_TO_RAD(35.0f);
                } else if (lean < -DEG_TO_RAD(35.0f)) {
                    hero_joint_springs_us.gun_clavicle.target_x = -DEG_TO_RAD(35.0f);
                }
            }
        }
        hero_joint_springs_us.neck.target_y = -hero_us.vel.z * 7.69999981f;
        if (DEG_TO_RAD(37.0f) < hero_joint_springs_us.neck.target_y) {
            hero_joint_springs_us.neck.target_y = DEG_TO_RAD(37.0f);
        } else if (hero_joint_springs_us.neck.target_y < -DEG_TO_RAD(37.0f)) {
            hero_joint_springs_us.neck.target_y = -DEG_TO_RAD(37.0f);
        }
        hero_joint_springs_us.tail[0].target_z = -c * 0.349999994f;
        hero_joint_springs_us.tail[1].target_z = -c * 0.300000012f;
        hero_joint_springs_us.tail[2].target_z = -c * 0.300000012f;
        hero_joint_springs_us.tail[3].target_z = -c * 0.300000012f;
        return;
    }

    if (hero_us.state_type == 2 || hero_us.state_type == 4) {
        f32 c;
        hero_root_spring_set_gains(0.0399999991f, 0.200000003f);
        hero_waist_spring_set_gains(0.0399999991f, 0.200000003f);
        hero_chest_spring_set_gains(0.0399999991f, 0.200000003f);
        hero_neck_spring_set_gains(0.0199999996f, 0.200000003f);
        c = hero_us.turn_left;
        if (1.39999998f < c) {
            c = 1.39999998f;
        } else if (c < -1.39999998f) {
            c = -1.39999998f;
        }
        hero_joint_springs_us.waist.target_z = c * 0.289999992f;
        hero_joint_springs_us.chest.target_x = c * -0.270000011f;
        hero_joint_springs_us.neck.target_z = c * 0.870000005f;
        hero_joint_springs_us.tail[0].target_z = -c * 0.349999994f;
        hero_joint_springs_us.tail[1].target_z = -c * 0.300000012f;
        hero_joint_springs_us.tail[2].target_z = -c * 0.300000012f;
        hero_joint_springs_us.tail[3].target_z = -c * 0.300000012f;
    }
}
/* localdecomp:end func_L01_004EF060 */
