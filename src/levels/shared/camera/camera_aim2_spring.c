#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/camera/camera_aim2_spring.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_camera_records.h"
#include "pvars/florana.h"
#include "pvars/shared_gameplay.h"
#include "structs/shared_ui_records.h"
#include "structs/globals_camera.h"
#include "structs/globals_ui.h"
#include "structs/camera_types.h"
#include "structs/gameplay_types.h"
#include "structs/vehicles_types.h"
#include "structs/enemy.h"

typedef struct {
    u8 pad[1120];
} Ent1120;
typedef struct {
    /* 0x000 */ u8 pad[0x120];
    /* 0x120 */ f32 unk_120[3];
} V_3E3730;
typedef struct {
    /* 0x00 */ u8 pad[0x70];
    /* 0x70 */ V_3E3730 *unk_70;
} O_3E3730;
typedef struct {
    /* 0x00 */ u8 pad[80];
    /* 0x50 */ u8 *camera_obj;
    /* 0x54 */ u8 pad_54[0x3c];
    /* 0x90 */ vu0_v4 unk_90;
    /* 0xA0 */ u8 unk_A0[0xB0];
    /* 0x150 */ u8 unk_150[0x310];
} Entry;
typedef struct {
    u8 pad[80];
    u8 *camera_obj;
    u8 pad2[1120 - 84];
} S_003E7430;
typedef struct {
    u8 pad[512];
    u8 data[48];
    vu0_q q;
    u8 pad2[1120 - 576];
} Slot;
typedef struct {
    u8 pad[56];
    u8 unk_38[4];
    u8 unk_3C[4];
} Base;
typedef struct {
    u8 pad[28];
    Base *pvars;
} Ent;
typedef struct {
    u8 pad_00[0x20];
    vu0_v4 unk_20;
    vu0_q unk_30;
    vu0_v4 unk_40;
    u8 pad_50[0x20];
    s32 *unk_70;
    u8 pad3[10];
    s16 unk_7E;
    u8 pad4[4];
    s16 unk_84;
    u8 pad5[14];
    s32 camera_transform_index;
} CameraObject;
typedef struct {
    /* 0x00 */ u8 pad[0x30];
    /* 0x30 */ vu0_q unk_30;
    /* 0x40 */ u8 pad40[0x94 - 0x40];
    /* 0x94 */ s32 camera_transform_index;
} O_3E8D18;
typedef struct {
    /* 0x000 */ u8 pad[80];
    /* 0x050 */ u8 *o;
    /* 0x054 */ u8 pad2[1036];
} Slot_003E94A0;

typedef struct {
    u8 pad[0x70];
    u8 *unk_70;
    u8 pad2[0x86 - 0x74];
    s16 unk_86;
} Q_003E8F20;

typedef struct {
    u8 pad00[0x134];
    f32 *unk_134;
} Ent_003E92F8;
typedef struct {
    u8 pad00[0x60];
    u16 count;
    u8 pad62[2];
    u32 best;
    u32 flags;
} Counter;

typedef struct {
    u8 pad0[0x24C];
    s32 requested_class;
    u8 pad1[0x2A0 - 0x250];
    s16 unk_2A0;
    u8 pad2[0x2A3 - 0x2A2];
    u8 unk_2A3;
    u8 pad3[0x2B8 - 0x2A4];
    f32 unk_2B8;
    f32 unk_2BC;
    f32 unk_2C0;
    f32 unk_2C4;
    f32 unk_2C8;
    f32 unk_2CC;
    u8 pad4[1120 - 0x2D0];
} Ent_003EB200;

/* declared by functions of L01_003E3930.c, which this file was cut from */
extern Entry camera_transform[];
extern s32 timer_tick_short(struct CameraOrientLookup *);
extern f32 camera_spring(f32 *, f32, f32, f32, f32, f32);

/* localdecomp:start func_L01_003E5700 */
extern void camera_spring_vec(O_3E3730 *a0, f32 *a1, f32 *a2, f32 b, f32 c, f32 d);
extern void camera_offset_to_goal(u8 *, s32, void *, s32);

/*
 * Springs the follow block's third point towards this frame's vertical-mode position. Modes 1, 3,
 * 5, 6 and 7 use a stiffer spring that softens as the mode blend advances; the others use gain
 * 0.01 and damping 0.2.
 */
void camera_aim2_spring(struct Camera *camera_obj, s32 offset) {
    u8 goal[16];
    u8 *follow;
    struct CameraAim2SpringPoint2 *point;
    f32 blend;
    f32 gain;
    f32 damping;
    u8 mode;

    follow = camera_obj->follow;
    point = follow + 0x60;
    if (timer_tick_short(follow + 0x146) != 0) {
        point->mode2 = point->mode;
    }
    blend = (f32)point->unk_E6 * point->unk_E8;
    camera_offset_to_goal(camera_obj, offset, goal, point->mode);
    mode = point->mode;
    if (mode == 3 || mode == 5 || mode == 6 || mode == 7 || mode == 1) {
        gain = blend * -0.049999997f + 0.0599999987f;
        damping = blend * -0.200000003f + 0.400000006f;
    } else {
        gain = 0.00999999978f;
        damping = 0.200000003f;
    }
    ((void (*)(u8 *, u8 *, void *, f32, f32, f32))camera_spring_vec)(camera_obj, &point->unk_00[176], goal, gain, damping, 0.0f);
}
/* localdecomp:end func_L01_003E5700 */

/* localdecomp:start func_L01_003E5828 */
#include "vu0.h"


typedef struct {
    u8 pad0[0x70];
    u8 *follow;
    u8 pad74[0x94 - 0x74];
    s32 player;
} Cam;

extern struct CameraTransform camera_transform_003E5828[];
extern s32 camera_arm_coll_masks_003E5828[2] __attribute__((section(".sdata")));
extern vu0_v4 coll_hit_point_l01_003E5828;

extern void camera_hero_position(u8 *, vu0_q *);
extern void camera_vertical_modes(Cam *);
extern void camera_follow_vertical(Cam *, vu0_v4 *);
extern f32 vec3_dot_003E5828(void *, void *);
extern void vec_scale_003E5828(void *, void *, f32);
extern f32 vec_distance_003E5828(void *, void *);
extern s32 timer_tick_byte(void *);
extern void vec3_lerp_003E5828(f32 *, f32 *, f32 *, f32);
extern void camera_aim2_spring(struct Camera *, s32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern f32 vec_length_003E5828(void *);
extern void camera_set_height(s32, f32, f32);

/* Moves the follow camera's anchor points for one frame: springs the follow point's horizontal
   and vertical parts towards the hero, updates the aim (blended by the aim-blend counter) and
   places the pivot above the point. Rays 20 units up and down then keep the pivot clear of
   ceiling and floor, lowering the height target when space is tight. */
void camera_follow_motion(Cam *camera_obj) {
    vu0_v4 dir;
    vu0_v4 pos[2];      /* `camera_hero_position` fills pos[0]; retail keeps the 16 bytes of pos[1] (sp+0x20) unused */
    vu0_v4 old;
    vu0_v4 vertical_part;
    vu0_v4 horizontal_part;
    vu0_v4 offset;
    vu0_v4 head;
    vu0_v4 ray_end;
    vu0_v4 ceiling_hit;
    vu0_v4 d;
    vu0_v4 middle;
    u8 *camera;
    u8 *follow;
    struct CameraFollowMotionRatchet2 *ratchet;
    u8 *look_point;
    u8 *follow_height;
    struct CameraFollowLookState *point;
    struct FloranaEnemyProjectileVars *arm;
    u8 *view;
    u8 *up;
    f32 zero;
    f32 radius;
    f32 height;
    f32 ceiling_distance;

    camera = (u8 *)&camera_transform_003E5828[camera_obj->player];
    follow = camera_obj->follow;
    zero = 0.0f;
    arm = (struct FloranaEnemyProjectileVars *)(follow + 0x180);
    look_point = follow + 0xC0;
    follow_height = follow + 0x70;
    point = follow + 0x60;
    view = camera + 0x60;
    ratchet = camera + 0x150;

    camera_hero_position((u8 *)camera_obj, (vu0_q *)pos);
    camera_vertical_modes(camera_obj);
    camera_follow_vertical(camera_obj, &dir);
    *(vu0_q *)(follow_height) = *(vu0_q *)&dir;
    *(vu0_q *)&old = *(vu0_q *)point;
    {
        f32 t = vec3_dot_003E5828(camera + 0x90, look_point);
        vec_scale_003E5828(&vertical_part, camera + 0x90, t);
    }
    vec_sub_ba(&horizontal_part, look_point, &vertical_part);
    point->distance = vec_distance_003E5828(&vertical_part, follow_height);
    vertical_part.x = camera_spring((f32 *)(follow + 0x100), vertical_part.x, point->target_10, point->gain_104, point->damping_108, zero);
    vertical_part.y = camera_spring((f32 *)(follow + 0x104), vertical_part.y, point->target_14, point->gain_104, point->damping_108, zero);
    vertical_part.z = camera_spring((f32 *)(follow + 0x108), vertical_part.z, point->target_18, point->gain_104, point->damping_108, zero);
    horizontal_part.x = camera_spring((f32 *)(follow + 0xF0), horizontal_part.x, point->target_0.x, point->gain_FC, point->damping_100, zero);
    horizontal_part.y = camera_spring((f32 *)(follow + 0xF4), horizontal_part.y, point->target_0.y, point->gain_FC, point->damping_100, zero);
    horizontal_part.z = camera_spring((f32 *)(follow + 0xF8), horizontal_part.z, point->target_0.z, point->gain_FC, point->damping_100, zero);
    vec_add_ba(point, point, follow_height);
    vec_add_ab(look_point, &horizontal_part, &vertical_part);
    vec_scale_003E5828(&offset, camera + 0x80, point->scale);
    if (point->unk_F9 != 0) {
        point->counter++;
        if (point->counter2 < point->counter) {
            point->counter = point->counter2;
        }
        vec3_lerp_003E5828((f32 *)&head, (f32 *)point, (f32 *)look_point, (f32)point->counter / (f32)point->counter2);
        vec_add_ab(follow + 0xA0, &offset, &head);
    } else {
        timer_tick_byte(follow + 0x158);
        vec3_lerp_003E5828((f32 *)&head, (f32 *)point, (f32 *)look_point, (f32)point->counter / (f32)point->counter2);
        vec_add_ab(follow + 0xA0, &offset, &head);
    }
    camera_aim2_spring(camera_obj, (s32)&offset);
    if (ratchet->unk_12B == 2) {
        vec_scale_003E5828(&offset, view + 0x20, 2.25f);
    } else if (ratchet->unk_12B == 1) {
        vec_scale_003E5828(&offset, view + 0x20, 0.4f);
    } else if (ratchet->unk_104 == 0x11) {
        qzero(&offset);
    } else {
        vec_scale_003E5828(&offset, view + 0x20, 0.5f);
    }
    up = view + 0x20;
    vec_add_ba(&head, pos, &offset);
    vec_scale_003E5828(&offset, up, arm->position.x);
    vec_add_ba(&point->mid, &offset, point);
    {
        struct CameraTransform *e = &camera_transform_003E5828[camera_obj->player];
        struct CameraFollowMotionRecord2 *m = *(u8 **)&e->object->unk_10[96];
        radius = m->unk_254 * m->unk_24C * (m->unk_250 - 1.0f) + 0.35f;
    }
    vec_scale_003E5828(&ray_end, up, 20.0f);
    vec_add_ab(&ray_end, &head, &ray_end);
    if (coll_line(&head, &ray_end, camera_arm_coll_masks_003E5828[camera_obj->player], ratchet->unk_F0, 0) != 0) {
        ceiling_hit = coll_hit_point_l01_003E5828;
    } else {
        ceiling_hit = ray_end;
    }
    vec_scale_003E5828(&ray_end, up, 20.0f);
    vec_sub_ab(&ray_end, &head, &ray_end);
    if (coll_line(&head, &ray_end, camera_arm_coll_masks_003E5828[camera_obj->player], ratchet->unk_F0, 0) != 0) {
        ray_end = coll_hit_point_l01_003E5828;
    }
    vec_sub_ab(&d, &ray_end, &ceiling_hit);
    if (vec_length_003E5828(&d) < radius + radius) {
        vec_add_ba(&middle, &ceiling_hit, &ray_end);
        vec_scale_003E5828(&middle, &middle, 0.5f);
        point->mid = middle;
        vec_sub_ba(&d, &middle, point);
        camera_set_height(camera_obj->player, vec3_dot_003E5828(&d, up), 0.006f);
    } else {
        vec_sub_ab(&d, &ceiling_hit, point);
        ceiling_distance = vec_length_003E5828(&d);
        height = arm->position.x;
        if (ceiling_distance <= height + radius) {
            vec_scale_003E5828(&middle, up, radius);
            vec_sub_ba(&middle, &ceiling_hit, &middle);
            point->mid = middle;
            vec_sub_ba(&d, &middle, point);
            camera_set_height(camera_obj->player, vec3_dot_003E5828(&d, up), 0.006f);
        } else {
            f32 point_height = vec3_dot_003E5828(point, view + 0x30);
            if (vec3_dot_003E5828(&ray_end, view + 0x30) < point_height) {
                ray_end = *(vu0_v4 *)point;
            }
            vec_scale_003E5828(&offset, up, height);
            vec_add_ab(&point->mid, &offset, &ray_end);
        }
    }
}
/* localdecomp:end func_L01_003E5828 */

/* localdecomp:start func_L01_003E5E50 */
__asm__(".extern D_L01_001DF664, 4");
__asm__(".extern D_L01_001DF668, 4");
__asm__(".extern D_L01_001DF66C, 4");
__asm__(".extern D_L01_001DF670, 4");
extern f32 camera_look_spring_h_gain;
extern f32 camera_look_spring_v_gain;
extern f32 camera_look_spring_damping;
extern s32 camera_look_blend_frames;
extern f32 camera_stick_turn_speeds[2];
extern s32 camera_sweep_coll_masks[2];      /* one per player: 8 bytes, so its address is one `la` */
extern void approach_eased(f32 *, f32 *, f32, f32, f32, f32);
extern void camera_look_springs_h(s32, f32, f32);

extern u8 camera_rest_cameras[];

/*
 * Springs the distance (gain 0.003, damping 0.2), height and look height to their targets and
 * resets the per-frame overrides. The fields are struct members on purpose: a member store cannot
 * alias a scalar global, which is what lets retail load the look-spring defaults ahead of the
 * stores around them. Ps2EeAs only uses $gp for these if it knows they are small before the use.
 */
void camera_end_of_frame(Update *update) {
    Stick *stick = &update->follow->stick;
    FollowCameraData *follow;
    FollowCameraArm *springs;
    Look *look;
    FollowCameraData *rest;
    Look *rest_look;
    FollowCameraArm *rest_springs;
    FollowCameraLookUp *view;
    Steer *steer;
    Approach *approach;

    /* the virtual stick */
    stick->unk_14 = camera_stick_turn_speeds[update->player];
    stick->max_speed = 0.0f;
    stick->unk_20 = 0.0f;
    stick->unk_10 = 0;
    stick->unk_24 = 0.0f;

    follow = update->follow;
    springs = &follow->springs;
    look = &follow->look;
    /* the follow camera at rest gives the targets nothing set this frame */
    rest = ((CameraAim2SpringSlot *)(camera_rest_cameras + update->player * 0xB0))->follow;
    rest_springs = &rest->springs;
    rest_look = &rest->look;
    /* the distance: towards this frame's target if one was set, else the resting one */
    if (springs->distance_set != 0) {
        springs->distance = camera_spring(&follow->springs.distance_velocity, springs->distance,
            springs->distance_target, springs->distance_gain, 0.2f, stick->max_speed);
    } else {
        springs->distance = camera_spring(&follow->springs.distance_velocity, springs->distance,
            rest_springs->distance, springs->distance_gain, 0.2f, stick->max_speed);
    }
    /* the height */
    if (springs->height_set != 0) {
        springs->height = camera_spring(&springs->height_velocity, springs->height,
            springs->height_target, springs->height_gain, 0.2f, 0.0f);
    } else {
        springs->height = camera_spring(&springs->height_velocity, springs->height,
            rest_springs->height, springs->height_gain, 0.2f, 0.0f);
    }
    /* the look height */
    if (look->height_set != 0) {
        look->height = camera_spring(&look->height_velocity, look->height,
            look->height_target, look->height_gain, 0.2f, 0.0f);
    } else {
        look->height = camera_spring(&look->height_velocity, look->height,
            rest_look->height, look->height_gain, 0.2f, 0.0f);
    }
    springs->distance_set = 0;
    springs->height_set = 0;
    springs->distance_target = 0.0f;
    springs->height_target = 0.0f;
    springs->rest_distance = rest_springs->distance;
    look->height_set = 0;
    look->height_target = 0.0f;

    update->follow->unk_10 = 1;
    view = &update->follow->view;
    /* the look-up's spring */
    view->gain = 0.005f;
    view->damping = 0.2f;
    view->unk_02 = 0;
    if (view->target != 0.0f) {
        approach_eased(&view->value, &view->velocity, view->target, view->accel, view->decel, 1.0f);
    } else if (view->value != 0.0f) {
        approach_eased(&view->value, &view->velocity, 0.0f, view->accel, view->decel, 1.0f);
    }
    view->target = 0.0f;

    /* the look point's springs back to their defaults */
    camera_look_springs_h(update->player, camera_look_spring_h_gain, camera_look_spring_damping);
    look->spring_gain = camera_look_spring_v_gain;
    look->spring_damping = camera_look_spring_damping;
    look->unk_F9 = 0;
    look->spring_frames = (camera_look_blend_frames * 5 + 2) / 6;

    steer = &update->follow->steer;
    steer->unk_44 = 0.1f;
    steer->unk_3C = 1.0f;
    steer->unk_40 = 8.0f;
    steer->unk_48 = camera_sweep_coll_masks[update->player];
    steer->unk_4E = 0;
    /* the approach's far distance, and its per-frame switch */
    approach = &update->follow->approach;
    approach->far_distance = 6.0f;
    approach->unk_06 = 0;
}
/* localdecomp:end func_L01_003E5E50 */

/* localdecomp:start func_L01_003E6120 */
#include "vu0.h"


typedef struct {
    /* 0x00 */ u8 pad0[0x12];
    /* 0x12 */ s16 timer;
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ s16 unk_16;
    /* 0x18 */ u8 pad18[0x130 - 0x18];
    /* 0x130 */ f32 unk_130;
    /* 0x134 */ u8 unk_134[0xDC];
    /* 0x210 */ u8 unk_210[0x10];
} Cam_003E6120;

typedef struct {
    s16 unk_00;
    s16 unk_02;
    f32 unk_04;
    f32 unk_08;
    f32 unk_0C;
    f32 unk_10;
    f32 unk_14;
    f32 unk_18;
} C20;

typedef struct {
    u8 pad_00[0x30];
    vu0_v4 unk_30;
    u8 pad_40[0x30];
    Cam_003E6120 *cam;
    u8 pad74[0x94 - 0x74];
    s32 player;
} Obj;

extern CameraFollowParamsView camera_transform_003E6120[];
extern s32 camera_arm_coll_masks_003E6120[] __attribute__((section(".sdata")));
extern s32 level_custom_gravity_003E6120;
__asm__(".extern D_L01_001D673C_003E6120, 16");
extern f32 camera_arm_drag_blends_003E6120[] __attribute__((section(".sdata")));
extern s32 ball_touched_mobys_003E6120[];
extern f32 camera_look_spring_v_gain_003E6120;
extern s32 D_L01_001DF684_003E6120;
extern f32 D_L01_001DF688_003E6120;
extern f32 D_L01_001DF68C_003E6120;
extern f32 D_L01_001DF690_003E6120;
extern f32 D_L01_001DF694_003E6120;
extern f32 D_L01_001DF698_003E6120;
extern f32 D_L01_001DF69C_003E6120;
extern f32 D_L01_001DF6AC_003E6120;
extern f32 D_L01_001DF6B0_003E6120;
__asm__(".extern D_L01_001DF668_003E6120, 4");
__asm__(".extern D_L01_001DF684_003E6120, 4");
__asm__(".extern D_L01_001DF688_003E6120, 4");
__asm__(".extern D_L01_001DF68C_003E6120, 4");
__asm__(".extern D_L01_001DF690_003E6120, 4");
__asm__(".extern D_L01_001DF694_003E6120, 4");
__asm__(".extern D_L01_001DF698_003E6120, 4");
__asm__(".extern D_L01_001DF69C_003E6120, 4");
__asm__(".extern D_L01_001DF6AC_003E6120, 4");
__asm__(".extern D_L01_001DF6B0_003E6120, 4");
extern struct Hero hero_003E6120;

extern s32 camera_volumes_update(s32 player);
extern void camera_set_distance(s32 player, s32 both, f32 distance, f32 gain);
extern void camera_set_height(s32 player, f32 height, f32 gain);
extern void camera_set_look_height(s32 idx, s32 flag, f32 a, f32 b);
extern void camera_follow_snap_003E6120(s32 player, s32 a);
extern void camera_set_arm_drag(s32 player, s32 a);
extern void camera_look_springs_h(s32 player, f32 spring, f32 damping);
extern void camera_look_springs_v(s32 player, f32 spring, f32 damping);
extern void camera_no_push_back(s32 player);
extern void camera_look_blend_on(s32 player);
extern void camera_set_collision_mask(s32 player, s32 a);
extern void camera_set_arm_sweep(s32 player, f32 x, f32 y, f32 z);
extern void camera_steer_at_003E6120(s32 player, void *direction, f32 speed, f32 a);
extern void camera_lock_on_turn_003E6120(s32 player, void *direction, f32 speed, f32 a);
extern s32 ball_damage_003E6120(void *centre, f32 radius, s32 kinds, void *skip, s32 extra);
extern s32 timer_tick(void *);
extern s32 timer_tick_short_003E6120(s16 *count);
extern void vec_scale_003E6120(void *, void *, f32);
extern f32 angle_add_003E6120(f32, f32);
extern f32 angle_between(f32, f32);
extern f32 fast_cos_003E6120(f32);
extern f32 fast_sin_003E6120(f32);
extern struct DamageRecord *moby_damage_record(s32);

typedef struct {
    /* 0x000 */ u8 pad_00[0x230];
    /* 0x230 */ vu0_v4 unk_230;
} CameraAim2SpringData;

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ s32 unk_30;
} CameraAim2SpringS210;

