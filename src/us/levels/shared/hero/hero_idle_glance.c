#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/hero_types.h"

extern struct Hero hero_us;
extern s32 hero_item_in_slot(s32 slot);
extern struct HeroJointSpring hero_joint_springs_us[];
extern f32 approach_float_us(f32 *, f32, f32);
extern f32 rand_range_us(f32, f32);
extern s32 rand_int_us(s32, s32);

/* localdecomp:start func_L01_004E2A30 */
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
    struct Moby *body_moby;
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
extern void hero_glance_reset(void);
extern void hero_waist_spring_set_gains(f32 a, f32 b);
extern void hero_neck_spring_set_gains(f32 a, f32 b);
extern s32 timer_tick_us(s32 *timer);
extern f32 rand_range_signed_us(f32 a, f32 b);
extern f32 lerp_us(f32 a, f32 b, f32 t);

/*
 * Idle glances on the neck and waist springs at random targets and times; firing or with a gun
 * target, zeroes them (gains 0.03, 0.2); facing a wall close ahead, looks up at it.
 */
void hero_idle_glance_us(void) {
    s32 turn_waist;
    f32 pitch;
    f32 cap;
    f32 t;
    s32 timer;

    if (cheat_big_clank_us != 0 && (*(HeroIdleGlance *)&(*(struct Hero *)&hero_us)).back_clank != 0) {
        (*(HeroIdleGlanceHeroJointSprings *)hero_joint_springs_us).clank.one = big_clank_scale_us;
    }
    (*(HeroIdleGlanceHeroJointSprings *)hero_joint_springs_us).head.one = hero_head_scale_us;
    if (cheat_big_head_us != 0) {
        approach_float_us(&hero_head_scale_us, 1.57000005f, 0.0500000007f);
    } else {
        approach_float_us(&hero_head_scale_us, 0.875f, 0.0500000007f);
    }
    if ((*(HeroIdleGlance *)&(*(struct Hero *)&hero_us)).idle_time <= 19) {
        return;
    }
    if (hero_us.firing != 0 || hero_us.aimed_target != 0) {
        hero_glance_reset();
        hero_neck_spring_set_gains(0.03f, 0.2f);
        hero_waist_spring_set_gains(0.03f, 0.2f);
        (*(HeroIdleGlance *)&(*(struct Hero *)&hero_us)).glance_timer = rand_int_us(90, 120);
        hero_us.fidget_cooldown = rand_int_us(90, 120);
        return;
    }
    /* a wall close ahead: looks up at it */
    if ((*(HeroIdleGlance *)&(*(struct Hero *)&hero_us)).wall_valid != 0 && (*(HeroIdleGlance *)&(*(struct Hero *)&hero_us)).wall_distance > 1.39999998f &&
        (*(HeroIdleGlance *)&(*(struct Hero *)&hero_us)).wall_height > 1.0f) {
        hero_neck_spring_set_gains(0.015f, 0.3f);
        /* 11 deg and 1.5 deg a unit away, at most 27 deg */
        pitch = (*(HeroIdleGlance *)&(*(struct Hero *)&hero_us)).wall_distance * (90.0f / 60.0f) * 0.0174532924f + DEG_TO_RAD(11.0f);
        if (pitch > DEG_TO_RAD(27.0f)) {
            pitch = DEG_TO_RAD(27.0f);
        }
        cap = (1.0f - (*(HeroIdleGlance *)&(*(struct Hero *)&hero_us)).wall_clearance) * 35.0f * (3.1415927f / 180.0f);
        if (cap < pitch) {
            pitch = cap;
        }
        (*(HeroIdleGlanceHeroJointSprings *)hero_joint_springs_us).neck.target_y = pitch;
        hero_waist_spring_set_gains(0.008f, 0.3f);
        (*(HeroIdleGlanceHeroJointSprings *)hero_joint_springs_us).waist.target_y = (*(HeroIdleGlanceHeroJointSprings *)hero_joint_springs_us).neck.target_y * 0.699999988f;
        return;
    }
    turn_waist = hero_item_in_slot(0) != 0x2F;
    if (hero_us.state != 0) {
        return;
    }
    if (!(hero_us.body_moby->cur_seq < 3 || hero_us.body_moby->cur_seq == 0x35) ||
        hero_us.look_at_list != 0) {
        return;
    }
    if (hero_us.body_moby->cur_seq == 1 || hero_us.body_moby->cur_seq == 2) {
        (*(HeroIdleGlance *)&(*(struct Hero *)&hero_us)).glance_timer = rand_int_us(40, 70);
    }
    /* a new glance when the timer runs out */
    if (timer_tick_us(&hero_us.idle_timer) != 0) {
        (*(HeroIdleGlance *)&(*(struct Hero *)&hero_us)).glance_pitch = -rand_range_us(-DEG_TO_RAD(9.0f), DEG_TO_RAD(25.0f));
        if ((*(HeroIdleGlance *)&(*(struct Hero *)&hero_us)).wall_height < 1.5f) {
            (*(HeroIdleGlance *)&(*(struct Hero *)&hero_us)).glance_yaw = rand_range_signed_us(DEG_TO_RAD(50.0f), DEG_TO_RAD(70.0f));
        } else {
            (*(HeroIdleGlance *)&(*(struct Hero *)&hero_us)).glance_yaw = rand_range_signed_us(DEG_TO_RAD(20.0f), DEG_TO_RAD(57.0f));
        }
        t = rand_range_us(0.0f, 1.0f);
        (*(HeroIdleGlance *)&(*(struct Hero *)&hero_us)).glance_gain = lerp_us(0.0149999997f, 0.00700000022f, t);
        (*(HeroIdleGlance *)&(*(struct Hero *)&hero_us)).glance_damping = lerp_us(0.289999992f, 0.300000012f, t);
        /* 90-200 frames to the next, and up to 80 more the longer it lasts */
        timer = rand_int_us(90, 200);
        t *= 80.0f;
        (*(HeroIdleGlance *)&(*(struct Hero *)&hero_us)).glance_timer = timer + (s32)t;
    }
    if (hero_us.body_moby->cur_seq == 1 || hero_us.body_moby->cur_seq == 2) {
        if ((*(HeroIdleGlance *)&(*(struct Hero *)&hero_us)).glance_yaw > DEG_TO_RAD(20.0f)) {
            (*(HeroIdleGlance *)&(*(struct Hero *)&hero_us)).glance_yaw = DEG_TO_RAD(20.0f);
        } else if ((*(HeroIdleGlance *)&(*(struct Hero *)&hero_us)).glance_yaw < -DEG_TO_RAD(20.0f)) {
            (*(HeroIdleGlance *)&(*(struct Hero *)&hero_us)).glance_yaw = -DEG_TO_RAD(20.0f);
        }
        if ((*(HeroIdleGlance *)&(*(struct Hero *)&hero_us)).glance_pitch > (DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME)) {
            (*(HeroIdleGlance *)&(*(struct Hero *)&hero_us)).glance_pitch = DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME;
        }
        if ((*(HeroIdleGlance *)&(*(struct Hero *)&hero_us)).glance_pitch < 0.0f) {
            (*(HeroIdleGlance *)&(*(struct Hero *)&hero_us)).glance_pitch = 0.0f;
        }
    }
    hero_neck_spring_set_gains((*(HeroIdleGlance *)&(*(struct Hero *)&hero_us)).glance_gain, (*(HeroIdleGlance *)&(*(struct Hero *)&hero_us)).glance_damping);
    (*(HeroIdleGlanceHeroJointSprings *)hero_joint_springs_us).neck.target_z = (*(HeroIdleGlance *)&(*(struct Hero *)&hero_us)).glance_yaw;
    (*(HeroIdleGlanceHeroJointSprings *)hero_joint_springs_us).neck.target_y = (*(HeroIdleGlance *)&(*(struct Hero *)&hero_us)).glance_pitch;
    if (turn_waist) {
        hero_waist_spring_set_gains(0.008f, 0.3f);
        (*(HeroIdleGlanceHeroJointSprings *)hero_joint_springs_us).waist.target_z = (*(HeroIdleGlanceHeroJointSprings *)hero_joint_springs_us).neck.target_z * 0.519999981f;
        (*(HeroIdleGlanceHeroJointSprings *)hero_joint_springs_us).waist.target_y = (*(HeroIdleGlanceHeroJointSprings *)hero_joint_springs_us).neck.target_y * 0.550000012f;
    }
}
/* localdecomp:end func_L01_004E2A30 */
