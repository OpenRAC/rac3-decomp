#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u128_t v0, v1, v2;
    u128_t matrix[3];
} DomeBlastOrientation;

typedef struct __attribute__((packed)) { s32 values[2]; } Pair;

/* localdecomp:start func_L39_0051FC18 */
extern u8 *moby_spawn(s32, s32);
extern void mat3_from_euler_vu0(void *, void *);
extern void mat3_identity(void *);
extern void gravity_up_at_mp(void *, void *, s32);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern f32 vec3_dot(void *, void *);
extern f32 fast_sin(f32);
extern void vec_scale(void *, void *, f32);
extern f32 fast_cos(f32);
extern void front_mat3_from_quat(void *, void *);
extern void matrix_multiply(void *, void *, void *);

/* Spawns a class 0x1091 explosion moby at pos for owner a3, storing dir and a2 in its pvars and
   turning it to match the gravity up direction at that point. Returns it, or 0 if none is free. */
u8 *mp_dome_blast_spawn(u128_t *pos, u128_t *dir, s32 damage_value, u8 *owner)
{
    DomeBlastOrientation local;
    u8 *moby = moby_spawn(0x1091, 0x80);
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *up_axis;
    f32 half_angle;
    s16 header;

    if (moby != 0) {
        header = 0xFF;
        *(u16 *)(moby + 0x34) |= 0x100;
        moby[0x20] = 0;
        *(s16 *)(moby + 0x32) = header;
        moby[0x30] = header;
        *(u128_t *)(moby + 0x10) = *pos;
        *(u128_t *)pvars = *dir;
        *(s32 *)(pvars + 0x2C) = damage_value;
        *(u8 **)(pvars + 0x30) = owner;
        if (owner != 0)
            mat3_from_euler_vu0((moby + 0xC0), *(u8 **)(owner + 0x2524) + 0xF0);
        else
            mat3_identity((moby + 0xC0));
        gravity_up_at_mp(moby + 0x10, &local.v2, 1);
        up_axis = moby + 0xE0;
        vec_set_length(&local.v2, &local.v2, 1.0f);
        vec3_cross(&local.v1, up_axis, &local.v2);
        half_angle = vec3_dot(up_axis, &local.v2) * 0.5f;
        vec_scale(&local.v0, &local.v1, fast_sin(half_angle));
        *(f32 *)((u8 *)&local.v0 + 12) = fast_cos(half_angle);
        front_mat3_from_quat(&local.v0, local.matrix);
        matrix_multiply((moby + 0xC0), local.matrix, (moby + 0xC0));
    }
    return moby;
}
/* localdecomp:end func_L39_0051FC18 */