typedef struct {
    /* 0x000 */ u8 pad_00[0x50];
    /* 0x050 */ u8 *camera_obj;
    /* 0x054 */ u8 pad_54[0x400];
    /* 0x454 */ s32 unk_454;
} CameraAim2SpringCamera;


/* Returns a moby's state byte. */
static __inline__ u8 state_003E6120(struct Moby *moby)
{
    return moby->state;
}

/* Chooses the follow camera's targets for this frame from the hero's state and camera volumes:
   distance, height, look height, spring gains, stick locks and arm drag. It also turns the
   camera towards a lock-on moby, and notes whether a moby with a damage record is within 15
   units of the hero. */
void camera_follow_params(Obj *camera_obj)
{
    s32 player = camera_obj->player;
    CameraFollowParamsView *camera = &camera_transform_003E6120[player];
    CameraHeroData *ratchet = &camera->ratchet;
    struct CameraFollowParamsRecord *follow = (struct CameraFollowParamsRecord *)camera_obj->cam;
    CameraFollowSettingsView *point = (CameraFollowSettingsView *)&follow->point;
    P210 *sweep = (P210 *)(follow->unk_210);
    P260 *approach = (P260 *)(follow->unk_260);
    s32 height_overridden = 0;
    s32 volume;
    s32 i;
    f32 t;
    f32 v[4] __attribute__((aligned(16)));
    f32 roughness;
    void *ratchet_position;
    s32 moby_count;
    s32 k;
    CameraFollowParamsView *e;
    CameraFollowParamsView *e2;

    if (ratchet->unk_12B == 2) {
        if (approach->unk_10 < 2) {
            camera_set_look_height(player, 0, D_L01_001DF694_003E6120 * 0.75f, 0.005f);
            camera_set_distance(player, 1, D_L01_001DF698_003E6120 * 0.75f, 0.003f);
            camera_set_height(player, D_L01_001DF69C_003E6120 * 0.75f, 0.003f);
            if (((CameraAim2SpringCamera *)camera)->unk_454 < 2) {
                f32 t1, t2, t3;
                u8 *e1D0 = (u8 *)camera + 0x1D0;
                struct CameraFollowParamsRecord2 *c1 = camera_obj->cam;
                struct CameraFollowParamsRecord3 *dd = &c1->unk_180;
                u8 *c2;
                CameraAim2SpringS210 *s210;
                C20 *c20;
                t1 = D_L01_001DF698_003E6120 * 0.75f;
                t2 = D_L01_001DF69C_003E6120 * 0.75f;
                t3 = D_L01_001DF694_003E6120 * 0.75f;
                dd->unk_2C = t1;
                dd->unk_30 = t2;
                point->unk_D0 = t3;
                camera_follow_snap_003E6120(player, 1);
                c2 = (u8 *)camera_obj->cam;
                vec_scale_003E6120(v, e1D0, -dd->unk_30);
                c20 = (C20 *)(c2 + 0x20);
                s210 = c2 + 0x210;
                vec_add_ab(&follow->unk_B0, (u8 *)camera + 0x190, v);
                vec_sub_ab(&c1->unk_180, &camera_obj->unk_30, &follow->unk_B0);
                c1->unk_190 = c1->unk_180;
                vec_scale_003E6120(v, e1D0, -point->unk_D0);
                vec_add_ab(&follow->unk_A0, (u8 *)camera + 0x190, v);
                *(vu0_v4 *)&follow->unk_110 = *(vu0_v4 *)&follow->unk_A0;
                *(vu0_v4 *)&follow->unk_C0 = *(vu0_v4 *)&follow->point = *(vu0_v4 *)camera->ratchet.pos;
                *(vu0_v4 *)c2 = camera_obj->unk_30;
                ((CameraAim2SpringData *)c2)->unk_230 = camera_obj->unk_30;
                s210->unk_30 = 0;
                c20->unk_14 = 0.0f;
                c20->unk_04 = point->unk_D0;
                c20->unk_08 = dd->unk_30;
                c20->unk_02 = 0;
                c20->unk_18 = c20->unk_14;
                c20->unk_10 = c20->unk_14;
                c20->unk_0C = c20->unk_14;
            }
        }
        camera_no_push_back(player);
        {
            Q210 *q = (Q210 *)(camera_obj->cam->unk_210);
            q->unk_3C = D_L01_001DF6B0_003E6120 * 0.75f;
            q->unk_44 = D_L01_001DF6AC_003E6120 * 0.75f;
        }
    }
    volume = camera_volumes_update(player);
    if (ratchet->unk_100 == 0x81 || ratchet->unk_100 == 0x7D || ratchet->unk_100 == 0x7E || ratchet->unk_100 == 0x7F || ratchet->unk_100 == 0x50) {
        sweep->unk_4E = 1;
    }
    if (ratchet->unk_11C == 0 || point->timer != 0) {
        t = point->unk_110;
        if (t > 2.0f) {
            t = 2.0f;
        }
        point->unk_104 = (camera_look_spring_v_gain_003E6120 - 0.002f) * (t * 0.5f) + 0.002f;
        if (ratchet->unk_11C != 0) {
            timer_tick(&point->timer);
        } else {
            point->timer = 12;
        }
    }
    if (ratchet->unk_104 == 0x1E) {
        camera_obj->cam->unk_130 = 0.75f;
        camera_look_springs_v(player, 0.04f, 0.2f);
    }
    if (ratchet->unk_FC == 0xD && ratchet->unk_144 != 0) {
        f32 ang = angle_add_003E6120(ratchet->angle, 3.1415927f);
        v[0] = fast_cos_003E6120(ang);
        v[1] = fast_sin_003E6120(ang);
        v[2] = 0.0f;
        camera_steer_at_003E6120(player, v, 0.20943952f, v[2]);
        camera_look_blend_on(player);
    }
    if (ratchet->unk_104 == 0x11) {
        point->unk_D0 = 0.25f;
        camera_set_height(player, 0.5f, 0.003f);
        camera_arm_coll_masks_003E6120[player] = 0xB4;
    } else {
        camera_set_collision_mask(player, 0x14);
        camera_arm_coll_masks_003E6120[player] = 0x94;
    }
    if (ratchet->unk_104 == 5 && level_custom_gravity_003E6120 == 0) {
        CameraFollowSettingsView *q60;
        height_overridden = 1;
        q60 = (CameraFollowSettingsView *)&((struct CameraFollowParamsRecord *) camera_obj->cam)->point;
        if (ratchet->unk_12B == 1 && volume == -1) {
            q60->unk_D0 = 0.25f;
            camera_set_height(player, 1.5f, 0.003f);
        } else {
            q60->unk_D0 = 0.25f;
            camera_set_height(player, 2.5f, 0.003f);
        }
    }
    if (ratchet->unk_104 == 0x10) {
        point->unk_D0 = 0.25f;
    }
    if (ratchet->unk_12B == 1) {
        if (approach->unk_00 == 0 && volume == -1) {
            camera_set_distance(player, 1, D_L01_001DF68C_003E6120, 0.003f);
            if (height_overridden == 0) {
                point->unk_D0 = D_L01_001DF688_003E6120;
                camera_set_height(player, D_L01_001DF690_003E6120, 0.003f);
            }
        }
        ((ObjCam *)camera_obj->cam)->unk_24C = 0.6f;
    }
    if (camera->fn400 != 0) {
        camera->fn400(player);
    }
    e = &camera_transform_003E6120[player];
    if (e->unk_144.w144 != 0) {
        if (approach->unk_10 < 2) {
            if (state_003E6120(e->unk_144.w144) == 0xFE || state_003E6120(e->unk_144.w144) == 0xFD) {
                e->unk_144.w144 = 0;
            } else {
                if (__builtin_fabsf(ratchet->unk_134->unk_100) >= 0.3f || __builtin_fabsf(ratchet->unk_134->unk_104) >= 0.3f) {
                    e->unk_144.w148 = 0x215;
                }
                e2 = &camera_transform_003E6120[player];
                if (e2->unk_144.w148 >= 0x14E) {
                    timer_tick(&camera_transform_003E6120[player].unk_144.w148);
                    if (e2->unk_144.w148 < 0x14E) {
                        e2->unk_144.w148 = 0;
                    }
                } else {
                    e2->unk_144.w148 = e2->unk_144.w148 + 1;
                    if (e2->unk_144.w148 >= 0x14E) {
                        e2->unk_144.w148 = 0x14D;
                    }
                    camera_lock_on_turn_003E6120(player, e2->unk_144.w144 + 0x10, (f32)e2->unk_144.w148 / 333.0f * 1.5707964f, 0.0f);
                    camera_look_blend_on(player);
                    camera_look_springs_h(player, 0.03f, 0.2f);
                }
            }
        }
    }
    if (hero_003E6120.lockon_target != 0) {
        if ((s8)(((u8 *)hero_003E6120.lockon_target))[0x20] >= 0) {
            e = &camera_transform_003E6120[player];
            e->unk_144.w148 = e->unk_144.w148 + 1;
            if (e->unk_144.w148 >= 0x14E) {
                e->unk_144.w148 = 0x14D;
            }
            camera_lock_on_turn_003E6120(player, ((u8 *)hero_003E6120.lockon_target) + 0x10, (f32)e->unk_144.w148 / 333.0f * 1.5707964f, 0.0f);
            camera_look_blend_on(player);
            camera_look_springs_h(player, 0.03f, 0.2f);
        }
    }
    e = &camera_transform_003E6120[player];
    if (e->unk_144.w144 == 0 && hero_003E6120.lockon_target == 0) {
        e->unk_144.w148 = 0;
    }
    if (ratchet->unk_100 == 0x86) {
        camera_look_blend_on(player);
        camera_look_springs_h(player, 1.0f, 1.0f);
        camera_look_springs_v(player, 0.06f, 0.2f);
        camera_no_push_back(player);
    }
    if (ratchet->unk_100 == 0x80) {
        camera_look_springs_h(player, 0.04f, 0.2f);
        camera_steer_at_003E6120(player, ratchet->unk_F0 + 0xC0, 0.7853982f, 0.017453292f);
        camera_set_distance(player, 0, 3.0f, 0.003f);
        camera_set_arm_sweep(player, -1.0f, -1.0f, 0.18f);
        camera_no_push_back(player);
    }
    if (approach->unk_10 < 2 && ratchet->unk_100 != 0x86 && ratchet->unk_100 != 0x80 &&
        (ratchet->unk_100 == 0x83 || ratchet->unk_100 == 0x87 || ratchet->unk_126 != 0) && (ratchet->unk_134->unk_1A0 & 3) != 0) {
        camera_set_arm_drag(player, 0);
        ratchet_position = ratchet->pos;
        camera_look_blend_on(player);
        camera_look_springs_h(player, 0.04f, 0.2f);
        {
            Cam_003E6120 *c = camera_obj->cam;
            c->unk_16 = 0;
            c->timer = 0;
            c->unk_14 = 0;
        }
    } else if (ratchet->unk_104 == 0x25) {
        camera_set_arm_drag(player, 0);
        ratchet_position = ratchet->pos;
        camera_look_blend_on(player);
        camera_look_springs_h(player, 0.005f, 0.025f);
        {
            Cam_003E6120 *c = camera_obj->cam;
            c->unk_16 = 0;
            c->timer = 0;
            c->unk_14 = 0;
        }
    } else {
        ratchet_position = ratchet->pos;
        if (D_L01_001DF684_003E6120 != 0) {
            Cam_003E6120 *c = camera_obj->cam;
            f32 t;
            roughness = 0.0f;
            for (i = 0; i < 4; i++) {
                v[i] = angle_between(camera->unk_108[i + 1], camera->unk_108[i + 2]);
                roughness += v[i];
            }
            roughness *= 0.25f;
            t = roughness * 5.0f;
            if (t > 1.0f) {
                t = 1.0f;
            }
            t = 1.0f - t;
            if (t < 0.3f) {
                c->timer = 0x1B;
            }
            if (c->timer != 0) {
                if (timer_tick_short_003E6120(&c->timer)) {
                    c->unk_14 = 0x25;
                }
                camera_look_blend_on(player);
                c->unk_16 = c->unk_16 + 1;
                if (c->unk_16 >= 0x1A) {
                    c->unk_16 = 0x19;
                }
                camera_look_springs_h(player, (f32)c->unk_16 / 25.0f * (0.04f - 0.015f) + 0.015f, 0.2f);
                camera_arm_drag_blends_003E6120[player] = 0.0f;
            } else if (c->unk_14 != 0) {
                timer_tick_short_003E6120(&c->unk_14);
                camera_arm_drag_blends_003E6120[player] = (f32)c->unk_14 / 37.0f * -0.85f + 0.85f;
                c->unk_16 = 0;
            } else {
                c->unk_16 = 0;
                camera_arm_drag_blends_003E6120[player] = 0.85f;
            }
        }
    }
    approach->unk_10 = 0;
    moby_count = ball_damage_003E6120(ratchet_position, 15.0f, 1, ratchet->unk_F0, 0);
    if (moby_count > 0) {
        for (k = 0; k < moby_count; k++) {
            struct DamageRecord *o = moby_damage_record(ball_touched_mobys_003E6120[k]);
            if (o != 0 && (f32)o->steers_camera != 0.0f) {
                approach->unk_10 = 1;
                break;
            }
        }
    }
}
/* localdecomp:end func_L01_003E6120 */

/* localdecomp:start func_L01_003E6DA0 */
#include "vu0.h"
extern s32 camera_arm_coll_masks[2];
extern vu0_v4 coll_hit_point_l01_003E6DA0;
extern void copy_matrix_rows3_003E6DA0(f32 *, u8 *);
extern void vec_rotate_by_matrix(f32 *, f32 *, u8 *);
extern void vec_scale_003E6DA0(f32 *, f32 *, f32);
extern f32 vec_length_003E6DA0(f32 *);
extern void vec_set_length_003E6DA0(f32 *, f32 *, f32);
extern void vec3_cross_003E6DA0(f32 *, f32 *, f32 *);

/* Puts the player's camera straight onto the follow arm and points it at the follow point plus
   the look height. With collision set, it first places the camera from the arm's distance and
   height in the hero's frame and pulls it in if a line from the look position hits level
   geometry. */
void camera_follow_snap(s32 player, s32 collision) {
    vu0_v4 up, scaled, direction, target, offset, angles;
    f32 matrix[12] __attribute__((aligned(16)));
    vu0_v4 delta;
    Entry *camera = &camera_transform[player];
    struct CameraFollowSnapCameraObj *camera_obj = camera->camera_obj;
    u8 *follow = camera_obj->follow;
    struct CameraFollowRatchet *ratchet = (struct CameraFollowRatchet *)(camera->unk_150);
    struct CameraFollowSnapArm *arm = follow + 0x180;
    struct LevelUpEffectHeroPickupPoint *point = follow + 0x60;
    f32 distance;
    s32 mask;
    f32 *from, *copy;
    if (collision) {
        angles.x = -arm->unk_2C;
        angles.y = 0.0f;
        angles.z = arm->unk_30;
        angles.w = 0.0f;
        copy_matrix_rows3_003E6DA0(matrix, (u8 *)ratchet);
        vec_rotate_by_matrix(&offset.x, &angles.x, ((u8 *)point->unk_E0) + 0xC0);
        vec_add_ba(&camera_obj->target, follow + 0x60, &offset);
        vec_scale_003E6DA0(&scaled.x, (f32 *)(((u8 *)point->unk_E0) + 0xE0), point->unk_D0);
        vec_add_ab(&target, follow + 0x60, &scaled);
        if (coll_line(&target, &camera_obj->target, camera_arm_coll_masks[player], (void *)ratchet->unk_F0, 0)) {
            vec_sub_ba(&delta, &coll_hit_point_l01_003E6DA0, &target);
            distance = vec_length_003E6DA0(&delta.x);
            if (distance == 0.0f) {
                camera_obj->target = target;
            } else {
                vec_scale_003E6DA0(&delta.x, &delta.x, (distance - 0.5f) / distance);
                vec_add_ab(&camera_obj->target, &target, &delta);
            }
        }
    }
    from = &camera_obj->target.x;
    copy = (f32 *)&camera_obj->unk_50[20];
    copy[0] = from[0];
    copy[1] = from[1];
    copy[2] = from[2];
    up = camera->unk_90;
    vec_set_length_003E6DA0(&scaled.x, &up.x, point->unk_D0);
    vec_add_ab(&target, &scaled, point);
    vec_sub_ba(&direction, &target, &camera_obj->target);
    vec_set_length_003E6DA0((f32 *)camera_obj, &direction.x, 1.0f);
    camera_obj->unk_20 = up;
    vec3_cross_003E6DA0(&camera_obj->unk_10.x, (f32 *)camera_obj, &camera_obj->unk_20.x);
    vec_set_length_003E6DA0(&camera_obj->unk_10.x, &camera_obj->unk_10.x, 1.0f);
    vec3_cross_003E6DA0(&camera_obj->unk_20.x, &camera_obj->unk_10.x, (f32 *)camera_obj);
    camera_obj->unk_40 = camera_obj->unk_00;
}
/* localdecomp:end func_L01_003E6DA0 */

