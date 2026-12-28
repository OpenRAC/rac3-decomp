#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"


void func_L01_0031C770(u8 *a0, u8 *a1, s8 *a2, s32 a3);
#define CHK(m) ((m) != 0 && ((struct Moby *)(m))->pclass != 0 && ((struct Moby *)(m))->pclass->kind == 18)
extern f32 rand_range_us(f32, f32);
extern void vec_set_length_us(f32 *, s32, f32);
/* localdecomp:start func_L01_0031D6C0 */
extern void moby_play_sound_us(s32, s32, struct Moby *);
extern void explosion_spawn_us(float, u8 *,
                              s32, s32, s32, s32, s32, s32, s32,
                              s32, s32, s32, s32, s32, s32, s32,
                              s32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                              float, float, float);
extern void gravity_up(u8 *, float *);
extern void vec3_cross_us(float *, float *, float *);
extern float rand_angle_us(void);
extern float rand_range_us(float, float);
extern void dir_from_angles_us(float *, float, float, float);
extern void vec_rotate_by_matrix_us(float *, float *, float *);
extern u8 *bouncer_bomblet_spawn_us(u8 *, float *, s32, s32, s32);
extern void projectile_curve_release(s32);
extern s32 carry_platform_us;
__asm__(".extern D_L01_001DC8B4, 4");
extern s32 bouncer_bomblet_count_us;

/*
 * Plays a sound, spawns two bursts of effect particles, then fires a ring of bouncer_bomblet_spawn
 * fragments in random directions around the up axis, finishing with a call that takes the state's
 * value.
 */
void bouncer_canister_burst_us(struct Moby *object) {
    int i;
    float basis[3][4];
    float perpendicular[4];
    float direction[4];
    struct BouncerCanisterVars *state = object->pvar;
    struct Moby *fragment;
    float strength;
    float heading;
    float elevation;
    float speed;
    int j;

    moby_play_sound_us(0, 0, object);
    strength = 0.7f;
    for (j = 0; j < 2; j++) {
        explosion_spawn_us(strength, &object->position, 1, 14, 10, 15, 10, 20, 0,
                          1, 0, 1, 0, 0, 0, 0, carry_platform_us, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                          0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0.0f, 0.0f, 0.0f);
        strength += 0.3f;
    }
    gravity_up(&object->position,basis[2]);
    perpendicular[0] = basis[2][2];
    perpendicular[1] = basis[2][2];
    perpendicular[2] = -(basis[2][0] + basis[2][1]);
    vec_set_length_us(basis[0], perpendicular, 1.0f);
    vec3_cross_us(basis[1], basis[0], basis[2]);
    basis[0][3] = basis[1][3] = basis[2][3] = 0.0f;
    for (i = 0; i < bouncer_bomblet_count_us; i++) {
        heading = rand_angle_us();
        if (state->heavy != 0) {
            elevation = rand_range_us(DEG_TO_RAD(40.0f), DEG_TO_RAD(75.0f));
            speed = rand_range_us(4.0f, 12.0f) * NTSC_FRAME_TIME;
        } else {
            elevation = rand_range_us(DEG_TO_RAD(50.0f), DEG_TO_RAD(90.0f));
            speed = rand_range_us(4.0f, 9.0f) * NTSC_FRAME_TIME;
        }
        dir_from_angles_us(direction, speed, heading, elevation);
        direction[3] = 0.0f;
        vec_rotate_by_matrix_us(direction, direction, basis[0]);
        fragment = bouncer_bomblet_spawn_us(&object->position,direction, i, state->heavy, 0);
        if (fragment != 0) fragment->parent = object->parent;
    }
    projectile_curve_release(state->curve);
}
/* localdecomp:end func_L01_0031D6C0 */
