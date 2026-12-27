#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/mp_hero.h"
#include "structs/shared_camera_records.h"
#include "structs/camera.h"

/* localdecomp:start func_L39_0056A7B8 */
#include "vu0.h"


typedef struct {
    u8 pad0[0x70];
    u8 *follow;
    u8 pad74[0x94 - 0x74];
    s32 player;
} MpFollowCamera;

extern struct GameCamera mp_game_cameras[];
extern s32 camera_line_coll_flags_mp[2] __attribute__((section(".sdata")));
extern vu0_v4 coll_hit_point_mp;

extern void camera_hero_position(u8 *, vu0_q *);
extern void camera_vertical_modes_mp(MpFollowCamera *);
extern void camera_follow_vertical_mp(MpFollowCamera *, vu0_v4 *);
extern f32 vec3_dot(void *, void *);
extern void vec_scale(void *, void *, f32);
extern f32 vec_distance(void *, void *);
extern f32 spring_step_mp(f32 *, f32, f32, f32, f32, f32);
extern s32 fast_subtract_rotations_cf(void *);
extern void vec3_lerp(f32 *, f32 *, f32 *, f32);
extern void camera_aim2_spring(u8 *, s32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern f32 vec_length(void *);
extern void camera_set_height(s32, f32, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ f32 unk_30;
} CameraFollowUpdateMpSprings;

typedef struct {
    /* 0x00 */ u8 pad_00[0x70];
    /* 0x70 */ u8 *unk_70;
} GameCameraUpdateCur;



/* Update function of the follow camera: eases the follow point with springs on the horizontal
   and vertical parts, places the look offset, then casts lines above and below to keep the view
   point clear of floors and ceilings. */
void camera_follow_update_mp(MpFollowCamera *camera) {
    vu0_v4 dir;
    vu0_v4 pos[2];      /* `camera_hero_position` fills pos[0]; retail keeps the 16 bytes of pos[1] (sp+0x20) unused */
    vu0_v4 old;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 off;
    vu0_v4 from;
    vu0_v4 to;
    vu0_v4 hit;
    vu0_v4 gap;
    vu0_v4 mid;
    u8 *entry;
    u8 *follow;
    CameraFollowUpdateMpSprings *springs;
    u8 *target;
    u8 *vel;
    struct CameraFollowLookState *look_state;
    struct MpHero *ratchet;
    u8 *body;
    u8 *p;
    f32 zero;
    f32 radius;
    f32 height;
    f32 distance;

    entry = (u8 *)&mp_game_cameras[camera->player];
    follow = camera->follow;
    zero = 0.0f;
    springs = follow + 0x180;
    target = follow + 0xC0;
    vel = follow + 0x70;
    look_state = follow + 0x60;
    body = entry + 0x60;
    ratchet = entry + 0x150;

    camera_hero_position((u8 *)camera, (vu0_q *)pos);
    camera_vertical_modes_mp(camera);
    camera_follow_vertical_mp(camera, &dir);
    *(vu0_q *)(vel) = *(vu0_q *)&dir;
    old = look_state->target_0;
    {
        f32 t = vec3_dot(entry + 0x90, target);
        vec_scale(&a, entry + 0x90, t);
    }
    vec_sub_ba(&b, target, &a);
    look_state->distance = vec_distance(&a, vel);
    a.x = spring_step_mp((f32 *)(follow + 0x100), a.x, look_state->target_10, look_state->gain_104, look_state->damping_108, zero);
    a.y = spring_step_mp((f32 *)(follow + 0x104), a.y, look_state->target_14, look_state->gain_104, look_state->damping_108, zero);
    a.z = spring_step_mp((f32 *)(follow + 0x108), a.z, look_state->target_18, look_state->gain_104, look_state->damping_108, zero);
    b.x = spring_step_mp((f32 *)(follow + 0xF0), b.x, look_state->target_0.x, look_state->gain_FC, look_state->damping_100, zero);
    b.y = spring_step_mp((f32 *)(follow + 0xF4), b.y, look_state->target_0.y, look_state->gain_FC, look_state->damping_100, zero);
    b.z = spring_step_mp((f32 *)(follow + 0xF8), b.z, look_state->target_0.z, look_state->gain_FC, look_state->damping_100, zero);
    vec_add_ba(look_state, look_state, vel);
    vec_add_ab(target, &b, &a);
    vec_scale(&off, entry + 0x80, look_state->scale);
    if (look_state->unk_F9 != 0) {
        look_state->counter++;
        if (look_state->counter2 < look_state->counter) {
            look_state->counter = look_state->counter2;
        }
        vec3_lerp((f32 *)&from, (f32 *)look_state, (f32 *)target, (f32)look_state->counter / (f32)look_state->counter2);
        vec_add_ab(follow + 0xA0, &off, &from);
    } else {
        fast_subtract_rotations_cf(follow + 0x158);
        vec3_lerp((f32 *)&from, (f32 *)look_state, (f32 *)target, (f32)look_state->counter / (f32)look_state->counter2);
        vec_add_ab(follow + 0xA0, &off, &from);
    }
    camera_aim2_spring((u8 *)camera, (s32)&off);
    if (*(u8 *)&ratchet->velocity.w != 0 && ((u8 *)ratchet)[0x133] != 0) {
        vec_scale(&off, body + 0x20, 2.0f);
    } else if (*(s32 *)&ratchet->unk_100.y == 0x11) {
        qzero(&off);
    } else {
        vec_scale(&off, body + 0x20, 0.5f);
    }
    p = body + 0x20;
    vec_add_ba(&from, pos, &off);
    vec_scale(&off, p, springs->unk_30);
    vec_add_ba(&look_state->mid, &off, look_state);
    {
        struct GameCamera *e = &mp_game_cameras[camera->player];
        struct CameraFollowRecord *m = ((GameCameraUpdateCur *)e->update_cur)->unk_70;
        radius = m->unk_254 * m->unk_24C * (m->unk_250 - 1.0f) + 0.35f;
    }
    vec_scale(&to, p, 20.0f);
    vec_add_ab(&to, &from, &to);
    if (coll_line(&from, &to, camera_line_coll_flags_mp[camera->player], *(void **)&ratchet->unk_F0.x, 0) != 0) {
        hit = coll_hit_point_mp;
    } else {
        hit = to;
    }
    vec_scale(&to, p, 20.0f);
    vec_sub_ab(&to, &from, &to);
    if (coll_line(&from, &to, camera_line_coll_flags_mp[camera->player], *(void **)&ratchet->unk_F0.x, 0) != 0) {
        to = coll_hit_point_mp;
    }
    vec_sub_ab(&gap, &to, &hit);
    if (vec_length(&gap) < radius + radius) {
        vec_add_ba(&mid, &hit, &to);
        vec_scale(&mid, &mid, 0.5f);
        look_state->mid = mid;
        vec_sub_ba(&gap, &mid, look_state);
        camera_set_height(camera->player, vec3_dot(&gap, p), 0.006f);
    } else {
        vec_sub_ab(&gap, &hit, look_state);
        distance = vec_length(&gap);
        height = springs->unk_30;
        if (distance <= height + radius) {
            vec_scale(&mid, p, radius);
            vec_sub_ba(&mid, &hit, &mid);
            look_state->mid = mid;
            vec_sub_ba(&gap, &mid, look_state);
            camera_set_height(camera->player, vec3_dot(&gap, p), 0.006f);
        } else {
            f32 dl = vec3_dot(look_state, body + 0x30);
            if (vec3_dot(&to, body + 0x30) < dl) {
                to = look_state->target_0;
            }
            vec_scale(&off, p, height);
            vec_add_ab(&look_state->mid, &off, &to);
        }
    }
}
/* localdecomp:end func_L39_0056A7B8 */