/* localdecomp:start func_L01_003E7000 */
#include "vu0.h"
extern u8 camera_hero_copies[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x40];
    /* 0x40 */ vu0_q unk_40;
    /* 0x50 */ u8 pad_50[0xA0];
    /* 0xF0 */ u8 *unk_F0;
} CameraAim2SpringRatchet;

/* Initialises the follow block from the camera's current position, so following starts from
   where the camera already is: puts the follow point on the hero, derives the pivot and aim from
   the height settings, sets the arm to the offset from the pivot to the camera and clears spring
   velocities. Does nothing unless the camera class is 0. */
void camera_follow_adopt_position(struct CameraFollowCameraObj *camera_obj) {
    extern void vec_scale(f32 *, f32 *, f32);
    extern f32 vec3_dot(f32 *, f32 *);
    f32 up[4] __attribute__((aligned(16)));
    f32 offset[4] __attribute__((aligned(16)));
    f32 height;
    u8 *ratchet;
    struct CameraFollowRecord *follow;
    Look *point;
    FollowCameraArm *arm;
    if (camera_obj->unk_86!=0) return;
    ratchet=camera_hero_copies+camera_obj->player*0x460;
    follow=camera_obj->follow;
    arm=(FollowCameraArm *)&follow->unk_130[80];
    point=(Look *)&follow->unk_60;
    vec_scale(up,(f32 *)(ratchet+0x80),-1.0f);
    *(vu0_q *)&follow->unk_C0=*(vu0_q *)point=((CameraAim2SpringRatchet *)ratchet)->unk_40;
    height=vec3_dot((f32 *)point,up);
    vec_scale(&follow->height_part.x,up,height);
    qzero(&follow->unk_F0);
    qzero(&follow->unk_100);
    qzero(&follow->unk_120);
    vec_scale(offset,up,arm->height);
    {
        vu0_q a, b, r;
        __asm__("lqc2 %0, %1" : "=j"(b) : "m"(*(vu0_v4 *)(point)));
        __asm__("lqc2 %0, %1" : "=j"(a) : "m"(*(vu0_v4 *)(offset)));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(r) : "j"(a), "j"(b));
        __asm__("sqc2 %1, %0" : "=m"(follow->unk_B0) : "j"(r));
    }
    vec_scale(offset,up,point->height);
    {
        vu0_q a, b, r;
        __asm__("lqc2 %0, %1" : "=j"(b) : "m"(*(vu0_v4 *)(point)));
        __asm__("lqc2 %0, %1" : "=j"(a) : "m"(*(vu0_v4 *)(offset)));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(r) : "j"(a), "j"(b));
        __asm__("sqc2 %1, %0" : "=m"(follow->unk_110) : "j"(r));
    }
    follow->unk_A0=follow->unk_110;
    {
        vu0_q a, b, r;
        __asm__("lqc2 %0, %1" : "=j"(b) : "m"(follow->unk_B0));
        __asm__("lqc2 %0, %1" : "=j"(a) : "m"(camera_obj->unk_30));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(r) : "j"(a), "j"(b));
        __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)(arm)) : "j"(r));
    }
    *(vu0_q *)&follow->unk_190=*(vu0_q *)arm;
    follow->unk_00=camera_obj->unk_30;
    {
        vu0_q a, b, r;
        __asm__("lqc2 %0, %1" : "=j"(a) : "m"(follow->unk_B0));
        __asm__("lqc2 %0, %1" : "=j"(b) : "m"(*(vu0_v4 *)(arm)));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(r) : "j"(a), "j"(b));
        __asm__("sqc2 %1, %0" : "=m"(follow->unk_230) : "j"(r));
    }
    follow->unk_260=0;
}
/* localdecomp:end func_L01_003E7000 */

/* localdecomp:start func_L01_003E7138 */

extern f32 camera_arm_drag_blends[] __attribute__((section(".sdata")));
extern s32 camera_sweep_coll_masks[2];
extern s32 camera_stick_held_frames, camera_stick_use_counted;
extern f32 camera_look_spring_h_gain, camera_look_spring_v_gain, camera_look_spring_damping;


__asm__(".extern D_L01_001DF664, 4");
__asm__(".extern D_L01_001DF668, 4");
__asm__(".extern D_L01_001DF66C, 4");
__asm__(".extern D_L01_001DF670, 4");
__asm__(".extern D_L01_001DF674, 4");
__asm__(".extern D_L01_001DF678, 4");
/* Sets up the player's follow camera: resets every block of the follow data to its defaults
   (distance 4.64, height 2, look height 1.5), then either adopts the current camera position
   (when the camera was asked for with value 2) or snaps the camera onto the arm. */
void camera_follow_init(struct CameraFollowCameraObj *camera_obj) {
    extern void camera_follow_adopt_position(struct CameraFollowCameraObj *);
    extern void camera_follow_reset(struct CameraFollowCameraObj *);
    extern void camera_follow_snap(s32, s32);
    extern f32 vec3_dot(f32 *, f32 *);
    extern void vec_scale(f32 *, f32 *, f32);
    extern f32 vec_length(f32 *);
    vu0_q vertical_part, horizontal_part;
    struct CameraFollowRatchet *ratchet;
    struct CameraFollowCamera *camera;
    struct CameraFollowRecord *follow;
    struct CameraFollowRecord *follow_base;
    FollowCameraLookPoint *point;
    State_springs *arm;
    FollowCameraControl *control;
    State_view *lookup;
    FollowCameraStick *stick;
    FollowCameraApproach *approach;
    FollowCameraSweep *sweep;

    s32 player = camera_obj->player;
    camera = (u8 *)&camera_transform[player];
    ratchet = camera->unk_150;
    camera_obj->unk_98 = 0;
    point = (FollowCameraLookPoint *)((u8 *)camera_obj->follow + 0x60);
    camera_stick_held_frames = 0;
    camera_stick_use_counted = 0;
    *(vu0_q *)point = *(vu0_q *)&camera->unk_190;
    point->unk_D0 = 1.5f;
    point->unk_E0 = ratchet->unk_F0;
    point->unk_E4 = 0;
    point->unk_F8 = 0;
    point->unk_F9 = 0;
    point->unk_F6 = 0;
    point->unk_10C = (camera_look_blend_frames * 5 + 2) / 6;
    point->unk_10E = 0;
    point->unk_E6 = 0;
    point->unk_FC = camera_look_spring_h_gain;
    point->unk_100 = camera_look_spring_damping;
    point->unk_104 = camera_look_spring_v_gain;
    point->unk_108 = camera_look_spring_damping;
    point->unk_D4 = 0;
    point->unk_FA = 0;
    point->unk_DC = 0;
    point->unk_D8 = 0.005f;
    point->unk_110 = 0;
    point->unk_114 = 0;
    point->unk_118 = 0;
    point->unk_11C = 0;
    arm = (State_springs *)((u8 *)camera_obj->follow + 0x180);
    arm->unk_2C = 4.639999866485596f;
    arm->unk_30 = 2.0f;
    arm->unk_34 = 0;
    arm->unk_38 = 0;
    arm->unk_28 = 0;
    arm->unk_20 = 0;
    arm->unk_24 = 0;
    arm->unk_3C = 0;
    arm->unk_3E = 0;
    arm->unk_44 = 0;
    arm->unk_50 = 0;
    arm->unk_48 = 0.003000000026077032f;
    arm->unk_54 = 0.003000000026077032f;
    arm->unk_58 = arm->unk_2C;
    control = (FollowCameraControl *)((u8 *)camera_obj->follow);
    control->unk_10 = 1;
    control->unk_12 = 0;
    control->unk_14 = 0;
    control->unk_16 = 0;
    camera_arm_drag_blends[player] = 0.85f;
    follow = camera_obj->follow;
    lookup = (State_view *)&follow->unk_20;
    lookup->unk_00 = 0;
    lookup->unk_1C = 0.005f;
    lookup->unk_20 = 0.2f;
    lookup->unk_10 = 0;
    lookup->unk_0C = 0;
    lookup->unk_02 = 0;
    lookup->unk_14 = 0;
    lookup->unk_18 = 0;
    lookup->unk_28 = 0;
    lookup->unk_2C = 0;
    lookup->unk_30 = 0;
    lookup->unk_38 = lookup->unk_34 = 0.0004188790626358241f;
    stick = (FollowCameraStick *)((u8 *)camera_obj->follow + 0x1E0);
    stick->unk_00 = 0;
    stick->unk_08 = 0;
    stick->unk_04 = 0;
    stick->unk_0C = 0;
    stick->unk_10 = 0;
    stick->unk_14 = camera_stick_turn_speeds[player];
    stick->unk_18 = 0.5235987901687622f;
    stick->unk_1C = 0;
    stick->unk_20 = 0;
    stick->unk_24 = 0;
    approach = (FollowCameraApproach *)((u8 *)camera_obj->follow + 0x260);
    approach->unk_00 = 0;
    approach->unk_10 = 0;
    approach->unk_04 = 0;
    approach->unk_06 = 0;
    approach->unk_08 = arm->unk_2C;
    approach->unk_0C = 6.0f;
    follow_base = camera_obj->follow;
    sweep = (FollowCameraSweep *)&follow_base->unk_1A0[112];
    sweep->unk_34 = 0x683;
    sweep->unk_44 = 0.1f;
    sweep->unk_3C = 1.0f;
    sweep->unk_40 = 8.0f;
    sweep->unk_30 = 0;
    sweep->unk_3A = 0;
    sweep->unk_36 = 0;
    sweep->unk_38 = 0;
    sweep->unk_48 = camera_sweep_coll_masks[player];
    sweep->unk_4C = 0;
    sweep->unk_4E = 0;
    qzero(&follow_base->unk_220);
    if (camera_obj->unk_7D == 2) {
        camera_follow_adopt_position(camera_obj);
        camera_obj->camera_obj2 = camera_obj->camera_obj;
        if (((CameraFollowCameraUnk54 *)camera->unk_54)->unk_86 == 7 && ratchet->unk_120 == 0) {
            follow->unk_20 = 0;
        } else {
            lookup->unk_00 = 75;
            lookup->unk_24 = 0.013333333656191826f;
        }
    } else {
        camera_follow_reset(camera_obj);
        camera_follow_snap(player, 1);
    }
    vec_sub_ba(arm, &camera_obj->unk_30, &point->unk_50);
    arm->unk_10 = *(vu0_q *)arm;
    *(vu0_q *)control = *(vu0_q *)&camera_obj->unk_30;
    sweep->unk_20 = *(vu0_q *)&camera_obj->unk_30;
    vec_scale((f32 *)&vertical_part, &ratchet->unk_80.x, vec3_dot((f32 *)arm, &ratchet->unk_80.x));
    vec_sub_ab(&horizontal_part, arm, &vertical_part);
    sweep->unk_30 = arm->unk_2C - vec_length((f32 *)&horizontal_part);
    if (sweep->unk_30 < -0.1f) sweep->unk_3A = 1;
    lookup->unk_08 = arm->unk_30;
    lookup->unk_04 = point->unk_D0;
    camera_obj->unk_7E = 0;
    if (camera->unk_54 && ((CameraFollowCameraUnk54 *)camera->unk_54)->unk_86 == 32) {
        ((struct CameraTransform *)camera_transform)[camera_obj->player].unk_2C8 = 0.075f;
        ((struct CameraTransform *)camera_transform)[camera_obj->player].unk_2B8 = 0.075f;
    }
}
/* localdecomp:end func_L01_003E7138 */

/* localdecomp:start func_L01_003E75A8 */
#include "vu0.h"

extern u8 camera_hero_copies_003E75A8[];
extern f32 vec_length_003E75A8(void *);
extern void vec_set_length_003E75A8(void *, void *, f32);
extern void vec_scale_003E75A8(void *, void *, f32);


/* Sets the desired arm to reach the given end position and updates the pull-in (how much shorter
   than the follow distance the arm is). It does not let the arm lengthen at once after
   shortening, shortens it a little while the right stick turns into an obstacle, and keeps it at
   least 0.2 long. Returns 1, or the passed 'moved' flag on the early exits. */
s32 camera_set_pull_in(struct CameraSetPullCameraObj *camera_obj, void *end_position, s32 in_collider, s32 moved) {
    u8 *follow = camera_obj->follow;
    struct CameraSetPullInRatchet *ratchet = camera_hero_copies_003E75A8 + camera_obj->unk_94 * 0x460;
    struct CameraFollowSnapArm *arm = (struct CameraFollowSnapArm *)(follow + 0x180);
    struct CameraSetPullSweep *sweep = follow + 0x210;
    struct LevelUpEffectHeroPickupPoint *point = (struct LevelUpEffectHeroPickupPoint *)(follow + 0x60);
    f32 old_length;
    f32 new_length;

    old_length = vec_length_003E75A8(arm);
    vec_sub_ab(follow + 0x180, end_position, follow + 0xB0);
    if (sweep->unk_38 != 0) {
        vec_set_length_003E75A8(arm, arm, arm->unk_2C - sweep->unk_30);
        return moved;
    }
    new_length = vec_length_003E75A8(arm);
    if (ratchet->unk_12B != 2 && __builtin_fabsf(((CameraSetPullInRatchetUnk134 *)ratchet->unk_134)->unk_100) > 0.05f && moved != 0) {
        sweep->unk_34 = 0x719;
        new_length -= 0.09f;
    }
    if (in_collider == 0 && ratchet->unk_104 != 2 && old_length < new_length) {
        vec_scale_003E75A8(arm, arm, old_length / new_length);
        sweep->unk_30 = arm->unk_2C - old_length;
        return moved;
    }
    if (new_length < 0.2f) {
        if (new_length <= 0.0001f) {
            vec_set_length_003E75A8(arm, point->unk_E0 + 0xC0, -0.2f);
        } else {
            vec_scale_003E75A8(arm, arm, 0.2f / new_length);
        }
        new_length = 0.2f;
    }
    sweep->unk_30 = arm->unk_2C - new_length;
    return 1;
}
/* localdecomp:end func_L01_003E75A8 */

/* localdecomp:start func_L01_003E77B0 */
#include "vu0.h"
extern u8 camera_view_blocks[];
extern vu0_q coll_hit_point_l01_003E77B0[];
extern vu0_q coll_resolved_position_003E77B0[];
extern f32 vec3_dot(f32 *, f32 *);
extern void vec_set_length(f32 *, f32 *, f32);
extern s32 camera_collider_push(void *, f32);
extern s32 coll_sphere_push_003E77B0(void *, f32, s32, u8 *);
extern s32 coll_sphere_camera_groups(void *, f32, s32);
extern s32 camera_set_pull_in_003E77B0(struct CameraSetPullCameraObj *, void *, s32, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0xC4];
    /* 0xC4 */ u8 *unk_C4;
} CameraAim2SpringView2;

typedef struct {
    /* 0x00 */ u8 pad_00[0x70];
    /* 0x70 */ u8 *follow_block;
} CameraAim2SpringUpdateCamera;


/* Resolves collision for a sphere at the end of the camera arm: stops it behind any wall between
   the camera's last position and the new end, then pushes it out of camera colliders and level
   geometry up to three times. Records whether the contact is floor (1), ceiling (-1) or wall (0)
   and passes the result to the pull-in update, whose return value it returns. */
s32 camera_end_sphere(struct CameraSetPullCameraObj *camera_obj) {
    vu0_v4 end_position, delta, normal;
    u8 *follow = camera_obj->follow;
    u8 *point = follow + 0x60;
    u8 *arm = follow + 0x180;
    struct CameraEndSphereSweep *sweep = follow + 0x210;
    s32 idx = camera_obj->unk_94;
    u8 *view = camera_view_blocks + idx * 1120;
    CameraAim2SpringUpdateCamera *update_camera;
    struct CameraEndSphereFollowBlock *follow_block;
    s32 mask;
    f32 radius;
    s32 in_collider = 0, moved = 0, i, pushed, result;

    vec_add_ab(&end_position, follow + 0xB0, follow + 0x180);
    sweep->unk_38 = 2;
    update_camera = *(u8 **)(camera_view_blocks + idx * 1120 - 0x10);
    mask = sweep->mask;
    follow_block = update_camera->follow_block;
    radius = follow_block->unk_254 * follow_block->unk_24C * (follow_block->unk_250 - 1.0f) + 0.35f;
    vec_sub_ab(&delta, &camera_obj->unk_30, &end_position);
    if (vec3_dot(&delta.x, &delta.x) > radius * radius && coll_line(&camera_obj->unk_30, &end_position, mask, 0, 0)) {
        *(vu0_q *)&end_position = coll_hit_point_l01_003E77B0[0];
        vec_set_length(&delta.x, (f32 *)(coll_hit_point_l01_003E77B0 + 2), 0.005f);
        vec_add_ab(&end_position, &end_position, &delta);
    }
    for (i = 0; i < 3; i++) {
        if (camera_collider_push(&end_position, radius)) in_collider = 1;
        pushed = 0;
        if (coll_sphere_push_003E77B0(&end_position, radius, mask, ((CameraAim2SpringView2 *)view)->unk_C4)) {
            *(vu0_q *)&end_position = coll_resolved_position_003E77B0[0];
            pushed = 1; moved = 1;
        }
        if (coll_sphere_camera_groups(&end_position, radius, 0)) {
            *(vu0_q *)&end_position = coll_resolved_position_003E77B0[0];
            pushed = 1; moved = 1;
        }
        if (!pushed) break;
        if (sweep->unk_38 != 0) {
            f32 dot;
            vec_sub_ba(&normal, coll_hit_point_l01_003E77B0, &end_position);
            vec_set_length(&normal.x, &normal.x, 1.0f);
            dot = vec3_dot((f32 *)(view + 0x30), &normal.x);
            if (dot > 0.75f) sweep->unk_38 = 1;
            else if (dot < -0.5f) sweep->unk_38 = -1;
            else sweep->unk_38 = 0;
        }
    }
    result = camera_set_pull_in_003E77B0(camera_obj, &end_position, in_collider, moved);
    vec_add_ab(&sweep->unk_20, point + 0x50, arm);
    if (sweep->unk_38 == 2) sweep->unk_38 = 0;
    return result;
}
/* localdecomp:end func_L01_003E77B0 */

/* localdecomp:start func_L01_003E7AA0 */
/* An obstacle check that does nothing and returns 0. */
s32 camera_obstacle_none(void) {
    u8 buf[80];
    return 0;
}
/* localdecomp:end func_L01_003E7AA0 */

/* localdecomp:start func_L01_003E7AB0 */
#include "vu0.h"
/* vu0_s: 128-bit struct with TImode, so "m" operands are TImode MEMs (per-offset stack deps) */

/* vec_load_003E7AB0(): lqc2 into a "j" register */
static __inline__ vu0_q vec_load_003E7AB0(void *source) {
    vu0_q q;
    __asm__("lqc2 %0, %1" : "=j"(q) : "m"(*(vu0_s *)source));
    return q;
}

