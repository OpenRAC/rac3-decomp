#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0051E9A8 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_0051E9A8;
typedef struct S_0051E9A8_owner {
    s32 f0;
    u8 pad4[0x2520];
    u8 *f2524;
} S_0051E9A8_owner;
typedef struct {
    V4_0051E9A8 v;
    u8 pad10[0x1C];
    s32 f2C;
    S_0051E9A8_owner *f30;
    u8 pad34[0xC];
    V4_0051E9A8 v40;
} MpBlastSpawnVars;
typedef struct {
    u8 pad0[0x10];
    V4_0051E9A8 v10;
    u8 b20;
    u8 pad21[0xF];
    u8 b30;
    u8 pad31;
    s16 s32;
    u16 flags;
    u8 pad36[0x32];
    MpBlastSpawnVars *p68;
    u8 pad6C[0x24];
    s32 f90;
    u8 pad94[0x24];
    u8 *fB8;
    u8 padBC[4];
    V4_0051E9A8 vC0;
    u8 padD0[0x10];
    V4_0051E9A8 vE0;
} MpBlastSpawnMoby;
extern MpBlastSpawnMoby *moby_spawn(s32, s32);
extern void mat3_from_euler_vu0(V4_0051E9A8 *, void *);
extern void mat3_identity(V4_0051E9A8 *);
extern void vec_set_length(V4_0051E9A8 *, void *, f32);
extern void vec3_cross(V4_0051E9A8 *, V4_0051E9A8 *, V4_0051E9A8 *);
extern f32 vec3_dot(V4_0051E9A8 *, V4_0051E9A8 *);
extern f32 fast_sin(f32);
extern f32 fast_cos(f32);
extern void vec_scale(V4_0051E9A8 *, V4_0051E9A8 *, f32);
extern void front_mat3_from_quat(V4_0051E9A8 *, f32 *);
extern void matrix_multiply(V4_0051E9A8 *, f32 *, V4_0051E9A8 *);

/* Spawns a class 0x108F explosion moby at a0 for owner a3, storing a1, a2 and the surface normal
   a4 in its pvars and turning it to face along that normal. Returns it, or 0 if none is free. */
MpBlastSpawnMoby *mp_blast_spawn(V4_0051E9A8 *pos, V4_0051E9A8 *velocity, s32 damage_value, S_0051E9A8_owner *owner, V4_0051E9A8 *normal) {
    MpBlastSpawnMoby *moby = moby_spawn(0x108F, 0x80);
    MpBlastSpawnVars *pvars;
    V4_0051E9A8 rotation;
    V4_0051E9A8 axis;
    V4_0051E9A8 tmp;
    f32 mat[12];
    f32 half_angle;

    if (moby != 0) {
        moby->b20 = 0;
        moby->s32 = 255;
        moby->b30 = 255;
        moby->flags |= 0x100;
        pvars = moby->p68;
        moby->v10 = *pos;
        pvars->v = *velocity;
        pvars->v40 = *normal;
        pvars->f2C = damage_value;
        pvars->f30 = owner;
        moby->f90 = owner->f0;
        if (owner != 0) {
            moby->fB8 = owner->f2524;
            mat3_from_euler_vu0(&moby->vC0, owner->f2524 + 0xF0);
        } else {
            moby->fB8 = 0;
            mat3_identity(&moby->vC0);
        }
        vec_set_length(&tmp, normal, -1.0f);
        vec3_cross(&axis, &moby->vE0, &tmp);
        half_angle = vec3_dot(&moby->vE0, &tmp) * 0.5f;
        vec_scale(&rotation, &axis, fast_sin(half_angle));
        rotation.w = fast_cos(half_angle);
        front_mat3_from_quat(&rotation, mat);
        matrix_multiply(&moby->vC0, mat, &moby->vC0);
    }
    return moby;
}
/* localdecomp:end func_L39_0051E9A8 */
