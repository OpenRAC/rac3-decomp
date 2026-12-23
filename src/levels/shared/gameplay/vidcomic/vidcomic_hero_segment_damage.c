#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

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
} VidcomicSegmentDamage;

typedef struct {
    u8 pad0[0x84];
    f32 f84;
    u8 pad88[0x25C0 - 0x88];
    u8 *p25C0;
} VidcomicSegmentHeroView;
extern VidcomicSegmentHeroView hero;
extern u8 hero_position[];
extern f32 moby_target_size(u8 *obj);
extern void damage_record_init(VidcomicSegmentDamage *s, u8 *o, f32 f, void *pos, s32 a3, s32 a4);
extern void moby_point_position(void *, s32, void *);
extern f32 vec3_dot(void *, void *);
extern f32 vec_length(void *);
extern f32 vec_distance(void *, void *);
extern void vec_scale(f32 *, void *, f32);
extern s32 vidcomic_melee_window_active(void);
extern void damage_queue(void *, void *);

/* Damages the hero if he is within f13 (plus his height term) of the line segment between two
   points on moby a0. The points are t0 and t1 when given, otherwise the moby's points a2 and a3;
   both are flattened to the hero's y first, so the test is two-dimensional in x and z. t2 adds
   0x30000 to the damage flags and skips the `vidcomic_melee_window_active` veto. */
void vidcomic_hero_segment_damage(u8 *moby, void *a1, f32 damage, f32 radius, s32 point_a_index, s32 point_b_index, s32 point_a_override, s32 point_b_override, s32 extra_flags) {
    VidcomicSegmentDamage hit_record;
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

    hero_center = *(V_00347FE8 *)hero_position;
    hero_height = moby_target_size(*(u8 **)(hero_position + 0x2540));
    hero_center.z += hero_height;
    damage_record_init(&hit_record, moby, damage, a1, 1, 0);
    if (extra_flags != 0) {
        hit_record.flags |= 0x30000;
    }
    if (point_a_override != 0) {
        point_a = *(V_00347FE8 *)point_a_override;
    } else {
        moby_point_position(moby, point_a_index, &point_a);
    }
    if (point_b_override != 0) {
        point_b = *(V_00347FE8 *)point_b_override;
    } else {
        moby_point_position(moby, point_b_index, &point_b);
    }
    range = radius + hero_height;
    point_b.y = point_a.y = hero.f84;
    vec_sub_ab(&segment, &point_b, &point_a);
    vec_sub_ab(&to_hero, &hero_center, &point_a);
    vec_scale(&along_segment.x, &segment, vec3_dot(&segment, &to_hero) / vec3_dot(&segment, &segment));
    vec_sub_ab(&off_segment, &to_hero, &along_segment);
    if (vec_distance(&point_a, &hero_center) < range || vec_distance(&point_b, &hero_center) < range
        || (vec_length(&off_segment) < range && 0.0f < vec3_dot(&along_segment, &segment)
            && vec_length(&along_segment) < vec_length(&segment) + hero_height)) {
        vec_sub_ab(&r, moby + 0x10, hero.p25C0 + 0x10);
        if (vidcomic_melee_window_active() == 0 || extra_flags != 0) {
            damage_queue(hero.p25C0, &hit_record);
        }
    }
}
/* localdecomp:end func_L32_00347FE8 */
