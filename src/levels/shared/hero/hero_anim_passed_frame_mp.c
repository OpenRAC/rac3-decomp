#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/mp_hero.h"
#include "structs/hero_types.h"
#include "structs/hero.h"

typedef struct {
    /* 0x000 */ u8 pad[288];
    /* 0x120 */ u8 sub[4020 - 288];
    /* 0xFB4 */ f32 f;
} S630;

typedef struct {
    /* 0x0000 */ u8 pad0[0xFB0];
    /* 0x0FB0 */ f32 target_speed;
    /* 0x0FB4 */ u8 pad1[0x2468 - 0xFB4];
    /* 0x2468 */ f32 stick_mag;
} S_00633160;

typedef struct {
    u8 pad0[0x474];
    s32 mode;
    s32 kind;
    u8 pad1[0x142F - 0x47C];
    u8 alternate;
    u8 pad2[0x1A07 - 0x1430];
    u8 special;
    u8 pad3[0x2468 - 0x1A08];
    f32 speed;
} View;

/* declared by functions of L39_00632888.c, which this file was cut from */
extern void matrix_from_angles(GatlingVec4 *, GatlingVec4 *);
extern void vec4_transform(GatlingVec4 *out, void *a, void *b);

/* localdecomp:start func_L39_00632C48 */
/*
 * Returns 1 if the hero's animation frame has just passed the given frame: it is greater, by no
 * more than the step.
 */
s32 hero_anim_passed_frame_mp(struct MpHero *ratchet, f32 frame) {
    f32 anim_frame;
    s32 passed;

    anim_frame = ratchet->anim_frame;
    passed = 0;
    if (frame < anim_frame) {
        passed = 1;
        if (!((anim_frame - frame) <= (ratchet->anim_step))) {
            passed = 0;
        }
    }
    return passed;
}
/* localdecomp:end func_L39_00632C48 */

/* localdecomp:start func_L39_00632C80 */
extern float approach_float(float *, float, float);
/*
 * Eases two smoothed values towards the negated stick axes by at most step a frame, limits them to
 * -1..1 and copies them to out.
 */
void hero_smooth_stick_mp(struct MpHero *ratchet, float *out, float *smoothed, float step)
{
    float target[2];
    target[0] = -ratchet->stick.x;
    target[1] = -ratchet->stick.y;
    approach_float(smoothed + 2, target[0], step);
    if (smoothed[2] > 1.0f)
        smoothed[2] = 1.0f;
    if (smoothed[2] < -1.0f)
        smoothed[2] = -1.0f;
    out[0] = smoothed[2];
    approach_float(smoothed + 1, target[1], step);
    if (smoothed[1] > 1.0f)
        smoothed[1] = 1.0f;
    if (smoothed[1] < -1.0f)
        smoothed[1] = -1.0f;
    out[1] = smoothed[1];
}
/* localdecomp:end func_L39_00632C80 */

/* localdecomp:start func_L39_00632D78 */
#include "vu0.h"


typedef union {
    vu0_v4 v;
    u8 b[8];
    u32 w[2];
} HeroAnimPassedFrameHeroValueDecodeBuffer;

typedef struct {
    u8 pad0[0xB8];
    f32 yaw;
    u8 padBC[0x110 - 0xBC];
    f32 stick_x;
    f32 stick_y;
    u8 pad118[0x3E4 - 0x118];
    s16 lockon_strafing;
    u8 lockon_strafe_back;
    u8 direction;
    u8 pad3E8[0xFB0 - 0x3E8];
    f32 target_speed;
    u8 padFB4[0xFC0 - 0xFB4];
    u8 move_dir[0x10];
    f32 heading;
    u8 padFD4[0x1310 - 0xFD4];
    s32 look_cam_mode;
    u8 pad1314[0x19E4 - 0x1314];
    u8 state;
    u8 pad19E5[0x1A06 - 0x19E5];
    u8 gravity_mode;
    u8 pad1A07[0x23B8 - 0x1A07];
    f32 camera_yaw;
    u8 pad23BC[0x23C0 - 0x23BC];
    u8 unk_23C0[0x2468 - 0x23C0];
    f32 stick_amount;
    u8 pad246C[0x2524 - 0x246C];
    u8 *body_moby;
    u8 pad2528[0x2534 - 0x2528];
    void *unk_2534;
} HeroAnimPassedFrameHeroMp;

