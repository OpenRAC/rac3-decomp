#include "common.h"

/* localdecomp:start func_L32_00347FE8 */
#include "vu0.h"

typedef int u128_t_00347FE8 __attribute__((mode(TI)));
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_00347FE8;
typedef struct {
    V_00347FE8 v;
    u8 *o;
    s32 flags;
    u8 pad[0x14];
} S_00347FE8;

typedef struct {
    u8 pad0[0x84];
    f32 f84;
    u8 pad88[0x25C0 - 0x88];
    u8 *p25C0;
} G_00347FE8;
extern G_00347FE8 D_001A4BE0;
extern u8 D_001A4C60[];
extern f32 func_L30_0034CE78(u8 *obj);
extern void func_L30_0034CC28(S_00347FE8 *s, u8 *o, f32 f, void *pos, s32 a3, s32 a4);
extern void func_003C2F58(void *, s32, void *);
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038CEA8(void *);
extern f32 func_0038CF00(void *, void *);
extern void func_0038CE20(f32 *, void *, f32);
extern s32 func_L30_004E5370(void);
extern void func_L01_00446978(void *, void *);

/* Damages the hero if he is within f13 (plus his height term) of the line segment between two
   points on moby a0. The points are t0 and t1 when given, otherwise the moby's points a2 and a3;
   both are flattened to the hero's y first, so the test is two-dimensional in x and z. t2 adds
   0x30000 to the damage flags and skips the func_L30_004E5370 veto. */
void func_L32_00347FE8(u8 *moby, void *a1, f32 damage, f32 radius, s32 point_a_index, s32 point_b_index, s32 point_a_override, s32 point_b_override, s32 extra_flags) {
    S_00347FE8 hit_record;
    V_00347FE8 point_a;
    V_00347FE8 point_b;
    V_00347FE8 segment;
    V_00347FE8 along_segment;
    V_00347FE8 off_segment;
    V_00347FE8 to_hero;
    V_00347FE8 hero_center;
    V_00347FE8 r;
    f32 hero_height;
    f32 range;

    hero_center = *(V_00347FE8 *)D_001A4C60;
    hero_height = func_L30_0034CE78(*(u8 **)(D_001A4C60 + 0x2540));
    hero_center.z += hero_height;
    func_L30_0034CC28(&hit_record, moby, damage, a1, 1, 0);
    if (extra_flags != 0) {
        hit_record.flags |= 0x30000;
    }
    if (point_a_override != 0) {
        point_a = *(V_00347FE8 *)point_a_override;
    } else {
        func_003C2F58(moby, point_a_index, &point_a);
    }
    if (point_b_override != 0) {
        point_b = *(V_00347FE8 *)point_b_override;
    } else {
        func_003C2F58(moby, point_b_index, &point_b);
    }
    range = radius + hero_height;
    point_b.y = point_a.y = D_001A4BE0.f84;
    vec_sub_ab(&segment, &point_b, &point_a);
    vec_sub_ab(&to_hero, &hero_center, &point_a);
    func_0038CE20(&along_segment.x, &segment, func_0038CE68(&segment, &to_hero) / func_0038CE68(&segment, &segment));
    vec_sub_ab(&off_segment, &to_hero, &along_segment);
    if (func_0038CF00(&point_a, &hero_center) < range || func_0038CF00(&point_b, &hero_center) < range
        || (func_0038CEA8(&off_segment) < range && 0.0f < func_0038CE68(&along_segment, &segment)
            && func_0038CEA8(&along_segment) < func_0038CEA8(&segment) + hero_height)) {
        vec_sub_ab(&r, moby + 0x10, D_001A4BE0.p25C0 + 0x10);
        if (func_L30_004E5370() == 0 || extra_flags != 0) {
            func_L01_00446978(D_001A4BE0.p25C0, &hit_record);
        }
    }
}
/* localdecomp:end func_L32_00347FE8 */
