#include "common.h"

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
} P_0051E9A8;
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
    P_0051E9A8 *p68;
    u8 pad6C[0x24];
    s32 f90;
    u8 pad94[0x24];
    u8 *fB8;
    u8 padBC[4];
    V4_0051E9A8 vC0;
    u8 padD0[0x10];
    V4_0051E9A8 vE0;
} O_0051E9A8;
extern O_0051E9A8 *func_003C24B0(s32, s32);
extern void func_0038D308(V4_0051E9A8 *, void *);
extern void func_0038D278(V4_0051E9A8 *);
extern void func_0038CF68(V4_0051E9A8 *, void *, f32);
extern void func_0038CE90(V4_0051E9A8 *, V4_0051E9A8 *, V4_0051E9A8 *);
extern f32 func_0038CE68(V4_0051E9A8 *, V4_0051E9A8 *);
extern f32 func_0038D0B0(f32);
extern f32 func_0038D098(f32);
extern void func_0038CE20(V4_0051E9A8 *, V4_0051E9A8 *, f32);
extern void func_0038D810(V4_0051E9A8 *, f32 *);
extern void func_0038D5F0(V4_0051E9A8 *, f32 *, V4_0051E9A8 *);

/* Spawns a class 0x108F explosion moby at a0 for owner a3, storing a1, a2 and the surface normal
   a4 in its pvars and turning it to face along that normal. Returns it, or 0 if none is free. */
O_0051E9A8 *func_L39_0051E9A8(V4_0051E9A8 *pos, V4_0051E9A8 *velocity, s32 damage_value, S_0051E9A8_owner *owner, V4_0051E9A8 *normal) {
    O_0051E9A8 *moby = func_003C24B0(0x108F, 0x80);
    P_0051E9A8 *pvars;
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
            func_0038D308(&moby->vC0, owner->f2524 + 0xF0);
        } else {
            moby->fB8 = 0;
            func_0038D278(&moby->vC0);
        }
        func_0038CF68(&tmp, normal, -1.0f);
        func_0038CE90(&axis, &moby->vE0, &tmp);
        half_angle = func_0038CE68(&moby->vE0, &tmp) * 0.5f;
        func_0038CE20(&rotation, &axis, func_0038D0B0(half_angle));
        rotation.w = func_0038D098(half_angle);
        func_0038D810(&rotation, mat);
        func_0038D5F0(&moby->vC0, mat, &moby->vC0);
    }
    return moby;
}
/* localdecomp:end func_L39_0051E9A8 */