/* vec_add_r2_003E7AB0(): vadd.xyz of two loaded values; a is listed twice so its register wins the result */
static __inline__ vu0_q vec_add_r2_003E7AB0(vu0_q a, vu0_q b) {
    vu0_q r;
    __asm__("vadd.xyz %0, %1, %2" : "=j"(r) : "j"(a), "j"(b), "j"(a));
    return r;
}

/* vec_store2_003E7AB0(): two sqc2 in one statement */
static __inline__ void vec_store2_003E7AB0(void *d1, vu0_q q1, void *d2, vu0_q q2) {
    __asm__("sqc2 %2, %0\n\tsqc2 %3, %1" : "=m"(*(vu0_s *)d1), "=m"(*(vu0_s *)d2) : "j"(q1), "j"(q2));
}

/* vec_sub_l1_003E7AB0(): d = a - b; a loaded alone, b loaded and subtracted in one statement, then sqc2 */
static __inline__ void vec_sub_l1_003E7AB0(void *d, void *a, void *b) {
    vu0_q x, t;
    __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*(vu0_s *)a));
    __asm__("lqc2 %1, %2\n\tvsub.xyz %0, %0, %1" : "+j"(x), "=&j"(t) : "m"(*(vu0_s *)b));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)d) : "j"(x));
}


typedef struct {
    /* 0x000 */ u8 pad_00[0x10];
    /* 0x010 */ s16 unk_10;
    /* 0x012 */ u8 pad_12[0x5E];
    /* 0x070 */ u8 *follow;
    /* 0x074 */ u8 pad_74[0x12];
    /* 0x086 */ s16 unk_86;
    /* 0x088 */ u8 pad_88[0xC];
    /* 0x094 */ s32 camera_transform_index;
    /* 0x098 */ u8 pad_98[0xC1];
    /* 0x159 */ u8 unk_159;
    /* 0x15A */ u8 pad_15A[0xFE];
    /* 0x258 */ s32 unk_258;
    /* 0x25C */ u8 pad_25C[0xA];
    /* 0x266 */ s16 unk_266;
    /* 0x268 */ u8 pad_268[0x4];
    /* 0x26C */ f32 unk_26C;
} CameraAim2SpringCameraObj;


/* Works out how to bend the arm around an obstacle point: moves position `push` units further
   from the obstacle, rescales its offset from the pivot to the given arm length, and returns in
   out how far that point is from the original probe position. */
void camera_arm_deflect(CameraAim2SpringCameraObj *camera_obj, vu0_v4 *out, vu0_v4 *closest, vu0_v4 *obstacle, vu0_v4 *probe, f32 push, f32 arm_length) {
    vu0_v4 delta, scaled, from_pivot, sum, origin_copy;
    u8 *follow = camera_obj->follow;
    vec_sub_ba(&delta, closest, obstacle);
    vec_set_length((f32 *)&scaled, (f32 *)&delta, push);
    vec_add_ba(closest, closest, &scaled);
    vec_sub_ba(&from_pivot, closest, follow + 0xB0);
    vec_set_length((f32 *)&from_pivot, (f32 *)&from_pivot, arm_length);
    {
        vu0_q qs = vec_load_003E7AB0(follow + 0xB0);
        vu0_q qf = vec_load_003E7AB0(&from_pivot);
        vu0_q qo;
        qs = vec_add_r2_003E7AB0(qs, qf);
        qo = vec_load_003E7AB0(probe);
        vec_store2_003E7AB0(&origin_copy, qo, &sum, qs);
    }
    vec_sub_l1_003E7AB0(out, &sum, &origin_copy);
}
/* localdecomp:end func_L01_003E7AB0 */

/* localdecomp:start func_L01_003E7B80 */
#include "vu0.h"
extern vu0_v4 coll_hit_point_l01_003E7B80[];
extern s32 camera_collision_mask[] __attribute__((section(".sdata")));
extern f32 segment_l01_closest_point(void *, void *, void *, void *, f32);
extern f32 vec_distance(void *, void *);
extern void camera_arm_deflect_003E7B80(u8 *, vu0_v4 *, vu0_v4 *, vu0_v4 *, vu0_v4 *, f32, f32);
extern s32 coll_sphere_push(void *, s32, u8 *, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0xF0];
    /* 0xF0 */ u8 *unk_F0;
} CameraAim2SpringHeroCopy;

typedef struct {
    /* 0x00 */ u8 pad_00[0x70];
    /* 0x70 */ u8 *follow_block;
} CameraAim2SpringCameraHeroCopies;


/* Keeps one probe sphere of the arm clear of a contact: if the contact point is closer to the
   arm line than a threshold that grows along the arm, moves the probe away, then tests again and
   corrects up to twice more. Updates position and returns 1 if it moved. */
s32 camera_arm_push(CameraAim2SpringCameraObj *camera_obj, vu0_v4 *position, s32 index, f32 arm_length, f32 radius) {
    vu0_v4 correction, delta, start, contact, pushed_position, arm_end, closest, extra;
    CameraAim2SpringHeroCopy *hero_copy = (u8 *)((Ent1120 *)camera_hero_copies + camera_obj->camera_transform_index);
    struct CameraArmPushFollowBlock *follow_block = ((CameraAim2SpringCameraHeroCopies *)(*(u8 **)(camera_hero_copies + camera_obj->camera_transform_index * 1120 - 0x100)))->follow_block;
    u8 *follow = camera_obj->follow;
    u8 *pivot = follow + 0xB0;
    struct FluxScopeBeamVars *arm = (struct FluxScopeBeamVars *)(follow + 0x180);
    struct CameraSetPullSweep *sweep = (struct CameraSetPullSweep *)(follow + 0x210);
    f32 end_radius, limit, clearance, distance, threshold;
    s32 moved;

    end_radius = follow_block->unk_254 * follow_block->unk_24C * (follow_block->unk_250 - 1.0f) + 0.35f;
    start = *position;
    contact = coll_hit_point_l01_003E7B80[0];
    pushed_position = coll_hit_point_l01_003E7B80[1];
    qzero(&correction);
    vec_add_ab(&arm_end, pivot, arm);
    clearance = segment_l01_closest_point(&closest, &contact, pivot, &arm_end, 0.0f);
    limit = end_radius - 0.35f;
    distance = vec_distance(pivot, &closest);
    moved = 0;
    threshold = (limit * (distance / (arm->unk_20.w - sweep->unk_30)) + 0.35f) * 0.75f;
    if (clearance < threshold) {
        camera_arm_deflect_003E7B80(camera_obj, &correction, &closest, &contact, &start, threshold - clearance, arm_length);
        moved = 1;
        *position = pushed_position;
        if (coll_sphere_push(position, camera_collision_mask[camera_obj->camera_transform_index], hero_copy->unk_F0, radius) != 0) {
            vec_sub_ab(&delta, &start, position);
            vec_add_ba(&contact, coll_hit_point_l01_003E7B80, &delta);
            clearance = segment_l01_closest_point(&closest, &contact, pivot, &arm_end, 0.0f);
            distance = vec_distance(pivot, &closest);
            threshold = (limit * (distance / (arm->unk_20.w - sweep->unk_30)) + 0.35f) * 0.75f;
            if (clearance < threshold) {
                camera_arm_deflect_003E7B80(camera_obj, &extra, &closest, &contact, &start, threshold - clearance, arm_length);
                vec_add_ab(&correction, &correction, &extra);
                *position = coll_hit_point_l01_003E7B80[1];
                if (coll_sphere_push(position, camera_collision_mask[camera_obj->camera_transform_index], hero_copy->unk_F0, radius) != 0) {
                    vec_sub_ab(&delta, &start, position);
                    vec_add_ba(&contact, coll_hit_point_l01_003E7B80, &delta);
                    clearance = segment_l01_closest_point(&closest, &contact, pivot, &arm_end, 0.0f);
                    distance = vec_distance(pivot, &closest);
                    threshold = (limit * (distance / (arm->unk_20.w - sweep->unk_30)) + 0.35f) * 0.75f;
                    if (clearance < threshold) {
                        camera_arm_deflect_003E7B80(camera_obj, &extra, &closest, &contact, &start, threshold - clearance, arm_length);
                        vec_add_ab(&correction, &correction, &extra);
                    }
                }
            }
        }
    }
    vec_add_ab(position, &start, &correction);
    return moved;
}
/* localdecomp:end func_L01_003E7B80 */

/* localdecomp:start func_L01_003E7F48 */
#include "vu0.h"
extern short coll_hit_point_l01[];

/* Returns 1 if, on sweep step 1, the latest contact point lies on the pivot side of the probe
   (against the arm direction), so the sweep should ignore it; otherwise 0. */
s32 camera_arm_contact_behind(CameraAim2SpringCameraObj *camera_obj, s32 step, f32 *probe) {
    vu0_v4 to_contact;

    f32 *arm;

    if (step == 1) {
        arm = (f32 *)(camera_obj->follow + 0x180);
        vec_sub_ab(&to_contact, coll_hit_point_l01, probe);
        if (vec3_dot((f32 *)&to_contact, arm) < 0.0f) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_003E7F48 */

/* localdecomp:start func_L01_003E7FA8 */
#include "vu0.h"


extern u8 camera_transform_003E7FA8[];
extern s32 camera_collision_mask_003E7FA8[2];
extern vu0_v4 coll_hit_point_l01_003E7FA8;
extern s32 level_current;
__asm__(".extern D_001D545C, 16");
extern void vec_set_length_003E7FA8(void *, void *, f32);
extern f32 vec3_dot_003E7FA8(void *, void *);
extern void vec_scale_003E7FA8(void *, void *, f32);
extern s32 point_in_camera_collider(void *);
extern s32 camera_arm_contact_behind_003E7FA8(void *, s32, void *, f32);
extern s32 camera_arm_push_003E7FA8(void *, void *, s32, f32, f32);

typedef struct {
    /* 0x000 */ u8 pad_00[0xB0];
    /* 0x0B0 */ vu0_q unk_B0;
    /* 0x0C0 */ u8 pad_C0[0xC0];
    /* 0x180 */ vu0_q unk_180;
    /* 0x190 */ u8 pad_190[0x74];
    /* 0x204 */ f32 tilt;
    /* 0x208 */ u8 pad_208[0x58];
    /* 0x260 */ u8 *level_camera;
} CameraAim2SpringFollow;


/* Sweeps a growing sphere from the pivot along the desired arm and bends the arm wherever the
   sphere is pushed by geometry. While the right stick is turning into a wall it also pulls the
   arm in slightly. Returns 1 if the arm changed. */
s32 camera_arm_sweep(u8 *camera_obj) {
    vu0_v4 desired_arm;
    vu0_v4 probe;
    vu0_v4 arm_direction;
    vu0_v4 step;
    vu0_v4 old;
    vu0_v4 d;
    u8 *follow;
    struct CameraFollowSnapArm *arm;
    struct CameraArmSweepRecord *sweep;
    u8 *camera;
    struct CameraArmSweepRatchet *ratchet;
    struct CameraFollowLookState *point;
    s32 moved;
    s32 added_mask_bit;
    s32 i;
    f32 radius;
    f32 travelled;
    s32 *q;

    moved = 0;
    follow = ((CameraAim2SpringCameraObj *)camera_obj)->follow;
    point = (struct CameraFollowLookState *)(follow + 0x60);
    arm = (struct CameraFollowSnapArm *)(follow + 0x180);
    *(vu0_q *)&desired_arm = ((CameraAim2SpringFollow *)follow)->unk_180;
    sweep = follow + 0x210;
    camera = camera_transform_003E7FA8 + ((CameraAim2SpringCameraObj *)camera_obj)->camera_transform_index * 0x460;
    travelled = 0.0f;
    *(vu0_q *)&probe = ((CameraAim2SpringFollow *)follow)->unk_B0;
    ratchet = (struct CameraArmSweepRatchet *)(camera + 0x150);
    vec_set_length_003E7FA8(&arm_direction, &desired_arm, 1.0f);
    radius = 0.35f;
    added_mask_bit = 0;
    if (level_current == 0x30 || level_current == 0x1C) {
        if (!(camera_collision_mask_003E7FA8[((CameraAim2SpringCameraObj *)camera_obj)->camera_transform_index] & 0x20)) {
            added_mask_bit = 1;
            camera_collision_mask_003E7FA8[((CameraAim2SpringCameraObj *)camera_obj)->camera_transform_index] |= 0x20;
        }
    }
    for (i = 0; i < (s32)(sweep->unk_40 - 1.0f); i++) {
        if (i > 0 && point_in_camera_collider(&probe) == 0
            && coll_sphere_push(&probe, camera_collision_mask_003E7FA8[((CameraAim2SpringCameraObj *)camera_obj)->camera_transform_index], ((u8 *)ratchet->unk_F0), radius) != 0
            && camera_arm_contact_behind_003E7FA8(camera_obj, i, &probe, radius) == 0) {
            step = coll_hit_point_l01_003E7FA8;
            old = probe;
            if (camera_arm_push_003E7FA8(camera_obj, &probe, i, travelled, radius) != 0) {
                moved = 1;
                if (ratchet->unk_12B != 2 && fabs_asm(((CameraArmSweepRatchetUnk134 *)ratchet->unk_134)->unk_100) > 0.05f) {
                    {
                        vu0_q qa, qb;
                        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(step));
                        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(old));
                        __asm__("vsub.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
                        __asm__("sqc2 %1, %0" : "=m"(d) : "j"(qa));
                    }
                    vec_set_length_003E7FA8(&d, &d, 1.0f);
                    if (fabs_asm(vec3_dot_003E7FA8(camera + 0x90, &d)) < 0.75f) {
                        sweep->unk_34 = 0x719;
                        sweep->unk_30 += 0.09f;
                        if (arm->unk_2C - sweep->unk_30 < 0.2f) {
                            sweep->unk_30 = arm->unk_2C - 0.2f;
                        }
                    }
                }
                {
                    vu0_q qa, qb;
                    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(probe));
                    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(point->mid));
                    __asm__("vsub.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
                    __asm__("sqc2 %1, %0" : "=m"(d) : "j"(qa));
                }
                vec_set_length_003E7FA8(arm, &d, arm->unk_2C - sweep->unk_30);
                vec_set_length_003E7FA8(&arm_direction, arm, 1.0f);
            }
        }
        radius += sweep->unk_44 * sweep->unk_3C;
        travelled += radius;
        vec_scale_003E7FA8(&step, &arm_direction, radius * ((arm->unk_2C - sweep->unk_30) / arm->unk_2C));
        {
            vu0_q qa, qb;
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(probe));
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(step));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
            __asm__("sqc2 %1, %0" : "=m"(probe) : "j"(qa));
        }
    }
    if (level_current == 0x30 || level_current == 0x1C) {
        if (added_mask_bit) {
            q = &camera_collision_mask_003E7FA8[((CameraAim2SpringCameraObj *)camera_obj)->camera_transform_index];
            *q &= ~0x20;
        }
    }
    return moved;
}
/* localdecomp:end func_L01_003E7FA8 */

/* localdecomp:start func_L01_003E8360 */
#include "vu0.h"


typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos; /* 0x10 */
    u8 *unk_20;
    struct { u8 pad[0x10]; s32 w10; } *unk_24; /* 0x24 */
    u8 pad28[0x98 - 0x28];
    s32 unk_98; /* 0x98 */
    u8 pad9C[0xAA - 0x9C];
    s16 o_class; /* 0xAA */
} M_003E8360;


typedef struct {
    u8 pad0[0x30];
    f32 unk_30;
    s16 timer;
    s16 pad36;
    s16 pad38;
    s16 unk_3A;
    u8 pad3C[0x4C - 0x3C];
    s16 counter;
    s16 unk_4E;
} E_003E8360;

typedef struct {
    u8 pad0[0x60];
    CameraObstaclesView point;  /* 0x60 */
    u8 padC0[0x180 - 0xC0];
    CameraAim2SpringView arm;  /* 0x180 */
    u8 pad1B0[0x210 - 0x1B0];
    E_003E8360 sweep;  /* 0x210 */
} B_003E8360;

typedef struct {
    u8 pad0[0x30];
    vu0_v4 pos; /* 0x30 */
    u8 pad40[0x70 - 0x40];
    B_003E8360 *base; /* 0x70 */
    u8 pad74[0x94 - 0x74];
    s32 idx; /* 0x94 */
} S_003E8360;

typedef struct {
    u8 pad0[0x80];
    vu0_v4 unk_80; /* 0x80 */
    u8 pad90[0xF0 - 0x90];
    void *unk_F0; /* 0xF0 */
    u8 padF4[0x100 - 0xF4];
    s32 unk_100; /* 0x100 */
    u8 pad104[0x11C - 0x104];
    s32 unk_11C; /* 0x11C */
    u8 pad120[0x12B - 0x120];
    u8 unk_12B; /* 0x12B */
    u8 pad12C[0x134 - 0x12C];
    struct { u8 pad[0x100]; f32 f100; f32 f104; } *unk_134; /* 0x134 */
} R_003E8360;

typedef struct {
    u8 pad0[0x20];
    vu0_v4 unk_20; /* 0x80 */
    vu0_v4 unk_30; /* 0x90 */
} T_003E8360;

typedef struct {
    u8 pad0[0x54];
    struct { u8 pad[0x86]; s16 h86; } *unk_54; /* 0x54 */
    u8 pad58[0x60 - 0x58];
    T_003E8360 view;   /* 0x60 */
    u8 padA0[0x150 - 0xA0];
    R_003E8360 r;   /* 0x150 */
    u8 pad290[0x454 - 0x290];
    s32 unk_454;       /* 0x454 */
    u8 pad458[0x460 - 0x458];
} P_003E8360;

extern u8 camera_transform_003E8360[];
extern s32 camera_arm_coll_masks_003E8360[] __attribute__((section(".sdata")));
extern M_003E8360 *ball_touched_mobys_003E8360[];
extern M_003E8360 *D_L01_002A41C0_003E8360[];
extern vu0_v4 coll_hit_point_l01_003E8360;
extern f32 D_L01_001DF680_003E8360 __attribute__((section(".sdata")));
extern s32 challenge_current_index;
extern s32 hero_back_item[];
__asm__(".extern D_L01_001DF680_003E8360, 4");
__asm__(".extern D_L01_001D7BE0_003E8360, 4");

extern void vec3_lerp_003E8360(void *, void *, void *, f32);
extern s32 ball_damage_003E8360(void *, s32, void *, void *, f32);
extern void camera_set_arm_sweep(s32, f32, f32, f32);
extern s32 moby_damageable(char *);
extern f32 vec3_dot_003E8360(void *, void *);
extern void vec_scale_003E8360(void *, void *, f32);
extern void vec_set_length_003E8360(void *, void *, f32);
extern f32 fast_asin_003E8360(f32);
extern void vec3_cross_003E8360(void *, void *, void *);
extern void vec_rotate_axis_003E8360(void *, void *, void *, f32);
extern s32 camera_arm_sweep(u8 *);
extern s32 camera_obstacle_none_003E8360(void *);
extern s32 camera_end_sphere_003E8360(void *);
extern s32 timer_tick_short_003E8360(void *);
extern f32 cosine_ease(f32, f32, f32);
extern s32 coll_line_003E8360(void *, void *, s32, void *, s32);
extern void camera_reset_follow(s32, s32);
extern f32 vec_length_003E8360(void *);

/* Keeps the follow camera out of obstacles: turns off collision on most mobys near the arm
   (restoring it at the end), swings the arm away from the listed classes that must stay solid,
   runs the arm sweep and end-sphere checks and eases the pull-in back out. It resets the follow
   camera if the view of the arm stays blocked for 25 frames or the camera is left too far
   behind. */
