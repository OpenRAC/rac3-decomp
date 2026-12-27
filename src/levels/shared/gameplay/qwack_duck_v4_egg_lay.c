#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L01_003A0528 */

extern void gravity_up(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern f32 rand_range(f32, f32);
extern f32 angle_add(f32, f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern s32 rand_int(s32, s32);
extern u8 *duck_egg_spawn(void *, void *, s32, s32, s32);

/* Lays one egg from a Qwack-O-Ray V4 duck: spawns it just above the duck along the level's up,
   thrown in a random backward direction, and sets the delay of 60 to 120 frames (at 60 per
   second) before the next. */
void qwack_duck_v4_egg_lay(struct Moby *duck) {
    vu0_v4 v;
    vu0_v4 c;
    vu0_v4 up;
    vu0_v4 b;
    vu0_v4 velocity;
    vu0_v4 position;
    struct QwackDuckV4Vars *pvars;
    struct Moby *egg;
    f32 z;
    f32 yaw;
    f32 pitch;
    f32 spd;

    pvars = duck->pvar;
    gravity_up(&duck->position, &up);
    z = 0.0f;
    b.x = up.z;
    b.y = up.z;
    b.z = -(up.x + up.y);
    vec_set_length(&v, &b, 1.0f);
    vec3_cross(&c, &v, &up);
    up.w = z;
    c.w = z;
    v.w = z;
    spd = rand_range(160.0f, 200.0f);
    yaw = angle_add(duck->rotation.z, spd * 0.017453292f);
    pitch = rand_range(0.17453292f, 0.87266463f);
    spd = rand_range(2.0f, 5.0f);
    dir_from_angles(&velocity, spd * 0.020000001f, yaw, pitch);
    velocity.w = z;
    vec_rotate_by_matrix(&velocity, &velocity, &v);
    pvars->timer_A0 = (rand_int(0x3C, 0x78) * 5 + 2) / 6;
    gravity_up(&duck->position, &position);
    vec_set_length(&position, &position, 0.2f);
    vec_add_ba(&position, &duck->position, &position);
    egg = duck_egg_spawn(&position, &velocity, 0, 0, 0);
    if (egg != 0) {
        egg->parent = duck->parent;
    }
}
/* localdecomp:end func_L01_003A0528 */
