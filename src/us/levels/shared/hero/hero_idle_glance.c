#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_004E67F8 (src/levels/shared/L01_004DF428.c) */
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
extern f32 func_003BEBF8(f32 *, f32, f32);
extern f32 func_003BEBF8(f32 *, f32, f32);
extern HeroBlock hero_us;
extern f32 func_0037E250(f32, f32);
extern f32 func_0037E250(f32, f32);
extern s32 func_0037E208(s32, s32);
extern JointSpringBytes hero_joint_springs_us[];
extern JointSpringBytes hero_joint_springs_us[];
extern JointSpringBytes hero_joint_springs_us[];
extern JointSpringBytes hero_joint_springs_us[];

/* localdecomp:start func_L01_004E2A30 */
typedef struct {
    u8 pad0[0x60];
    f32 target_x;
    f32 target_y;
    f32 target_z;
    u8 pad6C[0xA4 - 0x6C];
    f32 gain;
    f32 damping;
    f32 one; /* the joint's scale */
} JointSpring;
/* the hero's joint springs (43, from `hero_joint_springs_us`) */
typedef struct {
    JointSpring root;
    JointSpring waist;
    JointSpring chest;
    JointSpring neck;
    JointSpring others[13];
    JointSpring head;
    JointSpring clank;
} HeroJointSprings;
typedef struct {
    u8 pad0[0x43];
    u8 sequence;
} Moby_4E67F8;
typedef struct {
    u8 pad0[0x1E8];
    s32 idle_time;
    u8 pad1EC[0x208 - 0x1EC];
    s16 fidget_gap;
    u8 pad20A[0x298 - 0x20A];
    f32 wall_height;
    u8 pad29C[0x2A8 - 0x29C];
    f32 wall_distance;
    f32 wall_clearance;
    s32 wall_valid;
    u8 pad2B4[0xBD8 - 0x2B4];
    s32 aim_target;
    u8 padBDC[0x1174 - 0xBDC];
    f32 glance_pitch;
    f32 glance_yaw;
    u8 pad117C[0x1180 - 0x117C];
    s32 glance_timer;
    f32 glance_gain;
    f32 glance_damping;
    u8 pad118C[0x12F4 - 0x118C];
    s32 back_clank;
    u8 pad12F8[0x25C0 - 0x12F8];
    Moby_4E67F8 *body_moby;
    s32 state;
    u8 pad25C8[0x25E9 - 0x25C8];
    u8 firing;
    u8 pad25EA[0x27FC - 0x25EA];
    s32 look_at;
} HeroIdleGlance;
extern u8 cheat_big_clank_us; /* a cheat: a big Clank */
extern u8 cheat_big_head_us; /* a cheat: a big head */
__asm__(".extern D_L01_001DBD78, 4");
extern f32 hero_head_scale_us __attribute__((section(".sdata"))); /* the head's scale */
extern f32 big_clank_scale_us __attribute__((section(".sdata"))); /* Clank's scale */
extern f32 func_003BEBF8(f32 *, f32, f32);
extern void hero_glance_reset(void);
extern void hero_waist_spring_set_gains(f32 a, f32 b);
extern void hero_neck_spring_set_gains(f32 a, f32 b);
extern s32 func_0037E208(s32, s32);
extern s32 hero_item_in_slot(s32 slot);
extern s32 func_00388398(s32 *timer);
extern f32 func_0037E250(f32, f32);
extern f32 rand_range_signed(f32 a, f32 b);
extern f32 func_003BEB48(f32 a, f32 b, f32 t);

/* hero_idle_glance: idle glances on the neck and waist springs at random targets and times;
   firing or with a gun target, zeroes them (gains 0.03, 0.2); facing a wall close ahead,
   looks up at it. */
