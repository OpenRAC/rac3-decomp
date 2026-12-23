#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_004E64C0 (src/levels/shared/L01_004DF428.c) */
typedef struct { u8 pad[0xB0]; } JointSpringBytes;
typedef struct {
    u8 pad0[4688];
    s32 f1250;
    u8 pad1254[36];
    s32 f1278;
    u8 pad127C[4932];
    s32 f25C0;
} HeroBlock;
extern HeroBlock hero_us;
extern s32 hero_item_in_slot(s32 slot);
extern JointSpringBytes hero_joint_springs_us[];
extern JointSpringBytes hero_joint_springs_us[];
extern HeroBlock hero_us;
extern HeroBlock hero_us;
extern HeroBlock hero_us;
extern HeroBlock hero_us;
extern HeroBlock hero_us;
extern HeroBlock hero_us;
extern HeroBlock hero_us;
extern f32 func_003893C8(f32, f32);
extern JointSpringBytes hero_joint_springs_us[];
extern JointSpringBytes hero_joint_springs_us[];
extern JointSpringBytes hero_joint_springs_us[];
extern JointSpringBytes hero_joint_springs_us[];
extern float func_003887C8(char *source, short *table);
extern short coll_hit_point_us_l01[];

/* localdecomp:start func_L01_004E26F8 */
typedef struct {
    u8 pad0[0x60];
    f32 target_x;
    f32 target_y;
    f32 target_z;
    u8 pad6C[0xA4 - 0x6C];
    f32 gain;
    f32 damping;
    f32 one;
} Spring_4E64C0;
/* the hero's joint springs (43, from `hero_joint_springs_us`) */
typedef struct {
    Spring_4E64C0 root;
    Spring_4E64C0 waist;
    Spring_4E64C0 others[6];
    Spring_4E64C0 other_clavicle;
    Spring_4E64C0 gun_clavicle;
} Springs_4E64C0;
typedef struct {
    u8 pad0[0x204];
    f32 radius;
} HeroCylinder;
typedef struct {
    u8 pad0[0x222];
    s16 no_gun_raise;
    u8 pad224[0x15A0 - 0x224];
    f32 look_cam_pitch;
    u8 pad15A4[0x16B0 - 0x15A4];
    s32 camera_mode;
    u8 pad16B4[0x25E9 - 0x16B4];
    u8 firing;
    u8 pad25EA[0x25EC - 0x25EA];
    u8 hold_type; /* 0 none, 1 one hand, 2 both */
    u8 pad25ED[0x25F0 - 0x25ED];
    u8 no_hold; /* on ledges */
    u8 pad25F1[0x2874 - 0x25F1];
    s16 gun_arm_raised;
} HeroGunArm;
extern HeroCylinder hero_position_us;
extern s32 coll_hit_moby_us[];
extern s32 func_003BF5E0(s32 moby);
extern int hero_wall_probe(float *out, float scale, float amount);

/* hero_gun_arm_raise: with a gun in hand, a ray 0.57 u up (0.7 firing) to 1.3 u ahead; a hit
   raises the gun arm by -70 deg x 1.25 x (1.3 - d) / 1.3, clamped to -30..-70 deg, and sets
   gun_arm_raised. In lock-strafe the arm follows the camera pitch (-80..45 deg) instead. Past
   35 deg the waist bends back for the rest; items 0x3F and 0x97 roll the arm too. */
void hero_gun_arm_raise_us(void) {
    f32 pitch;
    f32 roll;
    f32 height;
    s32 item;

    (*(HeroGunArm *)&hero_us).gun_arm_raised = 0;
    if ((*(HeroGunArm *)&hero_us).hold_type == 0 || (*(HeroGunArm *)&hero_us).no_gun_raise != 0 ||
        (*(HeroGunArm *)&hero_us).no_hold != 0) {
        return;
    }
    /* the ray: 0.57 u up, 0.7 firing, to 1.3 u ahead */
    height = (*(HeroGunArm *)&hero_us).firing ? 0.699999988f : 0.569999993f;
    pitch = 0.0f;
    if (hero_wall_probe(0, height, 1.29999995f)) {
        /* firing with a target that passes func_003BF5E0, the arm stays level but raised */
        if (!(*(HeroGunArm *)&hero_us).firing || coll_hit_moby_us[0] == 0 || !func_003BF5E0(coll_hit_moby_us[0])) {
            f32 d = func_003887C8((char *)&hero_position_us, coll_hit_point_us_l01) - hero_position_us.radius;
            pitch = (1.29999995f - d) / 1.29999995f * 1.25f * -1.22173047f;
            if (pitch > -0.52359879f) {
                pitch = -0.52359879f;
            }
            if (pitch < -1.22173047f) {
                pitch = -1.22173047f;
            }
        }
        (*(HeroGunArm *)&hero_us).gun_arm_raised = 1;
    }
    /* lock-strafe: the camera's pitch, where it raises the arm more */
    if ((*(HeroGunArm *)&hero_us).camera_mode == 1) {
        f32 down = -1.39626336f;
        f32 up = 0.785398185f;
        f32 camera = (*(HeroGunArm *)&hero_us).look_cam_pitch;
        if ((*(HeroGunArm *)&hero_us).gun_arm_raised == 0 || camera < pitch) {
            pitch = camera;
            if (pitch > up) {
                pitch = up;
            } else if (pitch < down) {
                pitch = down;
            }
            (*(HeroGunArm *)&hero_us).gun_arm_raised = 0;
        }
    }
    if (pitch == 0.0f) {
        return;
    }
    /* past 35 deg up the waist bends back for the rest */
    if (pitch < -0.610865235f) {
        (*(Springs_4E64C0 *)hero_joint_springs_us).waist.gain = 0.05f;
        (*(Springs_4E64C0 *)hero_joint_springs_us).waist.damping = 0.3f;
        (*(Springs_4E64C0 *)hero_joint_springs_us).waist.target_y = func_003893C8(pitch, -0.610865235f);
        pitch = -0.610865235f;
    }
    (*(Springs_4E64C0 *)hero_joint_springs_us).gun_clavicle.gain = 0.05f;
    (*(Springs_4E64C0 *)hero_joint_springs_us).gun_clavicle.damping = 0.3f;
    roll = 0.0f;
    item = hero_item_in_slot(0);
    /* items 0x3F and 0x97 roll the arm too */
    if (item == 0x3F || item == 0x97) {
        roll = pitch * 0.00997330993f;
        if (roll > 0.69813168f) {
            roll = 0.69813168f;
        }
    }
    (*(Springs_4E64C0 *)hero_joint_springs_us).gun_clavicle.target_y = pitch;
    (*(Springs_4E64C0 *)hero_joint_springs_us).gun_clavicle.target_x = roll;
    /* a gun in both hands: the other clavicle too */
    if ((*(HeroGunArm *)&hero_us).hold_type == 2) {
        (*(Springs_4E64C0 *)hero_joint_springs_us).other_clavicle.gain = (*(Springs_4E64C0 *)hero_joint_springs_us).gun_clavicle.gain;
        (*(Springs_4E64C0 *)hero_joint_springs_us).other_clavicle.damping = (*(Springs_4E64C0 *)hero_joint_springs_us).gun_clavicle.damping;
        (*(Springs_4E64C0 *)hero_joint_springs_us).other_clavicle.target_y = pitch;
        (*(Springs_4E64C0 *)hero_joint_springs_us).other_clavicle.target_x = roll;
    }
}
/* localdecomp:end func_L01_004E26F8 */
