#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L07_003DC598 */
extern void copy_memory_aligned(void *, void *, s32);
extern f32 lerp(f32, f32, f32);
extern int lerp_int(int, int, f32);

typedef struct {
    f32 unk_00;
    f32 unk_04;
    f32 unk_08;
    f32 unk_0C;
    f32 unk_10;
    u8 unk_14;
    u8 unk_15;
    u8 unk_16;
    u8 unk_17;
    u8 pad[8];
} RopeParams;

/* Blends two rope parameter sets into dst by t, copying one of them outright when t is at an end
   or both are the same. */
void rope_params_lerp(RopeParams *dst, RopeParams *from, RopeParams *to, f32 t) {
    if (from == to || t <= 0.0f) {
        copy_memory_aligned(dst, from, 0x20);
    } else if (t >= 1.0f) {
        copy_memory_aligned(dst, to, 0x20);
    } else {
        dst->unk_00 = lerp(from->unk_00, to->unk_00, t);
        dst->unk_04 = lerp(from->unk_04, to->unk_04, t);
        dst->unk_08 = lerp(from->unk_08, to->unk_08, t);
        dst->unk_0C = lerp(from->unk_0C, to->unk_0C, t);
        dst->unk_10 = lerp(from->unk_10, to->unk_10, t);
        dst->unk_14 = lerp_int(from->unk_14, to->unk_14, t);
        dst->unk_15 = lerp_int(from->unk_15, to->unk_15, t);
        dst->unk_16 = lerp_int(from->unk_16, to->unk_16, t);
        dst->unk_17 = lerp_int(from->unk_17, to->unk_17, t);
    }
}
/* localdecomp:end func_L07_003DC598 */

/* localdecomp:start func_L07_003DC6E8 */



typedef struct {
    u8 unk_00[0xE0];
    vu0_q position;
    u8 unk_F0[0x25C0 - 0xF0];
    struct Moby *unk_25C0;
} RopeHeroTarget;

extern f32 vec_distance_squared(void *, void *);
extern void rope_hit_test(struct Moby *, struct Moby *, vu0_q *, f32);
extern struct Moby *attack_target_mobys[];
extern struct Hero hero;

typedef struct {
    /* 0x000 */ u8 pad_00[0x11C];
    /* 0x11C */ f32 damage;
} RopeParamsLerpPvars;


/* Tests every moby in the target list, except the rope's owner, and then the hero against the
   rope. */
void rope_hit_targets(struct Moby *rope) {
    f32 reach_sq;
    s32 i;
    struct Moby *target;
    vu0_q position;

    reach_sq = vec_distance_squared(rope->pvar, rope->pvar + 0x70);
    for (i = 0; (target = attack_target_mobys[i]) != 0; i++) {
        if (target != rope->parent) {
            position = *(vu0_q *)&target->position;
            rope_hit_test(rope, target, &position, reach_sq);
        }
    }
    position = (*(RopeHeroTarget *)&hero).position;
    rope_hit_test(rope, hero.body_moby, &position, reach_sq);
}
/* localdecomp:end func_L07_003DC6E8 */

/* localdecomp:start func_L07_003DC790 */
/* If a position within reach of the rope's base lies within 1 unit of the rope, queues damage on
   the target, pushing it the way that part of the rope is moving. */
void rope_hit_test(struct Moby *rope, struct Moby *target, vu0_q *position, f32 reach_sq) {
    extern f32 dist2_xy(void *, void *);
    extern f32 vec_distance_squared(void *, void *);
    extern void segment_closest_point(void *, void *, void *, void *);
    extern void vec_scale(void *, void *, f32);
    extern void damage_queue_add(void *, void *, s32, void *, void *, f32);
    vu0_q direction, projected, point;
    u8 *pvars=rope->pvar;
    s32 point_address=(s32)&point;
    s32 projected_address;
    s32 direction_address;
    s32 best=0;
    s32 i, neighbor, offset;
    u8 *cur;
    f32 closest_sq, d, prev;
    point=*position;
    closest_sq=dist2_xy((void *)point_address,(u8 *)rope+0x10);
    if (reach_sq < closest_sq) return;
    cur=pvars+16;
    i=1;
    projected_address=(s32)&projected;
    for (;i<7;i++,cur+=16) {
        d=dist2_xy((void *)point_address,cur);
        if (d<closest_sq) { closest_sq=d; best=i; }
    }
    offset=best*16;
    prev=dist2_xy((void *)point_address,pvars+(offset-16));
    neighbor=best+1;
    d=dist2_xy((void *)point_address,pvars+(offset+16));
    if (prev<d) neighbor=best-1;
    segment_closest_point((void *)projected_address,pvars+best*16,pvars+neighbor*16,(void *)point_address);
    d=vec_distance_squared((void *)point_address,(void *)projected_address);
    if (1.0f < d) return;
    __asm__ __volatile__("lqc2 $vf1, 0x80(%0)\n\tlqc2 $vf2, 0(%0)" : : "r"(pvars+best*16) : "vf1", "vf2");
    direction_address=(s32)&direction;
    __asm__ __volatile__("vsub.xyz $vf2, $vf2, $vf1" : : : "vf1", "vf2");
    __asm__("sqc2 $vf2, %0" : "=m"(direction) : : "vf2");
    vec_scale((void *)direction_address,(void *)direction_address,1.0f);
    damage_queue_add(target,rope,0x10001,(void *)projected_address,(void *)direction_address,((RopeParamsLerpPvars *)pvars)->damage);
}
/* localdecomp:end func_L07_003DC790 */

/* localdecomp:start func_L07_003DC940 */
extern void rope_segment_draw(void *, void *, void *);
extern f32 rand_range(f32, f32);
extern void ribbon_l07_draw(void *, s32, s32, s32, s32, s32, f32, f32);

/* Draws the rope: scrolls its texture, draws the glow along each of the seven segments and then
   a ribbon through the points, wider when moby byte 0x95 is 1. */
void rope_draw(struct Moby *moby)
{
    struct Rope2Vars *pvars;
    s32 i;
    vu0_q *point;
    f32 width, width_ratio;
    vu0_q a, b;

    if (moby == 0 || moby->state == 0xFE || moby->state == 0xFD) {
        return;
    }
    pvars = moby->pvar;
    pvars->unk_120 += 0.1f;
    if (pvars->unk_120 >= 4.0f) {
        pvars->unk_120 -= 4.0f;
    }
    point = (vu0_q *)&pvars->unk_00[16];
    for (i = 0; i < 7; i++) {
        a = point[-1];
        b = point[0];
        point++;
        rope_segment_draw(moby, &a, &b);
    }
    width = rand_range(0.03f, 0.05f);
    width_ratio = rand_range(3.0f, 5.0f);
    if (moby->behavior == 1) {
        width = rand_range(0.05f, 0.07f);
        width_ratio = rand_range(3.0f, 5.0f);
    }
    ribbon_l07_draw(pvars, 7, 79, 0x7F7F7F, 0xFF2020, 0, width, width_ratio);
}
/* localdecomp:end func_L07_003DC940 */
