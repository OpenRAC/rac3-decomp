#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "vu0.h"

typedef struct {
    vu0_q unk_00, v1, v2;
    vu0_q matrix[3];
} DomeBlastOrientation;


/* localdecomp:start func_L39_0051FC18 */
extern struct Moby *moby_spawn(s32, s32);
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

typedef struct {
    /* 0x0000 */ u8 pad_00[0x2524];
    /* 0x2524 */ u8 *unk_2524;
} MpDomeBlastSpawnOwner;

typedef struct {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ f32 unk_0C;
} MpDomeBlastSpawnUnk00;



/* Spawns a class 0x1091 explosion moby at pos for owner a3, storing dir and a2 in its pvars and
   turning it to match the gravity up direction at that point. Returns it, or 0 if none is free. */
struct Moby *mp_dome_blast_spawn(vu0_q *pos, vu0_q *dir, s32 damage_value, MpDomeBlastSpawnOwner *owner)
{
    DomeBlastOrientation local;
    struct Moby *moby = moby_spawn(0x1091, 0x80);
    struct MpDomeBlastVars *pvars = moby->pvar;
    u8 *up_axis;
    f32 half_angle;
    s16 header;

    if (moby != 0) {
        header = 0xFF;
        moby->mode_flags |= 0x100;
        moby->state = 0;
        moby->draw_dist = header;
        moby->update_dist = header;
        *(vu0_q *)&moby->position = *pos;
        *(vu0_q *)&pvars->unk_00 = *dir;
        pvars->damage_value = damage_value;
        pvars->owner = owner;
        if (owner != 0)
            mat3_from_euler_vu0((moby->matrix), owner->unk_2524 + 0xF0);
        else
            mat3_identity((moby->matrix));
        gravity_up_at_mp(&moby->position, &local.v2, 1);
        up_axis = &moby->matrix[2];
        vec_set_length(&local.v2, &local.v2, 1.0f);
        vec3_cross(&local.v1, up_axis, &local.v2);
        half_angle = vec3_dot(up_axis, &local.v2) * 0.5f;
        vec_scale(&local.unk_00, &local.v1, fast_sin(half_angle));
        ((MpDomeBlastSpawnUnk00 *)(&local.unk_00))->unk_0C = fast_cos(half_angle);
        front_mat3_from_quat(&local.unk_00, local.matrix);
        matrix_multiply((moby->matrix), local.matrix, (moby->matrix));
    }
    return moby;
}
/* localdecomp:end func_L39_0051FC18 */
