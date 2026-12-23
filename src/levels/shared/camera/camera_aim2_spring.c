#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/camera/camera_aim2_spring.h"

typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u8 pad[1120];
} Ent1120;
typedef int q128 __attribute__((mode(TI)));
typedef struct { u8 pad[0x120]; f32 x120[3]; } V_3E3730;
typedef struct { u8 pad[0x70]; V_3E3730 *x70; } O_3E3730;
typedef struct {
    u8 pad[80];
    u8 *p50;
    u8 pad2[1036];
} Entry_3E6C58;
typedef struct {
    u8 pad[80];
    u8 *p50;
    u8 pad2[1036];
} Entry_3E6CA8;
typedef struct {
    u8 pad[28];
    u8 *p1C;
} M_3E6CA8;
typedef struct {
    u8 pad[80];
    u8 *p;
    u8 pad2[1120 - 84];
} S_003E7430;
typedef struct {
    u8 pad[588];
    s32 v;
    u8 pad2[1120 - 592];
} Unk003E8810;
typedef int s128_003E8C50 __attribute__((mode(TI)));
typedef struct {
    u8 pad[512];
    u8 data[48];
    s128_003E8C50 q;
    u8 pad2[1120 - 576];
} Slot_003E8C50;
typedef struct {
    u8 pad[56];
    u8 a38[4];
    u8 a3C[4];
} Base_003E8C50;
typedef struct {
    u8 pad[28];
    Base_003E8C50 *p;
} Ent_003E8C50;
typedef struct {
    u8 pad[48];
    s128_003E8C50 q30;
    u8 pad2[112 - 64];
    s32 *f70;
    u8 pad3[10];
    s16 h7E;
    u8 pad4[4];
    s16 h84;
    u8 pad5[14];
    s32 f94;
} CameraObject;
typedef int u128_3E8D18 __attribute__((mode(TI)));
typedef struct { u8 pad[0x200]; u8 x200[0x30]; u128_3E8D18 x230; u8 pad240[0x2A0 - 0x240]; s16 x2A0; u8 pad2A2[0x2C0 - 0x2A2]; f32 x2C0; u8 pad2C4[1120 - 0x2C4]; } E_3E8D18;
typedef struct { u8 pad[0x25E5]; u8 x25E5; } G_3E8D18;
typedef struct { u8 pad[0x30]; u128_3E8D18 x30; u8 pad40[0x94 - 0x40]; s32 x94; } O_3E8D18;
typedef struct {
    u8 pad0[292];
    s32 w124;
    u8 pad128[672 - 296];
    s16 h2A0;
    u8 b2A2;
    u8 b2A3;
    u8 pad2A4[696 - 676];
    f32 f2B8;
    u8 pad2BC[712 - 700];
    f32 f2C8;
    u8 pad2CC[1120 - 716];
} Entry_3E92A8;
typedef int u128_003E94A0 __attribute__((mode(TI)));
typedef struct { u8 pad[80]; u8 *o; u8 pad2[1036]; } Slot_003E94A0;
typedef int u128_003E9510 __attribute__((mode(TI)));
typedef struct { u8 pad[80]; u8 *o; u8 pad2[1036]; } Slot_003E9510;

typedef struct {
    u8 pad[0x70];
    u8 *x70;
    u8 pad2[0x86 - 0x74];
    s16 h86;
} Q_003E8F20;

typedef struct {
    u8 pad00[0x10];
    u32 flags;
    f32 f14;
    u8 pad18[4];
    f32 f1C;
    u8 pad20[4];
    f32 f24;
} Input_003E92F8;
typedef struct {
    u8 pad00[0x134];
    f32 *p134;
} Ent_003E92F8;
typedef struct {
    u8 pad00[0x60];
    u16 count;
    u8 pad62[2];
    u32 best;
    u32 flags;
} Counter_003E92F8;
typedef struct {
    s32 v;
    u8 pad[0x1C];
} CameraOptionRow;

typedef struct {
    u8 pad0[0x24C];
    s32 x24C;
    u8 pad1[0x2A0 - 0x250];
    s16 h2A0;
    u8 pad2[0x2A3 - 0x2A2];
    u8 b2A3;
    u8 pad3[0x2B8 - 0x2A4];
    f32 f2B8;
    f32 f2BC;
    f32 f2C0;
    f32 f2C4;
    f32 f2C8;
    f32 f2CC;
    u8 pad4[1120 - 0x2D0];
} Ent_003EB200;

/* declared by functions of L01_003E3930.c, which this file was cut from */
extern Entry_3E6C58 camera_transform[];
extern s32 timer_tick_short(u8 *);
extern f32 camera_spring(f32 *, f32, f32, f32, f32, f32);

/* localdecomp:start func_L01_003E5700 */
extern void camera_spring_vec(O_3E3730 *a0, f32 *a1, f32 *a2, f32 b, f32 c, f32 d);
extern s32 timer_tick_short(u8 *);
extern void camera_offset_to_goal(u8 *, s32, void *, s32);

/* Springs the follow block's third point (+0x110) towards this frame's vertical-mode position.
   Modes 1, 3, 5, 6 and 7 use a stiffer spring that softens as the mode blend advances; the
   others use gain 0.01 and damping 0.2. */
void camera_aim2_spring(u8 *camera_obj, s32 offset) {
    u8 goal[16];
    u8 *follow;
    u8 *point;
    f32 blend;
    f32 gain;
    f32 damping;
    u8 mode;

    follow = *(u8 **)(camera_obj + 0x70);
    point = follow + 0x60;
    if (timer_tick_short(follow + 0x146) != 0) {
        point[0xE5] = point[0xE4];
    }
    blend = (f32)*(s16 *)(point + 0xE6) * *(f32 *)(point + 0xE8);
    camera_offset_to_goal(camera_obj, offset, goal, point[0xE4]);
    mode = point[0xE4];
    if (mode == 3 || mode == 5 || mode == 6 || mode == 7 || mode == 1) {
        gain = blend * -0.049999997f + 0.0599999987f;
        damping = blend * -0.200000003f + 0.400000006f;
    } else {
        gain = 0.00999999978f;
        damping = 0.200000003f;
    }
    ((void (*)(u8 *, u8 *, void *, f32, f32, f32))camera_spring_vec)(camera_obj, point + 0xB0, goal, gain, damping, 0.0f);
}
/* localdecomp:end func_L01_003E5700 */

/* localdecomp:start func_L01_003E5828 */
#include "vu0.h"

typedef int q128_003E5828 __attribute__((mode(TI)));
typedef struct { u8 pad0[0x50]; u8 *p50; u8 pad54[0x460 - 0x54]; } Entry_003E5828;

typedef struct {
    u8 pad0[0x70];
    u8 *follow;
    u8 pad74[0x94 - 0x74];
    s32 player;
} Cam_003E5828;

extern Entry_003E5828 camera_transform_003E5828[];
extern s32 camera_arm_coll_masks_003E5828[2] __attribute__((section(".sdata")));
extern vu0_v4 coll_hit_point_l01_003E5828;