void camera_obstacles(struct CameraObj *camera_obj) {
    S_003E8360 *self = (S_003E8360 *)camera_obj;
    vu0_v4 arm_middle;
    vu0_v4 moby_offset;
    vu0_v4 v20;
    vu0_v4 v30;
    vu0_v4 v40;
    P_003E8360 *camera = &((P_003E8360 *)camera_transform_003E8360)[self->idx];
    B_003E8360 *follow = self->base;
    R_003E8360 *ratchet = &camera->r;
    CameraObstaclesView *point = &follow->point;
    E_003E8360 *sweep;
    CameraAim2SpringView *arm = &follow->arm;
    T_003E8360 *view;
    f32 arm_length;
    s32 collided = 0;
    s32 hidden_count = 0;
    s32 moby_count;
    s32 i;
    s32 j;
    f32 distance;
    s32 added_mask_bit;
    f32 camera_distance;

    sweep = &follow->sweep;
    view = &camera->view;
    arm_length = arm->distance - sweep->unk_30 + 1.5f;

    vec3_lerp_003E8360(&arm_middle, &point->pos, camera, 0.5f);
    moby_count = ball_damage_003E8360(&arm_middle, 1, ratchet->unk_F0, 0, arm_length * 0.5f);
    if (moby_count > 0) {
        for (i = 0; i < moby_count; i++) {
            M_003E8360 *m = ball_touched_mobys_003E8360[i];
            if (m->o_class == 0x191F || m->o_class == 0x1920) {
                camera_set_arm_sweep(self->idx, -1.0f, -1.0f, D_L01_001DF680_003E8360);
            }
            if (m->unk_98 != 0 && (!moby_damageable((char *)m) || m->o_class == 0xB6B)) {
                if (m->o_class != 0x477 && m->o_class != 0xB && m->o_class != 0x1AD6 && m->o_class != 0x1ADA &&
                    m->o_class != 0x1944 && m->o_class != 0x18DE && m->o_class != 0x1F89 && m->o_class != 0x1CAA &&
                    m->o_class != 0x109E && m->o_class != 0x109F) {
                    D_L01_002A41C0_003E8360[hidden_count++] = m;
                    m->unk_98 = 0;
                } else {
                    vec_sub_ab(&moby_offset, &m->pos, &point->pos);
                    vec_scale_003E8360(&v20, &view->unk_30, vec3_dot_003E8360(&view->unk_30, &moby_offset));
                    vec_sub_ab(&v30, &moby_offset, &v20);
                    vec_set_length_003E8360(&v30, &v30, 1.0f);
                    if (fabs_asm(1.5707964f - fast_asin_003E8360(vec3_dot_003E8360(&v30, arm) / (arm->distance - sweep->unk_30))) < 0.43633232f) {
                        vec3_cross_003E8360(&v40, arm, &view->unk_30);
                        vec_set_length_003E8360(&v40, &v40, 1.0f);
                        if (vec3_dot_003E8360(&v40, &moby_offset) > 0.0f) {
                            vec_rotate_axis_003E8360(arm, arm, &view->unk_20, -0.017453292f);
                        } else {
                            vec_rotate_axis_003E8360(arm, arm, &view->unk_20, 0.017453292f);
                        }
                    }
                }
            }
        }
    }

    if (sweep->unk_4E == 0) {
        if (camera_arm_sweep((u8 *)self)) {
            collided = 1;
        }
        if (camera_obstacle_none_003E8360(self)) {
            collided = 1;
        }
    }
    if (camera_end_sphere_003E8360(self)) {
        collided = 1;
    }
    /* The arm is never pulled in to shorter than 1.5 units here. */
    distance = arm->distance;
    if (distance - sweep->unk_30 < 1.5f) {
        sweep->timer = 0x683;
        sweep->unk_30 = distance - 1.5f;
    }
    if (camera->unk_54 != 0 && (camera->unk_54->h86 == 4 || camera->unk_54->h86 == 0x51)) {
        if (camera->unk_454 < 8) {
            sweep->timer = 0x589;
        }
    }
    if (sweep->unk_3A != 0 || (!collided && ((sweep->timer > 0 && sweep->timer < 0x683) ||
                                 (ratchet->unk_134->f100 < 0.3f && ratchet->unk_134->f104 < 0.3f)))) {
        if (timer_tick_short_003E8360(&sweep->timer)) {
            sweep->unk_3A = 0;
        }
        if (sweep->unk_3A != 0) {
            if (timer_tick_short_003E8360(&sweep->timer)) {
                sweep->unk_3A = 0;
            }
        }
        sweep->unk_30 = cosine_ease(0.0f, sweep->unk_30, (f32)sweep->timer / 1667.0f);
    } else {
        if (sweep->timer >= 0x684) {
            timer_tick_short_003E8360(&sweep->timer);
        } else {
            sweep->timer = 0x683;
        }
    }
    vec_set_length_003E8360(arm, arm, arm->distance - sweep->unk_30);

    added_mask_bit = 0;
    vec_add_ab(&moby_offset, arm, &point->pos);
    if (!(camera_arm_coll_masks_003E8360[self->idx] & 0x20)) {
        camera_arm_coll_masks_003E8360[self->idx] |= 0x20;
        added_mask_bit = 1;
    }
    if (ratchet->unk_100 != 0x31 && challenge_current_index == -1 && sweep->unk_4E == 0 &&
        coll_line_003E8360(&point->pos, &moby_offset, camera_arm_coll_masks_003E8360[self->idx], ratchet->unk_F0, 0) &&
        !point_in_camera_collider(&coll_hit_point_l01_003E8360)) {
        if (++sweep->counter >= 25) {
            camera_reset_follow(self->idx, 1);
        }
    } else {
        sweep->counter = 0;
    }

    vec_sub_ba(&v30, &self->pos, &moby_offset);
    camera_distance = vec_length_003E8360(&v30);
    vec_sub_ab(&v20, &self->pos, &point->pos);
    vec_set_length_003E8360(&v20, &v20, 1.0f);
    if ((30.0f < camera_distance && camera->unk_454 >= 9) ||
        (!ratchet->unk_12B && (challenge_current_index == -1 || hero_back_item[0] != 3) && ratchet->unk_11C > 0 && vec3_dot_003E8360(&v20, &ratchet->unk_80) > 0.0f && camera_distance < 20.0f &&
         coll_line_003E8360(&self->pos, &moby_offset, camera_arm_coll_masks_003E8360[self->idx], ratchet->unk_F0, 0))) {
        camera_reset_follow(self->idx, 0);
    }
    if (added_mask_bit) {
        camera_arm_coll_masks_003E8360[self->idx] &= ~0x20;
    }
    for (j = 0; j < hidden_count; j++) {
        D_L01_002A41C0_003E8360[j]->unk_98 = D_L01_002A41C0_003E8360[j]->unk_24->w10;
    }
}
/* localdecomp:end func_L01_003E8360 */

/* localdecomp:start func_L01_003E8AD8 */
/* Gives up a level camera's hold on the player's follow camera. Returns 1 if this camera held
   it, 0 if another did, and -1 if the current camera is not the follow camera (class 0). */
