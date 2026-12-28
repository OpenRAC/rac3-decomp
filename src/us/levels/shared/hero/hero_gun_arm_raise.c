#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/globals_gameplay.h"
#include "structs/hero_types.h"

extern struct Hero hero_us;
extern s32 hero_item_in_slot(s32 slot);
extern struct HeroJointSpring hero_joint_springs_us[];
extern f32 angle_sub_us(f32, f32);
extern float vec_distance_us(char *source, short *table);
extern short coll_hit_point_us_l01[];

/* localdecomp:start func_L01_004E26F8 */
extern struct HeroPosition hero_position_us;
extern s32 coll_hit_moby_us[];
extern s32 moby_is_class_500_to_540_us(s32 moby);
extern int hero_wall_probe(float *out, float scale, float amount);

/*
 * With a gun in hand, a ray 0.57 u up (0.7 firing) to 1.3 u ahead; a hit raises the gun arm by -70
 * deg x 1.25 x (1.3 - d) / 1.3, clamped to -30..-70 deg, and sets gun_arm_raised. In lock-strafe
 * the arm follows the camera pitch (-80..45 deg) instead. Past 35 deg the waist bends back for the
 * rest; items 0x3F and 0x97 roll the arm too.
 */
void hero_gun_arm_raise_us(void) {
    f32 pitch;
    f32 roll;
    f32 height;
    s32 item;

    hero_us.gun_points_up = 0;
    if (hero_us.hold_type == 0 || hero_us.unk_222 != 0 ||
        hero_us.no_hold != 0) {
        return;
    }
    /* the ray: 0.57 u up, 0.7 firing, to 1.3 u ahead */
    height = hero_us.firing ? 0.699999988f : 0.569999993f;
    pitch = 0.0f;
    if (hero_wall_probe(0, height, 1.29999995f)) {
        /* firing with a target that passes `moby_is_class_500_to_540_us`, the arm stays level but raised */
        if (!hero_us.firing || coll_hit_moby_us[0] == 0 || !moby_is_class_500_to_540_us(coll_hit_moby_us[0])) {
            f32 d = vec_distance_us((char *)&hero_position_us, coll_hit_point_us_l01) - hero_position_us.radius;
#ifdef VERSION_KR
            {
                f32 part = 1.29999995f - d;
                part = part / 1.29999995f * 1.25f;
                pitch = part * -DEG_TO_RAD(70.0f);
            }
#else
            pitch = (1.29999995f - d) / 1.29999995f * 1.25f * -DEG_TO_RAD(70.0f);
#endif
            if (pitch > -DEG_TO_RAD(30.0f)) {
                pitch = -DEG_TO_RAD(30.0f);
            }
            if (pitch < -DEG_TO_RAD(70.0f)) {
                pitch = -DEG_TO_RAD(70.0f);
            }
        }
        hero_us.gun_points_up = 1;
    }
    /* lock-strafe: the camera's pitch, where it raises the arm more */
    if (hero_us.look_cam_mode == 1) {
        f32 down = -DEG_TO_RAD(80.0f);
        f32 up = DEG_TO_RAD(45.0f);
        f32 camera = hero_us.look_cam_pitch;
        if (hero_us.gun_points_up == 0 || camera < pitch) {
            pitch = camera;
            if (pitch > up) {
                pitch = up;
            } else if (pitch < down) {
                pitch = down;
            }
            hero_us.gun_points_up = 0;
        }
    }
    if (pitch == 0.0f) {
        return;
    }
    /* past 35 deg up the waist bends back for the rest */
    if (pitch < -DEG_TO_RAD(35.0f)) {
        (*(HeroDamageFlashSprings *)hero_joint_springs_us).waist.gain = 0.05f;
        (*(HeroDamageFlashSprings *)hero_joint_springs_us).waist.damping = 0.3f;
        (*(HeroDamageFlashSprings *)hero_joint_springs_us).waist.target_y = angle_sub_us(pitch, -DEG_TO_RAD(35.0f));
        pitch = -DEG_TO_RAD(35.0f);
    }
    (*(HeroDamageFlashSprings *)hero_joint_springs_us).gun_clavicle.gain = 0.05f;
    (*(HeroDamageFlashSprings *)hero_joint_springs_us).gun_clavicle.damping = 0.3f;
    roll = 0.0f;
    item = hero_item_in_slot(0);
    /* items 0x3F and 0x97 roll the arm too */
    if (item == 0x3F || item == 0x97) {
        roll = pitch * BY_VERSION(0.00997330993f, 0.00997330993f, 0.00997331179f);
        if (roll > DEG_TO_RAD(40.0f)) {
            roll = DEG_TO_RAD(40.0f);
        }
    }
    (*(HeroDamageFlashSprings *)hero_joint_springs_us).gun_clavicle.target_y = pitch;
    (*(HeroDamageFlashSprings *)hero_joint_springs_us).gun_clavicle.target_x = roll;
    /* a gun in both hands: the other clavicle too */
    if (hero_us.hold_type == 2) {
        (*(HeroDamageFlashSprings *)hero_joint_springs_us).other_clavicle.gain = (*(HeroDamageFlashSprings *)hero_joint_springs_us).gun_clavicle.gain;
        (*(HeroDamageFlashSprings *)hero_joint_springs_us).other_clavicle.damping = (*(HeroDamageFlashSprings *)hero_joint_springs_us).gun_clavicle.damping;
        (*(HeroDamageFlashSprings *)hero_joint_springs_us).other_clavicle.target_y = pitch;
        (*(HeroDamageFlashSprings *)hero_joint_springs_us).other_clavicle.target_x = roll;
    }
}
/* localdecomp:end func_L01_004E26F8 */
