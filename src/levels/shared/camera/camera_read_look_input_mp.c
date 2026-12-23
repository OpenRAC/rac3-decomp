#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0056DF80 */
typedef struct { u8 p0[0x100]; f32 f100; f32 f104; } CameraPadStick;
typedef struct { u8 p0[0x134]; CameraPadStick *w134; u8 p138[0x460 - 0x138]; } MpCameraHeroEntry;
typedef struct { u8 p0[0x10]; s32 w10; f32 f14; u8 p18[4]; f32 f1C; u8 p20[4]; f32 f24; } CameraStickState;
typedef struct { u8 p0[0x1E0]; CameraStickState q; } MpLookFollowData;
typedef struct { u8 p0[0x70]; MpLookFollowData *w70; u8 p74[0x20]; s32 w94; } MpLookCamera;
typedef struct { u8 pad[0xA4]; u8 flags[0x100]; } Tab_0056DF80;
extern MpCameraHeroEntry mp_game_camera_heroes[];
extern Tab_0056DF80 mp_player_settings;
extern s32 net_camera_invert_x[][8];
extern s32 net_camera_invert_y[][8];
extern f32 D_L39_00242398[];
extern u8 *hero_local_get(s32);

/* Reads the player's look stick into x and y, applying the invert options, and substitutes
   stored automatic turn values when the stick is idle or locked out. */
void camera_read_look_input_mp(MpLookCamera *camera, f32 *x, f32 *y) {
    CameraStickState *q = &camera->w70->q;
    MpCameraHeroEntry *entry = &mp_game_camera_heroes[camera->w94];
    s32 idx = *(s32 *)(hero_local_get(camera->w94) + 0x2544);
    f32 f;
    f32 k = 0.6981317f;

    if (q->w10 & 1) {
        *x = 0;
    } else {
        *x = entry->w134->f100;
        if (net_camera_invert_x[mp_player_settings.flags[idx]][idx] == 0) *x = -*x;
    }
    if (*x == 0) {
        if (q->f1C != 0) *x = q->f1C;
    } else {
        q->f14 = D_L39_00242398[camera->w94];
    }
    if (q->w10 & 2) {
        *y = 0;
        if (*y == 0) *y = q->f24 / k;
    } else {
        f = entry->w134->f104;
        *y = -f;
        if (net_camera_invert_y[mp_player_settings.flags[idx]][idx] == 0) *y = f;
        if (*y == 0) *y = q->f24 / 0.6981317f;
    }
}
/* localdecomp:end func_L39_0056DF80 */

/* localdecomp:start func_L39_0056E140 */
typedef struct S_0056E140_Obj {
    u8 pad00[0x22];
    s16 f22;
    u8 pad24[0x15C];
    f32 v180[0x34 / 4];
    f32 f1B4;
    f32 f1B8;
    u8 pad1BC[0x24];
    f32 a1E0[9];
    u8 pad204[0x44];
    s16 f248;
} S_0056E140_Obj;

typedef struct S_0056E140_Vec {
    f32 v0[0xD];
    f32 f34;
    f32 f38;
} S_0056E140_Vec;

typedef struct S_0056E140_Ctl {
    u8 pad00[0x70];
    S_0056E140_Obj *obj;
    u8 pad74[0x20];
    s32 idx;
} S_0056E140_Ctl;

typedef struct S_0056E140_Ent {
    u8 pad00[0x20];
    f32 v20[4];
    u8 pad30[0x430];
} S_0056E140_Ent;

extern S_0056E140_Ent mp_game_camera_bodies[];
extern s32 *mp_local_player_count;
extern s32 frame_step_count_mp;
extern f32 camera_pitch_step_max_mp[2];
extern f32 spring_step_mp(f32, f32 *, f32, f32, f32, f32);
extern f32 vec3_dot(void *, void *);
extern f32 vec_length(void *);
extern void vec3_cross(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 fast_atan2(f32, f32);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);

/* Turns the camera arm from the look input: a smoothed horizontal input rotates it about the up
   axis, and the vertical input, past a 0.3 dead zone, tilts it within a per-frame limit. */
void camera_look_turn_mp(S_0056E140_Ctl *camera, f32 input_x, f32 input_y) {
    S_0056E140_Obj *obj;
    S_0056E140_Ent *e;
    f32 *w;
    S_0056E140_Vec *v;
    f32 *vec;
    f32 f21;
    f32 f23;
    f32 t;
    f32 sp[4];
    f32 *tab;

    e = &mp_game_camera_bodies[camera->idx];
    obj = camera->obj;
    w = &obj->a1E0[0];
    f21 = w[5];
    v = (S_0056E140_Vec *)obj->v180;
    obj->a1E0[0] = spring_step_mp(obj->a1E0[0], &obj->a1E0[1], input_x, 2.0f, 4.0f, 0.0f);
    if (*mp_local_player_count >= 2 && frame_step_count_mp == 1) {
        f21 = f21 * 60.0f / 30.0f;
    }
    v->f34 = f21 * w[0];
    if (input_y < -0.3f) {
        input_y = (input_y + 0.3f) * 1.4285715f;
    } else if (input_y > 0.3f) {
        input_y = (input_y - 0.3f) * 1.4285715f;
    } else {
        input_y = 0.0f;
    }
    if (input_y == 0.0f || (__builtin_fabsf(input_y) < __builtin_fabsf(w[2]) && ((input_y > 0.0f && w[2] > 0.0f) || (input_y < 0.0f && w[2] < 0.0f)))) {
        f23 = 0.01f;
    } else {
        f23 = 0.02f;
    }
    w[2] = spring_step_mp(w[2], &w[3], input_y, 2.0f, 4.0f, f23);
    t = w[2] * 0.6981317f;
    if (input_x == 0.0f) {
        vec_rotate_axis(v, v, e->v20, w[8]);
        vec = e->v20;
    } else {
        vec = e->v20;
        vec_rotate_axis(v, v, vec, v->f34);
    }
    f21 = vec3_dot(v, vec);
    input_y = vec_length(v);
    vec3_cross(sp, vec, v);
    vec_set_length(sp, sp, 1.0f);
    input_y = fast_atan2(input_y, f21);
    if (__builtin_fabsf(input_y) < __builtin_fabsf(t)) {
        if (f23 == 0.01f) {
            w[2] = input_y / 0.6981317f;
        }
    }
    if (input_y < t) {
        tab = camera_pitch_step_max_mp;
        if (t < angle_add(input_y, tab[frame_step_count_mp])) {
            v->f38 = angle_sub(t, input_y);
        } else {
            v->f38 = tab[frame_step_count_mp];
        }
    } else if (t < input_y) {
        if (camera->obj->f248 >= 0) {
            tab = camera_pitch_step_max_mp;
            if (angle_add(input_y, -tab[frame_step_count_mp]) < t) {
                v->f38 = angle_sub(t, input_y);
            } else {
                v->f38 = -tab[frame_step_count_mp];
            }
        } else {
            v->f38 = 0.0f;
        }
    } else {
        v->f38 = 0.0f;
    }
    if (t < 0.0f) {
        camera->obj->f22 = 1;
    }
    vec_rotate_axis(v, v, sp, v->f38);
}
/* localdecomp:end func_L39_0056E140 */
