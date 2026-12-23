#include "common.h"

typedef struct S_L02_003532F0 {
    f32 x;
    f32 y;
    u8 pad08[0xC];
    s32 state;
    f32 t18;
    f32 t1C;
} S_L02_003532F0;
typedef struct T_L02_003532F0 {
    f32 thr;
    f32 pad[6];
} T_L02_003532F0;
typedef struct O_L02_003532F0 {
    u8 pad00[0x20];
    s32 count;
    u8 pad24[0xC];
    f32 vx;
    f32 vy;
} O_L02_003532F0;

typedef struct B_L02_00352C80 {
    s32 id;
    u8 pad04[0x1C];
    s32 cnt20;
    s32 a24;
    s32 a28;
    s32 r2C;
    u8 pad30[0x10];
    s32 cnt40;
    s32 a44;
    s32 a48;
    s32 r4C;
    s32 flag50;
    f32 f54;
    f32 f58;
} B_L02_00352C80;
typedef struct A_L02_00352C80 {
    u8 pad00[0x20];
    u8 b20;
    u8 pad21[0x47];
    B_L02_00352C80 *sub;
} A_L02_00352C80;

/* declared by functions of L02_00352C80.c, which this file was cut from */
extern void func_L02_00352DF0(A_L02_00352C80 *, B_L02_00352C80 *);

/* localdecomp:start func_L02_00352DF0 */
#include "vu0.h"
extern void func_0038D308(void *, void *);
extern f32 func_003C3D30(void *, s32, s32, f32);
extern f32 func_0038CEA8(void *);
extern void func_L01_004450F0(void *, s32, s32);
extern u8 *D_L02_001DEA80;
extern f32 D_L02_001DCF80;
__asm__(".extern D_L02_001DCF80, 4");

/* Initializes the effect emitter: orients it, caps the splash pool at 32 and empties it,
   optionally snaps it to the ground, takes its position from a cuboid if one is set, sets its
   draw distance and converts the drift speeds to per frame. */
void func_L02_00352DF0(A_L02_00352C80 *moby, B_L02_00352C80 *pvars) {
    u8 *o = (u8 *)moby;
    u8 *s = (u8 *)pvars;
    vu0_v4 vec;
    f32 draw_dist;
    s32 i;
    u8 *cuboid;

    func_0038D308(o + 0xC0, o + 0xF0);
    if (pvars->cnt20 > 32) {
        pvars->cnt20 = 32;
    }
    pvars->r2C = 0;
    pvars->r4C = 0;
    pvars->f58 = 0;
    if (s[9]) {
        *(f32 *)(o + 0x18) = func_003C3D30(o + 0x10, 0, 0, 0.5f);
    }
    if (*(s32 *)(s + 0x10) != -1) {
        cuboid = D_L02_001DEA80 + (*(s32 *)(s + 0x10) << 7);
        *(f32 *)(o + 0x10) = *(f32 *)(cuboid + 0x30);
        *(f32 *)(o + 0x14) = *(f32 *)(cuboid + 0x34);
        vec_add_ab(&vec, cuboid, cuboid + 0x10);
        draw_dist = func_0038CEA8(&vec) + *(f32 *)(s + 4) + D_L02_001DCF80;
    } else {
        draw_dist = *(f32 *)(s + 4) + *(f32 *)(s + 0x14) + D_L02_001DCF80;
    }
    *(s16 *)(o + 0x32) = (s32)draw_dist;
    if (draw_dist > 255.0f) {
        draw_dist = 255.0f;
    }
    o[0x30] = (s32)draw_dist;
    for (i = 0; i < pvars->cnt20; i++) {
        *(s32 *)(s + 0x74 + i * 0x20) = -1;
    }
    *(f32 *)(s + 0x30) *= 0.020000001f;
    *(f32 *)(s + 0x34) *= 0.020000001f;
    func_L01_004450F0(moby, 1, -1);
}
/* localdecomp:end func_L02_00352DF0 */