extern void camera_hero_position(u8 *, q128_003E5828 *);
extern void camera_vertical_modes(Cam_003E5828 *);
extern void camera_follow_vertical(Cam_003E5828 *, vu0_v4 *);
extern f32 vec3_dot_003E5828(void *, void *);
extern void vec_scale_003E5828(void *, void *, f32);
extern f32 vec_distance_003E5828(void *, void *);
extern f32 camera_spring(f32 *, f32, f32, f32, f32, f32);
extern s32 fast_subtract_rotations_cf(void *);
extern void vec3_lerp_003E5828(f32 *, f32 *, f32 *, f32);
extern void camera_aim2_spring(u8 *, s32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern f32 vec_length_003E5828(void *);
extern void camera_set_height(s32, f32, f32);

/* Moves the follow camera's anchor points for one frame: springs the follow point's horizontal
   and vertical parts towards the hero, updates the aim (blended by the aim-blend counter) and
   places the pivot above the point. Rays 20 units up and down then keep the pivot clear of
   ceiling and floor, lowering the height target when space is tight. */
void camera_follow_motion(Cam_003E5828 *camera_obj) {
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
    u8 *ratchet;
    u8 *look_point;
    u8 *follow_height;
    u8 *point;
    u8 *arm;
    u8 *view;
    u8 *up;
    f32 zero;
    f32 radius;
    f32 height;
    f32 ceiling_distance;

    camera = (u8 *)&camera_transform_003E5828[camera_obj->player];
    follow = camera_obj->follow;
    zero = 0.0f;
    arm = follow + 0x180;
    look_point = follow + 0xC0;
    follow_height = follow + 0x70;
    point = follow + 0x60;
    view = camera + 0x60;
    ratchet = camera + 0x150;

    camera_hero_position((u8 *)camera_obj, (q128_003E5828 *)pos);
    camera_vertical_modes(camera_obj);
    camera_follow_vertical(camera_obj, &dir);
    *(q128_003E5828 *)(follow_height) = *(q128_003E5828 *)&dir;
    *(q128_003E5828 *)&old = *(q128_003E5828 *)point;
    {
        f32 t = vec3_dot_003E5828(camera + 0x90, look_point);
        vec_scale_003E5828(&vertical_part, camera + 0x90, t);
    }
    vec_sub_ba(&horizontal_part, look_point, &vertical_part);
    *(f32 *)(point + 0x110) = vec_distance_003E5828(&vertical_part, follow_height);
    vertical_part.x = camera_spring((f32 *)(follow + 0x100), vertical_part.x, *(f32 *)(point + 0x10), *(f32 *)(point + 0x104), *(f32 *)(point + 0x108), zero);
    vertical_part.y = camera_spring((f32 *)(follow + 0x104), vertical_part.y, *(f32 *)(point + 0x14), *(f32 *)(point + 0x104), *(f32 *)(point + 0x108), zero);
    vertical_part.z = camera_spring((f32 *)(follow + 0x108), vertical_part.z, *(f32 *)(point + 0x18), *(f32 *)(point + 0x104), *(f32 *)(point + 0x108), zero);
    horizontal_part.x = camera_spring((f32 *)(follow + 0xF0), horizontal_part.x, *(f32 *)(point + 0x0), *(f32 *)(point + 0xFC), *(f32 *)(point + 0x100), zero);
    horizontal_part.y = camera_spring((f32 *)(follow + 0xF4), horizontal_part.y, *(f32 *)(point + 0x4), *(f32 *)(point + 0xFC), *(f32 *)(point + 0x100), zero);
    horizontal_part.z = camera_spring((f32 *)(follow + 0xF8), horizontal_part.z, *(f32 *)(point + 0x8), *(f32 *)(point + 0xFC), *(f32 *)(point + 0x100), zero);
    vec_add_ba(point, point, follow_height);
    vec_add_ab(look_point, &horizontal_part, &vertical_part);
    vec_scale_003E5828(&offset, camera + 0x80, *(f32 *)(point + 0xD0));
    if (point[0xF9] != 0) {
        point[0xF8]++;
        if (*(s16 *)(point + 0x10C) < point[0xF8]) {
            point[0xF8] = *(s16 *)(point + 0x10C);
        }
        vec3_lerp_003E5828((f32 *)&head, (f32 *)point, (f32 *)look_point, (f32)point[0xF8] / (f32)*(s16 *)(point + 0x10C));
        vec_add_ab(follow + 0xA0, &offset, &head);
    } else {
        fast_subtract_rotations_cf(follow + 0x158);
        vec3_lerp_003E5828((f32 *)&head, (f32 *)point, (f32 *)look_point, (f32)point[0xF8] / (f32)*(s16 *)(point + 0x10C));
        vec_add_ab(follow + 0xA0, &offset, &head);
    }
    camera_aim2_spring((u8 *)camera_obj, (s32)&offset);
    if (ratchet[0x12B] == 2) {
        vec_scale_003E5828(&offset, view + 0x20, 2.25f);
    } else if (ratchet[0x12B] == 1) {
        vec_scale_003E5828(&offset, view + 0x20, 0.4f);
    } else if (*(s32 *)(ratchet + 0x104) == 0x11) {
        qzero(&offset);
    } else {
        vec_scale_003E5828(&offset, view + 0x20, 0.5f);
    }
    up = view + 0x20;
    vec_add_ba(&head, pos, &offset);
    vec_scale_003E5828(&offset, up, *(f32 *)(arm + 0x30));
    vec_add_ba(point + 0x50, &offset, point);
    {
        Entry_003E5828 *e = &camera_transform_003E5828[camera_obj->player];
        u8 *m = *(u8 **)(e->p50 + 0x70);
        radius = *(f32 *)(m + 0x254) * *(f32 *)(m + 0x24C) * (*(f32 *)(m + 0x250) - 1.0f) + 0.35f;
    }
    vec_scale_003E5828(&ray_end, up, 20.0f);
    vec_add_ab(&ray_end, &head, &ray_end);
    if (coll_line(&head, &ray_end, camera_arm_coll_masks_003E5828[camera_obj->player], *(void **)(ratchet + 0xF0), 0) != 0) {
        ceiling_hit = coll_hit_point_l01_003E5828;
    } else {
        ceiling_hit = ray_end;
    }
    vec_scale_003E5828(&ray_end, up, 20.0f);
    vec_sub_ab(&ray_end, &head, &ray_end);
    if (coll_line(&head, &ray_end, camera_arm_coll_masks_003E5828[camera_obj->player], *(void **)(ratchet + 0xF0), 0) != 0) {
        ray_end = coll_hit_point_l01_003E5828;
    }
    vec_sub_ab(&d, &ray_end, &ceiling_hit);
    if (vec_length_003E5828(&d) < radius + radius) {
        vec_add_ba(&middle, &ceiling_hit, &ray_end);
        vec_scale_003E5828(&middle, &middle, 0.5f);
        *(vu0_v4 *)(point + 0x50) = middle;
        vec_sub_ba(&d, &middle, point);
        camera_set_height(camera_obj->player, vec3_dot_003E5828(&d, up), 0.006f);
    } else {
        vec_sub_ab(&d, &ceiling_hit, point);
        ceiling_distance = vec_length_003E5828(&d);
        height = *(f32 *)(arm + 0x30);
        if (ceiling_distance <= height + radius) {
            vec_scale_003E5828(&middle, up, radius);
            vec_sub_ba(&middle, &ceiling_hit, &middle);
            *(vu0_v4 *)(point + 0x50) = middle;
            vec_sub_ba(&d, &middle, point);
            camera_set_height(camera_obj->player, vec3_dot_003E5828(&d, up), 0.006f);
        } else {
            f32 point_height = vec3_dot_003E5828(point, view + 0x30);
            if (vec3_dot_003E5828(&ray_end, view + 0x30) < point_height) {
                ray_end = *(vu0_v4 *)point;
            }
            vec_scale_003E5828(&offset, up, height);
            vec_add_ab(point + 0x50, &offset, &ray_end);
        }
    }
}
/* localdecomp:end func_L01_003E5828 */

/* localdecomp:start func_L01_003E5E50 */
/* Ps2EeAs only uses $gp for these if it knows they are small before the use. */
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
extern f32 camera_spring(f32 *, f32, f32, f32, f32, f32);
extern void approach_eased(f32 *, f32 *, f32, f32, f32, f32);
extern void camera_look_springs_h(s32, f32, f32);

typedef struct {
    s16 x0;
    s16 x2;
    u8 pad_4[0x1C - 0x4];
    f32 gain;                  /* 0x1C */
    f32 damping;               /* 0x20 */
    u8 pad_24[4];
    f32 value;                 /* 0x28 */
    f32 target;                /* 0x2C */
    f32 velocity;              /* 0x30 */
    f32 x34;
    f32 x38;
} FollowCameraLookUp;
typedef struct {
    u8 pad_0[0xD0];
    f32 height;                /* 0xD0 */
    f32 height_target;         /* 0xD4 */
    f32 height_gain;           /* 0xD8 */
    f32 height_velocity;       /* 0xDC */
    u8 pad_E0[0xF9 - 0xE0];
    u8 xF9;
    s16 height_set;            /* 0xFA */
    u8 pad_FC[0x104 - 0xFC];
    f32 spring_gain;           /* 0x104 */
    f32 spring_damping;        /* 0x108 */
    s16 spring_frames;         /* 0x10C */
} Look_3E5E50;
typedef struct {
    u8 pad_0[0x2C];
    f32 distance;              /* 0x2C */
    f32 height;                /* 0x30 */
    u8 pad_34[0x3C - 0x34];
    s16 distance_set;          /* 0x3C */
    s16 height_set;            /* 0x3E */
    f32 distance_target;       /* 0x40 */
    f32 distance_velocity;     /* 0x44 */
    f32 distance_gain;         /* 0x48 */
    f32 height_target;         /* 0x4C */
    f32 height_velocity;       /* 0x50 */
    f32 height_gain;           /* 0x54 */
    f32 rest_distance;         /* 0x58 */
} FollowCameraArm;
typedef struct {
    u8 pad_0[0x10];
    s32 x10;
    f32 x14;
    u8 pad_18[4];
    f32 x1C;
    f32 x20;
    f32 x24;
} Stick_3E5E50;
typedef struct {
    u8 pad_0[0x3C];
    f32 x3C;
    f32 x40;
    f32 x44;
    s32 x48;
    u8 pad_4C[2];
    s16 x4E;
} Steer_3E5E50;
typedef struct {
    u8 pad_0[6];
    s16 x6;
    u8 pad_8[4];
    f32 far_distance;          /* 0xC */
} Approach_3E5E50;
typedef struct {
    u8 pad_0[0x10];
    s16 x10;
    u8 pad_12[0x20 - 0x12];
    FollowCameraLookUp view;          /* 0x20 */
    u8 pad_5C[0x60 - 0x5C];
    Look_3E5E50 look;          /* 0x60 */
    u8 pad_170[0x180 - 0x170];
    FollowCameraArm springs;    /* 0x180 */
    u8 pad_1DC[0x1E0 - 0x1DC];
    Stick_3E5E50 stick;        /* 0x1E0 */
    u8 pad_208[0x210 - 0x208];
    Steer_3E5E50 steer;        /* 0x210 */
    Approach_3E5E50 approach;  /* 0x260 */
} FollowCameraData;
typedef struct {
    u8 pad_0[0x70];
    FollowCameraData *follow;     /* 0x70 */
    u8 pad_74[0x94 - 0x74];
    s32 player;                /* 0x94 */
} Update_3E5E50;
typedef struct {
    u8 pad_0[0x70];
    FollowCameraData *follow;     /* 0x70 */
    u8 pad_74[0xB0 - 0x74];
} Slot_3E5E50;
extern u8 camera_rest_cameras[];

/* camera_end_of_frame: springs the distance (gain 0.003, damping 0.2), height and look
   height to their targets and resets the per-frame overrides. The fields are struct members
   on purpose: a member store cannot alias a scalar global, which is what lets retail load
   the look-spring defaults ahead of the stores around them. */
void camera_end_of_frame(Update_3E5E50 *update) {
    Stick_3E5E50 *stick = &update->follow->stick;
    FollowCameraData *follow;
    FollowCameraArm *springs;
    Look_3E5E50 *look;
    FollowCameraData *rest;
    Look_3E5E50 *rest_look;
    FollowCameraArm *rest_springs;
    FollowCameraLookUp *view;
    Steer_3E5E50 *steer;
    Approach_3E5E50 *approach;

    /* the virtual stick */
    stick->x14 = camera_stick_turn_speeds[update->player];
    stick->x1C = 0.0f;
    stick->x20 = 0.0f;
    stick->x10 = 0;
    stick->x24 = 0.0f;

    follow = update->follow;
    springs = &follow->springs;
    look = &follow->look;
    /* the follow camera at rest gives the targets nothing set this frame */
    rest = ((Slot_3E5E50 *)(camera_rest_cameras + update->player * 0xB0))->follow;
    rest_springs = &rest->springs;
    rest_look = &rest->look;
    /* the distance: towards this frame's target if one was set, else the resting one */
    if (springs->distance_set != 0) {
        springs->distance = camera_spring(&follow->springs.distance_velocity, springs->distance,
            springs->distance_target, springs->distance_gain, 0.2f, stick->x1C);
    } else {
        springs->distance = camera_spring(&follow->springs.distance_velocity, springs->distance,
            rest_springs->distance, springs->distance_gain, 0.2f, stick->x1C);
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

    update->follow->x10 = 1;
    view = &update->follow->view;
    /* the look-up's spring */
    view->gain = 0.005f;
    view->damping = 0.2f;
    view->x2 = 0;
    if (view->target != 0.0f) {
        approach_eased(&view->value, &view->velocity, view->target, view->x34, view->x38, 1.0f);
    } else if (view->value != 0.0f) {
        approach_eased(&view->value, &view->velocity, 0.0f, view->x34, view->x38, 1.0f);
    }
    view->target = 0.0f;

    /* the look point's springs back to their defaults */
    camera_look_springs_h(update->player, camera_look_spring_h_gain, camera_look_spring_damping);
    look->spring_gain = camera_look_spring_v_gain;
    look->spring_damping = camera_look_spring_damping;
    look->xF9 = 0;
    look->spring_frames = (camera_look_blend_frames * 5 + 2) / 6;

    steer = &update->follow->steer;
    steer->x44 = 0.1f;
    steer->x3C = 1.0f;
    steer->x40 = 8.0f;
    steer->x48 = camera_sweep_coll_masks[update->player];
    steer->x4E = 0;
    /* the approach's far distance, and its per-frame switch */
    approach = &update->follow->approach;
    approach->far_distance = 6.0f;
    approach->x6 = 0;
}
/* localdecomp:end func_L01_003E5E50 */

/* localdecomp:start func_L01_003E6120 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003E6120;

typedef struct {
    u8 pad0[0x100];
    f32 f100;
    f32 f104;
    u8 pad108[0x1A0 - 0x108];
    s32 w1A0;
} CameraHeroPad;

typedef struct {
    u8 pad0[0x40];
    u8 pos[0x10];
    u8 pad50[0xF0 - 0x50];
    u8 *wF0;
    s32 wF4;
    s32 wF8;
    s32 wFC;
    s32 w100;
    s32 w104;
    u8 pad108[0x11C - 0x108];
    s32 w11C;
    u8 pad120[0x126 - 0x120];
    s16 h126;
    u8 pad128[0x12B - 0x128];
    u8 b12B;
    u8 pad12C[0x134 - 0x12C];
    CameraHeroPad *p134;
    u8 pad138[0x144 - 0x138];
    s32 w144;
    f32 f148;
    u8 pad14C[0x2B0 - 0x14C];
} CameraHeroData;

typedef struct {
    u8 pad0[0x108];
    f32 f108[6];
    u8 pad120[0x144 - 0x120];
    struct {
        u8 *w144;
        s32 w148;
    } s144;
    u8 pad14C[4];
    CameraHeroData st;
    void (*fn400)(s32);
    u8 pad404[0x460 - 0x404];
} Ent_003E6120;

typedef struct {
    u8 pad0[0xD0];
    f32 fD0;
    u8 padD4[0x104 - 0xD4];
    f32 f104;
    u8 pad108[0x110 - 0x108];
    f32 f110;
    s32 w114;
} P60_003E6120;

typedef struct {
    u8 pad0[0x4E];
    s16 h4E;
} P210_003E6120;

typedef struct {
    u8 pad0[0x3C];
    f32 f3C;
    u8 pad40[4];
    f32 f44;
} Q210_003E6120;

typedef struct {
    s32 w0;
    u8 pad4[0xC];
    s32 w10;
} P260_003E6120;

typedef struct {
    u8 pad0[0x12];
    s16 h12;
    s16 h14;
    s16 h16;
    u8 pad18[0x130 - 0x18];
    f32 f130;
} Cam_003E6120;

typedef struct {
    s16 h0;
    s16 h2;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    f32 f14;
    f32 f18;
} C20_003E6120;

typedef struct {
    u8 pad0[0x70];
    Cam_003E6120 *cam;
    u8 pad74[0x94 - 0x74];
    s32 player;
} Obj_003E6120;

extern Ent_003E6120 camera_transform_003E6120[];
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
typedef struct {
    u8 pad0[0x1430];
    u8 *target;
} Hero_003E6120;
extern Hero_003E6120 hero_003E6120;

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
extern u8 *moby_damage_record(s32);

/* Returns a moby's state byte (+0x20). */
static __inline__ u8 state_003E6120(u8 *moby)
{
    return moby[0x20];
}

/* Chooses the follow camera's targets for this frame from the hero's state and camera volumes:
   distance, height, look height, spring gains, stick locks and arm drag. It also turns the
   camera towards a lock-on moby, and notes whether a moby with a damage record is within 15
   units of the hero. */
void camera_follow_params(Obj_003E6120 *camera_obj)
{
    s32 player = camera_obj->player;
    Ent_003E6120 *camera = &camera_transform_003E6120[player];
    CameraHeroData *ratchet = &camera->st;
    u8 *follow = (u8 *)camera_obj->cam;
    P60_003E6120 *point = (P60_003E6120 *)(follow + 0x60);
    P210_003E6120 *sweep = (P210_003E6120 *)(follow + 0x210);
    P260_003E6120 *approach = (P260_003E6120 *)(follow + 0x260);
    s32 height_overridden = 0;
    s32 volume;
    s32 i;
    f32 t;
    f32 v[4] __attribute__((aligned(16)));
    f32 roughness;
    void *ratchet_position;
    s32 moby_count;
    s32 k;
    Ent_003E6120 *e;
    Ent_003E6120 *e2;

    if (ratchet->b12B == 2) {
        if (approach->w10 < 2) {
            camera_set_look_height(player, 0, D_L01_001DF694_003E6120 * 0.75f, 0.005f);
            camera_set_distance(player, 1, D_L01_001DF698_003E6120 * 0.75f, 0.003f);
            camera_set_height(player, D_L01_001DF69C_003E6120 * 0.75f, 0.003f);
            if (*(s32 *)((u8 *)camera + 0x454) < 2) {
                f32 t1, t2, t3;
                u8 *e1D0 = (u8 *)camera + 0x1D0;
                u8 *c1 = (u8 *)camera_obj->cam;
                u8 *dd = c1 + 0x180;
                u8 *c2;
                u8 *s210;
                C20_003E6120 *c20;
                t1 = D_L01_001DF698_003E6120 * 0.75f;
                t2 = D_L01_001DF69C_003E6120 * 0.75f;
                t3 = D_L01_001DF694_003E6120 * 0.75f;
                *(f32 *)(dd + 0x2C) = t1;
                *(f32 *)(dd + 0x30) = t2;
                point->fD0 = t3;
                camera_follow_snap_003E6120(player, 1);
                c2 = (u8 *)camera_obj->cam;
                vec_scale_003E6120(v, e1D0, -*(f32 *)(dd + 0x30));
                c20 = (C20_003E6120 *)(c2 + 0x20);
                s210 = c2 + 0x210;
                vec_add_ab(follow + 0xB0, (u8 *)camera + 0x190, v);
                vec_sub_ab(c1 + 0x180, (u8 *)camera_obj + 0x30, follow + 0xB0);
                *(V4_003E6120 *)(c1 + 0x190) = *(V4_003E6120 *)(c1 + 0x180);
                vec_scale_003E6120(v, e1D0, -point->fD0);
                vec_add_ab(follow + 0xA0, (u8 *)camera + 0x190, v);
                *(V4_003E6120 *)(follow + 0x110) = *(V4_003E6120 *)(follow + 0xA0);
                *(V4_003E6120 *)(follow + 0xC0) = *(V4_003E6120 *)(follow + 0x60) = *(V4_003E6120 *)((u8 *)camera + 0x190);
                *(V4_003E6120 *)c2 = *(V4_003E6120 *)((u8 *)camera_obj + 0x30);
                *(V4_003E6120 *)(c2 + 0x230) = *(V4_003E6120 *)((u8 *)camera_obj + 0x30);
                *(s32 *)(s210 + 0x30) = 0;
                c20->f14 = 0.0f;
                c20->f4 = point->fD0;
                c20->f8 = *(f32 *)(dd + 0x30);
                c20->h2 = 0;
                c20->f18 = c20->f14;
                c20->f10 = c20->f14;
                c20->fC = c20->f14;
            }
        }
        camera_no_push_back(player);
        {
            Q210_003E6120 *q = (Q210_003E6120 *)((u8 *)camera_obj->cam + 0x210);
            q->f3C = D_L01_001DF6B0_003E6120 * 0.75f;
            q->f44 = D_L01_001DF6AC_003E6120 * 0.75f;
        }
    }
    volume = camera_volumes_update(player);
    if (ratchet->w100 == 0x81 || ratchet->w100 == 0x7D || ratchet->w100 == 0x7E || ratchet->w100 == 0x7F || ratchet->w100 == 0x50) {
        sweep->h4E = 1;
    }
    if (ratchet->w11C == 0 || point->w114 != 0) {
        t = point->f110;
        if (t > 2.0f) {
            t = 2.0f;
        }
        point->f104 = (camera_look_spring_v_gain_003E6120 - 0.002f) * (t * 0.5f) + 0.002f;
        if (ratchet->w11C != 0) {
            timer_tick(&point->w114);
        } else {
            point->w114 = 12;
        }
    }
    if (ratchet->w104 == 0x1E) {
        camera_obj->cam->f130 = 0.75f;
        camera_look_springs_v(player, 0.04f, 0.2f);
    }
    if (ratchet->wFC == 0xD && ratchet->w144 != 0) {
        f32 ang = angle_add_003E6120(ratchet->f148, 3.1415927f);
        v[0] = fast_cos_003E6120(ang);
        v[1] = fast_sin_003E6120(ang);
        v[2] = 0.0f;
        camera_steer_at_003E6120(player, v, 0.20943952f, v[2]);
        camera_look_blend_on(player);
    }
    if (ratchet->w104 == 0x11) {
        point->fD0 = 0.25f;
        camera_set_height(player, 0.5f, 0.003f);
        camera_arm_coll_masks_003E6120[player] = 0xB4;
    } else {
        camera_set_collision_mask(player, 0x14);
        camera_arm_coll_masks_003E6120[player] = 0x94;
    }
    if (ratchet->w104 == 5 && level_custom_gravity_003E6120 == 0) {
        P60_003E6120 *q60;
        height_overridden = 1;
        q60 = (P60_003E6120 *)((u8 *)camera_obj->cam + 0x60);
        if (ratchet->b12B == 1 && volume == -1) {
            q60->fD0 = 0.25f;
            camera_set_height(player, 1.5f, 0.003f);
        } else {
            q60->fD0 = 0.25f;
            camera_set_height(player, 2.5f, 0.003f);
        }
    }
    if (ratchet->w104 == 0x10) {
        point->fD0 = 0.25f;
    }
    if (ratchet->b12B == 1) {
        if (approach->w0 == 0 && volume == -1) {
            camera_set_distance(player, 1, D_L01_001DF68C_003E6120, 0.003f);
            if (height_overridden == 0) {
                point->fD0 = D_L01_001DF688_003E6120;
                camera_set_height(player, D_L01_001DF690_003E6120, 0.003f);
            }
        }
        *(f32 *)((u8 *)camera_obj->cam + 0x24C) = 0.6f;
    }
    if (camera->fn400 != 0) {
        camera->fn400(player);
    }
    e = &camera_transform_003E6120[player];
    if (e->s144.w144 != 0) {
        if (approach->w10 < 2) {
            if (state_003E6120(e->s144.w144) == 0xFE || state_003E6120(e->s144.w144) == 0xFD) {
                e->s144.w144 = 0;
            } else {
                if (__builtin_fabsf(ratchet->p134->f100) >= 0.3f || __builtin_fabsf(ratchet->p134->f104) >= 0.3f) {
                    e->s144.w148 = 0x215;
                }
                e2 = &camera_transform_003E6120[player];
                if (e2->s144.w148 >= 0x14E) {
                    timer_tick(&camera_transform_003E6120[player].s144.w148);
                    if (e2->s144.w148 < 0x14E) {
                        e2->s144.w148 = 0;
                    }
                } else {
                    e2->s144.w148 = e2->s144.w148 + 1;
                    if (e2->s144.w148 >= 0x14E) {
                        e2->s144.w148 = 0x14D;
                    }
                    camera_lock_on_turn_003E6120(player, e2->s144.w144 + 0x10, (f32)e2->s144.w148 / 333.0f * 1.5707964f, 0.0f);
                    camera_look_blend_on(player);
                    camera_look_springs_h(player, 0.03f, 0.2f);
                }
            }
        }
    }
    if (hero_003E6120.target != 0) {
        if ((s8)(hero_003E6120.target)[0x20] >= 0) {
            e = &camera_transform_003E6120[player];
            e->s144.w148 = e->s144.w148 + 1;
            if (e->s144.w148 >= 0x14E) {
                e->s144.w148 = 0x14D;
            }
            camera_lock_on_turn_003E6120(player, hero_003E6120.target + 0x10, (f32)e->s144.w148 / 333.0f * 1.5707964f, 0.0f);
            camera_look_blend_on(player);
            camera_look_springs_h(player, 0.03f, 0.2f);
        }
    }
    e = &camera_transform_003E6120[player];
    if (e->s144.w144 == 0 && hero_003E6120.target == 0) {
        e->s144.w148 = 0;
    }
    if (ratchet->w100 == 0x86) {
        camera_look_blend_on(player);
        camera_look_springs_h(player, 1.0f, 1.0f);
        camera_look_springs_v(player, 0.06f, 0.2f);
        camera_no_push_back(player);
    }
    if (ratchet->w100 == 0x80) {
        camera_look_springs_h(player, 0.04f, 0.2f);
        camera_steer_at_003E6120(player, ratchet->wF0 + 0xC0, 0.7853982f, 0.017453292f);
        camera_set_distance(player, 0, 3.0f, 0.003f);
        camera_set_arm_sweep(player, -1.0f, -1.0f, 0.18f);
        camera_no_push_back(player);
    }
    if (approach->w10 < 2 && ratchet->w100 != 0x86 && ratchet->w100 != 0x80 &&
        (ratchet->w100 == 0x83 || ratchet->w100 == 0x87 || ratchet->h126 != 0) && (ratchet->p134->w1A0 & 3) != 0) {
        camera_set_arm_drag(player, 0);
        ratchet_position = ratchet->pos;
        camera_look_blend_on(player);
        camera_look_springs_h(player, 0.04f, 0.2f);
        {
            Cam_003E6120 *c = camera_obj->cam;
            c->h16 = 0;
            c->h12 = 0;
            c->h14 = 0;
        }
    } else if (ratchet->w104 == 0x25) {
        camera_set_arm_drag(player, 0);
        ratchet_position = ratchet->pos;
        camera_look_blend_on(player);
        camera_look_springs_h(player, 0.005f, 0.025f);
        {
            Cam_003E6120 *c = camera_obj->cam;
            c->h16 = 0;
            c->h12 = 0;
            c->h14 = 0;
        }
    } else {
        ratchet_position = ratchet->pos;
        if (D_L01_001DF684_003E6120 != 0) {
            Cam_003E6120 *c = camera_obj->cam;
            f32 t;
            roughness = 0.0f;
            for (i = 0; i < 4; i++) {
                v[i] = angle_between(camera->f108[i + 1], camera->f108[i + 2]);
                roughness += v[i];
            }
            roughness *= 0.25f;
            t = roughness * 5.0f;
            if (t > 1.0f) {
                t = 1.0f;
            }
            t = 1.0f - t;
            if (t < 0.3f) {
                c->h12 = 0x1B;
            }
            if (c->h12 != 0) {
                if (timer_tick_short_003E6120(&c->h12)) {
                    c->h14 = 0x25;
                }
                camera_look_blend_on(player);
                c->h16 = c->h16 + 1;
                if (c->h16 >= 0x1A) {
                    c->h16 = 0x19;
                }
                camera_look_springs_h(player, (f32)c->h16 / 25.0f * (0.04f - 0.015f) + 0.015f, 0.2f);
                camera_arm_drag_blends_003E6120[player] = 0.0f;
            } else if (c->h14 != 0) {
                timer_tick_short_003E6120(&c->h14);
                camera_arm_drag_blends_003E6120[player] = (f32)c->h14 / 37.0f * -0.85f + 0.85f;
                c->h16 = 0;
            } else {
                c->h16 = 0;
                camera_arm_drag_blends_003E6120[player] = 0.85f;
            }
        }
    }
    approach->w10 = 0;
    moby_count = ball_damage_003E6120(ratchet_position, 15.0f, 1, ratchet->wF0, 0);
    if (moby_count > 0) {
        for (k = 0; k < moby_count; k++) {
            u8 *o = moby_damage_record(ball_touched_mobys_003E6120[k]);
            if (o != 0 && (f32)o[0xD] != 0.0f) {
                approach->w10 = 1;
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
extern s32 coll_line(void *, void *, s32, void *, s32);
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
    Entry_3E6C58 *camera = &camera_transform[player];
    u8 *camera_obj = camera->p50;
    u8 *follow = *(u8 **)(camera_obj + 0x70);
    u8 *ratchet = (u8 *)camera + 0x150;
    u8 *arm = follow + 0x180;
    u8 *point = follow + 0x60;
    f32 distance;
    s32 mask;
    f32 *from, *copy;
    if (collision) {
        angles.x = -*(f32 *)(arm + 0x2C);
        angles.y = 0.0f;
        angles.z = *(f32 *)(arm + 0x30);
        angles.w = 0.0f;
        copy_matrix_rows3_003E6DA0(matrix, ratchet);
        vec_rotate_by_matrix(&offset.x, &angles.x, *(u8 **)(point + 0xE0) + 0xC0);
        vec_add_ba(camera_obj + 0x30, follow + 0x60, &offset);
        vec_scale_003E6DA0(&scaled.x, (f32 *)(*(u8 **)(point + 0xE0) + 0xE0), *(f32 *)(point + 0xD0));
        vec_add_ab(&target, follow + 0x60, &scaled);
        if (coll_line(&target, camera_obj + 0x30, camera_arm_coll_masks[player], *(void **)(ratchet + 0xF0), 0)) {
            vec_sub_ba(&delta, &coll_hit_point_l01_003E6DA0, &target);
            distance = vec_length_003E6DA0(&delta.x);
            if (distance == 0.0f) {
                *(vu0_q *)(camera_obj + 0x30) = *(vu0_q *)&target;
            } else {
                vec_scale_003E6DA0(&delta.x, &delta.x, (distance - 0.5f) / distance);
                vec_add_ab(camera_obj + 0x30, &target, &delta);
            }
        }
    }
    from = (f32 *)(camera_obj + 0x30);
    copy = (f32 *)(camera_obj + 0x64);
    copy[0] = from[0];
    copy[1] = from[1];
    copy[2] = from[2];
    *(vu0_q *)&up = *(vu0_q *)((u8 *)camera + 0x90);
    vec_set_length_003E6DA0(&scaled.x, &up.x, *(f32 *)(point + 0xD0));
    vec_add_ab(&target, &scaled, point);
    vec_sub_ba(&direction, &target, camera_obj + 0x30);
    vec_set_length_003E6DA0((f32 *)camera_obj, &direction.x, 1.0f);
    *(vu0_q *)(camera_obj + 0x20) = *(vu0_q *)&up;
    vec3_cross_003E6DA0((f32 *)(camera_obj + 0x10), (f32 *)camera_obj, (f32 *)(camera_obj + 0x20));
    vec_set_length_003E6DA0((f32 *)(camera_obj + 0x10), (f32 *)(camera_obj + 0x10), 1.0f);
    vec3_cross_003E6DA0((f32 *)(camera_obj + 0x20), (f32 *)(camera_obj + 0x10), (f32 *)camera_obj);
    *(vu0_q *)(camera_obj + 0x40) = *(vu0_q *)camera_obj;
}
/* localdecomp:end func_L01_003E6DA0 */

/* localdecomp:start func_L01_003E7000 */
#include "vu0.h"
extern u8 camera_hero_copies[];
typedef int Q_3E7000 __attribute__((mode(TI)));
/* Initialises the follow block from the camera's current position, so following starts from
   where the camera already is: puts the follow point on the hero, derives the pivot and aim from
   the height settings, sets the arm to the offset from the pivot to the camera and clears spring
   velocities. Does nothing unless the camera class is 0. */
void camera_follow_adopt_position(u8 *camera_obj) {
    extern void vec_scale(f32 *, f32 *, f32);
    extern f32 vec3_dot(f32 *, f32 *);
    f32 up[4] __attribute__((aligned(16)));
    f32 offset[4] __attribute__((aligned(16)));
    f32 height;
    u8 *ratchet;
    u8 *follow;
    Look_3E5E50 *point;
    FollowCameraArm *arm;
    if (*(s16 *)(camera_obj+0x86)!=0) return;
    ratchet=camera_hero_copies+*(s32 *)(camera_obj+0x94)*0x460;
    follow=*(u8 **)(camera_obj+0x70);
    arm=(FollowCameraArm *)(follow+0x180);
    point=(Look_3E5E50 *)(follow+0x60);
    vec_scale(up,(f32 *)(ratchet+0x80),-1.0f);
    *(u128_t *)(follow+0xC0)=*(u128_t *)point=*(u128_t *)(ratchet+0x40);
    height=vec3_dot((f32 *)point,up);
    vec_scale((f32 *)(follow+0x70),up,height);
    qzero(follow+0xF0);
    qzero(follow+0x100);
    qzero(follow+0x120);
    vec_scale(offset,up,arm->height);
    {
        Q_3E7000 a, b, r;
        __asm__("lqc2 %0, %1" : "=j"(b) : "m"(*(vu0_v4 *)(point)));
        __asm__("lqc2 %0, %1" : "=j"(a) : "m"(*(vu0_v4 *)(offset)));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(r) : "j"(a), "j"(b));
        __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)(follow+0xB0)) : "j"(r));
    }
    vec_scale(offset,up,point->height);
    {
        Q_3E7000 a, b, r;
        __asm__("lqc2 %0, %1" : "=j"(b) : "m"(*(vu0_v4 *)(point)));
        __asm__("lqc2 %0, %1" : "=j"(a) : "m"(*(vu0_v4 *)(offset)));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(r) : "j"(a), "j"(b));
        __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)(follow+0x110)) : "j"(r));
    }
    *(u128_t *)(follow+0xA0)=*(u128_t *)(follow+0x110);
    {
        Q_3E7000 a, b, r;
        __asm__("lqc2 %0, %1" : "=j"(b) : "m"(*(vu0_v4 *)(follow+0xB0)));
        __asm__("lqc2 %0, %1" : "=j"(a) : "m"(*(vu0_v4 *)(camera_obj+0x30)));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(r) : "j"(a), "j"(b));
        __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)(arm)) : "j"(r));
    }
    *(u128_t *)(follow+0x190)=*(u128_t *)arm;
    *(u128_t *)follow=*(u128_t *)(camera_obj+0x30);
    {
        Q_3E7000 a, b, r;
        __asm__("lqc2 %0, %1" : "=j"(a) : "m"(*(vu0_v4 *)(follow+0xB0)));
        __asm__("lqc2 %0, %1" : "=j"(b) : "m"(*(vu0_v4 *)(arm)));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(r) : "j"(a), "j"(b));
        __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)(follow+0x230)) : "j"(r));
    }
    *(s32 *)(follow+0x260)=0;
}
/* localdecomp:end func_L01_003E7000 */