s32 camera_follow_release(struct Moby *level_camera) {
    Entry *cameras = camera_transform;
    struct CameraFollowReleaseRecord *follow = cameras[*(s32 *)&level_camera->prev_state].camera_obj;
    if (follow->unk_86) {
        return -1;
    }
    follow = follow->follow;
    if ((u8 *)follow->unk_260 == level_camera) {
        follow->unk_260 = 0;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_003E8AD8 */

/* localdecomp:start func_L01_003E8B28 */
extern struct CameraInstanceTable *camera_instance_table;

typedef struct {
    /* 0x00 */ u8 pad_00[0x84];
    /* 0x84 */ s16 camera_instance_index;
} CameraAim2SpringHolder;

/* Claims the player's follow camera for a level camera: succeeds if nobody holds it, if this
   camera already does, or if this camera's record has a higher priority byte than the holder's.
   Returns 1 on success, 0 if refused and -1 if the current camera is not the follow camera
   (class 0). */
s32 camera_follow_claim(struct Moby *level_camera) {
    Entry *cameras = ((Entry *)&camera_transform);
    CameraAim2SpringCameraObj *camera_obj = cameras[*(s32 *)&level_camera->prev_state].camera_obj;
    CameraAim2SpringFollow *follow;
    CameraAim2SpringHolder *holder;
    if (camera_obj->unk_86) {
        return -1;
    }
    follow = camera_obj->follow;
    holder = follow->level_camera;
    if (holder == 0) {
        follow->level_camera = level_camera;
        return 1;
    }
    if (holder == level_camera) {
        return 1;
    }
    if (((u8 *)camera_instance_table[holder->camera_instance_index].params)[28] < ((u8 *)camera_instance_table[*(s16 *)&level_camera->bsphere_class.y].params)[28]) {
        follow->level_camera = level_camera;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_003E8B28 */

/* localdecomp:start func_L01_003E8BD0 */
/* Sets the follow distance target and spring gain for this frame. With both set, the distance
   also becomes the approach's starting distance. Only acts while the follow camera is current. */
void camera_set_distance(s32 player, s32 both, f32 distance, f32 gain) {
    CameraAim2SpringCamera *camera = ((u8 *)&camera_transform) + player * 1120;
    CameraAim2SpringCameraObj *camera_obj = camera->camera_obj;
    if (camera_obj->unk_86 == 0) {
        struct CameraSetDistanceArm *arm = camera_obj->follow + 0x180;
        arm->unk_3C = 1;
        arm->gain = gain;
        arm->distance_40 = distance;
        if (both) {
            arm->distance_58 = distance;
        }
    }
}
/* localdecomp:end func_L01_003E8BD0 */

/* localdecomp:start func_L01_003E8C28 */
/* Sets the follow camera's height target and spring gain for this frame. Only acts while the
   follow camera is current. */
void camera_set_height(s32 player, f32 height, f32 gain) {
    CameraAim2SpringCamera *camera = ((u8 *)&camera_transform) + player * 1120;
    CameraAim2SpringCameraObj *camera_obj = camera->camera_obj;
    if (camera_obj->unk_86 == 0) {
        struct CameraSetHeightArm *arm = camera_obj->follow + 0x180;
        arm->unk_3E = 1;
        arm->height = height;
        arm->gain = gain;
    }
}
/* localdecomp:end func_L01_003E8C28 */

/* localdecomp:start func_L01_003E8C70 */

typedef struct {
    /* 0x00 */ u8 pad_00[0x70];
    /* 0x70 */ u8 *rest_follow;
} CameraAim2SpringRestSlot;

typedef struct {
    /* 0x000 */ u8 pad_00[0x130];
    /* 0x130 */ f32 unk_130;
} CameraAim2SpringRestFollow;


/* Sets the look-height target and spring gain for this frame; with the flag set the value is
   added to the resting follow camera's look height. Only acts while the follow camera is
   current. */
void camera_set_look_height(s32 player, s32 relative, f32 height, f32 gain)
{
    CameraAim2SpringCamera *camera = (u8 *)camera_transform + player * 0x460;
    CameraAim2SpringCameraObj *camera_obj = camera->camera_obj;

    if (camera_obj->unk_86 == 0) {
        u8 *follow = camera_obj->follow;
        struct CameraSetLookPoint *point = follow + 0x60;

        point->unk_FA = 1;
        point->gain = gain;
        if (relative) {
            CameraAim2SpringRestSlot *rest_slot = (u8 *)camera_rest_cameras + player * 0xB0;
            CameraAim2SpringRestFollow *rest_follow = rest_slot->rest_follow;
            point->height = rest_follow->unk_130 + height;
        } else {
            point->height = height;
        }
    }
}
/* localdecomp:end func_L01_003E8C70 */

/* localdecomp:start func_L01_003E8CE0 */
/* Sets the follow camera's extra yaw target and its two spring constants, given in degrees and
   scaled by 0.0004. Only acts while the follow camera is current. */
void camera_set_extra_yaw(s32 player, f32 yaw, f32 gain_degrees, f32 damping_degrees) {
    CameraAim2SpringCamera *camera = ((u8 *)&camera_transform) + player * 1120;
    CameraAim2SpringCameraObj *camera_obj = camera->camera_obj;
    if (camera_obj->unk_86 == 0) {
        u8 *follow = camera_obj->follow;
        struct CameraSetExtraLookup *lookup = follow + 32;

        lookup->yaw = yaw;
        lookup->unk_34 = gain_degrees * 0.0174532925f * 0.0004000000189f;
        lookup->unk_38 = damping_degrees * 0.0174532925f * 0.0004000000189f;
    }
}
/* localdecomp:end func_L01_003E8CE0 */

/* localdecomp:start func_L01_003E8D48 */
/* Sets the follow camera's tilt target (radians). Only acts while the follow camera is current. */
void camera_set_tilt(s32 player, f32 tilt) {
    CameraAim2SpringCamera *camera = ((u8 *)&camera_transform) + player * 1120;
    CameraAim2SpringCameraObj *camera_obj = camera->camera_obj;
    if (camera_obj->unk_86 == 0) {
        CameraAim2SpringFollow *follow = camera_obj->follow;
        follow->tilt = tilt;
    }
}
/* localdecomp:end func_L01_003E8D48 */

/* localdecomp:start func_L02_003C1360 */
extern u8 camera_transform_florana[];

typedef struct {
    /* 0x000 */ u8 pad_00[0x10];
    /* 0x010 */ s16 enabled;
    /* 0x012 */ u8 pad_12[0x147];
    /* 0x159 */ u8 unk_159;
    /* 0x15A */ u8 pad_15A[0xFE];
    /* 0x258 */ s32 mask;
    /* 0x25C */ u8 pad_25C[0xA];
    /* 0x266 */ s16 unk_266;
    /* 0x268 */ u8 pad_268[0x4];
    /* 0x26C */ f32 distance;
} CameraAim2SpringCameraObjUnk70;

/* Sets the far distance that the follow camera moves out to when the hero runs towards it. Only
   acts while the follow camera is current. */
void camera_set_approach_distance(s32 player, f32 distance) {
    CameraAim2SpringCamera *camera = camera_transform_florana + player * 1120;
    CameraAim2SpringCameraObj *camera_obj = camera->camera_obj;

    if (camera_obj->unk_86 == 0) {
        ((CameraAim2SpringCameraObjUnk70 *)camera_obj->follow)->distance = distance;
    }
}
/* localdecomp:end func_L02_003C1360 */

/* localdecomp:start func_L01_003E8D80 */
/* Switches the follow camera's arm drag on or off (follow +0x10). Only acts while the follow
   camera is current. */
void camera_set_arm_drag(s32 player, s32 enabled) {
    CameraAim2SpringCamera *camera = ((u8 *)&camera_transform) + player * 1120;
    CameraAim2SpringCameraObj *camera_obj = camera->camera_obj;
    if (camera_obj->unk_86 == 0) {
        ((CameraAim2SpringCameraObjUnk70 *)camera_obj->follow)->enabled = enabled;
    }
}
/* localdecomp:end func_L01_003E8D80 */

/* localdecomp:start func_L01_003E8DB8 */
/* Sets the horizontal look-point spring gain and damping; a zero leaves that value unchanged.
   Only acts while the follow camera is current. */
void camera_look_springs_h(s32 player, f32 gain, f32 damping) {
    CameraAim2SpringCamera *camera = ((u8 *)&camera_transform) + player * 1120;
    CameraAim2SpringCameraObj *camera_obj = camera->camera_obj;
    struct CameraFollowLookState *point;
    if (camera_obj->unk_86 != 0) {
        return;
    }
    point = (struct CameraFollowLookState *)(camera_obj->follow + 0x60);
    if (gain != 0.0f) {
        point->gain_FC = gain;
    }
    if (damping != 0.0f) {
        point->damping_100 = damping;
    }
}
/* localdecomp:end func_L01_003E8DB8 */

/* localdecomp:start func_L01_003E8E10 */
/* Sets the vertical look-point spring gain and damping; a zero leaves that value unchanged. Only
   acts while the follow camera is current. */
void camera_look_springs_v(s32 player, f32 gain, f32 damping) {
    Entry *camera = &camera_transform[player];
    CameraAim2SpringCameraObj *camera_obj = camera->camera_obj;
    struct CameraFollowLookState *point;

    if (camera_obj->unk_86 == 0) {
        point = (struct CameraFollowLookState *)(camera_obj->follow + 0x60);
        if (gain != 0.0f) {
            point->gain_104 = gain;
        }
        if (damping != 0.0f) {
            point->damping_108 = damping;
        }
    }
}
/* localdecomp:end func_L01_003E8E10 */


/* localdecomp:start func_L01_003E8E70 */
/* Stops the follow camera from backing away this frame when the hero runs towards it. Only acts
   while the follow camera is current. */
void camera_no_push_back(s32 player) {
    CameraAim2SpringCamera *camera = ((u8 *)&camera_transform) + player * 1120;
    CameraAim2SpringCameraObj *camera_obj = camera->camera_obj;
    if (camera_obj->unk_86 == 0) {
        ((CameraAim2SpringCameraObjUnk70 *)camera_obj->follow)->unk_266 = 1;
    }
}
/* localdecomp:end func_L01_003E8E70 */

/* localdecomp:start func_L01_003E8EA8 */
/* Turns on the aim blend for this frame. Only acts while the follow camera is current. */
void camera_look_blend_on(s32 player) {
    CameraAim2SpringCamera *camera = ((u8 *)&camera_transform) + player * 1120;
    CameraAim2SpringCameraObj *camera_obj = camera->camera_obj;
    if (camera_obj->unk_86 == 0) {
        ((CameraAim2SpringCameraObjUnk70 *)camera_obj->follow)->unk_159 = 1;
    }
}
/* localdecomp:end func_L01_003E8EA8 */

/* localdecomp:start func_L01_003E8EE8 */
/* Sets the collision mask used by the follow camera's arm checks. Only acts while the follow
   camera is current. */
void camera_set_collision_mask(s32 player, s32 mask) {
    CameraAim2SpringCamera *camera = ((u8 *)&camera_transform) + player * 1120;
    CameraAim2SpringCameraObj *camera_obj = camera->camera_obj;
    if (camera_obj->unk_86 == 0) {
        ((CameraAim2SpringCameraObjUnk70 *)camera_obj->follow)->mask = mask;
    }
}
/* localdecomp:end func_L01_003E8EE8 */

/* localdecomp:start func_L01_003E8F20 */
/* Sets the arm sweep's radius scale (x), step count (y) and radius growth per step (z); -1
   leaves a value unchanged. Only acts while the follow camera is current. */
void camera_set_arm_sweep(s32 player, f32 radius_scale, f32 steps, f32 radius_growth) {
    Entry *camera = (Entry *)((u8 *)camera_transform + player * 1120);
    Q_003E8F20 *camera_obj = (Q_003E8F20 *)camera->camera_obj;
    struct CameraSetArmRecord *sweep;

    if (camera_obj->unk_86 != 0) {
        return;
    }
    sweep = camera_obj->unk_70 + 0x210;
    if (radius_scale != -1.0f) {
        sweep->radius_scale = radius_scale;
    }
    if (steps != -1.0f) {
        sweep->steps = steps;
    }
    if (radius_growth != -1.0f) {
        sweep->radius_growth = radius_growth;
    }
}
/* localdecomp:end func_L01_003E8F20 */

/* localdecomp:start func_L01_003E8F90 */
/* Locks right-stick axes for this frame (bit 0 is x, bit 1 is y); -1 locks both. Only acts while
   the follow camera is current. */
void camera_lock_stick(s32 player, s32 axes) {
    CameraAim2SpringCamera *camera = ((u8 *)&camera_transform) + player * 1120;
    CameraAim2SpringCameraObj *camera_obj = camera->camera_obj;
    if (camera_obj->unk_86 == 0) {
        struct CameraLockStick *stick = (struct CameraLockStick *)(camera_obj->follow + 0x1E0);
        if (axes == -1) {
            stick->unk_10 |= 3;
        } else {
            stick->unk_10 |= axes;
        }
    }
}
/* localdecomp:end func_L01_003E8F90 */

/* localdecomp:start func_L01_003E8FE8 */
#include "vu0.h"
extern struct CameraViewBlocks camera_view_blocks_3E8FE8[];
extern void vec_scale(f32 *, f32 *, f32);
extern f32 vec_length(f32 *);
extern void vec3_cross(f32 *, f32 *, f32 *);
extern f32 fast_asin(f32);
extern f32 angle_sub(f32, f32);
extern f32 scalar_cubic(f32, f32, f32, f32, f32);
/* Steers the follow camera towards sitting behind a direction: measures the horizontal angle
   left between the arm and that direction and writes a virtual right-stick x that eases the
   camera round. Returns the angle; does not steer if limit is non-zero and the angle exceeds it. */
f32 camera_steer_to(struct CameraSteerCameraObj *camera_obj, f32 *direction, f32 limit) {
    f32 vertical_part[4] __attribute__((aligned(16)));
    f32 flat_direction[4] __attribute__((aligned(16)));
    f32 flat_arm[4] __attribute__((aligned(16)));
    f32 c[4] __attribute__((aligned(16)));
    u8 *follow = camera_obj->follow;
    u8 *arm = follow + 0x180;
    struct CameraLockStick *stick = (struct CameraLockStick *)(follow + 0x1E0);
    struct CameraViewBlocks *view = &camera_view_blocks_3E8FE8[camera_obj->unk_94];
    f32 *up;
    f32 dot, length_product, len_b, angle, sign, amount;
    f32 turn = 0.0f;
    up = view->unk_20;
    vec_scale(vertical_part, up, vec3_dot(direction, up));
    vec_sub_ba((vu0_v4 *)flat_direction, (vu0_v4 *)direction, (vu0_v4 *)vertical_part);
    vec_scale(vertical_part, up, vec3_dot((f32 *)arm, up));
    vec_sub_ba((vu0_v4 *)flat_arm, (vu0_v4 *)arm, (vu0_v4 *)vertical_part);
    dot = vec3_dot(flat_direction, flat_arm);
    length_product = vec_length(flat_direction);
    if (length_product == 0.0f) return turn;
    len_b = vec_length(flat_arm);
    length_product = length_product * len_b;
    if (length_product == 0.0f) return turn;
    angle = 1.5707964f - fast_asin(dot / length_product);
    sign = -1.0f;
    vec3_cross(c, flat_direction, up);
    if (0.0f <= vec3_dot(c, flat_arm)) sign = 1.0f;
    turn = angle_sub(3.1415927f, angle);
    if (limit != 0.0f && limit < __builtin_fabsf(turn)) return turn;
    amount = scalar_cubic(-1.0f, 0.0f, 1.0f, 0.0f, turn / 1.5707964f);
    if (1.0f < amount) amount = 1.0f;
    stick->unk_1C = amount * sign;
    return turn;
}
/* localdecomp:end func_L01_003E8FE8 */

/* localdecomp:start func_L01_003E9218 */
#include "vu0.h"
extern void camera_steer_to_003E9218(struct CameraSteerCameraObj *, vu0_v4 *);
/* Steers the follow camera to look towards a world position: passes the offset from the follow
   point to camera_steer_to. The turn limit is passed through in a float register. */
void camera_steer_to_point(struct CameraSteerCameraObj *camera_obj, vu0_v4 *position) {
    vu0_v4 direction;
    vec_sub_ab(&direction, position, (u8 *)camera_obj->follow + 0x60);
    camera_steer_to_003E9218(camera_obj, &direction);
}
/* localdecomp:end func_L01_003E9218 */

/* localdecomp:start func_L01_003E9250 */
extern void camera_steer_to_003E9250(struct CameraSteerCameraObj *a0, f32 f12);
/* Sets the camera's turn speed and steers it towards a direction. The direction vector arrives
   in the second argument register and is passed straight on; b is the turn limit. Does nothing
   if the speed is zero. */
void camera_steer_at(s32 player, f32 turn_speed, f32 limit) {
    CameraAim2SpringCamera *camera = ((u8 *)&camera_transform) + player * 1120; struct CameraSteerCameraObj *camera_obj = camera->camera_obj;
    if (camera_obj->unk_86 == 0 && turn_speed != 0.0f) {
        ((struct CameraLockOnTurnFollow *)camera_obj->follow)->turn_speed = turn_speed;
        camera_steer_to_003E9250(camera_obj, limit);
    }
}
/* localdecomp:end func_L01_003E9250 */

/* localdecomp:start func_L01_003E92B0 */
extern void camera_steer_to_point_003E92B0(struct CameraSteerCameraObj *, f32);
/* Sets the camera's turn speed and steers it towards a world position, which arrives in the
   second argument register and is passed straight on. */
void camera_lock_on_turn(s32 player, f32 turn_speed, f32 limit) {
    struct CameraSteerCameraObj *camera_obj = (((S_003E7430 *)&camera_transform) + player)->camera_obj;
    if (camera_obj->unk_86 == 0) {
        ((struct CameraLockOnTurnFollow *)camera_obj->follow)->turn_speed = turn_speed;
        camera_steer_to_point_003E92B0(camera_obj, limit);
    }
}
/* localdecomp:end func_L01_003E92B0 */

/* localdecomp:start func_L01_003E92F8 */
extern VehicleCameraMoveView camera_invert_h_options[];
extern s32 camera_invert_v_options[][8];
extern u8 camera_setting[];
extern s32 play_time_ticks;
extern Counter usage_records;
__asm__(".extern D_L01_001DF674, 4");
__asm__(".extern D_L01_001DF678, 4");
extern s32 camera_stick_held_frames;
extern s32 camera_stick_use_counted;

/* Reads the camera's right-stick input into x and y, applying the stick locks, the invert
   options and the virtual stick. The first time x has been held for more than 12 frames it also
   updates a set of statistics. */
void camera_stick_input(struct CameraObj *camera_obj, f32 *x, f32 *y)
{
    CameraStickInputCameraStickState *stick = (CameraStickInputCameraStickState *)((u8 *)camera_obj->follow + 0x1E0);
    Ent_003E92F8 *ratchet = (Ent_003E92F8 *)(camera_hero_copies + camera_obj->player * 0x460);
    Counter *stats;
    u32 time;
    s32 held_frames;
    s32 k = 0;

    if (stick->flags & 1) {
        *x = 0.0f;
    } else {
        *x = ratchet->unk_134[0x100 / 4];
        if (camera_invert_h_options[camera_setting[0]].v == 0)
            *x = -*x;
    }
    if (*x == 0.0f) {
        camera_stick_held_frames = 0;
        camera_stick_use_counted = 0;
        if (stick->unk_1C != 0.0f)
            *x = stick->unk_1C;
    } else {
        held_frames = camera_stick_held_frames + 1;
        stick->unk_14 = camera_stick_turn_speeds[camera_obj->player];
        camera_stick_held_frames = held_frames;
        if (camera_stick_use_counted == 0 && held_frames > 0xC) {
            stats = &usage_records;
            if (stats->count < 0xFFFF)
                stats->count++;
            time = (play_time_ticks * 5 + 2) / 6;
            if (stats->best < time)
                stats->best = time;
            stats->flags = (stats->flags | (1 << level_current)) | 0x80000000;
            camera_stick_use_counted = 1;
        }
    }
    if (stick->flags & 2) {
        *y = 0.0f;
        *y = stick->unk_24 / 0.6981317f;
    } else {
        f32 v = ratchet->unk_134[0x104 / 4];
        *y = -v;
        if (camera_invert_v_options[camera_setting[0]][k] == 0)
            *y = v;
        if (*y == 0.0f)
            *y = stick->unk_24 / 0.6981317f;
    }
}
/* localdecomp:end func_L01_003E92F8 */

/* localdecomp:start func_L01_003E9500 */
/* fabs is the game's fabs_asm (include/vu0.h) at every site of this file. */
#include "vu0.h"
extern f32 camera_elevation_step_limits[2];
extern s32 D_001D52F4;
extern void vec_rotate_axis(f32 *, f32 *, f32 *, f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);

/* Applies the stick to the desired arm: smooths the input, turns the arm about the up axis and
   moves its elevation towards the angle the y axis asks for, at a limited rate. It stops raising
   the arm after a ceiling contact. */
void camera_manual_input(struct CameraObj *camera_obj, f32 stick_x, f32 b)
{
    f32 tilt_axis[4];
    struct Follow *follow;
    struct CameraManualInputArm *arm;
    struct CameraManualInputStick *stick;
    u8 *view;
    f32 *up;
    f32 none;
    f32 accel_limit;
    f32 target_elevation;
    f32 x;
    f32 old_y;

    none = 0.0f;
    follow = camera_obj->follow;
    stick = &follow->unk_1E0;
    arm = &follow->arm;
    view = camera_view_blocks + camera_obj->player * 1120;
    x = stick->unk_14;
    follow->unk_1E0 = camera_spring((f32 *)(follow->unk_1E4), follow->unk_1E0, stick_x, 2.0f, 4.0f, none);
    x = x * follow->unk_1E0;
    arm->unk_34 = x;
    if (b < -0.3f) {
        b = (b + 0.3f) * 1.4285715f;
    } else if (0.3f < b) {
        b = (b - 0.3f) * 1.4285715f;
    } else {
        b = none;
    }
    if (b == 0.0f || (old_y = stick->old_y, fabs_asm(b) < fabs_asm(old_y) && ((0.0f < b && 0.0f < old_y) || (b < 0.0f && old_y < 0.0f)))) {
        accel_limit = 0.01f;
    } else {
        accel_limit = 0.02f;
    }
    stick->old_y = camera_spring((f32 *)stick->velocity, stick->old_y, b, 2.0f, 4.0f, accel_limit);
    target_elevation = stick->old_y * DEG_TO_RAD(40.0f);
    if (stick_x == 0.0f) {
        vec_rotate_axis((f32 *)arm, (f32 *)arm, (f32 *)(view + 32), stick->unk_20);
        up = (f32 *)(view + 32);
    } else {
        up = (f32 *)(view + 32);
        vec_rotate_axis((f32 *)arm, (f32 *)arm, up, arm->unk_34);
    }
    /* From here b and x give the arm's vertical part and length, then its elevation angle. */
    b = vec3_dot((f32 *)arm, up);
    x = vec_length((f32 *)arm);
    vec3_cross(tilt_axis, up, (f32 *)arm);
    vec_set_length(tilt_axis, tilt_axis, 1.0f);
    x = fast_atan2(x, b);
    if (fabs_asm(x) < fabs_asm(target_elevation) && accel_limit == 0.01f) {
        stick->old_y = x / DEG_TO_RAD(40.0f);
    }
    if (x < target_elevation) {
        if (target_elevation < angle_add(x, camera_elevation_step_limits[D_001D52F4])) {
            arm->angle = angle_sub(target_elevation, x);
        } else {
            arm->angle = camera_elevation_step_limits[D_001D52F4];
        }
    } else if (target_elevation < x) {
        if (((struct CameraLockOnTurnFollow *)camera_obj->follow)->unk_248 < 0) {
            arm->angle = 0.0f;
        } else if (angle_add(x, -camera_elevation_step_limits[D_001D52F4]) < target_elevation) {
            arm->angle = angle_sub(target_elevation, x);
        } else {
            arm->angle = -camera_elevation_step_limits[D_001D52F4];
        }
    } else {
        arm->angle = 0.0f;
    }
    if (target_elevation < 0.0f) {
        ((struct CameraLockOnTurnFollow *)camera_obj->follow)->unk_22 = 1;
    }
    vec_rotate_axis((f32 *)arm, (f32 *)arm, tilt_axis, arm->angle);
}
/* localdecomp:end func_L01_003E9500 */

/* localdecomp:start func_L01_003E9908 */
#include "vu0.h"
/* While arm drag is on, pulls the desired arm towards the offset from the pivot to the camera's
   last position, then clamps its length between the follow distance less the pull-in and the
   follow distance. */
void camera_arm_drag(struct CameraObj *camera_obj) {
    extern void vec3_lerp(f32 *, f32 *, f32 *, f32);
    extern f32 vec_length(f32 *);
    extern void vec_set_length(f32 *, f32 *, f32);
    vu0_v4 last_offset;
    struct Follow *follow = camera_obj->follow;
    struct CameraSetPullSweep *sweep = (struct CameraSetPullSweep *)(follow->unk_210);
    f32 *arm = &follow->arm.x;
    f32 length;
    if (follow->unk_10 > 0) {
        vec_sub_ba(&last_offset, follow, &follow->unk_B0);
        vec3_lerp(arm, arm, (f32 *)&last_offset, camera_arm_drag_blends[camera_obj->player]);
        length = vec_length(arm);
        if (arm[0x2C/4] < length) {
            length = arm[0x2C/4];
            vec_set_length(arm, arm, length);
        } else if (length < arm[0x2C/4] - sweep->unk_30) {
            length = arm[0x2C/4] - sweep->unk_30;
            vec_set_length(arm, arm, length);
        }
        sweep->unk_30 = arm[0x2C/4] - length;
    }
}
/* localdecomp:end func_L01_003E9908 */

/* localdecomp:start func_L01_003E99E8 */
#include "vu0.h"
/* One player's 0x460-byte slot of `camera_transform`: +0x60 is the view, +0x26C the pitch flag. */
typedef struct {
    /* 0x000 */ u8 pad[0x26C];
    /* 0x26C */ s32 unk_26C;
    /* 0x270 */ u8 pad2[0x460 - 0x270];
} CameraAim2SpringPlayer;

/*
 * Final placement of follow camera CAM's basis for the frame. rac2's twin is func_L00_00425560
 * (OpenRAC/rac2-decomp, src/levels/shared/L00_004224D0-follow-g8.c); this is that C with rac3's
 * addresses. In target mode 0xB it looks along the hero; otherwise it builds the forward row from
 * the target-to-eye direction with the view axis projected off, eases the orbit and eye heights,
 * pitches by the smoothed look angle clamped to +-70 degrees, blends out the start-up timer and
 * re-orthogonalises the right and up rows.
 */
void camera_orient(struct CameraObj *cam)
{
    extern f32 camera_angle_spring(f32 *, f32, f32, f32, f32, f32);
    extern void vec3_lerp(f32 *, f32 *, f32 *, f32);
    u8 *view;
    struct Follow *follow;
    struct CameraOrientPoint *point;
    struct CameraOrientLookup *lookup;
    struct Follow *follow_block;
    struct FloranaEnemyProjectileVars *arm;
    u8 *right;
    u8 *up;
    u8 *w;
    f32 g, r0, g2, d, r, pitch, slope_pitch, x, eased_pitch, arm_height, arm_length;
    vu0_v4 v0, v1, v2, v3, v4;

    view = camera_view_blocks + cam->player * 0x460;
    follow = cam->follow;
    point = &follow->unk_12[78];
    lookup = &follow->unk_12[14];
    if (point->unk_E4 == 0xB) {
        vec_sub_ba(cam, camera_view_blocks + 0x150 + cam->player * 0x460, &cam->unpushed_position);
        right = cam->unk_10;
        vec_set_length((f32 *)cam, (f32 *)cam, 1.0f);
        up = &cam->unk_10[16];
        timer_tick_short(lookup);
    } else {
        g = vec3_dot(&follow->unk_A0.x, (f32 *)(view + 0x20));
        vec_scale((f32 *)&v0, (f32 *)(view + 0x20), g);
        vec_sub_ba(&v1, &follow->unk_A0, &v0);
        follow_block = cam->follow;
        arm = &follow_block->arm;
        g = vec3_dot(&cam->unpushed_position.x, (f32 *)(view + 0x20));
        vec_scale((f32 *)&v0, (f32 *)(view + 0x20), g);
        vec_sub_ba(&v2, &cam->unpushed_position, &v0);
        vec_sub_ab(&v3, &v1, &v2);
        if (lookup->unk_28 != 0.0f) {
            vec_rotate_axis((f32 *)&v3, (f32 *)&v3, (f32 *)(view + 0x20), lookup->unk_28);
        }
        r0 = vec_length((f32 *)&v3);
        if (0.05f <= r0) {
            vec_scale((f32 *)cam, (f32 *)&v3, 1.0f / r0);
        } else {
            g = vec3_dot((f32 *)cam, (f32 *)(view + 0x20));
            vec_scale((f32 *)&v4, (f32 *)(view + 0x20), g);
            vec_sub_ab(cam, cam, &v4);
        }
        w = cam->unk_10;
        vec3_cross((f32 *)w, (f32 *)cam, (f32 *)(view + 0x20));
        vec_set_length((f32 *)w, (f32 *)w, 1.0f);
        right = w;
        slope_pitch = 0.0f;
        lookup->unk_08 = camera_spring((f32 *)lookup->velocity2, lookup->unk_08, arm->position.x, 0.004f, 0.2f, 0.0f);
        up = &cam->unk_10[16];
        g2 = camera_spring((f32 *)lookup->velocity, lookup->unk_04, point->target, 0.004f, 0.2f, 0.0f);
        d = lookup->unk_08 - g2;
        lookup->unk_04 = g2;
        vec_scale((f32 *)&v0, (f32 *)(view + 0x20), -vec3_dot((f32 *)&arm->unk_10[0], (f32 *)(view + 0x20)));
        vec_sub_ba(&v0, &v0, &v3);
        w = (u8 *)&v4;
        vec_sub_ba(w, &cam->unpushed_position, &v0);
        vec_scale((f32 *)&v0, (f32 *)(view + 0x20), -d);
        vec_sub_ba(w, w, &v0);
        vec_sub_ba(&v3, w, &cam->unpushed_position);
        r = vec_length((f32 *)&v3);
        if (r != 0.0f) {
            pitch = vec3_dot((f32 *)cam, (f32 *)&v3);
            pitch = 1.5707964f - fast_asin(pitch / r);
            vec3_cross((f32 *)up, (f32 *)right, (f32 *)cam);
            if (vec3_dot((f32 *)up, (f32 *)&v3) < 0.0f) {
                pitch = -pitch;
            }
            arm_height = vec3_dot((f32 *)arm, (f32 *)(view + 0x20));
            arm_length = vec_length((f32 *)arm);
            if (((CameraAim2SpringPlayer *)camera_transform)[cam->player].unk_26C != 0) {
                x = fast_atan2(arm_length, arm_height) / DEG_TO_RAD(40.0f);
                if (x < -0.1f) {
                    x = -x;
                    if (0.5f < x) {
                        x = 1.0f - x;
                    }
                    x = x + x;
                    slope_pitch += x * (DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME);
                }
            }
            eased_pitch = camera_angle_spring((f32 *)lookup->velocity3, lookup->eased_pitch, slope_pitch, lookup->accel, lookup->damping, 0.0f);
            lookup->eased_pitch = eased_pitch;
            pitch = angle_sub(pitch, eased_pitch);
            if (DEG_TO_RAD(70.0f) < pitch) {
                pitch = DEG_TO_RAD(70.0f);
            } else if (pitch < -DEG_TO_RAD(70.0f)) {
                pitch = -DEG_TO_RAD(70.0f);
            }
            vec_rotate_axis((f32 *)cam, (f32 *)cam, (f32 *)right, pitch);
            vec_set_length((f32 *)cam, (f32 *)cam, 1.0f);
        }
    }
    if (lookup->timer != 0) {
        timer_tick_short(lookup);
        vec3_lerp((f32 *)cam, (f32 *)cam, (f32 *)cam->unk_40, (f32)lookup->timer * lookup->unk_24);
        vec_set_length((f32 *)cam, (f32 *)cam, 1.0f);
    }
    vec3_cross((f32 *)right, (f32 *)cam, (f32 *)(view + 0x20));
    vec_set_length((f32 *)right, (f32 *)right, 1.0f);
    vec3_cross((f32 *)up, (f32 *)right, (f32 *)cam);
}
/* localdecomp:end func_L01_003E99E8 */

/* localdecomp:start func_L01_003E9F40 */
typedef struct {
    u8 pad0[0x60];
    u8 motion[0xF0];  /* 0x060: +0x80 the hero's move, +0xA4 his speed */
    u8 ratchet[0x310];   /* 0x150: the camera's copy of the hero */
} Camera;
extern f32 vec3_dot(f32 *, f32 *); /* the dot product */
extern void camera_set_distance(s32, s32, f32, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0xA4];
    /* 0xA4 */ f32 unk_A4;
} CameraAim2SpringMotion;

typedef struct {
    /* 0x00 */ u8 pad_00[0x58];
    /* 0x58 */ f32 distance;
} CameraAim2SpringSprings;


/*
 * The hero moving against the camera's facing (dot < -0.3): distance target up to 6.0 by speed
 * (full at 0.07 u/frame), and a stiffer arm spring.
 */
void camera_approach_distance(struct CameraObj *camera_obj, f32 *gain, f32 *damping) {
    struct Follow *follow = camera_obj->follow;
    struct CameraApproachDistanceRecord *approach = follow->unk_260;
    CameraAim2SpringSprings *springs = &follow->arm;
    s32 player = camera_obj->player;
    u8 *motion = ((Camera *)camera_transform)[player].motion;
    struct CameraApproachDistanceRatchet *ratchet = ((Camera *)camera_transform)[player].ratchet;
    f32 share;
    f32 far;
    f32 distance;

    if (approach->unk_06 == 0) {
        if ((approach->unk_04 != 0 && ((CameraAim2SpringMotion *)motion)->unk_A4 == 0.0f &&
             vec3_dot((f32 *)(((u8 *)ratchet->unk_F0) + 0xC0), (f32 *)camera_obj) <= -0.3f) ||
            (fabs_asm(((CameraAim2SpringMotion *)motion)->unk_A4) > 0.0001f &&
             vec3_dot((f32 *)(motion + 0x80), (f32 *)camera_obj) <= -0.3f)) {
            approach->unk_04 = 100;
            /* full at 0.07 u a frame */
            share = ((CameraAim2SpringMotion *)motion)->unk_A4 * 14.2857f;
            if (share > 1.0f) {
                share = 1.0f;
            }
            far = 4.0f;
            if (ratchet->unk_12B != 1) {
                far = approach->far;
            }
            distance = springs->distance + (far - springs->distance) * share;
            if (distance > approach->distance) {
                approach->distance = distance;
            }
            camera_set_distance(camera_obj->player, 0, approach->distance, 0.003f);
            *gain = share * 0.02f + 0.02f;
            *damping = share * 0.100000009f + 0.2f;
            return;
        }
    }
    if (approach->unk_04 != 0) {
        approach->unk_04 = 0;
        approach->distance = springs->distance;
    }
    if (ratchet->unk_100 == 0x89) {
        *gain = 0.04f;
        *damping = 0.2f;
    } else {
        *gain = 0.02f;
        *damping = 0.2f;
    }
}
/* localdecomp:end func_L01_003E9F40 */

/* localdecomp:start func_L01_003EA190 */
#include "vu0.h"

extern struct CameraViewBlocks camera_view_blocks_003EA190[];
extern vu0_v4 coll_resolved_position_003EA190;
extern f32 vec_length_003EA190(void *);
extern f32 vec3_dot_003EA190(void *, void *);
extern void vec_scale_003EA190(void *, void *, f32);
extern void vec3_cross_003EA190(void *, void *, void *);
extern void vec_rotate_axis_003EA190(void *, void *, void *, f32);
extern void vec_set_length_003EA190(void *, void *, f32);
extern f32 fast_asin_003EA190(f32);
extern void camera_approach_distance(struct CameraObj *, f32 *, f32 *);
extern f32 camera_spring_003EA190(f32, f32 *, f32, f32, f32, f32);
extern f32 camera_angle_spring(f32 *, f32, f32, f32, f32, f32);

/* Places the camera for this frame: springs the actual arm's length, elevation and heading
   towards the desired arm, sets the camera position to the pivot plus that arm, and pushes it
   out of geometry, shifting the follow anchors by the same correction. */
void camera_place(struct CameraObj *camera_obj)
{
    vu0_v4 v0;
    vu0_v4 desired_flat;
    vu0_v4 v20;
    vu0_v4 actual_flat;
    vu0_v4 v40;
    vu0_v4 v50;
    vu0_v4 v60;
    vu0_v4 v70;
    vu0_v4 unpushed_position;
    vu0_v4 correction;
    f32 distance_gain;
    f32 distance_damping;
    u8 *view = (u8 *)&camera_view_blocks_003EA190[camera_obj->player];
    u8 *st = (u8 *)camera_view_blocks_003EA190 + 0xF0 + camera_obj->player * 0x460;
    struct Follow *follow = camera_obj->follow;
    struct CameraPlaceArm *arm;
    struct CameraPlacePoint *point;
    f32 desired_length, actual_length, desired_rise, actual_rise;
    f32 desired_elevation;
    f32 elevation;
    f32 yaw_step;
    f32 t;
    f32 zero;
    f32 sgn;
    f32 dd, ll, yaw_error;
    f32 side;
    s32 i;
    s32 collided;

    arm = &follow->arm;
    {
        vu0_q qt, qd;
        __asm__("lqc2 %0, %1" : "=j"(qt) : "m"(*(vu0_v4 *)&follow->unk_B0));
        __asm__("lqc2 %0, %1" : "=j"(qd) : "m"(*(vu0_v4 *)&follow->arm));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qt) : "0"(qt), "j"(qd));
        __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&follow->unk_00) : "j"(qt));
    }
    point = &follow->unk_12[78];
    desired_length = vec_length_003EA190(arm);
    actual_length = vec_length_003EA190(&follow->unk_190);
    camera_approach_distance(camera_obj, &distance_gain, &distance_damping);
    actual_length = camera_spring_003EA190(actual_length, (f32 *)follow->unk_1A8, desired_length, distance_gain, distance_damping, 0.0f);
    desired_rise = vec3_dot_003EA190(arm, (view + 0x20));
    if (fabs_asm(desired_length) < 0.0001f) {
        desired_elevation = 0.0f;
    } else {
        t = desired_rise / desired_length;
        if (t > 1.0f) {
            t = 1.0f;
        } else if (t < -1.0f) {
            t = -1.0f;
        }
        desired_elevation = fast_asin_003EA190(t);
    }
    actual_rise = vec3_dot_003EA190(&arm->unk_10, (view + 0x20));
    if (fabs_asm(actual_length) < 0.0001f) {
        elevation = 0.0f;
    } else {
        t = actual_rise / actual_length;
        if (t > 1.0f) {
            t = 1.0f;
        } else if (t < -1.0f) {
            t = -1.0f;
        }
        elevation = fast_asin_003EA190(t);
    }
    zero = 0.0f;
    elevation = camera_angle_spring((f32 *)arm->velocity2, elevation, desired_elevation, 0.015f, 0.2f, zero);
    vec_scale_003EA190(&v0, (view + 0x20), desired_rise);
    vec_sub_ba(&desired_flat, arm, &v0);
    vec_scale_003EA190(&v20, (view + 0x20), actual_rise);
    vec_sub_ba(&actual_flat, &arm->unk_10, &v20);
    dd = vec3_dot_003EA190(&desired_flat, &actual_flat);
    ll = vec_length_003EA190(&desired_flat) * vec_length_003EA190(&actual_flat);
    if (ll < 0.0001f) {
        yaw_error = zero;
    } else {
        yaw_error = 1.5707964f - fast_asin_003EA190(dd / ll);
    }
    yaw_step = camera_angle_spring((f32 *)arm->velocity, 0.0f, yaw_error, 0.015f, 0.2f, 0.0f);
    vec3_cross_003EA190(&v40, &actual_flat, (view + 0x20));
    side = vec3_dot_003EA190(&v40, &desired_flat);
    sgn = -1.0f;
    if (side >= 0.0f) {
        sgn = 1.0f;
    }
    vec_rotate_axis_003EA190(&v50, &actual_flat, (view + 0x20), yaw_step * sgn);
    collided = 0;
    vec3_cross_003EA190(&v40, (view + 0x20), &v50);
    vec_rotate_axis_003EA190(&v50, &v50, &v40, elevation);
    vec_set_length_003EA190(&arm->unk_10, &v50, actual_length);
    vec_scale_003EA190(&v60, (view + 0x20), arm->unk_30);
    vec_add_ba(&v70, &v60, &point->unk_60);
    vec_add_ba(&camera_obj->unpushed_position, &v70, &arm->unk_10);
    unpushed_position = *(vu0_v4 *)&camera_obj->unpushed_position;
    for (i = 0; i < 3; i++) {
        if (coll_sphere_push(&camera_obj->unpushed_position, 0x36, 0, 0.25f)) {
            *(vu0_v4 *)&camera_obj->unpushed_position = coll_resolved_position_003EA190;
            collided = 1;
        } else {
            break;
        }
    }
    if (collided) {
        vec_sub_ba(&correction, &camera_obj->unpushed_position, &unpushed_position);
        {
            vu0_q qt, qd;
            __asm__("lqc2 %0, %1" : "=j"(qt) : "m"(*(vu0_v4 *)&point->unk_00));
            __asm__("lqc2 %0, %1" : "=j"(qd) : "m"(correction));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(qt) : "0"(qt), "j"(qd));
            __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&point->unk_00) : "j"(qt));
        }
        vec_add_ba(&point->unk_60, &point->unk_60, &correction);
        {
            vu0_q qt, qd;
            __asm__("lqc2 %0, %1" : "=j"(qt) : "m"(*(vu0_v4 *)&point->unk_B0));
            __asm__("lqc2 %0, %1" : "=j"(qd) : "m"(correction));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(qt) : "0"(qt), "j"(qd));
            __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&point->unk_B0) : "j"(qt));
        }
        vec_add_ab(&point->unk_30, &point->unk_30, &correction);
    }
}
/* localdecomp:end func_L01_003EA190 */