void hero_idle_glance_us(void) {
    s32 turn_waist;
    f32 pitch;
    f32 cap;
    f32 t;
    s32 timer;

    if (cheat_big_clank_us != 0 && (*(HeroIdleGlance *)&hero_us).back_clank != 0) {
        (*(HeroJointSprings *)hero_joint_springs_us).clank.one = big_clank_scale_us;
    }
    (*(HeroJointSprings *)hero_joint_springs_us).head.one = hero_head_scale_us;
    if (cheat_big_head_us != 0) {
        func_003BEBF8(&hero_head_scale_us, 1.57000005f, 0.0500000007f);
    } else {
        func_003BEBF8(&hero_head_scale_us, 0.875f, 0.0500000007f);
    }
    if ((*(HeroIdleGlance *)&hero_us).idle_time <= 19) {
        return;
    }
    if ((*(HeroIdleGlance *)&hero_us).firing != 0 || (*(HeroIdleGlance *)&hero_us).aim_target != 0) {
        hero_glance_reset();
        hero_neck_spring_set_gains(0.03f, 0.2f);
        hero_waist_spring_set_gains(0.03f, 0.2f);
        (*(HeroIdleGlance *)&hero_us).glance_timer = func_0037E208(90, 120);
        (*(HeroIdleGlance *)&hero_us).fidget_gap = func_0037E208(90, 120);
        return;
    }
    /* a wall close ahead: looks up at it */
    if ((*(HeroIdleGlance *)&hero_us).wall_valid != 0 && (*(HeroIdleGlance *)&hero_us).wall_distance > 1.39999998f &&
        (*(HeroIdleGlance *)&hero_us).wall_height > 1.0f) {
        hero_neck_spring_set_gains(0.015f, 0.3f);
        /* 11 deg and 1.5 deg a unit away, at most 27 deg */
        pitch = (*(HeroIdleGlance *)&hero_us).wall_distance * 1.5f * 0.0174532924f + 0.191986218f;
        if (pitch > 0.471238881f) {
            pitch = 0.471238881f;
        }
        cap = (1.0f - (*(HeroIdleGlance *)&hero_us).wall_clearance) * 35.0f * 0.0174532924f;
        if (cap < pitch) {
            pitch = cap;
        }
        (*(HeroJointSprings *)hero_joint_springs_us).neck.target_y = pitch;
        hero_waist_spring_set_gains(0.008f, 0.3f);
        (*(HeroJointSprings *)hero_joint_springs_us).waist.target_y = (*(HeroJointSprings *)hero_joint_springs_us).neck.target_y * 0.699999988f;
        return;
    }
    turn_waist = hero_item_in_slot(0) != 0x2F;
    if ((*(HeroIdleGlance *)&hero_us).state != 0) {
        return;
    }
    if (!((*(HeroIdleGlance *)&hero_us).body_moby->sequence < 3 || (*(HeroIdleGlance *)&hero_us).body_moby->sequence == 0x35) ||
        (*(HeroIdleGlance *)&hero_us).look_at != 0) {
        return;
    }
    if ((*(HeroIdleGlance *)&hero_us).body_moby->sequence == 1 || (*(HeroIdleGlance *)&hero_us).body_moby->sequence == 2) {
        (*(HeroIdleGlance *)&hero_us).glance_timer = func_0037E208(40, 70);
    }
    /* a new glance when the timer runs out */
    if (func_00388398(&(*(HeroIdleGlance *)&hero_us).glance_timer) != 0) {
        (*(HeroIdleGlance *)&hero_us).glance_pitch = -func_0037E250(-0.157079637f, 0.436332315f);
        if ((*(HeroIdleGlance *)&hero_us).wall_height < 1.5f) {
            (*(HeroIdleGlance *)&hero_us).glance_yaw = rand_range_signed(0.872664630f, 1.22173047f);
        } else {
            (*(HeroIdleGlance *)&hero_us).glance_yaw = rand_range_signed(0.349065840f, 0.994837642f);
        }
        t = func_0037E250(0.0f, 1.0f);
        (*(HeroIdleGlance *)&hero_us).glance_gain = func_003BEB48(0.0149999997f, 0.00700000022f, t);
        (*(HeroIdleGlance *)&hero_us).glance_damping = func_003BEB48(0.289999992f, 0.300000012f, t);
        /* 90-200 frames to the next, and up to 80 more the longer it lasts */
        timer = func_0037E208(90, 200);
        t *= 80.0f;
        (*(HeroIdleGlance *)&hero_us).glance_timer = timer + (s32)t;
    }
    if ((*(HeroIdleGlance *)&hero_us).body_moby->sequence == 1 || (*(HeroIdleGlance *)&hero_us).body_moby->sequence == 2) {
        if ((*(HeroIdleGlance *)&hero_us).glance_yaw > 0.349065840f) {
            (*(HeroIdleGlance *)&hero_us).glance_yaw = 0.349065840f;
        } else if ((*(HeroIdleGlance *)&hero_us).glance_yaw < -0.349065840f) {
            (*(HeroIdleGlance *)&hero_us).glance_yaw = -0.349065840f;
        }
        if ((*(HeroIdleGlance *)&hero_us).glance_pitch > 0.261799395f) {
            (*(HeroIdleGlance *)&hero_us).glance_pitch = 0.261799395f;
        }
        if ((*(HeroIdleGlance *)&hero_us).glance_pitch < 0.0f) {
            (*(HeroIdleGlance *)&hero_us).glance_pitch = 0.0f;
        }
    }
    hero_neck_spring_set_gains((*(HeroIdleGlance *)&hero_us).glance_gain, (*(HeroIdleGlance *)&hero_us).glance_damping);
    (*(HeroJointSprings *)hero_joint_springs_us).neck.target_z = (*(HeroIdleGlance *)&hero_us).glance_yaw;
    (*(HeroJointSprings *)hero_joint_springs_us).neck.target_y = (*(HeroIdleGlance *)&hero_us).glance_pitch;
    if (turn_waist) {
        hero_waist_spring_set_gains(0.008f, 0.3f);
        (*(HeroJointSprings *)hero_joint_springs_us).waist.target_z = (*(HeroJointSprings *)hero_joint_springs_us).neck.target_z * 0.519999981f;
        (*(HeroJointSprings *)hero_joint_springs_us).waist.target_y = (*(HeroJointSprings *)hero_joint_springs_us).neck.target_y * 0.550000012f;
    }
}
/* localdecomp:end func_L01_004E2A30 */
