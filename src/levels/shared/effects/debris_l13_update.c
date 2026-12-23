#include "common.h"
#include "names/levels/data_13.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_13.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L13_00336530 */
#include "vu0.h"

typedef struct {
    vu0_v4 velocity;      /* 0x00 */
    vu0_v4 spin;          /* 0x10 */
    vu0_v4 center_offset; /* 0x20 */
    s32 timer;            /* 0x30 */
    s32 flags;            /* 0x34 */
    f32 gravity;          /* 0x38 */
} DebrisL13Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;     /* 0x10 */
    u8 state;       /* 0x20 */
    u8 pad21[2];
    u8 alpha;       /* 0x23 */
    u8 pad24[0x10];
    u16 flags;      /* 0x34 */
    u8 pad36[0x32];
    DebrisL13Vars *vars; /* 0x68 */
    u8 pad6C[0x54];
    struct { vu0_v4 r[4]; } mtx; /* 0xC0 */
} M_00336530;

extern u8 zero_vector[] __attribute__((section(".sdata")));
extern vu0_v4 coll_hit_normal;
extern s32 timer_tick(void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void mat3_from_euler_vu0(void *, void *);
extern void matrix_multiply(void *, void *, void *);
extern s32 coll_sphere_push(void *, f32, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 vec_length(void *);
extern f32 vec3_dot(void *, void *);
extern void vec_reflect(void *, void *, void *);
extern void vec3_cross(void *, void *, void *);
extern void quaternion_from_axis_angle(void *, void *, f32);
extern void mat4_from_quat_frontbin(void *, void *);
extern void matrix_to_angles(void *, void *);
extern void moby_remove(void *);
extern void explosion_l13_fireball_burst(void *, void *, f32, f32, s32);
extern void blast_pieces_spawn(void *, void *, void *, f32, f32, s32, s32, s32, s32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32);

/* Update of a tumbling debris piece: it falls and spins about its center, bouncing off the
   world, until it blows up (state 2) or times out and fades (states 1 and 3). */
void debris_l13_update(M_00336530 *moby) {
    DebrisL13Vars *pvars = moby->vars;
    vu0_v4 center;
    vu0_v4 spin_matrix[3];
    vu0_v4 new_center;
    vu0_v4 shift;
    vu0_v4 next_center;
    vu0_v4 axis_matrix[4];
    vu0_v4 push;
    vu0_v4 spin_axis;
    f32 radius;
    f32 speed;
    f32 normal_speed;

    switch (moby->state) {
    case 0:
        moby_remove(moby);
        return;
    case 1:
        if (timer_tick(&pvars->timer)) {
            moby->state = 3;
            pvars->timer = 8;
            moby->flags |= 0x2000;
            return;
        }
        break;
    case 2:
        vec_rotate_by_matrix(&center, &pvars->center_offset, &moby->mtx);
        vec_add_ab(&center, &center, &moby->pos);
        if (pvars->flags & 2) {
            explosion_l13_fireball_burst(moby, &center, 0.3f, 10.0f, -1);
        } else {
            blast_pieces_spawn(moby, zero_vector, &center, 0.0f, 0.0f, 5, 3, 5, -1, 1.0f, 0.5f, 9.0f, 0.333f, 0.0f, 0, 0, -1, 0, 0x1010001);
        }
        moby_remove(moby);
        return;
    case 3:
        if (timer_tick(&pvars->timer)) {
            moby_remove(moby);
            return;
        }
        moby->alpha = (s32)(((f32)pvars->timer / 8.666667f) * 128.0f);
        break;
    }

    mat3_from_euler_vu0(spin_matrix, &pvars->spin);
    vec_rotate_by_matrix(&center, &pvars->center_offset, &moby->mtx);
    matrix_multiply(&moby->mtx, spin_matrix, &moby->mtx);
    vec_rotate_by_matrix(&new_center, &pvars->center_offset, &moby->mtx);
    vec_sub_ba(&shift, &new_center, &center);
    vec_sub_ab(&moby->pos, &moby->pos, &shift);
    vec_add_ba(&moby->pos, &moby->pos, &pvars->velocity);
    radius = pvars->center_offset.w;
    pvars->velocity.z = pvars->velocity.z - pvars->gravity;
    vec_rotate_by_matrix(&next_center, &pvars->center_offset, &moby->mtx);
    vec_add_ab(&next_center, &next_center, &moby->pos);
    if (coll_sphere_push(&next_center, radius, 0, moby)) {
        vec_set_length(&coll_hit_normal, &coll_hit_normal, 1.0f);
        speed = vec_length(pvars);
        normal_speed = vec3_dot(pvars, &coll_hit_normal);
        if (normal_speed < 0.0f) {
            vec_reflect(pvars, pvars, &coll_hit_normal);
            vec_set_length(&push, &coll_hit_normal, normal_speed * 0.5f);
            vec_add_ba(pvars, pvars, &push);
            vec_set_length(pvars, pvars, speed);
            vec3_cross(&spin_axis, &coll_hit_normal, pvars);
            vec_set_length(&spin_axis, &spin_axis, 1.0f);
            quaternion_from_axis_angle(&spin_axis, &spin_axis, vec_length(&pvars->spin));
            mat4_from_quat_frontbin(&spin_axis, axis_matrix);
            matrix_to_angles(axis_matrix, &pvars->spin);
        }
    }
}
/* localdecomp:end func_L13_00336530 */
