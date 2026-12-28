#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/shared_camera_records.h"
#include "structs/globals_camera.h"
#include "structs/globals_movie.h"
#include "structs/camera_types.h"
#include "structs/mp_hero.h"
#include "version.h"

/* localdecomp:start func_L39_0056DF80 */
extern struct MpGameCameraHeroes mp_game_camera_heroes[];
extern struct MpPlayerSettings mp_player_settings;
extern s32 net_camera_invert_x[][8];
extern s32 net_camera_invert_y[][8];
extern f32 D_L39_00242398[];
extern u8 *hero_local_get(s32);

/* Reads the player's look stick into x and y, applying the invert options, and substitutes
   stored automatic turn values when the stick is idle or locked out. */
void camera_read_look_input_mp(MpLookCamera *camera, f32 *x, f32 *y) {
    CameraStickState *q = &camera->unk_70->q;
    struct MpGameCameraHeroes *entry = &mp_game_camera_heroes[camera->player];
    s32 idx = ((struct MpHero *)hero_local_get(camera->player))->player_index;
    f32 f;
    f32 k = 0.6981317f;

    if (q->unk_10 & 1) {
        *x = 0;
    } else {
        *x = entry->unk_134->unk_100;
        if (net_camera_invert_x[mp_player_settings.time[idx]][idx] == 0) *x = -*x;
    }
    if (*x == 0) {
        if (q->unk_1C != 0) *x = q->unk_1C;
    } else {
        q->unk_14 = D_L39_00242398[camera->player];
    }
    if (q->unk_10 & 2) {
        *y = 0;
        if (*y == 0) *y = q->unk_24 / k;
    } else {
        f = entry->unk_134->unk_104;
        *y = -f;
        if (net_camera_invert_y[mp_player_settings.time[idx]][idx] == 0) *y = f;
        if (*y == 0) *y = q->unk_24 / 0.6981317f;
    }
}
/* localdecomp:end func_L39_0056DF80 */

/* localdecomp:start func_L39_0056E140 */
typedef struct S_0056E140_Obj {
    u8 pad00[0x22];
    s16 unk_22;
    u8 pad24[0x15C];
    f32 unk_180[0x34 / 4];
    f32 unk_1B4;
    f32 unk_1B8;
    u8 pad1BC[0x24];
    f32 unk_1E0[9];
    u8 pad204[0x44];
    s16 unk_248;
} S_0056E140_Obj;

typedef struct S_0056E140_Vec {
    f32 unk_00[0xD];
    f32 unk_34;
    f32 angle;
} S_0056E140_Vec;

typedef struct S_0056E140_Ctl {
    u8 pad00[0x70];
    S_0056E140_Obj *obj;
    u8 pad74[0x20];
    s32 idx;
} S_0056E140_Ctl;


extern struct MpGameCameraBodies mp_game_camera_bodies[];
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

/* The variables that hold the pitch and the part along the up axis; the Korean version swaps them. */
#define LOOK_PITCH BY_VERSION(input_y, input_y, f21)
#define LOOK_ALONG BY_VERSION(f21, f21, input_y)

/* Turns the camera arm from the look input: a smoothed horizontal input rotates it about the up
   axis, and the vertical input, past a 0.3 dead zone, tilts it within a per-frame limit. */
void camera_look_turn_mp(S_0056E140_Ctl *camera, f32 input_x, f32 input_y) {
    S_0056E140_Obj *obj;
    struct MpGameCameraBodies *e;
    struct CameraLookTurnRecord *w;
    S_0056E140_Vec *v;
    f32 *vec;
    f32 f21;
    f32 f23;
    f32 t;
    f32 sp[4];
    f32 *tab;

    e = &mp_game_camera_bodies[camera->idx];
    obj = camera->obj;
    w = &obj->unk_1E0[0];
    f21 = w->unk_14;
    v = (S_0056E140_Vec *)obj->unk_180;
    obj->unk_1E0[0] = spring_step_mp(obj->unk_1E0[0], &obj->unk_1E0[1], input_x, 2.0f, 4.0f, 0.0f);
    if (*mp_local_player_count >= 2 && frame_step_count_mp == 1) {
        f21 = BY_VERSION(f21 * 60.0f / 30.0f, f21 * 60.0f / 30.0f, f21 * 2.0f);
    }
    v->unk_34 = f21 * w->unk_00;
    if (input_y < -0.3f) {
        input_y = (input_y + 0.3f) * 1.4285715f;
    } else if (input_y > 0.3f) {
        input_y = (input_y - 0.3f) * 1.4285715f;
    } else {
        input_y = 0.0f;
    }
    if (input_y == 0.0f || (__builtin_fabsf(input_y) < __builtin_fabsf(w->velocity) && ((input_y > 0.0f && w->velocity > 0.0f) || (input_y < 0.0f && w->velocity < 0.0f)))) {
        f23 = 0.01f;
    } else {
        f23 = 0.02f;
    }
    w->velocity = spring_step_mp(w->velocity, w->unk_0C, input_y, 2.0f, 4.0f, f23);
    t = w->velocity * DEG_TO_RAD(40.0f);
    if (input_x == 0.0f) {
        vec_rotate_axis(v, v, e->unk_20, w->unk_20);
        vec = e->unk_20;
    } else {
        vec = e->unk_20;
        vec_rotate_axis(v, v, vec, v->unk_34);
    }
    LOOK_ALONG = vec3_dot(v, vec);
    LOOK_PITCH = vec_length(v);
    vec3_cross(sp, vec, v);
    vec_set_length(sp, sp, 1.0f);
    LOOK_PITCH = fast_atan2(LOOK_PITCH, LOOK_ALONG);
    if (__builtin_fabsf(LOOK_PITCH) < __builtin_fabsf(t)) {
        if (f23 == 0.01f) {
            w->velocity = LOOK_PITCH / DEG_TO_RAD(40.0f);
        }
    }
    if (LOOK_PITCH < t) {
        tab = camera_pitch_step_max_mp;
        if (t < angle_add(LOOK_PITCH, tab[frame_step_count_mp])) {
            v->angle = angle_sub(t, LOOK_PITCH);
        } else {
            v->angle = tab[frame_step_count_mp];
        }
    } else if (t < LOOK_PITCH) {
        if (camera->obj->unk_248 >= 0) {
            tab = camera_pitch_step_max_mp;
            if (angle_add(LOOK_PITCH, -tab[frame_step_count_mp]) < t) {
                v->angle = angle_sub(t, LOOK_PITCH);
            } else {
                v->angle = -tab[frame_step_count_mp];
            }
        } else {
            v->angle = 0.0f;
        }
    } else {
        v->angle = 0.0f;
    }
    if (t < 0.0f) {
        camera->obj->unk_22 = 1;
    }
    vec_rotate_axis(v, v, sp, v->angle);
}
/* localdecomp:end func_L39_0056E140 */