/* localdecomp:start func_L02_00352F60 */
#include "vu0.h"
typedef struct {
    u8 pad00[4];
    f32 range;
    u16 flags;
    u8 pad0A[6];
    s32 cuboid_index;
    f32 radius;
} S_00352F60;
typedef struct {
    u8 v00[0x10];
    u8 v10[0x20];
    u8 v30[8];
    f32 f38;
} R_00352F60;
__asm__(".extern D_L02_001DCF8C, 4");
extern f32 D_L02_001DCF8C;
extern u8 *D_L02_001DEA80;
typedef struct {
    vu0_v4 pos;
    vu0_v4 v10;
    vu0_v4 dir;
} C_00352F60;
extern C_00352F60 D_L02_001E1280;
extern f32 func_003824E0(f32, f32);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_00382538(void);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_L01_0040E4C0(void *);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038CE68(void *, void *);
extern f32 func_003C3D30(void *, s32, s32, f32);
extern s32 func_003D5630(void);
extern s32 func_L02_003E6F38(f32, f32, f32);

/* Picks a random spawn point for the emitter, inside its cuboid or around its own position.
   Returns 1 with the point, -1 if the point is too far from or outside the view, and 0 if the
   camera height is out of range or the ground there does not qualify. */
s32 func_L02_00352F60(A_L02_00352C80 *moby, B_L02_00352C80 *pvars, void *point, f32 range_scale) {
    S_00352F60 *params = (S_00352F60 *)pvars;
    R_00352F60 *cuboid;
    vu0_v4 to_point;
    vu0_v4 tmp;
    f32 range;
    f32 height_diff;
    f32 ground_height;
    s32 material;

    cuboid = 0;
    ground_height = 0.0f;
    range = range_scale * params->range;
    if (params->cuboid_index != -1) {
        cuboid = (R_00352F60 *)(D_L02_001DEA80 + (params->cuboid_index << 7));
        height_diff = fabs_asm(((f32 *)&D_L02_001E1280.pos)[2] - cuboid->f38);
    } else {
        height_diff = fabs_asm(((f32 *)&D_L02_001E1280.pos)[2] - *(f32 *)((u8 *)moby + 0x18));
    }
    if (range < height_diff) {
        return 0;
    }
    if (params->cuboid_index != -1) {
        func_0038CE20(point, cuboid->v00, func_003824E0(-1.0f, 1.0f));
        func_0038CE20(&tmp, cuboid->v10, func_003824E0(-1.0f, 1.0f));
        vec_add_ba(point, &tmp, point);
        vec_add_ab(point, point, cuboid->v30);
    } else {
        ((f32 *)point)[0] = func_0038D098(func_00382538()) * params->radius;
        ((f32 *)point)[1] = func_0038D0B0(func_00382538()) * params->radius;
        ((s32 *)point)[2] = 0;
        vec_add_ab(point, point, (u8 *)moby + 0x10);
    }
    vec_sub_ab(&to_point, point, &D_L02_001E1280.pos);
    if (func_L01_0040E4C0(&to_point) > range * range) {
        return -1;
    }
    func_0038CF68(&to_point, &to_point, 1.0f);
    if (func_0038CE68(&to_point, &D_L02_001E1280.dir) < D_L02_001DCF8C) {
        return -1;
    }
    if (params->flags != 0) {
        ground_height = func_003C3D30(point, 0, 0, 0.5f);
    }
    if (((u8 *)&params->flags)[0] != 0) {
        material = func_003D5630();
        switch (material) {
        case 0:
        case 1:
        case 3:
        case 11:
            break;
        default:
            return 0;
        }
    }
    if (((u8 *)&params->flags)[1] != 0 && func_L02_003E6F38(ground_height, *(f32 *)((u8 *)moby + 0x18), 0.01f) == 0) {
        return 0;
    }
    return 1;
}
/* localdecomp:end func_L02_00352F60 */
