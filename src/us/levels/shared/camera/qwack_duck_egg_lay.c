#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_camera.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/hero.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/hero.h"
extern f32 rand_range_us(f32, f32);
extern void qwack_duck_egg_lay_us(struct Moby *);
extern f32 angle_add_us(f32, f32);
extern s32 rand_int_us(s32, s32);


/* localdecomp:start func_L01_003D22B0 */
#include "vu0.h"
/*
 * Lays an egg: throws it backward and upward from just above the duck with a random angle and
 * speed, sets the delay, and copies the duck's +0xB8 to the egg.
 */
void qwack_duck_egg_lay_us(struct Moby *obj)
{
    extern void gravity_up(u8 *, f32 *);
    extern void vec_set_length_us(vu0_v4 *, vu0_v4 *, f32);
    extern void vec3_cross_us(void *, void *, void *);
    extern f32 rand_range_us(f32, f32);
    extern f32 angle_add_us(f32, f32);
    extern void dir_from_angles_us(void *, f32, f32, f32);
    extern void vec_rotate_by_matrix_us(void *, void *, void *);
    extern s32 rand_int_us(s32, s32);
    extern u8 *moby_1c59_piece_spawn_us(void *, void *, s32, s32, s32);
    vu0_v4 basis[3], perp, velocity, pos;
    struct QwackDuckEggLayVars *state = obj->pvar;
    f32 heading, elevation, speed;
    struct Moby *spawn;
    gravity_up(&obj->position, (f32 *)&basis[2]);
    perp.x = basis[2].z;
    perp.y = basis[2].z;
    perp.z = -(basis[2].x + basis[2].y);
    vec_set_length_us(&basis[0], &perp, 1.0f);
    vec3_cross_us(&basis[1], &basis[0], &basis[2]);
    basis[0].w = basis[1].w = basis[2].w = 0.0f;
    speed = rand_range_us(160.0f, 200.0f);
    heading = angle_add_us(obj->rotation.z, speed * DEG_TO_RAD(1.0f));
    elevation = rand_range_us(DEG_TO_RAD(10.0f), DEG_TO_RAD(50.0f));
    speed = rand_range_us(2.0f, 5.0f);
    dir_from_angles_us(&velocity, speed * NTSC_FRAME_TIME, heading, elevation);
    velocity.w = 0.0f;
    vec_rotate_by_matrix_us(&velocity, &velocity, basis);
    state->unk_18C = (rand_int_us(60, 120));
    gravity_up(&obj->position, &pos);
    vec_set_length_us(&pos, &pos, 0.75f);
    vec_add_ba(&pos, &obj->position, &pos);
    spawn = moby_1c59_piece_spawn_us(&pos, &velocity, 0, 0, 0);
    if (spawn != 0) spawn->parent = obj->parent;
}
/* localdecomp:end func_L01_003D22B0 */