extern u8 hero_value_decode_table[];
extern f32 vec_length_xy(void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern f32 angle_add(f32, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_set_length(void *, f32);
extern void divide_vector_xyz(void *, void *, f32);
extern s32 pad_pressed_within(s32, s32, void *, void *);
extern s32 hero_held_item_mp(void *);
extern f32 hero_facing_yaw_mp(void *);
extern void hero_set_up_component_mp(void *, void *, void *, f32);

/* Turns the left stick into the hero's wanted movement: heading relative to the camera,
   direction vector, and a speed of the stick length times scale. In mode 1 a small off-axis
   input is zeroed. While strafing it also records which of four directions the stick points. */
void hero_stick_move_mp(void *object, s32 mode, f32 scale) {
    HeroAnimPassedFrameHeroMp *ratchet = object;
    vu0_v4 stick;
    HeroAnimPassedFrameHeroValueDecodeBuffer buf;
    f32 length;
    f32 x;
    f32 y;
    f32 zero;

    stick.x = ratchet->stick_x;
    stick.y = -ratchet->stick_y;
    if (mode == 1) {
        if (fabs_asm(stick.y) > 0.7f && fabs_asm(stick.x) < 0.12f) {
            stick.x = 0.0f;
        }
        if (fabs_asm(stick.x) > 0.7f && fabs_asm(stick.y) < 0.12f) {
            stick.y = 0.0f;
        }
    }
    length = vec_length_xy(&stick);
    if (length > 1.0f) {
        divide_vector_xyz(&stick, &stick, length);
    }
    if (stick.x == 0.0f && stick.y == 0.0f) {
        ratchet->target_speed = 0.0f;
        if (ratchet->gravity_mode) {
            ratchet->heading = hero_facing_yaw_mp(ratchet);
        } else {
            ratchet->heading = ratchet->yaw;
        }
        *(vu0_q *)&buf.v = 0;
        buf.v.x = 1.0f;
        vec_rotate_by_matrix(ratchet->move_dir, &buf, ratchet->body_moby + 0xC0);
        return;
    }
    ratchet->heading = fast_atan2(-stick.y, -stick.x);
    if (ratchet->lockon_strafing != 0 ||
        (ratchet->look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, ratchet->unk_2534) != 0 &&
         hero_held_item_mp(ratchet) != 10)) {
        u8 *q = &ratchet->state;
        u32 dec;
        s32 eq;
        if (*q == 0) {
            dec = 0;
        } else {
            u32 a;
            u32 b;
            s32 n;
            s32 k;
            s32 m;
            s32 i;
            u8 *d;

            n = *q;
            k = ((u32)q - n) & 7;
            m = n + 1;
            d = buf.b;
            for (i = 0; i < 40; i += 5) {
                *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
            }
            a = buf.w[0] ^ (u32)q;
            b = buf.w[1] ^ a;
            buf.w[0] = a;
            buf.w[1] = b;
            dec = b;
        }
        eq = dec == 0x10;
        if (!eq) {
            s32 direction = 2;
            f32 stick_angle = fast_atan2(stick.x, stick.y);
            if (angle_between(stick_angle, DEG_TO_RAD(90.0f)) < DEG_TO_RAD(45.0f)) {
                direction = 3;
            } else if (angle_between(stick_angle, 0.0f) < DEG_TO_RAD(45.0f)) {
                direction = 1;
            } else if (angle_between(stick_angle, DEG_TO_RAD(180.0f)) < DEG_TO_RAD(45.0f)) {
                direction = 0;
            }
            ratchet->direction = direction;
            if (direction == 3 && 0.15f < ratchet->stick_amount) {
                ratchet->lockon_strafe_back = 1;
            } else {
                ratchet->lockon_strafe_back = 0;
            }
        }
    }
    zero = 0.0f;
    ratchet->heading = angle_add(ratchet->heading, ratchet->camera_yaw);
    {
        f32 stick_x = stick.x;
        f32 stick_y = stick.y;
        stick.y = -stick_x;
        stick.x = -stick_y;
        stick.w = zero;
        stick.z = zero;
    }
    vec_rotate_by_matrix(ratchet->move_dir, &stick, ratchet->unk_23C0);
    hero_set_up_component_mp(ratchet, ratchet->move_dir, ratchet->move_dir, zero);
    ((void (*)(void *, void *, f32))vec_set_length)(ratchet->move_dir, ratchet->move_dir, 1.0f);
    ratchet->target_speed = scale * vec_length_xy(&stick);
}
/* localdecomp:end func_L39_00632D78 */

/* localdecomp:start func_L39_00633160 */
extern void hero_stick_move_mp(void *, s32, f32);


/* Runs the stick movement at scale 1 and, if that gives a speed, replaces it with the raw stick
   magnitude times 0.02 times the value at 0x246010. */
void hero_stick_move_scaled_mp(S_00633160 *ratchet) {
    hero_stick_move_mp(ratchet, 0, 1.0f);
    if (0.0f < ratchet->target_speed) {
        ratchet->target_speed = *(f32 *)0x246010 * 0.020000001f * ratchet->stick_mag;
    }
}
/* localdecomp:end func_L39_00633160 */

/* localdecomp:start func_L39_006331D0 */

extern void mat4_multiply(GatlingVec4 *, GatlingVec4 *, GatlingVec4 *);
extern void matrix_to_angles(GatlingVec4 *, GatlingVec4 *);

/* Rotates the hero's orientation angles by the extra rotation (x, y, z). */
void hero_rotate_mp(struct MpHero *ratchet, f32 x, f32 y, f32 z) {
    GatlingVec4 angles;
    GatlingVec4 extra[4];
    GatlingVec4 current[4];

    angles.f[0] = x;
    angles.f[1] = y;
    angles.f[2] = z;
    matrix_from_angles(extra, &angles);
    matrix_from_angles(current, &ratchet->rotation);
    mat4_multiply(current, current, extra);
    matrix_to_angles(current, &ratchet->rotation);
}
/* localdecomp:end func_L39_006331D0 */

/* localdecomp:start func_L39_00633250 */
extern void hero_rotate_mp(struct MpHero *m, f32 x, f32 y, f32 z);

extern f32 fast_atan2(f32 x, f32 y);
extern f32 angle_spring(f32 *out, void *a, void *b, f32 f0, f32 f1, f32 f2, f32 f3);

/* Springs the hero's yaw, within his own frame, towards the stick direction: gain, damping and
   cap set the spring, and spring_mode is its mode. */
void hero_turn_towards_local_mp(struct MpHero *ratchet, void *spring_mode, f32 gain, f32 damping, f32 cap) {
    GatlingVec4 local_stick;
    f32 turn;
    f32 target_yaw;
    f32 zero = 0.0f;
    vec4_transform(&local_stick, &ratchet->move_dir, &ratchet->inverse_matrix);
    target_yaw = fast_atan2(local_stick.f[0], local_stick.f[1]);
    turn = zero;
    ratchet->yaw_error = angle_spring(&turn, &ratchet->yaw_rate, spring_mode, target_yaw, gain, damping, cap);
    ((void (*)(struct MpHero *ratchet, f32 gain, f32 damping, f32 cap))hero_rotate_mp)(ratchet, zero, zero, turn);
}
/* localdecomp:end func_L39_00633250 */

/* localdecomp:start func_L39_00633308 */
extern void hero_turn_towards_local_mp(struct MpHero *self, void *arg, f32 a, f32 b, f32 c);

/* Turns the hero towards his wanted heading with an angle spring (gain, damping, cap). While
   +0x1310 is set and he is strafing or has pressed the button, without held item 10, the gain
   and cap are raised to minimum values. */
void hero_turn_towards_mp(View *view, s32 spring_mode, f32 gain, f32 damping, f32 cap) {
    struct MpHero *ratchet = (struct MpHero *)view;

    if (ratchet->look_cam_mode != 0) {
        if (view->special != 0 || pad_pressed_within(0x28, 2, 0, ratchet->pad) != 0) {
            if (hero_held_item_mp(view) != 10) {
                if (gain < 0.2880000174f) {
                    gain = 0.2880000174f;
                }
                if (cap < 1.0471977f) {
                    cap = 1.0471977f;
                }
            }
        }
    }
    if (ratchet->gravity_mode != 0) {
        ((void (*)(u8 *, f32, f32, f32, void *))hero_turn_towards_local_mp)(ratchet, gain, damping, cap, (void *)spring_mode);
    } else {
        ratchet->yaw_error = ((f32 (*)(f32 *, f32, void *, f32, f32, f32, void *))angle_spring)(&ratchet->rotation.z, ratchet->move_yaw, &ratchet->yaw_rate, gain, damping, cap, (void *)spring_mode);
    }
}
/* localdecomp:end func_L39_00633308 */

/* localdecomp:start func_L39_00633428 */
extern void hero_turn_towards_mp(View *, s32, f32, f32, f32);

/* Picks turn spring values from the stick magnitude (with other values for the alternate flag
   and for two kinds of the current entry) and turns the hero with them. */
void hero_turn_mp(View *ratchet)
{
    f32 stick = ratchet->speed;
    f32 gain;
    f32 damping;
    f32 cap;
    s32 kind;
    if (stick == 1.0f) {
        gain = 0.0316800028f;
    } else {
        gain = stick * 0.0288000014f;
        if (gain > 0.0316800028f)
            gain = 0.0316800028f;
        if (gain < 0.0144000007f)
            gain = 0.0144000007f;
    }
    if (ratchet->speed == 1.0f) {
        cap = 0.1117010787f;
    } else {
        cap = stick * 0.0767944902f;
        if (cap > 0.1117010787f)
            cap = 0.1117010787f;
        if (cap < 0.0383972451f)
            cap = 0.0383972451f;
    }
    damping = 0.3888000250f;
    if (ratchet->alternate) {
        gain = 0.0504000038f;
        cap = 0.2338741273f;
    }
    kind = -1;
    if (ratchet->mode == 2)
        kind = ratchet->kind;
    if (kind == 1 || kind == 9) {
        if (ratchet->special && !ratchet->alternate) {
            if (stick > 0.95f) {
                gain = 0.0244800020f;
                damping = 0.2592000067f;
                cap = 0.174532935f;
            } else {
                gain = stick * 0.0129600000f;
                damping = 0.2160000205f;
                cap = stick * 0.0942477882f;
            }
        }
    }
    hero_turn_towards_mp(ratchet, 0, gain, damping, cap);
}
/* localdecomp:end func_L39_00633428 */

/* localdecomp:start func_L39_00633620 */
extern f32 approach_float(f32 *, f32, f32);
/* Moves the hero's current speed towards the target speed, by step accel when speeding up and
   decel when slowing down. */
void hero_approach_speed_mp(struct MpHero *ratchet, f32 accel, f32 decel) {
    f32 target = ratchet->target_speed;
    if (ratchet->ground_speed < target) {
        approach_float(&ratchet->ground_speed, target, accel);
    } else {
        approach_float(&ratchet->ground_speed, target, decel);
    }
}
/* localdecomp:end func_L39_00633620 */

/* localdecomp:start func_L39_00633670 */

extern f32 fast_cos(f32 x);
extern f32 fast_sin(f32 x);
extern void dir_from_angles(GatlingVec4 *out, f32 a, f32 b, f32 c);

/*
 * Sets the hero's velocity from his current speed. With normal gravity it points along the given
 * yaw (his own yaw if that is above pi) and the pitch; otherwise along forward in his frame.
 */
void hero_set_velocity_mp(struct MpHero *ratchet, f32 angle) {
    GatlingVec4 velocity;
    GatlingVec4 forward;
    f32 speed;
    f32 yaw;
    f32 zero;
    yaw = ratchet->rotation.z;
    if (angle <= 3.1415927f) {
        yaw = angle;
    }
    speed = ratchet->ground_speed;
    if (ratchet->gravity_mode != 0) {
        zero = 0.0f;
        forward.f[0] = fast_cos(zero) * speed;
        forward.f[1] = fast_sin(zero) * speed;
        forward.f[2] = zero;
        ((void (*)(GatlingVec4 *out, GatlingVec4 *a, void *b))vec4_transform)(&forward, &forward, &ratchet->matrix_x);
        velocity = forward;
    } else {
        dir_from_angles(&velocity, speed, yaw, ratchet->ground_pitch);
    }
    *(vu0_q *)&ratchet->velocity = velocity.q;
}
/* localdecomp:end func_L39_00633670 */

/* localdecomp:start func_L39_00633728 */
/* Sets the length of the vector (the velocity) to the value (the current speed). */
void hero_set_velocity_along_mp(S630 *ratchet) {
    vec_set_length(ratchet->sub, ratchet->f);
}
/* localdecomp:end func_L39_00633728 */
