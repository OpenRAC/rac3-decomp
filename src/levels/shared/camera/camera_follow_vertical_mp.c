#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/camera.h"
#include "structs/camera_types.h"

/* declared by functions of L39_00569868.c, which this file was cut from */
typedef int q128_00569868 __attribute__((mode(TI)));
extern struct GameCamera mp_game_cameras[];
extern void camera_rise_target(struct GameCamera *entry, q128_00569868 *target, f32 height, s32 from_ground);
extern s32 timer_tick_short(u8 *);

/* localdecomp:start func_L39_00569EB0 */
/* the follow point's vertical update by its mode; the twin of story `camera_follow_vertical` */
#include "vu0.h"

typedef int q_00569EB0 __attribute__((mode(TI)));

typedef struct {
    q_00569EB0 pos;             /* +0x00 */
    q_00569EB0 height;          /* +0x10 */
    q_00569EB0 height_start;    /* +0x20 */
    q_00569EB0 rise_target;     /* +0x30 */
    u8 pad40[0x60 - 0x40];
    q_00569EB0 unk_60;             /* +0x60 */
    u8 pad70[0xD0 - 0x70];
    f32 look_height;
    u8 padD4[0xE4 - 0xD4];
    u8 mode;                    /* +0xE4 */
    u8 old_mode;
    s16 blend_frames;           /* +0xE6 */
    f32 blend_rate;             /* +0xE8 */
    f32 rise_rate;              /* +0xEC */
    f32 rise_height;            /* +0xF0 */
    s16 rise_frames;            /* +0xF4 */
    u8 padF6;
    u8 rise_tick;               /* +0xF7 */
    u8 padF8[0x10E - 0xF8];
    u8 unk_10E;
    s8 unk_10F;
} CameraFollowVerticalCameraVerticalState;

typedef struct {
    u8 pad0[0x20];
    s16 view_ease_frames;
    u8 pad22[0x44 - 0x22];
    f32 view_ease_rate;
    u8 pad48[0x60 - 0x48];
    CameraFollowVerticalCameraVerticalState v;
} CameraFollowVerticalMpFollowData;

typedef struct {
    q_00569EB0 position;
    u8 pad10[0x30 - 0x10];
    u8 unk_30[0x10];
    q_00569EB0 view_from;
    u8 pad50[0x70 - 0x50];
    CameraFollowVerticalMpFollowData *follow;
    u8 pad74[0x94 - 0x74];
    s32 player;
} MpVerticalCamera;


typedef struct {
    q_00569EB0 unk_00;
    q_00569EB0 unk_10;
    q_00569EB0 unk_20;
    q_00569EB0 up;
} CameraHeroBasis;

typedef struct {
    u8 pad0[0x60];
    CameraHeroBasis m;
    u8 padA0[0x150 - 0xA0];
    CameraFollowVerticalMpCameraHeroState ratchet;
    u8 pad[0x460 - 0x150 - sizeof(CameraFollowVerticalMpCameraHeroState)];
} MpCameraEntry;

__asm__(".extern D_L39_002429BC, 16");
extern s32 non_flat_gravity_mp;
extern s32 camera_custom_gravity_frames_mp;
__asm__(".extern D_L39_0024B688, 4");
extern s32 camera_tilted_up_frames_mp;
__asm__(".extern D_L39_0024B680, 4");
extern f32 vec3_dot(void *, void *);
extern void vec_scale(void *, void *, f32);
extern f32 vec_length(void *);
extern void vec3_lerp(void *, void *, void *, f32);
extern void camera_hero_position(void *, void *);
extern f32 camera_head_angle(void *, f32);
extern s32 camera_ground_below(void *, void *, s32);
extern s32 coll_sphere_push(void *, s32, u8 *, f32);