/* localdecomp:start func_L01_003E7138 */
typedef struct {
    u8 pad0[0x50];
    vu0_v4 f50;
    u8 pad60[0x70];
    f32 fD0;
    s32 fD4;
    f32 fD8;
    s32 fDC;
    s32 fE0;
    u8 fE4;
    u8 padE5[0x1];
    s16 fE6;
    u8 padE8[0xE];
    u8 fF6;
    u8 padF7[0x1];
    u8 fF8;
    u8 fF9;
    s16 fFA;
    f32 fFC;
    f32 f100;
    f32 f104;
    f32 f108;
    s16 f10C;
    u8 f10E;
    u8 pad10F[0x1];
    s32 f110;
    s32 f114;
    s32 f118;
    s32 f11C;
} FollowCameraLookPoint;
typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    s32 f20;
    s32 f24;
    s32 f28;
    f32 f2C;
    f32 f30;
    s32 f34;
    s32 f38;
    s16 f3C;
    s16 f3E;
    u8 pad40[0x4];
    s32 f44;
    f32 f48;
    u8 pad4C[0x4];
    s32 f50;
    f32 f54;
    f32 f58;
} State_springs_003E7138;
typedef struct {
    u8 pad0[0x10];
    s16 f10;
    s16 f12;
    s16 f14;
    s16 f16;
} FollowCameraControl;
typedef struct {
    s16 f0;
    s16 f2;
    f32 f4;
    f32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    f32 f1C;
    f32 f20;
    f32 f24;
    s32 f28;
    s32 f2C;
    s32 f30;
    f32 f34;
    f32 f38;
} State_view_003E7138;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    f32 f14;
    f32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
} FollowCameraStick;
typedef struct {
    s32 f0;
    s16 f4;
    s16 f6;
    f32 f8;
    f32 fC;
    s32 f10;
} FollowCameraApproach;
typedef struct {
    u8 pad0[0x20];
    vu0_q f20;
    f32 f30;
    s16 f34;
    s16 f36;
    s16 f38;
    s16 f3A;
    f32 f3C;
    f32 f40;
    f32 f44;
    s32 f48;
    s16 f4C;
    s16 f4E;
} FollowCameraSweep;

extern Entry_3E6C58 camera_transform[];
extern f32 camera_arm_drag_blends[] __attribute__((section(".sdata")));
extern f32 camera_stick_turn_speeds[2];
extern s32 camera_sweep_coll_masks[2];
extern s32 camera_stick_held_frames, camera_stick_use_counted;
extern s32 camera_look_blend_frames;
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
void camera_follow_init(u8 *camera_obj) {
    extern void camera_follow_adopt_position(u8 *);
    extern void camera_follow_reset(u8 *);
    extern void camera_follow_snap(s32, s32);
    extern f32 vec3_dot(f32 *, f32 *);
    extern void vec_scale(f32 *, f32 *, f32);
    extern f32 vec_length(f32 *);
    vu0_q vertical_part, horizontal_part;
    u8 *ratchet;
    u8 *camera;
    u8 *follow, *follow_base;
    FollowCameraLookPoint *point;
    State_springs_003E7138 *arm;
    FollowCameraControl *control;
    State_view_003E7138 *lookup;
    FollowCameraStick *stick;
    FollowCameraApproach *approach;
    FollowCameraSweep *sweep;

    s32 player = *(s32 *)(camera_obj + 0x94);
    camera = (u8 *)&camera_transform[player];
    ratchet = camera + 0x150;
    *(s32 *)(camera_obj + 0x98) = 0;
    point = (FollowCameraLookPoint *)(*(u8 **)(camera_obj + 0x70) + 0x60);
    camera_stick_held_frames = 0;
    camera_stick_use_counted = 0;
    *(vu0_q *)point = *(vu0_q *)(camera + 0x190);
    point->fD0 = 1.5f;
    point->fE0 = *(s32 *)(ratchet + 0xF0);
    point->fE4 = 0;
    point->fF8 = 0;
    point->fF9 = 0;
    point->fF6 = 0;
    point->f10C = (camera_look_blend_frames * 5 + 2) / 6;
    point->f10E = 0;
    point->fE6 = 0;
    point->fFC = camera_look_spring_h_gain;
    point->f100 = camera_look_spring_damping;
    point->f104 = camera_look_spring_v_gain;
    point->f108 = camera_look_spring_damping;
    point->fD4 = 0;
    point->fFA = 0;
    point->fDC = 0;
    point->fD8 = 0.005f;
    point->f110 = 0;
    point->f114 = 0;
    point->f118 = 0;
    point->f11C = 0;
    arm = (State_springs_003E7138 *)(*(u8 **)(camera_obj + 0x70) + 0x180);
    arm->f2C = 4.639999866485596f;
    arm->f30 = 2.0f;
    arm->f34 = 0;
    arm->f38 = 0;
    arm->f28 = 0;
    arm->f20 = 0;
    arm->f24 = 0;
    arm->f3C = 0;
    arm->f3E = 0;
    arm->f44 = 0;
    arm->f50 = 0;
    arm->f48 = 0.003000000026077032f;
    arm->f54 = 0.003000000026077032f;
    arm->f58 = arm->f2C;
    control = (FollowCameraControl *)(*(u8 **)(camera_obj + 0x70));
    control->f10 = 1;
    control->f12 = 0;
    control->f14 = 0;
    control->f16 = 0;
    camera_arm_drag_blends[player] = 0.85f;
    follow = *(u8 **)(camera_obj + 0x70);
    lookup = (State_view_003E7138 *)(follow + 0x20);
    lookup->f0 = 0;
    lookup->f1C = 0.005f;
    lookup->f20 = 0.2f;
    lookup->f10 = 0;
    lookup->fC = 0;
    lookup->f2 = 0;
    lookup->f14 = 0;
    lookup->f18 = 0;
    lookup->f28 = 0;
    lookup->f2C = 0;
    lookup->f30 = 0;
    lookup->f38 = lookup->f34 = 0.0004188790626358241f;
    stick = (FollowCameraStick *)(*(u8 **)(camera_obj + 0x70) + 0x1E0);
    stick->f0 = 0;
    stick->f8 = 0;
    stick->f4 = 0;
    stick->fC = 0;
    stick->f10 = 0;
    stick->f14 = camera_stick_turn_speeds[player];
    stick->f18 = 0.5235987901687622f;
    stick->f1C = 0;
    stick->f20 = 0;
    stick->f24 = 0;
    approach = (FollowCameraApproach *)(*(u8 **)(camera_obj + 0x70) + 0x260);
    approach->f0 = 0;
    approach->f10 = 0;
    approach->f4 = 0;
    approach->f6 = 0;
    approach->f8 = arm->f2C;
    approach->fC = 6.0f;
    follow_base = *(u8 **)(camera_obj + 0x70);
    sweep = (FollowCameraSweep *)(follow_base + 0x210);
    sweep->f34 = 0x683;
    sweep->f44 = 0.1f;
    sweep->f3C = 1.0f;
    sweep->f40 = 8.0f;
    sweep->f30 = 0;
    sweep->f3A = 0;
    sweep->f36 = 0;
    sweep->f38 = 0;
    sweep->f48 = camera_sweep_coll_masks[player];
    sweep->f4C = 0;
    sweep->f4E = 0;
    qzero(follow_base + 0x220);
    if (camera_obj[0x7D] == 2) {
        camera_follow_adopt_position(camera_obj);
        *(vu0_q *)(camera_obj + 0x40) = *(vu0_q *)camera_obj;
        if (*(s16 *)(*(u8 **)(camera + 0x54) + 0x86) == 7 && *(s16 *)(ratchet + 0x120) == 0) {
            *(s16 *)(follow + 0x20) = 0;
        } else {
            lookup->f0 = 75;
            lookup->f24 = 0.013333333656191826f;
        }
    } else {
        camera_follow_reset(camera_obj);
        camera_follow_snap(player, 1);
    }
    vec_sub_ba(arm, camera_obj + 0x30, &point->f50);
    arm->f10 = *(vu0_q *)arm;
    *(vu0_q *)control = *(vu0_q *)(camera_obj + 0x30);
    sweep->f20 = *(vu0_q *)(camera_obj + 0x30);
    vec_scale((f32 *)&vertical_part, (f32 *)(ratchet + 0x80), vec3_dot((f32 *)arm, (f32 *)(ratchet + 0x80)));
    vec_sub_ab(&horizontal_part, arm, &vertical_part);
    sweep->f30 = arm->f2C - vec_length((f32 *)&horizontal_part);
    if (sweep->f30 < -0.1f) sweep->f3A = 1;
    lookup->f8 = arm->f30;
    lookup->f4 = point->fD0;
    *(s16 *)(camera_obj + 0x7E) = 0;
    if (*(u8 **)(camera + 0x54) && *(s16 *)(*(u8 **)(camera + 0x54) + 0x86) == 32) {
        ((Entry_3E92A8 *)camera_transform)[*(s32 *)(camera_obj + 0x94)].f2C8 = 0.075f;
        ((Entry_3E92A8 *)camera_transform)[*(s32 *)(camera_obj + 0x94)].f2B8 = 0.075f;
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
s32 camera_set_pull_in(u8 *camera_obj, void *end_position, s32 in_collider, s32 moved) {
    u8 *follow = *(u8 **)(camera_obj + 0x70);
    u8 *ratchet = camera_hero_copies_003E75A8 + *(s32 *)(camera_obj + 0x94) * 0x460;
    u8 *arm = follow + 0x180;
    u8 *sweep = follow + 0x210;
    u8 *point = follow + 0x60;
    f32 old_length;
    f32 new_length;

    old_length = vec_length_003E75A8(arm);
    vec_sub_ab(follow + 0x180, end_position, follow + 0xB0);
    if (*(s16 *)(sweep + 0x38) != 0) {
        vec_set_length_003E75A8(arm, arm, *(f32 *)(arm + 0x2C) - *(f32 *)(sweep + 0x30));
        return moved;
    }
    new_length = vec_length_003E75A8(arm);
    if (ratchet[0x12B] != 2 && __builtin_fabsf(*(f32 *)(*(u8 **)(ratchet + 0x134) + 0x100)) > 0.05f && moved != 0) {
        *(s16 *)(sweep + 0x34) = 0x719;
        new_length -= 0.09f;
    }
    if (in_collider == 0 && *(s32 *)(ratchet + 0x104) != 2 && old_length < new_length) {
        vec_scale_003E75A8(arm, arm, old_length / new_length);
        *(f32 *)(sweep + 0x30) = *(f32 *)(arm + 0x2C) - old_length;
        return moved;
    }
    if (new_length < 0.2f) {
        if (new_length <= 0.0001f) {
            vec_set_length_003E75A8(arm, *(u8 **)(point + 0xE0) + 0xC0, -0.2f);
        } else {
            vec_scale_003E75A8(arm, arm, 0.2f / new_length);
        }
        new_length = 0.2f;
    }
    *(f32 *)(sweep + 0x30) = *(f32 *)(arm + 0x2C) - new_length;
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
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 camera_collider_push(void *, f32);
extern s32 coll_sphere_push_003E77B0(void *, f32, s32, u8 *);
extern s32 coll_sphere_camera_groups(void *, f32, s32);
extern s32 camera_set_pull_in_003E77B0(u8 *, void *, s32, s32);

/* Resolves collision for a sphere at the end of the camera arm: stops it behind any wall between
   the camera's last position and the new end, then pushes it out of camera colliders and level
   geometry up to three times. Records whether the contact is floor (1), ceiling (-1) or wall (0)
   and passes the result to the pull-in update, whose return value it returns. */
s32 camera_end_sphere(u8 *camera_obj) {
    vu0_v4 end_position, delta, normal;
    u8 *follow = *(u8 **)(camera_obj + 0x70);
    u8 *point = follow + 0x60;
    u8 *arm = follow + 0x180;
    u8 *sweep = follow + 0x210;
    s32 idx = *(s32 *)(camera_obj + 0x94);
    u8 *view = camera_view_blocks + idx * 1120;
    u8 *update_camera;
    u8 *follow_block;
    s32 mask;
    f32 radius;
    s32 in_collider = 0, moved = 0, i, pushed, result;

    vec_add_ab(&end_position, follow + 0xB0, follow + 0x180);
    *(s16 *)(sweep + 0x38) = 2;
    update_camera = *(u8 **)(camera_view_blocks + idx * 1120 - 0x10);
    mask = *(s32 *)(sweep + 0x48);
    follow_block = *(u8 **)(update_camera + 0x70);
    radius = *(f32 *)(follow_block + 0x254) * *(f32 *)(follow_block + 0x24C) * (*(f32 *)(follow_block + 0x250) - 1.0f) + 0.35f;
    vec_sub_ab(&delta, camera_obj + 0x30, &end_position);
    if (vec3_dot(&delta.x, &delta.x) > radius * radius && coll_line(camera_obj + 0x30, &end_position, mask, 0, 0)) {
        *(vu0_q *)&end_position = coll_hit_point_l01_003E77B0[0];
        vec_set_length(&delta.x, (f32 *)(coll_hit_point_l01_003E77B0 + 2), 0.005f);
        vec_add_ab(&end_position, &end_position, &delta);
    }
    for (i = 0; i < 3; i++) {
        if (camera_collider_push(&end_position, radius)) in_collider = 1;
        pushed = 0;
        if (coll_sphere_push_003E77B0(&end_position, radius, mask, *(u8 **)(view + 0xC4))) {
            *(vu0_q *)&end_position = coll_resolved_position_003E77B0[0];
            pushed = 1; moved = 1;
        }
        if (coll_sphere_camera_groups(&end_position, radius, 0)) {
            *(vu0_q *)&end_position = coll_resolved_position_003E77B0[0];
            pushed = 1; moved = 1;
        }
        if (!pushed) break;
        if (*(s16 *)(sweep + 0x38) != 0) {
            f32 dot;
            vec_sub_ba(&normal, coll_hit_point_l01_003E77B0, &end_position);
            vec_set_length(&normal.x, &normal.x, 1.0f);
            dot = vec3_dot((f32 *)(view + 0x30), &normal.x);
            if (dot > 0.75f) *(s16 *)(sweep + 0x38) = 1;
            else if (dot < -0.5f) *(s16 *)(sweep + 0x38) = -1;
            else *(s16 *)(sweep + 0x38) = 0;
        }
    }
    result = camera_set_pull_in_003E77B0(camera_obj, &end_position, in_collider, moved);
    vec_add_ab(sweep + 0x20, point + 0x50, arm);
    if (*(s16 *)(sweep + 0x38) == 2) *(s16 *)(sweep + 0x38) = 0;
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
/* vu0_s_003E7AB0: 128-bit struct with TImode, so "m" operands are TImode MEMs (per-offset stack deps) */
typedef struct { vu0_q q; } vu0_s_003E7AB0;

/* vec_load_003E7AB0(): lqc2 into a "j" register */
static __inline__ vu0_q vec_load_003E7AB0(void *source) {
    vu0_q q;
    __asm__("lqc2 %0, %1" : "=j"(q) : "m"(*(vu0_s_003E7AB0 *)source));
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
    __asm__("sqc2 %2, %0\n\tsqc2 %3, %1" : "=m"(*(vu0_s_003E7AB0 *)d1), "=m"(*(vu0_s_003E7AB0 *)d2) : "j"(q1), "j"(q2));
}

/* vec_sub_l1_003E7AB0(): d = a - b; a loaded alone, b loaded and subtracted in one statement, then sqc2 */
static __inline__ void vec_sub_l1_003E7AB0(void *d, void *a, void *b) {
    vu0_q x, t;
    __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*(vu0_s_003E7AB0 *)a));
    __asm__("lqc2 %1, %2\n\tvsub.xyz %0, %0, %1" : "+j"(x), "=&j"(t) : "m"(*(vu0_s_003E7AB0 *)b));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)d) : "j"(x));
}

