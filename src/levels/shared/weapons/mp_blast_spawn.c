#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"

/* localdecomp:start func_L39_0051E9A8 */
typedef struct S_0051E9A8_owner {
    s32 collector_uid;
    u8 pad4[0x2520];
    u8 *body_moby;
} S_0051E9A8_owner;
typedef struct {
    vu0_v4 v;
    u8 pad10[0x1C];
    s32 damage;
    S_0051E9A8_owner *owner;
    u8 pad34[0xC];
    vu0_v4 unk_40;
} MpBlastSpawnVars;
extern struct Moby *moby_spawn(s32, s32);
extern void mat3_from_euler_vu0(vu0_v4 *, void *);
extern void mat3_identity(vu0_v4 *);
extern void vec_set_length(vu0_v4 *, void *, f32);
extern void vec3_cross(vu0_v4 *, vu0_v4 *, vu0_v4 *);
extern f32 vec3_dot(vu0_v4 *, vu0_v4 *);
extern f32 fast_sin(f32);
extern f32 fast_cos(f32);
extern void vec_scale(vu0_v4 *, vu0_v4 *, f32);
extern void front_mat3_from_quat(vu0_v4 *, f32 *);
extern void matrix_multiply(vu0_v4 *, f32 *, vu0_v4 *);

/* Spawns a class 0x108F explosion moby at a0 for owner a3, storing a1, a2 and the surface normal
   a4 in its pvars and turning it to face along that normal. Returns it, or 0 if none is free. */
struct Moby *mp_blast_spawn(vu0_v4 *pos, vu0_v4 *velocity, s32 damage_value, S_0051E9A8_owner *owner, vu0_v4 *normal) {
    struct Moby *moby = moby_spawn(0x108F, 0x80);
    MpBlastSpawnVars *pvars;
    vu0_v4 rotation;
    vu0_v4 axis;
    vu0_v4 tmp;
    f32 mat[12];
    f32 half_angle;

    if (moby != 0) {
        moby->state = 0;
        moby->draw_dist = 255;
        moby->update_dist = 255;
        moby->mode_flags |= 0x100;
        pvars = *(MpBlastSpawnVars **)&moby->pvar;
        moby->position = *pos;
        pvars->v = *velocity;
        pvars->unk_40 = *normal;
        pvars->damage = damage_value;
        pvars->owner = owner;
        *(s32 *)&moby->guber = owner->collector_uid;
        if (owner != 0) {
            *(u8 **)&moby->parent = owner->body_moby;
            mat3_from_euler_vu0(&moby->matrix[0], owner->body_moby + 0xF0);
        } else {
            *(u8 **)&moby->parent = 0;
            mat3_identity(&moby->matrix[0]);
        }
        vec_set_length(&tmp, normal, -1.0f);
        vec3_cross(&axis, &moby->matrix[2], &tmp);
        half_angle = vec3_dot(&moby->matrix[2], &tmp) * 0.5f;
        vec_scale(&rotation, &axis, fast_sin(half_angle));
        rotation.w = fast_cos(half_angle);
        front_mat3_from_quat(&rotation, mat);
        matrix_multiply(&moby->matrix[0], mat, &moby->matrix[0]);
    }
    return moby;
}
/* localdecomp:end func_L39_0051E9A8 */