/* Moves the camera up or down after the hero, more softly while the hero jumps. */
void camera_follow_vertical_mp(MpVerticalCamera *cam, q_00569EB0 *out) {
    CameraFollowVerticalMpFollowData *follow = cam->follow;
    CameraFollowVerticalCameraVerticalState *v = &follow->v;
    MpCameraEntry *entry = &((MpCameraEntry *)mp_game_cameras)[cam->player];
    CameraFollowVerticalMpCameraHeroState *ratchet = &entry->ratchet;
    CameraHeroBasis *m = &entry->m;
    vu0_v4 target[2];   /* the follow point, then the hero's point */
    s32 flag;
    f32 dot;
    f32 angle;

    if (vec3_dot(&m->unk_20, &m->up) < 0.999f || non_flat_gravity_mp != 0) {
        v->unk_10E = 1;
        if (non_flat_gravity_mp != 0) {
            v->unk_10F = (camera_custom_gravity_frames_mp * 5 + 2) / 6;
        } else if (v->unk_10F <= 0) {
            v->unk_10F = (camera_tilted_up_frames_mp * 5 + 2) / 6;
        } else {
            v->unk_10F += 2;
            if (v->unk_10F > (camera_tilted_up_frames_mp * 5 + 2) / 6) {
                v->unk_10F = (camera_tilted_up_frames_mp * 5 + 2) / 6;
            }
        }
    }
    if (ratchet->unk_124 != 0 || non_flat_gravity_mp != 0 || (v->unk_10E != 0 && ratchet->unk_122 != 0)) {
        dot = vec3_dot(v, &m->up);
        vec_scale(&v->height, &m->up, dot);
        v->height_start = v->height;
        *out = v->height;
        if (v->mode == 5 || v->mode == 6 || v->mode == 7 || v->mode == 3) {
            camera_rise_target((struct GameCamera *)entry, &v->rise_target, 1.5f, 1);
        }
    }
    camera_hero_position(cam, &target[0]);
    if (ratchet->state == 0x76) {
        vec_scale(out, &m->up, vec3_dot(v, &m->up));
        vec_sub_ab(v, v, out);
        vec_scale(out, &m->up, vec3_dot(&m->up, &v->unk_60));
        v->height = *out;
        if (v->mode != 11) {
            v->mode = 11;
            cam->view_from = cam->position;
            {
                CameraFollowVerticalMpFollowData *f = cam->follow;
                f->view_ease_frames = 75;
                f->view_ease_rate = 1.0f / f->view_ease_frames;
            }
        }
        return;
    }
    switch (v->mode) {
    case 2:
        if (ratchet->state == 0x11 ||
            (ratchet->unk_12A != 0 && ratchet->unk_114 > 0.2f &&
             ((angle = camera_head_angle(cam, v->look_height)) < -0.01f || angle > 1.5707964f))) {
            v->mode = 1;
            v->blend_frames = 10;
            v->blend_rate = 1.0f / v->blend_frames;
        }
        flag = 0;
        if (ratchet->unk_120 != 0 && (ratchet->unk_12A == 0 || ratchet->unk_128 >= 16)) {
            flag = 1;
        } else if (camera_ground_below(entry, &target[1], 1) != 1) {
            flag = 1;
        } else if (vec3_dot(&target[1], &m->up) < vec_length(&v->height)) {
            flag = 1;
        }
        if (flag) {
            *out = v->height;
            dot = vec3_dot(&target[0], &m->up);
            vec_scale(&target[1], &m->up, dot);
            vec_sub_ab(v, &target[0], &target[1]);
        } else {
            camera_ground_below(entry, &target[1], 1);
            vec_scale(out, &m->up, vec3_dot(&target[1], &m->up));
            vec_sub_ab(v, &target[1], out);
        }
        break;
    case 3:
    case 5:
    case 6:
    case 7:
        vec3_lerp(&v->height, &v->rise_target, &v->height_start, v->rise_frames * v->rise_rate);
        if (v->rise_tick == 0 && coll_sphere_push(cam->unk_30, 0x12, 0, 0.2f)) {
            v->rise_tick = 1;
            v->rise_target = v->height;
        }
        *out = v->height;
        dot = vec3_dot(&target[0], &m->up);
        vec_scale(&target[1], &m->up, dot);
        vec_sub_ab(v, &target[0], &target[1]);
        if (timer_tick_short((u8 *)&v->rise_frames)) {
            if (v->mode == 9) {
                v->mode = 10;
                v->rise_frames = 25;
                v->height_start = v->height;
                vec_scale(&target[1], &m->up, v->rise_height);
                vec_sub_ab(&v->rise_target, &v->height_start, &target[1]);
            } else if (v->mode == 6) {
                v->mode = 7;
                v->rise_frames = 29;
                v->rise_target = v->height_start;
                v->height_start = v->height;
            } else {
                v->mode = 4;
                v->blend_frames = 20;
                v->blend_rate = 1.0f / v->blend_frames;
            }
        }
        break;
    case 8:
        *out = v->height;
        dot = vec3_dot(&target[0], &m->up);
        vec_scale(&target[1], &m->up, dot);
        vec_sub_ab(v, &target[0], &target[1]);
        break;
    case 9:
    case 10:
        vec_scale(out, &m->up, vec3_dot(&target[0], &m->up));
        vec_sub_ab(v, &target[0], out);
        vec3_lerp(out, out, &v->height_start, 0.5f);
        break;
    default:
        vec_scale(out, &m->up, vec3_dot(&target[0], &m->up));
        vec_sub_ab(v, &target[0], out);
        break;
    }
}
/* localdecomp:end func_L39_00569EB0 */