/* localdecomp:start func_L01_003EA648 */
extern void camera_arm_drag(struct CameraObj *);
extern void camera_stick_input(struct CameraObj *, f32 *, f32 *);
extern void camera_manual_input(struct CameraObj *, f32, f32);
extern void camera_obstacles(struct CameraObj *);
extern void camera_place(struct CameraObj *);
extern void camera_orient(struct CameraObj *);

/* Runs the follow camera's arm for one frame: drag, stick input, obstacles, placement and
   orientation. */
void camera_follow_arm_update(struct CameraObj *camera_obj) {
    f32 stick_input[2];

    camera_arm_drag(camera_obj);
    camera_stick_input(camera_obj, &stick_input[0], &stick_input[1]);
    camera_manual_input(camera_obj, stick_input[0], stick_input[1]);
    camera_obstacles(camera_obj);
    camera_place(camera_obj);
    camera_orient(camera_obj);
}
/* localdecomp:end func_L01_003EA648 */

/* localdecomp:start func_L01_003EA6A8 */


/* Returns -1 if the hero is requesting camera class 4 or 81, else 0. */
s32 camera_follow_check(CameraAim2SpringCameraObj *camera_obj) {
    struct CameraTransform *camera = &((struct CameraTransform *)&camera_transform)[camera_obj->camera_transform_index];
    switch (camera->requested_class) {
    case 4:
    case 81:
        return -1;
    }
    return 0;
}
/* localdecomp:end func_L01_003EA6A8 */

/* localdecomp:start func_L01_003EA6E8 */
#include "vu0.h"

typedef struct {
    vu0_q pos;
    u8 pad10[0x30];
    vu0_q pos2;
    u8 pad50[0x20];
    u8 *follow_block;
    u8 pad74[0x20];
    s32 player;
    f32 platform_z;
} CameraAim2SpringFollowCameraObject;


extern struct DisplayIs50hz display_is_50hz;
extern s32 camera_speed_options[][8];
extern f32 D_001D5FF0_003EA6E8[] __attribute__((section(".sdata")));
extern struct CameraTransform camera_transform_003EA6E8[];
extern s32 level_custom_gravity_003EA6E8;
__asm__(".extern D_L01_001D673C_003EA6E8, 16");
extern s32 camera_up_tilt_hold_frames;
__asm__(".extern D_L01_001DF658_003EA6E8, 4");
extern f32 D_L01_001DF65C_003EA6E8;
__asm__(".extern D_L01_001DF65C_003EA6E8, 4");
extern f32 D_L01_001DF6C4_003EA6E8;
__asm__(".extern D_L01_001DF6C4_003EA6E8, 4");

extern void matrix_rotation_to_quaternion(void *, CameraAim2SpringFollowCameraObject *);
extern void camera_platform_ride(CameraAim2SpringFollowCameraObject *, void *);
extern void camera_follow_params_003EA6E8(CameraAim2SpringFollowCameraObject *);
extern void camera_follow_motion_003EA6E8(CameraAim2SpringFollowCameraObject *);
extern void camera_follow_arm_update_003EA6E8(CameraAim2SpringFollowCameraObject *);
extern void camera_end_of_frame_003EA6E8(CameraAim2SpringFollowCameraObject *);
extern void quat_nlerp_shortest(void *, void *, void *, f32);
extern void mat4_from_quat_frontbin(void *, void *);
extern void copy_matrix_rows3(CameraAim2SpringFollowCameraObject *, void *);

/* The follow camera's per-frame update: sets stick speed from the options, applies the platform
   carry (limiting how fast its height changes), then runs the parameter, motion, arm and
   end-of-frame steps. While a blend count remains it interpolates the orientation from the
   previous one. */
void camera_follow_update(CameraAim2SpringFollowCameraObject *camera_obj)
{
    vu0_v4 old_rotation;
    vu0_v4 blended_rotation;
    vu0_v4 new_rotation;
    vu0_v4 carry;
    vu0_v4 carry_move;
    vu0_v4 *src;
    f32 mat[16];
    u8 *point;
    f32 z_step;
    f32 carry_angle;

    point = camera_obj->follow_block + 0x60;
    matrix_rotation_to_quaternion(&old_rotation, camera_obj);
    D_001D5FF0_003EA6E8[camera_obj->player] =
        ((f32)camera_speed_options[display_is_50hz.view_setting][0] / 100.0f) * 0.0567232035f + 0.021816615f;
    src = &camera_transform_003EA6E8[camera_obj->player].hero_carry;
    carry_move = *src;
    z_step = carry_move.z - camera_obj->platform_z;
    if (z_step > 0.0f) {
        if (z_step > D_L01_001DF6C4_003EA6E8 * 0.0200000014f) {
            z_step = D_L01_001DF6C4_003EA6E8 * 0.0200000014f;
        }
    } else if (z_step < 0.0f) {
        if (z_step < -(D_L01_001DF6C4_003EA6E8 * 0.0200000014f)) {
            z_step = -(D_L01_001DF6C4_003EA6E8 * 0.0200000014f);
        }
    }
    camera_obj->platform_z = camera_obj->platform_z + z_step;
    if (carry_move.z == 0.0f) {
        if (__builtin_fabsf(camera_obj->platform_z) <= D_L01_001DF6C4_003EA6E8 * 0.0200000014f) {
            camera_obj->platform_z = 0.0f;
        }
    }
    carry_move.z = camera_obj->platform_z;
    vec_add_ab(&carry, &carry_move, &camera_transform_003EA6E8[camera_obj->player].unk_410);
    carry_angle = camera_transform_003EA6E8[camera_obj->player].hero_carry.w;
    if (level_custom_gravity_003EA6E8 != 0) {
        carry_angle = 0.0f;
    }
    carry.w = angle_add(carry_angle, camera_transform_003EA6E8[camera_obj->player].unk_410.w);
    camera_platform_ride(camera_obj, &carry);
    camera_follow_params_003EA6E8(camera_obj);
    camera_follow_motion_003EA6E8(camera_obj);
    camera_follow_arm_update_003EA6E8(camera_obj);
    camera_end_of_frame_003EA6E8(camera_obj);
    if ((s8)point[0x10F] > 0) {
        point[0x10F]--;
        matrix_rotation_to_quaternion(&new_rotation, camera_obj);
        quat_nlerp_shortest(&blended_rotation, &old_rotation, &new_rotation,
            D_L01_001DF65C_003EA6E8 + (1.0f - D_L01_001DF65C_003EA6E8) * (1.0f - (f32)(s8)point[0x10F] / (f32)camera_up_tilt_hold_frames));
        mat4_from_quat_frontbin(&blended_rotation, mat);
        copy_matrix_rows3(camera_obj, mat);
        camera_obj->pos2 = camera_obj->pos;
    } else {
        point[0x10E] = 0;
    }
}
/* localdecomp:end func_L01_003EA6E8 */

/* localdecomp:start func_L01_003EA9B8 */
/* Does nothing. */
void func_L01_003EA9B8(void) {

}
/* localdecomp:end func_L01_003EA9B8 */

LINKER_REMNANT("asm/levels", func_L01_003EA9C0);

/* localdecomp:start func_L01_003EA9C8 */
#include "vu0.h"
typedef struct {
    /* 0x000 */ u8 pad[0x54];
    /* 0x054 */ f32 *previous_forward;
    /* 0x058 */ u8 rest[0x460-0x58];
} Entry_003EA9C8;
/* Puts a camera at the hero's eye: above the hero along his up axis (1.6 units, or 3.75 and 0.75
   in modes 2 and 1), keeping the previous camera's facing levelled to that axis. */
void camera_place_at_eyes(CameraObject *camera_obj) {
    extern void vec_set_length(f32 *,f32 *,f32);
    extern void vec3_cross(f32 *,f32 *,f32 *);
    extern void vec_scale(f32 *,f32 *,f32);
    vu0_q hero_up, eye_offset;
    f32 *previous_forward;
    struct CameraFollowRatchet *ratchet = (struct CameraFollowRatchet *)(camera_hero_copies + camera_obj->camera_transform_index * 0x460);
    vec_set_length((f32 *)&hero_up,(f32 *)((u8 *)ratchet->unk_F0+0xE0),1.0f);
    if(ratchet->unk_12B==2) {
        vec_scale((f32 *)&eye_offset,(f32 *)&hero_up,3.75f);
    } else if(ratchet->unk_12B==1) {
        vec_scale((f32 *)&eye_offset,(f32 *)&hero_up,0.75f);
    } else {
        vec_scale((f32 *)&eye_offset,(f32 *)&hero_up,1.6f);
    }
    vec_add_ab((vu0_v4 *)&camera_obj->unk_30,(vu0_v4 *)((u8 *)ratchet+0x40),(vu0_v4 *)&eye_offset);
    previous_forward = ((Entry_003EA9C8 *)camera_transform)[camera_obj->camera_transform_index].previous_forward;
    *(vu0_q *)&camera_obj->unk_20=hero_up;
    vec3_cross((f32 *)((u8 *)camera_obj+0x10),previous_forward,(f32 *)&hero_up);
    vec_set_length((f32 *)((u8 *)camera_obj+0x10),(f32 *)((u8 *)camera_obj+0x10),1.0f);
    vec3_cross((f32 *)camera_obj,(f32 *)&hero_up,(f32 *)((u8 *)camera_obj+0x10));
    *(vu0_q *)&camera_obj->unk_40=*(vu0_q *)camera_obj;
}
/* localdecomp:end func_L01_003EA9C8 */