extern void vec_set_length(f32 *, f32 *, f32);

/* Works out how to bend the arm around an obstacle point: moves position `push` units further
   from the obstacle, rescales its offset from the pivot to the given arm length, and returns in
   out how far that point is from the original probe position. */
void camera_arm_deflect(u8 *camera_obj, vu0_v4 *out, vu0_v4 *closest, vu0_v4 *obstacle, vu0_v4 *probe, f32 push, f32 arm_length) {
    vu0_v4 delta, scaled, from_pivot, sum, origin_copy;
    u8 *follow = *(u8 **)(camera_obj + 0x70);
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
extern u8 camera_hero_copies[];
extern vu0_v4 coll_hit_point_l01_003E7B80[];
extern s32 camera_collision_mask[] __attribute__((section(".sdata")));
extern f32 segment_l01_closest_point(void *, void *, void *, void *, f32);
extern f32 vec_distance(void *, void *);
extern void camera_arm_deflect_003E7B80(u8 *, vu0_v4 *, vu0_v4 *, vu0_v4 *, vu0_v4 *, f32, f32);
extern s32 coll_sphere_push(void *, s32, u8 *, f32);

/* Keeps one probe sphere of the arm clear of a contact: if the contact point is closer to the
   arm line than a threshold that grows along the arm, moves the probe away, then tests again and
   corrects up to twice more. Updates position and returns 1 if it moved. */
s32 camera_arm_push(u8 *camera_obj, vu0_v4 *position, s32 index, f32 arm_length, f32 radius) {
    vu0_v4 correction, delta, start, contact, pushed_position, arm_end, closest, extra;
    u8 *hero_copy = (u8 *)((Ent1120 *)camera_hero_copies + *(s32 *)(camera_obj + 0x94));
    u8 *follow_block = *(u8 **)(*(u8 **)(camera_hero_copies + *(s32 *)(camera_obj + 0x94) * 1120 - 0x100) + 0x70);
    u8 *follow = *(u8 **)(camera_obj + 0x70);
    u8 *pivot = follow + 0xB0;
    u8 *arm = follow + 0x180;
    u8 *sweep = follow + 0x210;
    f32 end_radius, limit, clearance, distance, threshold;
    s32 moved;

    end_radius = *(f32 *)(follow_block + 0x254) * *(f32 *)(follow_block + 0x24C) * (*(f32 *)(follow_block + 0x250) - 1.0f) + 0.35f;
    start = *position;
    contact = coll_hit_point_l01_003E7B80[0];
    pushed_position = coll_hit_point_l01_003E7B80[1];
    qzero(&correction);
    vec_add_ab(&arm_end, pivot, arm);
    clearance = segment_l01_closest_point(&closest, &contact, pivot, &arm_end, 0.0f);
    limit = end_radius - 0.35f;
    distance = vec_distance(pivot, &closest);
    moved = 0;
    threshold = (limit * (distance / (*(f32 *)(arm + 0x2C) - *(f32 *)(sweep + 0x30))) + 0.35f) * 0.75f;
    if (clearance < threshold) {
        camera_arm_deflect_003E7B80(camera_obj, &correction, &closest, &contact, &start, threshold - clearance, arm_length);
        moved = 1;
        *position = pushed_position;
        if (coll_sphere_push(position, camera_collision_mask[*(s32 *)(camera_obj + 0x94)], *(u8 **)(hero_copy + 0xF0), radius) != 0) {
            vec_sub_ab(&delta, &start, position);
            vec_add_ba(&contact, coll_hit_point_l01_003E7B80, &delta);
            clearance = segment_l01_closest_point(&closest, &contact, pivot, &arm_end, 0.0f);
            distance = vec_distance(pivot, &closest);
            threshold = (limit * (distance / (*(f32 *)(arm + 0x2C) - *(f32 *)(sweep + 0x30))) + 0.35f) * 0.75f;
            if (clearance < threshold) {
                camera_arm_deflect_003E7B80(camera_obj, &extra, &closest, &contact, &start, threshold - clearance, arm_length);
                vec_add_ab(&correction, &correction, &extra);
                *position = coll_hit_point_l01_003E7B80[1];
                if (coll_sphere_push(position, camera_collision_mask[*(s32 *)(camera_obj + 0x94)], *(u8 **)(hero_copy + 0xF0), radius) != 0) {
                    vec_sub_ab(&delta, &start, position);
                    vec_add_ba(&contact, coll_hit_point_l01_003E7B80, &delta);
                    clearance = segment_l01_closest_point(&closest, &contact, pivot, &arm_end, 0.0f);
                    distance = vec_distance(pivot, &closest);
                    threshold = (limit * (distance / (*(f32 *)(arm + 0x2C) - *(f32 *)(sweep + 0x30))) + 0.35f) * 0.75f;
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
extern f32 vec3_dot(f32 *, f32 *);
extern short coll_hit_point_l01[];

/* Returns 1 if, on sweep step 1, the latest contact point lies on the pivot side of the probe
   (against the arm direction), so the sweep should ignore it; otherwise 0. */
s32 camera_arm_contact_behind(u8 *camera_obj, s32 step, f32 *probe) {
    vu0_v4 to_contact;

    f32 *arm;

    if (step == 1) {
        arm = (f32 *)(*(u8 **)(camera_obj + 0x70) + 0x180);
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

typedef int u128_003E7FA8 __attribute__((mode(TI)));

extern u8 camera_transform_003E7FA8[];
extern s32 camera_collision_mask_003E7FA8[2];
extern vu0_v4 coll_hit_point_l01_003E7FA8;
extern s32 level_current;
__asm__(".extern D_001D545C, 16");
extern void vec_set_length_003E7FA8(void *, void *, f32);
extern f32 vec3_dot_003E7FA8(void *, void *);
extern void vec_scale_003E7FA8(void *, void *, f32);
extern s32 point_in_camera_collider(void *);
extern s32 coll_sphere_push(void *, s32, u8 *, f32);
extern s32 camera_arm_contact_behind_003E7FA8(void *, s32, void *, f32);
extern s32 camera_arm_push_003E7FA8(void *, void *, s32, f32, f32);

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
    u8 *arm;
    u8 *sweep;
    u8 *camera;
    u8 *ratchet;
    u8 *point;
    s32 moved;
    s32 added_mask_bit;
    s32 i;
    f32 radius;
    f32 travelled;
    s32 *q;

    moved = 0;
    follow = *(u8 **)(camera_obj + 0x70);
    point = follow + 0x60;
    arm = follow + 0x180;
    *(u128_003E7FA8 *)&desired_arm = *(u128_003E7FA8 *)(follow + 0x180);
    sweep = follow + 0x210;
    camera = camera_transform_003E7FA8 + *(s32 *)(camera_obj + 0x94) * 0x460;
    travelled = 0.0f;
    *(u128_003E7FA8 *)&probe = *(u128_003E7FA8 *)(follow + 0xB0);
    ratchet = camera + 0x150;
    vec_set_length_003E7FA8(&arm_direction, &desired_arm, 1.0f);
    radius = 0.35f;
    added_mask_bit = 0;
    if (level_current == 0x30 || level_current == 0x1C) {
        if (!(camera_collision_mask_003E7FA8[*(s32 *)(camera_obj + 0x94)] & 0x20)) {
            added_mask_bit = 1;
            camera_collision_mask_003E7FA8[*(s32 *)(camera_obj + 0x94)] |= 0x20;
        }
    }
    for (i = 0; i < (s32)(*(f32 *)(sweep + 0x40) - 1.0f); i++) {
        if (i > 0 && point_in_camera_collider(&probe) == 0
            && coll_sphere_push(&probe, camera_collision_mask_003E7FA8[*(s32 *)(camera_obj + 0x94)], *(u8 **)(ratchet + 0xF0), radius) != 0
            && camera_arm_contact_behind_003E7FA8(camera_obj, i, &probe, radius) == 0) {
            *(u128_003E7FA8 *)&step = *(u128_003E7FA8 *)&coll_hit_point_l01_003E7FA8;
            *(u128_003E7FA8 *)&old = *(u128_003E7FA8 *)&probe;
            if (camera_arm_push_003E7FA8(camera_obj, &probe, i, travelled, radius) != 0) {
                moved = 1;
                if (ratchet[0x12B] != 2 && fabs_asm(*(f32 *)(*(u8 **)(ratchet + 0x134) + 0x100)) > 0.05f) {
                    {
                        vu0_q qa, qb;
                        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(step));
                        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(old));
                        __asm__("vsub.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
                        __asm__("sqc2 %1, %0" : "=m"(d) : "j"(qa));
                    }
                    vec_set_length_003E7FA8(&d, &d, 1.0f);
                    if (fabs_asm(vec3_dot_003E7FA8(camera + 0x90, &d)) < 0.75f) {
                        *(s16 *)(sweep + 0x34) = 0x719;
                        *(f32 *)(sweep + 0x30) += 0.09f;
                        if (*(f32 *)(arm + 0x2C) - *(f32 *)(sweep + 0x30) < 0.2f) {
                            *(f32 *)(sweep + 0x30) = *(f32 *)(arm + 0x2C) - 0.2f;
                        }
                    }
                }
                {
                    vu0_q qa, qb;
                    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(probe));
                    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(point + 0x50)));
                    __asm__("vsub.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
                    __asm__("sqc2 %1, %0" : "=m"(d) : "j"(qa));
                }
                vec_set_length_003E7FA8(arm, &d, *(f32 *)(arm + 0x2C) - *(f32 *)(sweep + 0x30));
                vec_set_length_003E7FA8(&arm_direction, arm, 1.0f);
            }
        }
        radius += *(f32 *)(sweep + 0x44) * *(f32 *)(sweep + 0x3C);
        travelled += radius;
        vec_scale_003E7FA8(&step, &arm_direction, radius * ((*(f32 *)(arm + 0x2C) - *(f32 *)(sweep + 0x30)) / *(f32 *)(arm + 0x2C)));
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
            q = &camera_collision_mask_003E7FA8[*(s32 *)(camera_obj + 0x94)];
            *q &= ~0x20;
        }
    }
    return moved;
}
/* localdecomp:end func_L01_003E7FA8 */

/* localdecomp:start func_L01_003E8360 */
#include "vu0.h"

typedef int q128_003E8360 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_003E8360;

typedef struct {
    u8 pad0[0x10];
    V_003E8360 pos; /* 0x10 */
    u8 *p20;
    struct { u8 pad[0x10]; s32 w10; } *p24; /* 0x24 */
    u8 pad28[0x98 - 0x28];
    s32 w98; /* 0x98 */
    u8 pad9C[0xAA - 0x9C];
    s16 o_class; /* 0xAA */
} M_003E8360;

typedef struct {
    u8 pad0[0x50];
    V_003E8360 pos; /* 0x50 */
} C_003E8360;

typedef struct {
    V_003E8360 v; /* 0x00 */
    u8 pad10[0x2C - 0x10];
    f32 f2C; /* 0x2C */
} D_003E8360_003E8360;

typedef struct {
    u8 pad0[0x30];
    f32 f30;
    s16 h34;
    s16 pad36;
    s16 pad38;
    s16 h3A;
    u8 pad3C[0x4C - 0x3C];
    s16 h4C;
    s16 h4E;
} E_003E8360;

typedef struct {
    u8 pad0[0x60];
    C_003E8360 c;  /* 0x60 */
    u8 padC0[0x180 - 0xC0];
    D_003E8360_003E8360 d;  /* 0x180 */
    u8 pad1B0[0x210 - 0x1B0];
    E_003E8360 e;  /* 0x210 */
} B_003E8360;

typedef struct {
    u8 pad0[0x30];
    V_003E8360 pos; /* 0x30 */
    u8 pad40[0x70 - 0x40];
    B_003E8360 *base; /* 0x70 */
    u8 pad74[0x94 - 0x74];
    s32 idx; /* 0x94 */
} S_003E8360;

typedef struct {
    u8 pad0[0x80];
    V_003E8360 v80; /* 0x80 */
    u8 pad90[0xF0 - 0x90];
    void *pF0; /* 0xF0 */
    u8 padF4[0x100 - 0xF4];
    s32 w100; /* 0x100 */
    u8 pad104[0x11C - 0x104];
    s32 w11C; /* 0x11C */
    u8 pad120[0x12B - 0x120];
    u8 b12B; /* 0x12B */
    u8 pad12C[0x134 - 0x12C];
    struct { u8 pad[0x100]; f32 f100; f32 f104; } *p134; /* 0x134 */
} R_003E8360;

typedef struct {
    u8 pad0[0x20];
    V_003E8360 v20; /* 0x80 */
    V_003E8360 v30; /* 0x90 */
} T_003E8360;

typedef struct {
    u8 pad0[0x54];
    struct { u8 pad[0x86]; s16 h86; } *p54; /* 0x54 */
    u8 pad58[0x60 - 0x58];
    T_003E8360 t;   /* 0x60 */
    u8 padA0[0x150 - 0xA0];
    R_003E8360 r;   /* 0x150 */
    u8 pad290[0x454 - 0x290];
    s32 w454;       /* 0x454 */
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
extern s32 point_in_camera_collider(void *);
extern void camera_reset_follow(s32, s32);
extern f32 vec_length_003E8360(void *);

/* Keeps the follow camera out of obstacles: turns off collision on most mobys near the arm
   (restoring it at the end), swings the arm away from the listed classes that must stay solid,
   runs the arm sweep and end-sphere checks and eases the pull-in back out. It resets the follow
   camera if the view of the arm stays blocked for 25 frames or the camera is left too far
   behind. */
void func_L01_003E8360(u8 *camera_obj) {
    S_003E8360 *self = (S_003E8360 *)camera_obj;
    V_003E8360 arm_middle;
    V_003E8360 moby_offset;
    V_003E8360 v20;
    V_003E8360 v30;
    V_003E8360 v40;
    P_003E8360 *camera = &((P_003E8360 *)camera_transform_003E8360)[self->idx];
    B_003E8360 *follow = self->base;
    R_003E8360 *ratchet = &camera->r;
    C_003E8360 *point = &follow->c;
    E_003E8360 *sweep;
    D_003E8360_003E8360 *arm = &follow->d;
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

    sweep = &follow->e;
    view = &camera->t;
    arm_length = arm->f2C - sweep->f30 + 1.5f;

    vec3_lerp_003E8360(&arm_middle, &point->pos, camera, 0.5f);
    moby_count = ball_damage_003E8360(&arm_middle, 1, ratchet->pF0, 0, arm_length * 0.5f);
    if (moby_count > 0) {
        for (i = 0; i < moby_count; i++) {
            M_003E8360 *m = ball_touched_mobys_003E8360[i];
            if (m->o_class == 0x191F || m->o_class == 0x1920) {
                camera_set_arm_sweep(self->idx, -1.0f, -1.0f, D_L01_001DF680_003E8360);
            }
            if (m->w98 != 0 && (!moby_damageable((char *)m) || m->o_class == 0xB6B)) {
                if (m->o_class != 0x477 && m->o_class != 0xB && m->o_class != 0x1AD6 && m->o_class != 0x1ADA &&
                    m->o_class != 0x1944 && m->o_class != 0x18DE && m->o_class != 0x1F89 && m->o_class != 0x1CAA &&
                    m->o_class != 0x109E && m->o_class != 0x109F) {
                    D_L01_002A41C0_003E8360[hidden_count++] = m;
                    m->w98 = 0;
                } else {
                    vec_sub_ab(&moby_offset, &m->pos, &point->pos);
                    vec_scale_003E8360(&v20, &view->v30, vec3_dot_003E8360(&view->v30, &moby_offset));
                    vec_sub_ab(&v30, &moby_offset, &v20);
                    vec_set_length_003E8360(&v30, &v30, 1.0f);
                    if (fabs_asm(1.5707964f - fast_asin_003E8360(vec3_dot_003E8360(&v30, arm) / (arm->f2C - sweep->f30))) < 0.43633232f) {
                        vec3_cross_003E8360(&v40, arm, &view->v30);
                        vec_set_length_003E8360(&v40, &v40, 1.0f);
                        if (vec3_dot_003E8360(&v40, &moby_offset) > 0.0f) {
                            vec_rotate_axis_003E8360(arm, arm, &view->v20, -0.017453292f);
                        } else {
                            vec_rotate_axis_003E8360(arm, arm, &view->v20, 0.017453292f);
                        }
                    }
                }
            }
        }
    }

    if (sweep->h4E == 0) {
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
    distance = arm->f2C;
    if (distance - sweep->f30 < 1.5f) {
        sweep->h34 = 0x683;
        sweep->f30 = distance - 1.5f;
    }
    if (camera->p54 != 0 && (camera->p54->h86 == 4 || camera->p54->h86 == 0x51)) {
        if (camera->w454 < 8) {
            sweep->h34 = 0x589;
        }
    }
    if (sweep->h3A != 0 || (!collided && ((sweep->h34 > 0 && sweep->h34 < 0x683) ||
                                 (ratchet->p134->f100 < 0.3f && ratchet->p134->f104 < 0.3f)))) {
        if (timer_tick_short_003E8360(&sweep->h34)) {
            sweep->h3A = 0;
        }
        if (sweep->h3A != 0) {
            if (timer_tick_short_003E8360(&sweep->h34)) {
                sweep->h3A = 0;
            }
        }
        sweep->f30 = cosine_ease(0.0f, sweep->f30, (f32)sweep->h34 / 1667.0f);
    } else {
        if (sweep->h34 >= 0x684) {
            timer_tick_short_003E8360(&sweep->h34);
        } else {
            sweep->h34 = 0x683;
        }
    }
    vec_set_length_003E8360(arm, arm, arm->f2C - sweep->f30);

    added_mask_bit = 0;
    vec_add_ab(&moby_offset, arm, &point->pos);
    if (!(camera_arm_coll_masks_003E8360[self->idx] & 0x20)) {
        camera_arm_coll_masks_003E8360[self->idx] |= 0x20;
        added_mask_bit = 1;
    }
    if (ratchet->w100 != 0x31 && challenge_current_index == -1 && sweep->h4E == 0 &&
        coll_line_003E8360(&point->pos, &moby_offset, camera_arm_coll_masks_003E8360[self->idx], ratchet->pF0, 0) &&
        !point_in_camera_collider(&coll_hit_point_l01_003E8360)) {
        if (++sweep->h4C >= 25) {
            camera_reset_follow(self->idx, 1);
        }
    } else {
        sweep->h4C = 0;
    }

    vec_sub_ba(&v30, &self->pos, &moby_offset);
    camera_distance = vec_length_003E8360(&v30);
    vec_sub_ab(&v20, &self->pos, &point->pos);
    vec_set_length_003E8360(&v20, &v20, 1.0f);
    if ((30.0f < camera_distance && camera->w454 >= 9) ||
        (!ratchet->b12B && (challenge_current_index == -1 || hero_back_item[0] != 3) && ratchet->w11C > 0 && vec3_dot_003E8360(&v20, &ratchet->v80) > 0.0f && camera_distance < 20.0f &&
         coll_line_003E8360(&self->pos, &moby_offset, camera_arm_coll_masks_003E8360[self->idx], ratchet->pF0, 0))) {
        camera_reset_follow(self->idx, 0);
    }
    if (added_mask_bit) {
        camera_arm_coll_masks_003E8360[self->idx] &= ~0x20;
    }
    for (j = 0; j < hidden_count; j++) {
        D_L01_002A41C0_003E8360[j]->w98 = D_L01_002A41C0_003E8360[j]->p24->w10;
    }
}
/* localdecomp:end func_L01_003E8360 */

/* localdecomp:start func_L01_003E8AD8 */
extern Entry_3E6C58 camera_transform[];
/* Gives up a level camera's hold on the player's follow camera. Returns 1 if this camera held
   it, 0 if another did, and -1 if the current camera is not the follow camera (class 0). */
s32 camera_follow_release(u8 *level_camera) {
    Entry_3E6C58 *cameras = camera_transform;
    u8 *follow = cameras[*(s32 *)(level_camera + 148)].p50;
    if (*(s16 *)(follow + 134)) {
        return -1;
    }
    follow = *(u8 **)(follow + 112);
    if (*(u8 **)(follow + 608) == level_camera) {
        *(s32 *)(follow + 608) = 0;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_003E8AD8 */

/* localdecomp:start func_L01_003E8B28 */
extern Entry_3E6C58 camera_transform[];
extern M_3E6CA8 *camera_instance_table;
/* Claims the player's follow camera for a level camera: succeeds if nobody holds it, if this
   camera already does, or if this camera's record has a higher priority byte than the holder's.
   Returns 1 on success, 0 if refused and -1 if the current camera is not the follow camera
   (class 0). */
s32 camera_follow_claim(u8 *level_camera) {
    Entry_3E6CA8 *cameras = ((Entry_3E6CA8 *)&camera_transform);
    u8 *camera_obj = cameras[*(s32 *)(level_camera + 148)].p50;
    u8 *follow;
    u8 *holder;
    if (*(s16 *)(camera_obj + 134)) {
        return -1;
    }
    follow = *(u8 **)(camera_obj + 112);
    holder = *(u8 **)(follow + 608);
    if (holder == 0) {
        *(u8 **)(follow + 608) = level_camera;
        return 1;
    }
    if (holder == level_camera) {
        return 1;
    }
    if (camera_instance_table[*(s16 *)(holder + 132)].p1C[28] < camera_instance_table[*(s16 *)(level_camera + 132)].p1C[28]) {
        *(u8 **)(follow + 608) = level_camera;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_003E8B28 */

/* localdecomp:start func_L01_003E8BD0 */
extern Entry_3E6C58 camera_transform[];
/* Sets the follow distance target and spring gain for this frame. With both set, the distance
   also becomes the approach's starting distance. Only acts while the follow camera is current. */
void camera_set_distance(s32 player, s32 both, f32 distance, f32 gain) {
    u8 *camera = ((u8 *)&camera_transform) + player * 1120;
    u8 *camera_obj = *(u8 **)(camera + 80);
    if (*(s16 *)(camera_obj + 134) == 0) {
        u8 *arm = *(u8 **)(camera_obj + 112) + 0x180;
        *(s16 *)(arm + 0x3C) = 1;
        *(f32 *)(arm + 0x48) = gain;
        *(f32 *)(arm + 0x40) = distance;
        if (both) {
            *(f32 *)(arm + 0x58) = distance;
        }
    }
}
/* localdecomp:end func_L01_003E8BD0 */

/* localdecomp:start func_L01_003E8C28 */
extern Entry_3E6C58 camera_transform[];
/* Sets the follow camera's height target and spring gain for this frame. Only acts while the
   follow camera is current. */
void camera_set_height(s32 player, f32 height, f32 gain) {
    u8 *camera = ((u8 *)&camera_transform) + player * 1120;
    u8 *camera_obj = *(u8 **)(camera + 80);
    if (*(s16 *)(camera_obj + 134) == 0) {
        u8 *arm = *(u8 **)(camera_obj + 112) + 0x180;
        *(s16 *)(arm + 0x3E) = 1;
        *(f32 *)(arm + 0x4C) = height;
        *(f32 *)(arm + 0x54) = gain;
    }
}
/* localdecomp:end func_L01_003E8C28 */

/* localdecomp:start func_L01_003E8C70 */
extern u8 camera_rest_cameras[];

/* Sets the look-height target and spring gain for this frame; with the flag set the value is
   added to the resting follow camera's look height. Only acts while the follow camera is
   current. */
void camera_set_look_height(s32 player, s32 relative, f32 height, f32 gain)
{
    u8 *camera = (u8 *)camera_transform + player * 0x460;
    u8 *camera_obj = *(u8 **)(camera + 0x50);

    if (*(s16 *)(camera_obj + 134) == 0) {
        u8 *follow = *(u8 **)(camera_obj + 112);
        u8 *point = follow + 0x60;

        *(s16 *)(point + 0xFA) = 1;
        *(f32 *)(point + 0xD8) = gain;
        if (relative) {
            u8 *rest_slot = (u8 *)camera_rest_cameras + player * 0xB0;
            u8 *rest_follow = *(u8 **)(rest_slot + 0x70);
            *(f32 *)(point + 0xD4) = *(f32 *)(rest_follow + 0x130) + height;
        } else {
            *(f32 *)(point + 0xD4) = height;
        }
    }
}
/* localdecomp:end func_L01_003E8C70 */

/* localdecomp:start func_L01_003E8CE0 */
extern Entry_3E6C58 camera_transform[];
/* Sets the follow camera's extra yaw target and its two spring constants, given in degrees and
   scaled by 0.0004. Only acts while the follow camera is current. */
void camera_set_extra_yaw(s32 player, f32 yaw, f32 gain_degrees, f32 damping_degrees) {
    u8 *camera = ((u8 *)&camera_transform) + player * 1120;
    u8 *camera_obj = *(u8 **)(camera + 80);
    if (*(s16 *)(camera_obj + 134) == 0) {
        u8 *follow = *(u8 **)(camera_obj + 112);
        u8 *lookup = follow + 32;

        *(f32 *)(lookup + 44) = yaw;
        *(f32 *)(lookup + 52) = gain_degrees * 0.0174532925f * 0.0004000000189f;
        *(f32 *)(lookup + 56) = damping_degrees * 0.0174532925f * 0.0004000000189f;
    }
}
/* localdecomp:end func_L01_003E8CE0 */

/* localdecomp:start func_L01_003E8D48 */
extern Entry_3E6C58 camera_transform[];
/* Sets the follow camera's tilt target (radians). Only acts while the follow camera is current. */
void camera_set_tilt(s32 player, f32 tilt) {
    u8 *camera = ((u8 *)&camera_transform) + player * 1120;
    u8 *camera_obj = *(u8 **)(camera + 80);
    if (*(s16 *)(camera_obj + 134) == 0) {
        u8 *follow = *(u8 **)(camera_obj + 112);
        *(f32 *)(follow + 0x204) = tilt;
    }
}
/* localdecomp:end func_L01_003E8D48 */

/* localdecomp:start func_L02_003C1360 */
extern u8 camera_transform_florana[];
/* Sets the far distance that the follow camera moves out to when the hero runs towards it. Only
   acts while the follow camera is current. */
void camera_set_approach_distance(s32 player, f32 distance) {
    u8 *camera = camera_transform_florana + player * 1120;
    u8 *camera_obj = *(u8 **)(camera + 80);

    if (*(s16 *)(camera_obj + 134) == 0) {
        *(f32 *)(*(u8 **)(camera_obj + 112) + 620) = distance;
    }
}
/* localdecomp:end func_L02_003C1360 */

/* localdecomp:start func_L01_003E8D80 */
extern Entry_3E6C58 camera_transform[];
/* Switches the follow camera's arm drag on or off (follow +0x10). Only acts while the follow
   camera is current. */
void camera_set_arm_drag(s32 player, s32 enabled) {
    u8 *camera = ((u8 *)&camera_transform) + player * 1120;
    u8 *camera_obj = *(u8 **)(camera + 80);
    if (*(s16 *)(camera_obj + 134) == 0) {
        *(s16 *)(*(u8 **)(camera_obj + 112) + 0x10) = enabled;
    }
}
/* localdecomp:end func_L01_003E8D80 */

/* localdecomp:start func_L01_003E8DB8 */
extern Entry_3E6C58 camera_transform[];
/* Sets the horizontal look-point spring gain and damping; a zero leaves that value unchanged.
   Only acts while the follow camera is current. */
void camera_look_springs_h(s32 player, f32 gain, f32 damping) {
    u8 *camera = ((u8 *)&camera_transform) + player * 1120;
    u8 *camera_obj = *(u8 **)(camera + 80);
    u8 *point;
    if (*(s16 *)(camera_obj + 134) != 0) {
        return;
    }
    point = *(u8 **)(camera_obj + 112) + 0x60;
    if (gain != 0.0f) {
        *(f32 *)(point + 0xFC) = gain;
    }
    if (damping != 0.0f) {
        *(f32 *)(point + 0x100) = damping;
    }
}
/* localdecomp:end func_L01_003E8DB8 */

/* localdecomp:start func_L01_003E8E10 */
/* Sets the vertical look-point spring gain and damping; a zero leaves that value unchanged. Only
   acts while the follow camera is current. */
void camera_look_springs_v(s32 player, f32 gain, f32 damping) {
    Entry_3E6C58 *camera = &camera_transform[player];
    u8 *camera_obj = camera->p50;
    u8 *point;

    if (*(s16 *)(camera_obj + 0x86) == 0) {
        point = *(u8 **)(camera_obj + 0x70) + 0x60;
        if (gain != 0.0f) {
            *(f32 *)(point + 0x104) = gain;
        }
        if (damping != 0.0f) {
            *(f32 *)(point + 0x108) = damping;
        }
    }
}
/* localdecomp:end func_L01_003E8E10 */


/* localdecomp:start func_L01_003E8E70 */
extern Entry_3E6C58 camera_transform[];
/* Stops the follow camera from backing away this frame when the hero runs towards it. Only acts
   while the follow camera is current. */
void camera_no_push_back(s32 player) {
    u8 *camera = ((u8 *)&camera_transform) + player * 1120;
    u8 *camera_obj = *(u8 **)(camera + 80);
    if (*(s16 *)(camera_obj + 134) == 0) {
        *(s16 *)(*(u8 **)(camera_obj + 112) + 0x266) = 1;
    }
}
/* localdecomp:end func_L01_003E8E70 */

/* localdecomp:start func_L01_003E8EA8 */
extern Entry_3E6C58 camera_transform[];
/* Turns on the aim blend for this frame. Only acts while the follow camera is current. */
void camera_look_blend_on(s32 player) {
    u8 *camera = ((u8 *)&camera_transform) + player * 1120;
    u8 *camera_obj = *(u8 **)(camera + 80);
    if (*(s16 *)(camera_obj + 134) == 0) {
        *(u8 *)(*(u8 **)(camera_obj + 112) + 0x159) = 1;
    }
}
/* localdecomp:end func_L01_003E8EA8 */

/* localdecomp:start func_L01_003E8EE8 */
extern Entry_3E6C58 camera_transform[];
/* Sets the collision mask used by the follow camera's arm checks. Only acts while the follow
   camera is current. */
void camera_set_collision_mask(s32 player, s32 mask) {
    u8 *camera = ((u8 *)&camera_transform) + player * 1120;
    u8 *camera_obj = *(u8 **)(camera + 80);
    if (*(s16 *)(camera_obj + 134) == 0) {
        *(s32 *)(*(u8 **)(camera_obj + 112) + 0x258) = mask;
    }
}
/* localdecomp:end func_L01_003E8EE8 */

/* localdecomp:start func_L01_003E8F20 */
/* Sets the arm sweep's radius scale (x), step count (y) and radius growth per step (z); -1
   leaves a value unchanged. Only acts while the follow camera is current. */
void camera_set_arm_sweep(s32 player, f32 radius_scale, f32 steps, f32 radius_growth) {
    Entry_3E6C58 *camera = (Entry_3E6C58 *)((u8 *)camera_transform + player * 1120);
    Q_003E8F20 *camera_obj = (Q_003E8F20 *)camera->p50;
    u8 *sweep;

    if (camera_obj->h86 != 0) {
        return;
    }
    sweep = camera_obj->x70 + 0x210;
    if (radius_scale != -1.0f) {
        *(f32 *)(sweep + 0x3C) = radius_scale;
    }
    if (steps != -1.0f) {
        *(f32 *)(sweep + 0x40) = steps;
    }
    if (radius_growth != -1.0f) {
        *(f32 *)(sweep + 0x44) = radius_growth;
    }
}
/* localdecomp:end func_L01_003E8F20 */

/* localdecomp:start func_L01_003E8F90 */
extern Entry_3E6C58 camera_transform[];
/* Locks right-stick axes for this frame (bit 0 is x, bit 1 is y); -1 locks both. Only acts while
   the follow camera is current. */
void camera_lock_stick(s32 player, s32 axes) {
    u8 *camera = ((u8 *)&camera_transform) + player * 1120;
    u8 *camera_obj = *(u8 **)(camera + 80);
    if (*(s16 *)(camera_obj + 134) == 0) {
        u8 *stick = *(u8 **)(camera_obj + 112) + 0x1E0;
        if (axes == -1) {
            *(u32 *)(stick + 0x10) |= 3;
        } else {
            *(u32 *)(stick + 0x10) |= axes;
        }
    }
}
/* localdecomp:end func_L01_003E8F90 */

/* localdecomp:start func_L01_003E8FE8 */
#include "vu0.h"
typedef struct { u8 pad[0x20]; f32 up[4]; u8 pad2[1120 - 0x30]; } CameraViewBlock;
extern CameraViewBlock camera_view_blocks_3E8FE8[];
extern f32 vec3_dot(f32 *, f32 *);
extern void vec_scale(f32 *, f32 *, f32);
extern f32 vec_length(f32 *);
extern void vec3_cross(f32 *, f32 *, f32 *);
extern f32 fast_asin(f32);
extern f32 angle_sub(f32, f32);
extern f32 scalar_cubic(f32, f32, f32, f32, f32);
/* Steers the follow camera towards sitting behind a direction: measures the horizontal angle
   left between the arm and that direction and writes a virtual right-stick x that eases the
   camera round. Returns the angle; does not steer if limit is non-zero and the angle exceeds it. */
f32 camera_steer_to(u8 *camera_obj, f32 *direction, f32 limit) {
    f32 vertical_part[4] __attribute__((aligned(16)));
    f32 flat_direction[4] __attribute__((aligned(16)));
    f32 flat_arm[4] __attribute__((aligned(16)));
    f32 c[4] __attribute__((aligned(16)));
    u8 *follow = *(u8 **)(camera_obj + 0x70);
    u8 *arm = follow + 0x180;
    u8 *stick = follow + 0x1E0;
    CameraViewBlock *view = &camera_view_blocks_3E8FE8[*(s32 *)(camera_obj + 0x94)];
    f32 *up;
    f32 dot, length_product, len_b, angle, sign, amount;
    f32 turn = 0.0f;
    up = view->up;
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
    *(f32 *)(stick + 0x1C) = amount * sign;
    return turn;
}
/* localdecomp:end func_L01_003E8FE8 */

/* localdecomp:start func_L01_003E9218 */
#include "vu0.h"
extern void camera_steer_to_003E9218(u8 *, vu0_v4 *);
/* Steers the follow camera to look towards a world position: passes the offset from the follow
   point to camera_steer_to. The turn limit is passed through in a float register. */
void camera_steer_to_point(u8 *camera_obj, vu0_v4 *position) {
    vu0_v4 direction;
    vec_sub_ab(&direction, position, *(u8 **)(camera_obj + 0x70) + 0x60);
    camera_steer_to_003E9218(camera_obj, &direction);
}
/* localdecomp:end func_L01_003E9218 */

/* localdecomp:start func_L01_003E9250 */
extern Entry_3E6C58 camera_transform[];
extern void camera_steer_to_003E9250(u8 *a0, f32 f12);
/* Sets the camera's turn speed and steers it towards a direction. The direction vector arrives
   in the second argument register and is passed straight on; b is the turn limit. Does nothing
   if the speed is zero. */
void camera_steer_at(s32 player, f32 turn_speed, f32 limit) {
    u8 *camera = ((u8 *)&camera_transform) + player * 1120; u8 *camera_obj = *(u8 **)(camera + 80);
    if (*(s16 *)(camera_obj + 134) == 0 && turn_speed != 0.0f) {
        *(f32 *)(*(u8 **)(camera_obj + 112) + 500) = turn_speed;
        camera_steer_to_003E9250(camera_obj, limit);
    }
}
/* localdecomp:end func_L01_003E9250 */

/* localdecomp:start func_L01_003E92B0 */
extern Entry_3E6C58 camera_transform[];
extern void camera_steer_to_point_003E92B0(u8 *, f32);
/* Sets the camera's turn speed and steers it towards a world position, which arrives in the
   second argument register and is passed straight on. */
void camera_lock_on_turn(s32 player, f32 turn_speed, f32 limit) {
    u8 *camera_obj = (((S_003E7430 *)&camera_transform) + player)->p;
    if (*(s16 *)(camera_obj + 134) == 0) {
        *(f32 *)(*(u8 **)(camera_obj + 112) + 500) = turn_speed;
        camera_steer_to_point_003E92B0(camera_obj, limit);
    }
}
/* localdecomp:end func_L01_003E92B0 */

/* localdecomp:start func_L01_003E92F8 */
extern u8 camera_hero_copies[];
extern f32 camera_stick_turn_speeds[2];
extern CameraOptionRow camera_invert_h_options[];
extern s32 camera_invert_v_options[][8];
extern u8 camera_setting[];
extern s32 play_time_ticks;
extern s32 level_current;
extern Counter_003E92F8 usage_records;
__asm__(".extern D_L01_001DF674, 4");
__asm__(".extern D_L01_001DF678, 4");
extern s32 camera_stick_held_frames;
extern s32 camera_stick_use_counted;

/* Reads the camera's right-stick input into x and y, applying the stick locks, the invert
   options and the virtual stick. The first time x has been held for more than 12 frames it also
   updates a set of statistics. */
void camera_stick_input(u8 *camera_obj, f32 *x, f32 *y)
{
    Input_003E92F8 *stick = (Input_003E92F8 *)(*(u8 **)(camera_obj + 0x70) + 0x1E0);
    Ent_003E92F8 *ratchet = (Ent_003E92F8 *)(camera_hero_copies + *(s32 *)(camera_obj + 0x94) * 0x460);
    Counter_003E92F8 *stats;
    u32 time;
    s32 held_frames;
    s32 k = 0;

    if (stick->flags & 1) {
        *x = 0.0f;
    } else {
        *x = ratchet->p134[0x100 / 4];
        if (camera_invert_h_options[camera_setting[0]].v == 0)
            *x = -*x;
    }
    if (*x == 0.0f) {
        camera_stick_held_frames = 0;
        camera_stick_use_counted = 0;
        if (stick->f1C != 0.0f)
            *x = stick->f1C;
    } else {
        held_frames = camera_stick_held_frames + 1;
        stick->f14 = camera_stick_turn_speeds[*(s32 *)(camera_obj + 0x94)];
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
        *y = stick->f24 / 0.6981317f;
    } else {
        f32 v = ratchet->p134[0x104 / 4];
        *y = -v;
        if (camera_invert_v_options[camera_setting[0]][k] == 0)
            *y = v;
        if (*y == 0.0f)
            *y = stick->f24 / 0.6981317f;
    }
}
/* localdecomp:end func_L01_003E92F8 */

/* localdecomp:start func_L01_003E9500 */
/* fabs is the game's fabs_asm (include/vu0.h) at every site of this file. */
#include "vu0.h"
extern u8 camera_view_blocks[];
extern f32 camera_elevation_step_limits[2];
extern s32 D_001D52F4;
extern f32 camera_spring(f32 *, f32, f32, f32, f32, f32);
extern void vec_rotate_axis(f32 *, f32 *, f32 *, f32);
extern f32 vec3_dot(f32 *, f32 *);
extern f32 vec_length(f32 *);
extern void vec3_cross(f32 *, f32 *, f32 *);
extern void vec_set_length(f32 *, f32 *, f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);

/* Applies the stick to the desired arm: smooths the input, turns the arm about the up axis and
   moves its elevation towards the angle the y axis asks for, at a limited rate. It stops raising
   the arm after a ceiling contact. */
void camera_manual_input(u8 *camera_obj, f32 stick_x, f32 b)
{
    f32 tilt_axis[4];
    u8 *follow;
    u8 *arm;
    u8 *stick;
    u8 *view;
    f32 *up;
    f32 none;
    f32 accel_limit;
    f32 target_elevation;
    f32 x;
    f32 old_y;

    none = 0.0f;
    follow = *(u8 **)(camera_obj + 112);
    stick = follow + 480;
    arm = follow + 384;
    view = camera_view_blocks + *(s32 *)(camera_obj + 148) * 1120;
    x = *(f32 *)(stick + 20);
    *(f32 *)(follow + 480) = camera_spring((f32 *)(follow + 484), *(f32 *)(follow + 480), stick_x, 2.0f, 4.0f, none);
    x = x * *(f32 *)(follow + 480);
    *(f32 *)(arm + 52) = x;
    if (b < -0.3f) {
        b = (b + 0.3f) * 1.4285715f;
    } else if (0.3f < b) {
        b = (b - 0.3f) * 1.4285715f;
    } else {
        b = none;
    }
    if (b == 0.0f || (old_y = *(f32 *)(stick + 8), fabs_asm(b) < fabs_asm(old_y) && ((0.0f < b && 0.0f < old_y) || (b < 0.0f && old_y < 0.0f)))) {
        accel_limit = 0.01f;
    } else {
        accel_limit = 0.02f;
    }
    *(f32 *)(stick + 8) = camera_spring((f32 *)(stick + 12), *(f32 *)(stick + 8), b, 2.0f, 4.0f, accel_limit);
    target_elevation = *(f32 *)(stick + 8) * 0.6981317f;
    if (stick_x == 0.0f) {
        vec_rotate_axis((f32 *)arm, (f32 *)arm, (f32 *)(view + 32), *(f32 *)(stick + 32));
        up = (f32 *)(view + 32);
    } else {
        up = (f32 *)(view + 32);
        vec_rotate_axis((f32 *)arm, (f32 *)arm, up, *(f32 *)(arm + 52));
    }
    /* From here b and x give the arm's vertical part and length, then its elevation angle. */
    b = vec3_dot((f32 *)arm, up);
    x = vec_length((f32 *)arm);
    vec3_cross(tilt_axis, up, (f32 *)arm);
    vec_set_length(tilt_axis, tilt_axis, 1.0f);
    x = fast_atan2(x, b);
    if (fabs_asm(x) < fabs_asm(target_elevation) && accel_limit == 0.01f) {
        *(f32 *)(stick + 8) = x / 0.6981317f;
    }
    if (x < target_elevation) {
        if (target_elevation < angle_add(x, camera_elevation_step_limits[D_001D52F4])) {
            *(f32 *)(arm + 56) = angle_sub(target_elevation, x);
        } else {
            *(f32 *)(arm + 56) = camera_elevation_step_limits[D_001D52F4];
        }
    } else if (target_elevation < x) {
        if (*(s16 *)(*(u8 **)(camera_obj + 112) + 584) < 0) {
            *(f32 *)(arm + 56) = 0.0f;
        } else if (angle_add(x, -camera_elevation_step_limits[D_001D52F4]) < target_elevation) {
            *(f32 *)(arm + 56) = angle_sub(target_elevation, x);
        } else {
            *(f32 *)(arm + 56) = -camera_elevation_step_limits[D_001D52F4];
        }
    } else {
        *(f32 *)(arm + 56) = 0.0f;
    }
    if (target_elevation < 0.0f) {
        *(s16 *)(*(u8 **)(camera_obj + 112) + 34) = 1;
    }
    vec_rotate_axis((f32 *)arm, (f32 *)arm, tilt_axis, *(f32 *)(arm + 56));
}
/* localdecomp:end func_L01_003E9500 */

/* localdecomp:start func_L01_003E9908 */
#include "vu0.h"
extern f32 camera_arm_drag_blends[] __attribute__((section(".sdata")));
/* While arm drag is on, pulls the desired arm towards the offset from the pivot to the camera's
   last position, then clamps its length between the follow distance less the pull-in and the
   follow distance. */
void camera_arm_drag(u8 *camera_obj) {
    extern void vec3_lerp(f32 *, f32 *, f32 *, f32);
    extern f32 vec_length(f32 *);
    extern void vec_set_length(f32 *, f32 *, f32);
    vu0_v4 last_offset;
    u8 *follow = *(u8 **)(camera_obj + 0x70);
    u8 *sweep = follow + 0x210;
    f32 *arm = (f32 *)(follow + 0x180);
    f32 length;
    if (*(s16 *)(follow + 0x10) > 0) {
        vec_sub_ba(&last_offset, follow, follow + 0xB0);
        vec3_lerp(arm, arm, (f32 *)&last_offset, camera_arm_drag_blends[*(s32 *)(camera_obj + 0x94)]);
        length = vec_length(arm);
        if (arm[0x2C/4] < length) {
            length = arm[0x2C/4];
            vec_set_length(arm, arm, length);
        } else if (length < arm[0x2C/4] - *(f32 *)(sweep + 0x30)) {
            length = arm[0x2C/4] - *(f32 *)(sweep + 0x30);
            vec_set_length(arm, arm, length);
        }
        *(f32 *)(sweep + 0x30) = arm[0x2C/4] - length;
    }
}
/* localdecomp:end func_L01_003E9908 */

/* localdecomp:start func_L01_003E99E8 */
#include "vu0.h"
/* One player's 0x460-byte slot of `camera_transform`: +0x60 is the view, +0x26C the pitch flag. */
typedef struct { u8 pad[0x26C]; s32 x26C; u8 pad2[0x460 - 0x270]; } Player_003E99E8;

/* Final placement of follow camera CAM's basis for the frame. rac2's twin is func_L00_00425560
   (OpenRAC/rac2-decomp, src/levels/shared/L00_004224D0-follow-g8.c); this is that C with rac3's
   addresses. In target mode 0xB it looks along the hero; otherwise it builds the forward row
   from the target-to-eye direction with the view axis at +0x20 projected off, eases the orbit
   and eye heights, pitches by the smoothed look angle clamped to +-70 degrees, blends out the
   start-up timer and re-orthogonalises the right and up rows. */
void camera_orient(u8 *cam)
{
    extern f32 camera_angle_spring(f32 *, f32, f32, f32, f32, f32);
    extern void vec3_lerp(f32 *, f32 *, f32 *, f32);
    u8 *view, *follow, *point, *lookup, *follow_block, *arm, *right, *up, *w;
    f32 g, r0, g2, d, r, pitch, slope_pitch, x, eased_pitch, arm_height, arm_length;
    vu0_v4 v0, v1, v2, v3, v4;

    view = camera_view_blocks + *(s32 *)(cam + 0x94) * 0x460;
    follow = *(u8 **)(cam + 0x70);
    point = follow + 0x60;
    lookup = follow + 0x20;
    if (point[0xE4] == 0xB) {
        vec_sub_ba(cam, camera_view_blocks + 0x150 + *(s32 *)(cam + 0x94) * 0x460, cam + 0x30);
        right = cam + 0x10;
        vec_set_length((f32 *)cam, (f32 *)cam, 1.0f);
        up = cam + 0x20;
        timer_tick_short(lookup);
    } else {
        g = vec3_dot((f32 *)(follow + 0xA0), (f32 *)(view + 0x20));
        vec_scale((f32 *)&v0, (f32 *)(view + 0x20), g);
        vec_sub_ba(&v1, follow + 0xA0, &v0);
        follow_block = *(u8 **)(cam + 0x70);
        arm = follow_block + 0x180;
        g = vec3_dot((f32 *)(cam + 0x30), (f32 *)(view + 0x20));
        vec_scale((f32 *)&v0, (f32 *)(view + 0x20), g);
        vec_sub_ba(&v2, cam + 0x30, &v0);
        vec_sub_ab(&v3, &v1, &v2);
        if (*(f32 *)(lookup + 0x28) != 0.0f) {
            vec_rotate_axis((f32 *)&v3, (f32 *)&v3, (f32 *)(view + 0x20), *(f32 *)(lookup + 0x28));
        }
        r0 = vec_length((f32 *)&v3);
        if (0.05f <= r0) {
            vec_scale((f32 *)cam, (f32 *)&v3, 1.0f / r0);
        } else {
            g = vec3_dot((f32 *)cam, (f32 *)(view + 0x20));
            vec_scale((f32 *)&v4, (f32 *)(view + 0x20), g);
            vec_sub_ab(cam, cam, &v4);
        }
        w = cam + 0x10;
        vec3_cross((f32 *)w, (f32 *)cam, (f32 *)(view + 0x20));
        vec_set_length((f32 *)w, (f32 *)w, 1.0f);
        right = w;
        slope_pitch = 0.0f;
        *(f32 *)(lookup + 8) = camera_spring((f32 *)(lookup + 0x10), *(f32 *)(lookup + 8), *(f32 *)(arm + 0x30), 0.004f, 0.2f, 0.0f);
        up = cam + 0x20;
        g2 = camera_spring((f32 *)(lookup + 0xC), *(f32 *)(lookup + 4), *(f32 *)(point + 0xD0), 0.004f, 0.2f, 0.0f);
        d = *(f32 *)(lookup + 8) - g2;
        *(f32 *)(lookup + 4) = g2;
        vec_scale((f32 *)&v0, (f32 *)(view + 0x20), -vec3_dot((f32 *)(arm + 0x10), (f32 *)(view + 0x20)));
        vec_sub_ba(&v0, &v0, &v3);
        w = (u8 *)&v4;
        vec_sub_ba(w, cam + 0x30, &v0);
        vec_scale((f32 *)&v0, (f32 *)(view + 0x20), -d);
        vec_sub_ba(w, w, &v0);
        vec_sub_ba(&v3, w, cam + 0x30);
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
            if (((Player_003E99E8 *)camera_transform)[*(s32 *)(cam + 0x94)].x26C != 0) {
                x = fast_atan2(arm_length, arm_height) / 0.6981317f;
                if (x < -0.1f) {
                    x = -x;
                    if (0.5f < x) {
                        x = 1.0f - x;
                    }
                    x = x + x;
                    slope_pitch += x * 0.2617994f;
                }
            }
            eased_pitch = camera_angle_spring((f32 *)(lookup + 0x18), *(f32 *)(lookup + 0x14), slope_pitch, *(f32 *)(lookup + 0x1C), *(f32 *)(lookup + 0x20), 0.0f);
            *(f32 *)(lookup + 0x14) = eased_pitch;
            pitch = angle_sub(pitch, eased_pitch);
            if (1.2217305f < pitch) {
                pitch = 1.2217305f;
            } else if (pitch < -1.2217305f) {
                pitch = -1.2217305f;
            }
            vec_rotate_axis((f32 *)cam, (f32 *)cam, (f32 *)right, pitch);
            vec_set_length((f32 *)cam, (f32 *)cam, 1.0f);
        }
    }
    if (*(s16 *)lookup != 0) {
        timer_tick_short(lookup);
        vec3_lerp((f32 *)cam, (f32 *)cam, (f32 *)(cam + 0x40), (f32)*(s16 *)lookup * *(f32 *)(lookup + 0x24));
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
} Camera_003E9F40;
extern Entry_3E6C58 camera_transform[];
extern f32 vec3_dot(f32 *, f32 *); /* the dot product */
extern void camera_set_distance(s32, s32, f32, f32);

/* camera_approach_distance: the hero moving against the camera's facing (dot < -0.3):
   distance target up to 6.0 by speed (full at 0.07 u/frame), and a stiffer arm spring. */
void camera_approach_distance(u8 *camera_obj, f32 *gain, f32 *damping) {
    u8 *follow = *(u8 **)(camera_obj + 0x70);
    u8 *approach = follow + 0x260;
    u8 *springs = follow + 0x180;
    s32 player = *(s32 *)(camera_obj + 0x94);
    u8 *motion = ((Camera_003E9F40 *)camera_transform)[player].motion;
    u8 *ratchet = ((Camera_003E9F40 *)camera_transform)[player].ratchet;
    f32 share;
    f32 far;
    f32 distance;

    if (*(s16 *)(approach + 6) == 0) {
        if ((*(s16 *)(approach + 4) != 0 && *(f32 *)(motion + 0xA4) == 0.0f &&
             vec3_dot((f32 *)(*(u8 **)(ratchet + 0xF0) + 0xC0), (f32 *)camera_obj) <= -0.3f) ||
            (fabs_asm(*(f32 *)(motion + 0xA4)) > 0.0001f &&
             vec3_dot((f32 *)(motion + 0x80), (f32 *)camera_obj) <= -0.3f)) {
            *(s16 *)(approach + 4) = 100;
            /* full at 0.07 u a frame */
            share = *(f32 *)(motion + 0xA4) * 14.2857f;
            if (share > 1.0f) {
                share = 1.0f;
            }
            far = 4.0f;
            if (ratchet[0x12B] != 1) {
                far = *(f32 *)(approach + 0xC);
            }
            distance = *(f32 *)(springs + 0x58) + (far - *(f32 *)(springs + 0x58)) * share;
            if (distance > *(f32 *)(approach + 8)) {
                *(f32 *)(approach + 8) = distance;
            }
            camera_set_distance(*(s32 *)(camera_obj + 0x94), 0, *(f32 *)(approach + 8), 0.003f);
            *gain = share * 0.02f + 0.02f;
            *damping = share * 0.100000009f + 0.2f;
            return;
        }
    }
    if (*(s16 *)(approach + 4) != 0) {
        *(s16 *)(approach + 4) = 0;
        *(f32 *)(approach + 8) = *(f32 *)(springs + 0x58);
    }
    if (*(s32 *)(ratchet + 0x100) == 0x89) {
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
typedef int Q_003EA190 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003EA190;
typedef struct {
    u8 pad0[0x460];
} Ent_003EA190;

extern Ent_003EA190 camera_view_blocks_003EA190[];
extern V4_003EA190 coll_resolved_position_003EA190;
extern f32 vec_length_003EA190(void *);
extern f32 vec3_dot_003EA190(void *, void *);
extern void vec_scale_003EA190(void *, void *, f32);
extern void vec3_cross_003EA190(void *, void *, void *);
extern void vec_rotate_axis_003EA190(void *, void *, void *, f32);
extern void vec_set_length_003EA190(void *, void *, f32);
extern f32 fast_asin_003EA190(f32);
extern void camera_approach_distance(u8 *, f32 *, f32 *);
extern f32 camera_spring_003EA190(f32, f32 *, f32, f32, f32, f32);
extern f32 camera_angle_spring(f32 *, f32, f32, f32, f32, f32);
extern s32 coll_sphere_push(void *, s32, u8 *, f32);

/* Places the camera for this frame: springs the actual arm's length, elevation and heading
   towards the desired arm, sets the camera position to the pivot plus that arm, and pushes it
   out of geometry, shifting the follow anchors by the same correction. */
void camera_place(u8 *camera_obj)
{
    V4_003EA190 v0;
    V4_003EA190 desired_flat;
    V4_003EA190 v20;
    V4_003EA190 actual_flat;
    V4_003EA190 v40;
    V4_003EA190 v50;
    V4_003EA190 v60;
    V4_003EA190 v70;
    V4_003EA190 unpushed_position;
    V4_003EA190 correction;
    f32 distance_gain;
    f32 distance_damping;
    u8 *view = (u8 *)&camera_view_blocks_003EA190[*(s32 *)(camera_obj + 0x94)];
    u8 *st = (u8 *)camera_view_blocks_003EA190 + 0xF0 + *(s32 *)(camera_obj + 0x94) * 0x460;
    u8 *follow = *(u8 **)(camera_obj + 0x70);
    u8 *arm;
    u8 *point;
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

    arm = follow + 0x180;
    {
        Q_003EA190 qt, qd;
        __asm__("lqc2 %0, %1" : "=j"(qt) : "m"(*(V4_003EA190 *)(follow + 0xB0)));
        __asm__("lqc2 %0, %1" : "=j"(qd) : "m"(*(V4_003EA190 *)(follow + 0x180)));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qt) : "0"(qt), "j"(qd));
        __asm__("sqc2 %1, %0" : "=m"(*(V4_003EA190 *)(follow + 0x0)) : "j"(qt));
    }
    point = follow + 0x60;
    desired_length = vec_length_003EA190(arm);
    actual_length = vec_length_003EA190(follow + 0x190);
    camera_approach_distance(camera_obj, &distance_gain, &distance_damping);
    actual_length = camera_spring_003EA190(actual_length, (f32 *)(follow + 0x1A8), desired_length, distance_gain, distance_damping, 0.0f);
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
    actual_rise = vec3_dot_003EA190(arm + 0x10, (view + 0x20));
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
    elevation = camera_angle_spring((f32 *)(arm + 0x24), elevation, desired_elevation, 0.015f, 0.2f, zero);
    vec_scale_003EA190(&v0, (view + 0x20), desired_rise);
    vec_sub_ba(&desired_flat, arm, &v0);
    vec_scale_003EA190(&v20, (view + 0x20), actual_rise);
    vec_sub_ba(&actual_flat, arm + 0x10, &v20);
    dd = vec3_dot_003EA190(&desired_flat, &actual_flat);
    ll = vec_length_003EA190(&desired_flat) * vec_length_003EA190(&actual_flat);
    if (ll < 0.0001f) {
        yaw_error = zero;
    } else {
        yaw_error = 1.5707964f - fast_asin_003EA190(dd / ll);
    }
    yaw_step = camera_angle_spring((f32 *)(arm + 0x20), 0.0f, yaw_error, 0.015f, 0.2f, 0.0f);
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
    vec_set_length_003EA190(arm + 0x10, &v50, actual_length);
    vec_scale_003EA190(&v60, (view + 0x20), *(f32 *)(arm + 0x30));
    vec_add_ba(&v70, &v60, point + 0x60);
    vec_add_ba(camera_obj + 0x30, &v70, arm + 0x10);
    unpushed_position = *(V4_003EA190 *)(camera_obj + 0x30);
    for (i = 0; i < 3; i++) {
        if (coll_sphere_push(camera_obj + 0x30, 0x36, 0, 0.25f)) {
            *(V4_003EA190 *)(camera_obj + 0x30) = coll_resolved_position_003EA190;
            collided = 1;
        } else {
            break;
        }
    }
    if (collided) {
        vec_sub_ba(&correction, camera_obj + 0x30, &unpushed_position);
        {
            Q_003EA190 qt, qd;
            __asm__("lqc2 %0, %1" : "=j"(qt) : "m"(*(V4_003EA190 *)(point + 0x0)));
            __asm__("lqc2 %0, %1" : "=j"(qd) : "m"(correction));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(qt) : "0"(qt), "j"(qd));
            __asm__("sqc2 %1, %0" : "=m"(*(V4_003EA190 *)(point + 0x0)) : "j"(qt));
        }
        vec_add_ba(point + 0x60, point + 0x60, &correction);
        {
            Q_003EA190 qt, qd;
            __asm__("lqc2 %0, %1" : "=j"(qt) : "m"(*(V4_003EA190 *)(point + 0xB0)));
            __asm__("lqc2 %0, %1" : "=j"(qd) : "m"(correction));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(qt) : "0"(qt), "j"(qd));
            __asm__("sqc2 %1, %0" : "=m"(*(V4_003EA190 *)(point + 0xB0)) : "j"(qt));
        }
        vec_add_ab(point + 0x30, point + 0x30, &correction);
    }
}
/* localdecomp:end func_L01_003EA190 */

/* localdecomp:start func_L01_003EA648 */
extern void camera_arm_drag(u8 *);
extern void camera_stick_input(u8 *, f32 *, f32 *);
extern void camera_manual_input(u8 *, f32, f32);
extern void func_L01_003E8360(u8 *);
extern void camera_place(u8 *);
extern void camera_orient(u8 *);

/* Runs the follow camera's arm for one frame: drag, stick input, obstacles, placement and
   orientation. */
void camera_follow_arm_update(u8 *camera_obj) {
    f32 stick_input[2];

    camera_arm_drag(camera_obj);
    camera_stick_input(camera_obj, &stick_input[0], &stick_input[1]);
    camera_manual_input(camera_obj, stick_input[0], stick_input[1]);
    func_L01_003E8360(camera_obj);
    camera_place(camera_obj);
    camera_orient(camera_obj);
}
/* localdecomp:end func_L01_003EA648 */

/* localdecomp:start func_L01_003EA6A8 */
extern Entry_3E6C58 camera_transform[];


/* Returns -1 if the hero is requesting camera class 4 or 81, else 0. */
s32 camera_follow_check(u8 *camera_obj) {
    Unk003E8810 *camera = &((Unk003E8810 *)&camera_transform)[*(s32 *)(camera_obj + 148)];
    switch (camera->v) {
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
} FollowCameraObject;

typedef struct {
    u8 pad0[0x1C0];
    vu0_v4 hero_carry;
    u8 pad1D0[0x410 - 0x1D0];
    vu0_v4 unk410;
    u8 pad420[0x460 - 0x420];
} Cam_003EA6E8;

typedef struct {
    u8 pad0[0xA4];
    u8 unkA4[1];
} G_003EA6E8;

extern G_003EA6E8 display_is_50hz;
extern s32 camera_speed_options[][8];
extern f32 D_001D5FF0_003EA6E8[] __attribute__((section(".sdata")));
extern Cam_003EA6E8 camera_transform_003EA6E8[];
extern s32 level_custom_gravity_003EA6E8;
__asm__(".extern D_L01_001D673C_003EA6E8, 16");
extern s32 camera_up_tilt_hold_frames;
__asm__(".extern D_L01_001DF658_003EA6E8, 4");
extern f32 D_L01_001DF65C_003EA6E8;
__asm__(".extern D_L01_001DF65C_003EA6E8, 4");
extern f32 D_L01_001DF6C4_003EA6E8;
__asm__(".extern D_L01_001DF6C4_003EA6E8, 4");

extern void matrix_rotation_to_quaternion(void *, FollowCameraObject *);
extern f32 angle_add(f32, f32);
extern void camera_platform_ride(FollowCameraObject *, void *);
extern void camera_follow_params_003EA6E8(FollowCameraObject *);
extern void camera_follow_motion_003EA6E8(FollowCameraObject *);
extern void camera_follow_arm_update_003EA6E8(FollowCameraObject *);
extern void camera_end_of_frame_003EA6E8(FollowCameraObject *);
extern void quat_nlerp_shortest(void *, void *, void *, f32);
extern void mat4_from_quat_frontbin(void *, void *);
extern void copy_matrix_rows3(FollowCameraObject *, void *);

/* The follow camera's per-frame update: sets stick speed from the options, applies the platform
   carry (limiting how fast its height changes), then runs the parameter, motion, arm and
   end-of-frame steps. While a blend count remains it interpolates the orientation from the
   previous one. */
void camera_follow_update(FollowCameraObject *camera_obj)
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
        ((f32)camera_speed_options[display_is_50hz.unkA4[0]][0] / 100.0f) * 0.0567232035f + 0.021816615f;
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
    vec_add_ab(&carry, &carry_move, &camera_transform_003EA6E8[camera_obj->player].unk410);
    carry_angle = camera_transform_003EA6E8[camera_obj->player].hero_carry.w;
    if (level_custom_gravity_003EA6E8 != 0) {
        carry_angle = 0.0f;
    }
    carry.w = angle_add(carry_angle, camera_transform_003EA6E8[camera_obj->player].unk410.w);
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
typedef int Q_003EA9C8 __attribute__((mode(TI)));
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) V_003EA9C8;
typedef struct { u8 pad[0x54]; f32 *up; u8 rest[0x460-0x58]; } Entry_003EA9C8;
extern u8 camera_hero_copies[];
extern Entry_3E6C58 camera_transform[];
/* Puts a camera at the hero's eye: above the hero along his up axis (1.6 units, or 3.75 and 0.75
   in modes 2 and 1), keeping the previous camera's facing levelled to that axis. */
void camera_place_at_eyes(CameraObject *camera_obj) {
    extern void vec_set_length(f32 *,f32 *,f32);
    extern void vec3_cross(f32 *,f32 *,f32 *);
    extern void vec_scale(f32 *,f32 *,f32);
    Q_003EA9C8 hero_up, eye_offset;
    f32 *previous_forward;
    u8 *ratchet = camera_hero_copies + camera_obj->f94 * 0x460;
    vec_set_length((f32 *)&hero_up,(f32 *)(*(u8 **)(ratchet+0xF0)+0xE0),1.0f);
    if(ratchet[0x12B]==2) {
        vec_scale((f32 *)&eye_offset,(f32 *)&hero_up,3.75f);
    } else if(ratchet[0x12B]==1) {
        vec_scale((f32 *)&eye_offset,(f32 *)&hero_up,0.75f);
    } else {
        vec_scale((f32 *)&eye_offset,(f32 *)&hero_up,1.6f);
    }
    vec_add_ab((V_003EA9C8 *)&camera_obj->q30,(V_003EA9C8 *)(ratchet+0x40),(V_003EA9C8 *)&eye_offset);
    previous_forward = ((Entry_003EA9C8 *)camera_transform)[camera_obj->f94].up;
    *(Q_003EA9C8 *)((u8 *)camera_obj+0x20)=hero_up;
    vec3_cross((f32 *)((u8 *)camera_obj+0x10),previous_forward,(f32 *)&hero_up);
    vec_set_length((f32 *)((u8 *)camera_obj+0x10),(f32 *)((u8 *)camera_obj+0x10),1.0f);
    vec3_cross((f32 *)camera_obj,(f32 *)&hero_up,(f32 *)((u8 *)camera_obj+0x10));
    *(Q_003EA9C8 *)((u8 *)camera_obj+0x40)=*(Q_003EA9C8 *)camera_obj;
}
/* localdecomp:end func_L01_003EA9C8 */

/* localdecomp:start func_L01_003EAAE8 */
extern M_3E6CA8 *camera_instance_table;
extern Entry_3E6C58 camera_transform[];





extern void copy_memory_aligned(CameraObject *, void *, s32);
extern void camera_place_at_eyes(CameraObject *);

/* Initialises the look camera's pose: restores the saved one if the record's flag for this
   player asks for it, otherwise clears its variables and puts it at the hero's eye. Then clears
   the per-player flag and the ending state. */
void camera_look_restore_pose(CameraObject *camera_obj) {
    Slot_003E8C50 *camera = (Slot_003E8C50 *)(camera_obj->f94 * 1120 + (u8 *)((Slot_003E8C50 *)&camera_transform));
    Base_003E8C50 *pvars = (*(Ent_003E8C50 * *)&camera_instance_table)[camera_obj->h84].p;
    if (pvars->a3C[camera_obj->f94]) {
        pvars->a3C[camera_obj->f94] = 0;
        camera_obj->q30 = camera->q;
        copy_memory_aligned(camera_obj, camera->data, 48);
    } else {
        s32 *vars = camera_obj->f70;
        vars[0] = 0;
        vars[2] = 0;
        vars[1] = 0;
        vars[3] = 0;
        vars[4] = 0;
        vars[5] = 0;
        vars[6] = 0;
        camera_place_at_eyes(camera_obj);
    }
    pvars->a38[camera_obj->f94] = 0;
    camera_obj->h7E = 0;
}
/* localdecomp:end func_L01_003EAAE8 */

/* localdecomp:start func_L01_003EABB0 */
extern void copy_memory_aligned(CameraObject *, void *, s32);
extern Entry_3E6C58 camera_transform[];
extern G_3E8D18 hero;
extern u8 look_ready[];
/* Per-frame update of the look camera: copies the pose stored in the player's camera and, during
   a running blend past halfway, sets a hero flag or completes the blend. With no blend it marks
   the look as ready. */
void camera_look_update(O_3E8D18 *camera_obj) {
    E_3E8D18 *camera = &((E_3E8D18 *)&camera_transform)[camera_obj->x94];
    camera_obj->x30 = camera->x230;
    ((void (*)(O_3E8D18 *, void *, s32))copy_memory_aligned)(camera_obj, camera->x200, 48);
    if (camera->x2A0 == 3 && camera->x2C0 >= 0.5f) {
        if (hero.x25E5 == 0) {
            hero.x25E5 = 1;
        } else {
            camera->x2C0 = 1.0f;
        }
    } else if (camera->x2A0 == 0) {
        look_ready[0] = 1;
    }
}
/* localdecomp:end func_L01_003EABB0 */

/* localdecomp:start func_L01_003EAC70 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_003EAC70;
typedef struct {
    V_003EAC70 pos;
    u8 p10[0x7C - 0x10];
    u8 b7C;
    u8 p7D[0x84 - 0x7D];
    s16 h84;
    s16 h86;
    u8 p88[0x94 - 0x88];
    s32 w94;
} M_003EAC70;
typedef struct {
    u8 p0[0xC0];
    V_003EAC70 vC0;
} T_003EAC70;
typedef struct {
    u8 p0[0x40];
    u128_t q40;
    u8 p50[0x58 - 0x50];
    f32 f58;
    u8 p5C[0xF0 - 0x5C];
    T_003EAC70 *pF0;
    u8 pF4[0xFC - 0xF4];
    s32 wFC;
} F_003EAC70;
typedef struct {
    u8 p0[0x50];
    M_003EAC70 *p50;
    M_003EAC70 *p54;
    u8 p58[0x90 - 0x58];
    V_003EAC70 v90;
    u8 pA0[0x150 - 0xA0];
    F_003EAC70 f150;
    u8 p250[0x460 - 0x250];
} E_003EAC70;
typedef struct {
    u8 p0[0x20];
    s16 h20[4];
    s16 h28[4];
    s16 h30[4];
    u8 p38[4];
    u8 b3C[4];
} LookCameraVars;
typedef struct {
    u8 p0[0x1C];
    LookCameraVars *r;
} CameraInstanceEntry;
typedef struct {
    u8 p0[0x198];
    u16 h198;
    u16 p19A;
    u32 w19C;
    u32 w1A0;
} St_003EAC70;
typedef struct {
    u8 p0[0x18];
    s32 w18;
} H_003EAC70;


extern CameraInstanceEntry *camera_instance_table_003EAC70;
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
extern f32 fast_asin(f32);
extern s32 timer_tick_short_003EAC70(void *);
extern void camera_steer_at_003EAC70(s32, f32 *, f32, f32);
extern void camera_reset_follow(s32, s32);

/* Decides whether the look camera should take over, returning 1 when it should. While the look
   is requested the camera turns towards the hero's facing and it takes over after six frames (at
   once when class 0x20 is involved); on release the camera keeps turning for up to 25 frames, or
   is reset if it faces 80 degrees or more away from the hero. */
s32 camera_look_cond(M_003EAC70 *look_camera, M_003EAC70 *active_camera) {
    V_003EAC70 facing;
    V_003EAC70 d1;
    V_003EAC70 d2;
    E_003EAC70 *camera;
    F_003EAC70 *ratchet;
    LookCameraVars *pvars;
    M_003EAC70 *current;
    s32 *blocked;
    f32 length;
    s32 n;

    camera = &camera_transform_003EAC70[look_camera->w94];
    blocked = &camera_look_block_flags_003EAC70[look_camera->w94];
    pvars = camera_instance_table_003EAC70[look_camera->h84].r;
    ratchet = &camera->f150;
    if (*blocked != 0) {
        *blocked = 0;
        return 0;
    }
    *blocked = 0;
    if (ratchet->wFC == look_camera->h86 || ratchet->wFC == 0x51) {
        current = camera->p50;
        if ((active_camera->h86 == 0x20 || active_camera->h86 == 0 || active_camera->h86 == 10 || active_camera->h86 == 14 || active_camera->h86 == 2) &&
            (active_camera->h86 == 0x20 || current->h86 == 0 || current->h86 == 10 || current->h86 == 14 || current->h86 == 2)) {
            H_003EAC70 *h;
            *(u128_t *)&facing = ratchet->q40;
            h = camera_collider_at(&facing, 0.25f);
            if (h != 0 && (h->w18 & 1)) {
                return 0;
            }
            pvars->h28[look_camera->w94] = 1;
            pvars->h30[look_camera->w94] = 0;
            pvars->h20[look_camera->w94]++;
            if (pvars->h20[look_camera->w94] >= 6) {
                if ((camera->p54 != 0 && camera->p54->h86 == 0x20) || current->h86 == 0x20) {
                    pvars->b3C[look_camera->w94] = 1;
                    return 1;
                }
                if (current->h86 == 0) {
                    look_camera->b7C = 5;
                }
                return 1;
            }
            if ((camera->p54 != 0 && camera->p54->h86 == 0x20) || current->h86 == 0x20) {
                pvars->b3C[look_camera->w94] = 1;
                return 1;
            }
            facing.x = fast_cos(ratchet->f58);
            facing.y = fast_sin(ratchet->f58);
            facing.z = 0.0f;
            camera_steer_at_003EAC70(look_camera->w94, &facing.x, 0.06981317f, facing.z);
        } else {
            pvars->h20[look_camera->w94] = 0;
            pvars->h28[look_camera->w94] = 0;
        }
    } else {
        pvars->h20[look_camera->w94] = 0;
        if (pvars->h28[look_camera->w94] != 0) {
            pvars->h28[look_camera->w94] = 0;
            if (camera->p50->h86 == 0) {
                if (usage_records_003EAC70.h198 < 0xFFFF) {
                    usage_records_003EAC70.h198++;
                }
                n = (play_time_ticks_003EAC70 * 5 + 2) / 6;
                if (usage_records_003EAC70.w19C < n) {
                    usage_records_003EAC70.w19C = n;
                }
                usage_records_003EAC70.w1A0 = usage_records_003EAC70.w1A0 | (1 << level_current_003EAC70) | 0x80000000;
                vec_scale_003EAC70(&facing, &camera->v90, vec3_dot_003EAC70(&camera->v90, camera->p50));
                vec_sub_ba(&d1, &camera->p50->pos, &facing);
                vec_scale_003EAC70(&facing, &camera->v90, vec3_dot_003EAC70(&camera->v90, &ratchet->pF0->vC0));
                vec_sub_ba(&d2, &ratchet->pF0->vC0, &facing);
                length = vec_length_003EAC70(&d2);
                if (length != 0.0f) {
                    length *= vec_length_003EAC70(&d1);
                }
                if (length != 0.0f) {
                    if (1.5707964f - fast_asin(vec3_dot_003EAC70(&d2, &d1) / length) >= 1.3962634f) {
                        camera_reset_follow(look_camera->w94, 1);
                        return 0;
                    }
                }
                pvars->h30[look_camera->w94] = 0x19;
            }
        }
    }
    if (pvars->h30[look_camera->w94] != 0 && camera->p50->h86 != 0x20 && (camera->p54 == 0 || camera->p54->h86 == 0x20)) {
        timer_tick_short_003EAC70(&pvars->h30[look_camera->w94]);
        facing.x = fast_cos(ratchet->f58);
        facing.y = fast_sin(ratchet->f58);
        facing.z = 0.0f;
        camera_steer_at_003EAC70(look_camera->w94, &facing.x, 0.13962634f, facing.z);
    }
    return 0;
}
/* localdecomp:end func_L01_003EAC70 */

/* localdecomp:start func_L01_003EB158 */
extern void camera_look_restore_pose(CameraObject *obj);
extern Entry_3E6C58 camera_transform[];
extern void moby_play_sound(s32, s32, s32);
/* Starts the look camera: marks a camera blend as started (or restarted), sets the fast blend
   rates, sets up the pose and plays the sound stored in the camera, if any. */
void camera_look_init(u8 *camera_obj) {
    Entry_3E92A8 *camera = &((Entry_3E92A8 *)&camera_transform)[*(s32 *)(camera_obj + 148)];
    if (camera->h2A0 != 0) {
        camera->h2A0 = 2;
    } else {
        camera->h2A0 = 1;
    }
    camera->b2A3 = 0;
    (((Entry_3E92A8 *)&camera_transform) + *(s32 *)(camera_obj + 148))->f2C8 = 0.075f;
    ((Entry_3E92A8 *)&camera_transform)[*(s32 *)(camera_obj + 148)].f2B8 = 0.075f;
    ((void (*)(u8 *))camera_look_restore_pose)(camera_obj);
    if (camera->w124) {
        moby_play_sound(0, 0, camera->w124);
    }
}
/* localdecomp:end func_L01_003EB158 */

/* localdecomp:start func_L01_003EB200 */
extern Entry_3E6C58 camera_transform[];

/* Ends the look camera unless the hero requests class 4 or 81. With no blend running it stages a
   slow blend back and sets ending state 2; otherwise it cancels the blend and sets ending state
   4. */
void camera_look_check(CameraObject *camera_obj) {
    Ent_003EB200 *camera = &((Ent_003EB200 *)&camera_transform)[camera_obj->f94];
    s32 requested_class = camera->x24C;
    if (requested_class == 0x51 || requested_class == 4) {
        return;
    }
    if (camera->h2A0 == 0) {
        camera->b2A3 = 0;
        camera_obj->h7E = 2;
        ((Ent_003EB200 *)&camera_transform)[camera_obj->f94].f2C8 = 0.018f;
        ((Ent_003EB200 *)&camera_transform)[camera_obj->f94].f2B8 = 0.018f;
        ((Ent_003EB200 *)&camera_transform)[camera_obj->f94].f2CC = 0.25f;
        ((Ent_003EB200 *)&camera_transform)[camera_obj->f94].f2BC = 0.25f;
        camera->f2C0 = 0.5f;
        return;
    }
    camera->h2A0 = 0;
    camera_obj->h7E = 4;
}
/* localdecomp:end func_L01_003EB200 */

/* localdecomp:start func_L01_003EB2C0 */
/* Ps2EeAs only uses $gp for this if it knows it is small before the use. */
__asm__(".extern D_L01_001DF700, 8");
extern s32 camera_look_block_flags[2];
/* Blocks the look camera for this player: the next look-camera check consumes the flag and
   refuses. */
void camera_block_look(s32 player) {
    camera_look_block_flags[player] = 1;
}
/* localdecomp:end func_L01_003EB2C0 */

/* localdecomp:start func_L01_003EB2D8 */
/* Ps2EeAs only uses $gp for it if it knows it is small before the use. */
__asm__(".extern D_L01_001DF700, 8");
extern s32 camera_look_block_flags[2];
extern Entry_3E6C58 camera_transform[];

/* camera_look_blocked: 0 when the hero may enter the look: the current camera is the follow
   camera (class 0) or class 0x20 and has been on for more than 4 frames. The second clause
   reads the class from the update again instead of the local: that is what keeps retail's
   redundant class tests (the compiler only sees they are the same value after its last
   pass that could fold them). */
s32 camera_look_blocked(s32 player) {
    u8 *camera;
    u8 *update;
    s16 class;
    s32 blocked = 0;

    if (camera_look_block_flags[player] == 0) {
        camera = (u8 *)&camera_transform + player * 1120;
        update = *(u8 **)(camera + 0x50);
        class = *(s16 *)(update + 0x86);
        if ((class != 0 && class != 0x20)
            || ((*(s16 *)(update + 0x86) == 0 || *(s16 *)(update + 0x86) == 0x20) && *(s32 *)(camera + 0x454) < 5)) {
            blocked = 1;
        }
    } else {
        blocked = 1;
    }
    return blocked;
}
/* localdecomp:end func_L01_003EB2D8 */

/* localdecomp:start func_L01_003EB350 */
extern Entry_3E6C58 camera_transform[];
extern u8 *camera_find_by_class(s32, s32);
/* Sets the position of the player's scripted camera (class 5), looking the camera up if it is
   not the current one. */
void camera_scripted_set_position(s32 player, u128_003E94A0 *position) {
    u8 *current = (&((Slot_003E94A0 *)&camera_transform)[player])->o;
    u8 *camera_obj;
    if (*(s16 *)(current + 134) != 5) {
        camera_obj = camera_find_by_class(player, 5);
    } else {
        camera_obj = current;
    }
    *(u128_003E94A0 *)(*(u8 **)(camera_obj + 112) + 128) = *position;
}
/* localdecomp:end func_L01_003EB350 */

/* localdecomp:start func_L01_003EB3C0 */
extern Entry_3E6C58 camera_transform[];
extern u8 *camera_find_by_class(s32, s32);
/* Sets the angles of the player's scripted camera (class 5), looking the camera up if it is not
   the current one. */
void camera_scripted_set_angles(s32 player, u128_003E9510 *angles) {
    u8 *current = (&((Slot_003E9510 *)&camera_transform)[player])->o;
    u8 *camera_obj;
    if (*(s16 *)(current + 134) != 5) {
        camera_obj = camera_find_by_class(player, 5);
    } else {
        camera_obj = current;
    }
    *(u128_003E9510 *)(*(u8 **)(camera_obj + 112) + 144) = *angles;
}
/* localdecomp:end func_L01_003EB3C0 */

LINKER_REMNANT("asm/levels", func_L01_003EB430);

/* localdecomp:start func_L01_003EB438 */
extern Entry_3E6C58 camera_transform[];
extern M_3E6CA8 *camera_instance_table;
extern s32 no_look_timer[];
#include "structs/camera.h"
/* Copies one 16-byte vector. */
static __inline__ void copy_003EB438(void *dest, void *source) { *(u128_t *)dest = *(u128_t *)source; }
/* Returns the address of the camera's copy of the hero's position. */
static __inline__ u128_t *hero_pos_003EB438(struct GameCamera *camera) { return (u128_t *)&camera->hero_pos; }
/* camera_scripted_set: switches player's camera to the scripted camera (mode 5) at a position
   and facing; kind 3 starts from the old pose aimed at the hero; no_look_timer = 2 */
void camera_scripted_set(s32 player, u128_t *position, u128_t *facing, s32 mode, s32 value, s32 owner) {
    extern u8 *camera_find_by_class(s32, s32);
    extern void camera_switch(u8 *, s32);
    extern s32 position_to_spherical(u8 *, u128_t *, u128_t *);
    f32 pos[4] __attribute__((aligned(16)));
    f32 rot[4] __attribute__((aligned(16)));
    f32 oldpos[4] __attribute__((aligned(16)));
    f32 oldrot[4] __attribute__((aligned(16)));
    u8 *obj = camera_find_by_class(player, 5);
    u8 *base = camera_instance_table[*(s16 *)(obj+0x84)].p1C;
    u8 *data;
    u8 *sub;
    copy_003EB438(pos, position);
    copy_003EB438(rot, facing);
    copy_003EB438(oldpos, &((struct GameCamera *)camera_transform)[player].position);
    copy_003EB438(oldrot, &((struct GameCamera *)camera_transform)[player].angles);
    camera_switch(obj, mode == 4);
    obj[0x7D] = 1;
    data = *(u8 **)(obj+0x70);
    sub = data+0xE0;
    *(u128_t *)(obj+0x30) = *(u128_t *)pos;
    copy_003EB438(&((struct GameCamera *)camera_transform)[player].position, pos);
    *(u128_t *)(obj+0x40) = *(u128_t *)rot;
    *(u128_t *)(data+0x80) = *(u128_t *)pos;
    *(u128_t *)(data+0x90) = *(u128_t *)rot;
    *(s32 *)(sub+0x40) = owner;
    obj[0x88] = mode;
    base[0x20] = 0;
    if (mode == 2) goto set_value;
    if (mode == 3) {
        *(f32 *)(sub+0x44) = 1.0f;
        *(s32 *)(sub+0x48) = 0;
        *(u128_t *)(obj+0x30) = *(u128_t *)oldpos;
        *(u128_t *)(obj+0x40) = *(u128_t *)oldrot;
        copy_003EB438(data + 0x110, &((struct GameCamera *)camera_transform)[player].hero_pos);
        position_to_spherical(data+0xFC, (u128_t *)oldpos, hero_pos_003EB438(&((struct GameCamera *)camera_transform)[player]));
set_value:
        *(s32 *)(sub+4) = value;
        *(s32 *)(data+0xE0) = value;
    }
    no_look_timer[0] = 2;
}
/* localdecomp:end func_L01_003EB438 */