/* localdecomp:start func_L01_003EAAE8 */


extern void copy_memory_aligned(CameraObject *, void *, s32);
extern void camera_place_at_eyes(CameraObject *);

/* Initialises the look camera's pose: restores the saved one if the record's flag for this
   player asks for it, otherwise clears its variables and puts it at the hero's eye. Then clears
   the per-player flag and the ending state. */
void camera_look_restore_pose(CameraObject *camera_obj) {
    Slot *camera = (Slot *)(camera_obj->camera_transform_index * 1120 + (u8 *)((Slot *)&camera_transform));
    Base *pvars = (*(Ent * *)&camera_instance_table)[camera_obj->unk_84].pvars;
    if (pvars->unk_3C[camera_obj->camera_transform_index]) {
        pvars->unk_3C[camera_obj->camera_transform_index] = 0;
        camera_obj->unk_30 = camera->q;
        copy_memory_aligned(camera_obj, camera->data, 48);
    } else {
        struct CameraLookRestoreRecord *vars = camera_obj->unk_70;
        vars->unk_00 = 0;
        vars->unk_08 = 0;
        vars->unk_04 = 0;
        vars->unk_0C = 0;
        vars->unk_10 = 0;
        vars->unk_14 = 0;
        vars->unk_18 = 0;
        camera_place_at_eyes(camera_obj);
    }
    pvars->unk_38[camera_obj->camera_transform_index] = 0;
    camera_obj->unk_7E = 0;
}
/* localdecomp:end func_L01_003EAAE8 */

/* localdecomp:start func_L01_003EABB0 */
extern struct Hero hero;
extern u8 look_ready[];
/* Per-frame update of the look camera: copies the pose stored in the player's camera and, during
   a running blend past halfway, sets a hero flag or completes the blend. With no blend it marks
   the look as ready. */
void camera_look_update(O_3E8D18 *camera_obj) {
    struct CameraTransform *camera = &((struct CameraTransform *)&camera_transform)[camera_obj->camera_transform_index];
    camera_obj->unk_30 = camera->look_position;
    ((void (*)(O_3E8D18 *, void *, s32))copy_memory_aligned)(camera_obj, camera->look_matrix, 48);
    if (camera->counter == 3 && camera->unk_2C0 >= 0.5f) {
        if (hero.look_cam_ready == 0) {
            hero.look_cam_ready = 1;
        } else {
            camera->unk_2C0 = 1.0f;
        }
    } else if (camera->counter == 0) {
        look_ready[0] = 1;
    }
}
/* localdecomp:end func_L01_003EABB0 */

/* localdecomp:start func_L01_003EAC70 */
#include "vu0.h"
typedef struct {
    vu0_v4 pos;
    u8 unk_10[0x7C - 0x10];
    u8 priority;
    u8 unk_7D[0x84 - 0x7D];
    s16 record_index;
    s16 cam_class;
    u8 unk_88[0x94 - 0x88];
    s32 player;
} M_003EAC70;
typedef struct {
    u8 unk_00[0x40];
    vu0_q unk_40;
    u8 unk_50[0x58 - 0x50];
    f32 angle;
    u8 unk_5C[0xF0 - 0x5C];
    struct CameraTransformUnk150UnkF0 *unk_F0;
    u8 unk_F4[0xFC - 0xF4];
    s32 unk_FC;
} F_003EAC70;
typedef struct {
    u8 unk_00[0x50];
    M_003EAC70 *current_camera;
    M_003EAC70 *unk_54;
    u8 unk_58[0x90 - 0x58];
    vu0_v4 unk_90;
    u8 unk_A0[0x150 - 0xA0];
    F_003EAC70 ratchet;
    u8 unk_250[0x460 - 0x250];
} E_003EAC70;
typedef struct {
    u8 unk_00[0x198];
    u16 counter;
    u16 unk_19A;
    u32 unk_19C;
    u32 unk_1A0;
} St_003EAC70;
typedef struct {
    u8 unk_00[0x18];
    s32 unk_18;
} H_003EAC70;


extern struct CameraInstanceTable *camera_instance_table_003EAC70;
extern E_003EAC70 camera_transform_003EAC70[];
extern s32 camera_look_block_flags_003EAC70[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DF700_003EAC70, 4");
extern St_003EAC70 usage_records_003EAC70;
extern s32 play_time_ticks_003EAC70;
extern s32 level_current_003EAC70;
extern H_003EAC70 *camera_collider_at(void *, f32);
extern f32 vec3_dot_003EAC70(void *, void *);
extern void vec_scale_003EAC70(void *, void *, f32);
extern f32 vec_length_003EAC70(void *);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 timer_tick_short_003EAC70(void *);
extern void camera_steer_at_003EAC70(s32, f32 *, f32, f32);

/* Decides whether the look camera should take over, returning 1 when it should. While the look
   is requested the camera turns towards the hero's facing and it takes over after six frames (at
   once when class 0x20 is involved); on release the camera keeps turning for up to 25 frames, or
   is reset if it faces 80 degrees or more away from the hero. */
s32 camera_look_cond(M_003EAC70 *look_camera, M_003EAC70 *active_camera) {
    vu0_v4 facing;
    vu0_v4 d1;
    vu0_v4 d2;
    E_003EAC70 *camera;
    F_003EAC70 *ratchet;
    LookCameraVars *pvars;
    M_003EAC70 *current;
    s32 *blocked;
    f32 length;
    s32 n;

    camera = &camera_transform_003EAC70[look_camera->player];
    blocked = &camera_look_block_flags_003EAC70[look_camera->player];
    pvars = (LookCameraVars *)camera_instance_table_003EAC70[look_camera->record_index].params;
    ratchet = &camera->ratchet;
    if (*blocked != 0) {
        *blocked = 0;
        return 0;
    }
    *blocked = 0;
    if (ratchet->unk_FC == look_camera->cam_class || ratchet->unk_FC == 0x51) {
        current = camera->current_camera;
        if ((active_camera->cam_class == 0x20 || active_camera->cam_class == 0 || active_camera->cam_class == 10 || active_camera->cam_class == 14 || active_camera->cam_class == 2) &&
            (active_camera->cam_class == 0x20 || current->cam_class == 0 || current->cam_class == 10 || current->cam_class == 14 || current->cam_class == 2)) {
            H_003EAC70 *h;
            *(vu0_q *)&facing = ratchet->unk_40;
            h = camera_collider_at(&facing, 0.25f);
            if (h != 0 && (h->unk_18 & 1)) {
                return 0;
            }
            pvars->was_asked[look_camera->player] = 1;
            pvars->steer_frames[look_camera->player] = 0;
            pvars->frames_asked[look_camera->player]++;
            if (pvars->frames_asked[look_camera->player] >= 6) {
                if ((camera->unk_54 != 0 && camera->unk_54->cam_class == 0x20) || current->cam_class == 0x20) {
                    pvars->unk_3C[look_camera->player] = 1;
                    return 1;
                }
                if (current->cam_class == 0) {
                    look_camera->priority = 5;
                }
                return 1;
            }
            if ((camera->unk_54 != 0 && camera->unk_54->cam_class == 0x20) || current->cam_class == 0x20) {
                pvars->unk_3C[look_camera->player] = 1;
                return 1;
            }
            facing.x = fast_cos(ratchet->angle);
            facing.y = fast_sin(ratchet->angle);
            facing.z = 0.0f;
            camera_steer_at_003EAC70(look_camera->player, &facing.x, 0.06981317f, facing.z);
        } else {
            pvars->frames_asked[look_camera->player] = 0;
            pvars->was_asked[look_camera->player] = 0;
        }
    } else {
        pvars->frames_asked[look_camera->player] = 0;
        if (pvars->was_asked[look_camera->player] != 0) {
            pvars->was_asked[look_camera->player] = 0;
            if (camera->current_camera->cam_class == 0) {
                if (usage_records_003EAC70.counter < 0xFFFF) {
                    usage_records_003EAC70.counter++;
                }
                n = (play_time_ticks_003EAC70 * 5 + 2) / 6;
                if (usage_records_003EAC70.unk_19C < n) {
                    usage_records_003EAC70.unk_19C = n;
                }
                usage_records_003EAC70.unk_1A0 = usage_records_003EAC70.unk_1A0 | (1 << level_current_003EAC70) | 0x80000000;
                vec_scale_003EAC70(&facing, &camera->unk_90, vec3_dot_003EAC70(&camera->unk_90, camera->current_camera));
                vec_sub_ba(&d1, &camera->current_camera->pos, &facing);
                vec_scale_003EAC70(&facing, &camera->unk_90, vec3_dot_003EAC70(&camera->unk_90, &ratchet->unk_F0->unk_C0));
                vec_sub_ba(&d2, &ratchet->unk_F0->unk_C0, &facing);
                length = vec_length_003EAC70(&d2);
                if (length != 0.0f) {
                    length *= vec_length_003EAC70(&d1);
                }
                if (length != 0.0f) {
                    if (1.5707964f - fast_asin(vec3_dot_003EAC70(&d2, &d1) / length) >= 1.3962634f) {
                        camera_reset_follow(look_camera->player, 1);
                        return 0;
                    }
                }
                pvars->steer_frames[look_camera->player] = 0x19;
            }
        }
    }
    if (pvars->steer_frames[look_camera->player] != 0 && camera->current_camera->cam_class != 0x20 && (camera->unk_54 == 0 || camera->unk_54->cam_class == 0x20)) {
        timer_tick_short_003EAC70(&pvars->steer_frames[look_camera->player]);
        facing.x = fast_cos(ratchet->angle);
        facing.y = fast_sin(ratchet->angle);
        facing.z = 0.0f;
        camera_steer_at_003EAC70(look_camera->player, &facing.x, 0.13962634f, facing.z);
    }
    return 0;
}
/* localdecomp:end func_L01_003EAC70 */

/* localdecomp:start func_L01_003EB158 */
extern void camera_look_restore_pose(CameraObject *obj);
extern void moby_play_sound(s32, s32, s32);
/* Starts the look camera: marks a camera blend as started (or restarted), sets the fast blend
   rates, sets up the pose and plays the sound stored in the camera, if any. */
void camera_look_init(CameraAim2SpringCameraObj *camera_obj) {
    struct CameraTransform *camera = &((struct CameraTransform *)&camera_transform)[camera_obj->camera_transform_index];
    if (camera->counter != 0) {
        camera->counter = 2;
    } else {
        camera->counter = 1;
    }
    camera->unk_2A3 = 0;
    (((struct CameraTransform *)&camera_transform) + camera_obj->camera_transform_index)->unk_2C8 = 0.075f;
    ((struct CameraTransform *)&camera_transform)[camera_obj->camera_transform_index].unk_2B8 = 0.075f;
    ((void (*)(u8 *))camera_look_restore_pose)(camera_obj);
    if (camera->moby) {
        moby_play_sound(0, 0, camera->moby);
    }
}
/* localdecomp:end func_L01_003EB158 */

/* localdecomp:start func_L01_003EB200 */

/* Ends the look camera unless the hero requests class 4 or 81. With no blend running it stages a
   slow blend back and sets ending state 2; otherwise it cancels the blend and sets ending state
   4. */
void camera_look_check(CameraObject *camera_obj) {
    Ent_003EB200 *camera = &((Ent_003EB200 *)&camera_transform)[camera_obj->camera_transform_index];
    s32 requested_class = camera->requested_class;
    if (requested_class == 0x51 || requested_class == 4) {
        return;
    }
    if (camera->unk_2A0 == 0) {
        camera->unk_2A3 = 0;
        camera_obj->unk_7E = 2;
        ((Ent_003EB200 *)&camera_transform)[camera_obj->camera_transform_index].unk_2C8 = 0.018f;
        ((Ent_003EB200 *)&camera_transform)[camera_obj->camera_transform_index].unk_2B8 = 0.018f;
        ((Ent_003EB200 *)&camera_transform)[camera_obj->camera_transform_index].unk_2CC = 0.25f;
        ((Ent_003EB200 *)&camera_transform)[camera_obj->camera_transform_index].unk_2BC = 0.25f;
        camera->unk_2C0 = 0.5f;
        return;
    }
    camera->unk_2A0 = 0;
    camera_obj->unk_7E = 4;
}
/* localdecomp:end func_L01_003EB200 */

/* localdecomp:start func_L01_003EB2C0 */
__asm__(".extern D_L01_001DF700, 8");
extern s32 camera_look_block_flags[2];
/*
 * Blocks the look camera for this player: the next look-camera check consumes the flag and
 * refuses. Ps2EeAs only uses $gp for this if it knows it is small before the use.
 */
void camera_block_look(s32 player) {
    camera_look_block_flags[player] = 1;
}
/* localdecomp:end func_L01_003EB2C0 */

/* localdecomp:start func_L01_003EB2D8 */
__asm__(".extern D_L01_001DF700, 8");

typedef struct {
    /* 0x00 */ u8 pad_00[0x86];
    /* 0x86 */ s16 class;
} CameraAim2SpringUpdate;


/*
 * 0 when the hero may enter the look: the current camera is the follow camera (class 0) or class
 * 0x20 and has been on for more than 4 frames. The second clause reads the class from the update
 * again instead of the local: that is what keeps retail's redundant class tests (the compiler only
 * sees they are the same value after its last pass that could fold them). Ps2EeAs only uses $gp
 * for it if it knows it is small before the use.
 */
s32 camera_look_blocked(s32 player) {
    struct CameraLookBlockedCamera *camera;
    CameraAim2SpringUpdate *update;
    s16 class;
    s32 blocked = 0;

    if (camera_look_block_flags[player] == 0) {
        camera = (u8 *)&camera_transform + player * 1120;
        update = camera->update;
        class = update->class;
        if ((class != 0 && class != 0x20)
            || ((update->class == 0 || update->class == 0x20) && camera->unk_454 < 5)) {
            blocked = 1;
        }
    } else {
        blocked = 1;
    }
    return blocked;
}
/* localdecomp:end func_L01_003EB2D8 */

/* localdecomp:start func_L01_003EB350 */
extern struct CameraScriptedRecord *camera_find_by_class(s32, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x86];
    /* 0x86 */ s16 unk_86;
} CameraAim2SpringCurrent;

typedef struct {
    /* 0x00 */ u8 pad_00[0x80];
    /* 0x80 */ vu0_q unk_80;
    /* 0x90 */ vu0_q unk_90;
} CameraScriptedRecordCameraData;


/* Sets the position of the player's scripted camera (class 5), looking the camera up if it is
   not the current one. */
void camera_scripted_set_position(s32 player, vu0_q *position) {
    CameraAim2SpringCurrent *current = (&((Slot_003E94A0 *)&camera_transform)[player])->o;
    struct CameraScriptedRecord *camera_obj;
    if (current->unk_86 != 5) {
        camera_obj = camera_find_by_class(player, 5);
    } else {
        camera_obj = current;
    }
    ((CameraScriptedRecordCameraData *)camera_obj->camera_data)->unk_80 = *position;
}
/* localdecomp:end func_L01_003EB350 */

/* localdecomp:start func_L01_003EB3C0 */
/* Sets the angles of the player's scripted camera (class 5), looking the camera up if it is not
   the current one. */
void camera_scripted_set_angles(s32 player, vu0_q *angles) {
    CameraAim2SpringCurrent *current = (&((Slot_003E94A0 *)&camera_transform)[player])->o;
    struct CameraScriptedRecord *camera_obj;
    if (current->unk_86 != 5) {
        camera_obj = camera_find_by_class(player, 5);
    } else {
        camera_obj = current;
    }
    ((CameraScriptedRecordCameraData *)camera_obj->camera_data)->unk_90 = *angles;
}
/* localdecomp:end func_L01_003EB3C0 */

LINKER_REMNANT("asm/levels", func_L01_003EB430);

/* localdecomp:start func_L01_003EB438 */
extern s32 no_look_timer[];
#include "structs/camera.h"
/* Copies one 16-byte vector. */
static __inline__ void copy_003EB438(void *dest, void *source) { *(vu0_q *)dest = *(vu0_q *)source; }
/* Returns the address of the camera's copy of the hero's position. */
static __inline__ vu0_q *hero_pos_003EB438(struct GameCamera *camera) { return (vu0_q *)&camera->hero_pos; }
/*
 * Switches player's camera to the scripted camera (mode 5) at a position and facing; kind 3 starts
 * from the old pose aimed at the hero; no_look_timer = 2.
 */
void camera_scripted_set(s32 player, vu0_q *position, vu0_q *facing, s32 mode, s32 value, s32 owner) {
    extern struct CameraScriptedRecord *camera_find_by_class(s32, s32);
    extern void camera_switch(struct CameraScriptedRecord *, s32);
    extern s32 position_to_spherical(u8 *, vu0_q *, vu0_q *);
    f32 pos[4] __attribute__((aligned(16)));
    f32 rot[4] __attribute__((aligned(16)));
    f32 oldpos[4] __attribute__((aligned(16)));
    f32 oldrot[4] __attribute__((aligned(16)));
    struct CameraScriptedRecord *obj = camera_find_by_class(player, 5);
    u8 *base = (u8 *)camera_instance_table[obj->unk_84].params;
    struct CameraScriptedRecord7 *data;
    struct CameraScriptedRecord5 *sub;
    copy_003EB438(pos, position);
    copy_003EB438(rot, facing);
    copy_003EB438(oldpos, &((struct GameCamera *)camera_transform)[player].position);
    copy_003EB438(oldrot, &((struct GameCamera *)camera_transform)[player].angles);
    camera_switch(obj, mode == 4);
    obj->unk_7D = 1;
    data = obj->camera_data;
    sub = &data->unk_E0;
    *(vu0_q *)&obj->position = *(vu0_q *)pos;
    copy_003EB438(&((struct GameCamera *)camera_transform)[player].position, pos);
    *(vu0_q *)&obj->from = *(vu0_q *)rot;
    *(vu0_q *)&data->unk_80 = *(vu0_q *)pos;
    *(vu0_q *)&data->unk_90 = *(vu0_q *)rot;
    sub->owner = owner;
    obj->mode = mode;
    base[0x20] = 0;
    if (mode == 2) goto set_value;
    if (mode == 3) {
        sub->unk_44 = 1.0f;
        sub->unk_48 = 0;
        *(vu0_q *)&obj->position = *(vu0_q *)oldpos;
        *(vu0_q *)&obj->from = *(vu0_q *)oldrot;
        copy_003EB438(&data->unk_110, &((struct GameCamera *)camera_transform)[player].hero_pos);
        position_to_spherical((u8 *)data+0xFC, (vu0_q *)oldpos, hero_pos_003EB438(&((struct GameCamera *)camera_transform)[player]));
set_value:
        sub->unk_04 = value;
        data->unk_E0 = value;
    }
    no_look_timer[0] = 2;
}
/* localdecomp:end func_L01_003EB438 */
