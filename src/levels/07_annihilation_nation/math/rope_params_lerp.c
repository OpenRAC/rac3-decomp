#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L07_003DC598 */
extern void copy_memory_aligned(void *, void *, s32);
extern f32 lerp(f32, f32, f32);
extern int lerp_int(int, int, f32);

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    u8 b14;
    u8 b15;
    u8 b16;
    u8 b17;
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
        dst->f0 = lerp(from->f0, to->f0, t);
        dst->f4 = lerp(from->f4, to->f4, t);
        dst->f8 = lerp(from->f8, to->f8, t);
        dst->fC = lerp(from->fC, to->fC, t);
        dst->f10 = lerp(from->f10, to->f10, t);
        dst->b14 = lerp_int(from->b14, to->b14, t);
        dst->b15 = lerp_int(from->b15, to->b15, t);
        dst->b16 = lerp_int(from->b16, to->b16, t);
        dst->b17 = lerp_int(from->b17, to->b17, t);
    }
}
/* localdecomp:end func_L07_003DC598 */

/* localdecomp:start func_L07_003DC6E8 */
typedef int Q_3DC6E8 __attribute__((mode(TI)));

typedef struct {
    u8 p0[0x10];
    Q_3DC6E8 pos;
} RopeTargetMoby;

typedef struct {
    u8 p0[0x68];
    u8 *f68;
    u8 p6C[0xB8 - 0x6C];
    RopeTargetMoby *fB8;
} RopeMoby;

typedef struct {
    u8 p0[0xE0];
    Q_3DC6E8 aE0;
    u8 pF0[0x25C0 - 0xF0];
    RopeTargetMoby *a25C0;
} RopeHeroTarget;

extern f32 vec_distance_squared(void *, void *);
extern void rope_hit_test(RopeMoby *, RopeTargetMoby *, Q_3DC6E8 *, f32);
extern RopeTargetMoby *attack_target_mobys[];
extern RopeHeroTarget hero;

/* Tests every moby in the target list, except the rope's owner, and then the hero against the
   rope. */
void rope_hit_targets(RopeMoby *rope) {
    f32 reach_sq;
    s32 i;
    RopeTargetMoby *target;
    Q_3DC6E8 position;

    reach_sq = vec_distance_squared(rope->f68, rope->f68 + 0x70);
    for (i = 0; (target = attack_target_mobys[i]) != 0; i++) {
        if (target != rope->fB8) {
            position = target->pos;
            rope_hit_test(rope, target, &position, reach_sq);
        }
    }
    position = hero.aE0;
    rope_hit_test(rope, hero.a25C0, &position, reach_sq);
}
/* localdecomp:end func_L07_003DC6E8 */

/* localdecomp:start func_L07_003DC790 */
/* If a position within reach of the rope's base lies within 1 unit of the rope, queues damage on
   the target, pushing it the way that part of the rope is moving. */
void rope_hit_test(RopeMoby *rope, RopeTargetMoby *target, Q_3DC6E8 *position, f32 reach_sq) {
    extern f32 dist2_xy(void *, void *);
    extern f32 vec_distance_squared(void *, void *);
    extern void segment_closest_point(void *, void *, void *, void *);
    extern void vec_scale(void *, void *, f32);
    extern void damage_queue_add(void *, void *, s32, void *, void *, f32);
    Q_3DC6E8 direction, projected, point;
    u8 *pvars=rope->f68;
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
    damage_queue_add(target,rope,0x10001,(void *)projected_address,(void *)direction_address,*(f32 *)(pvars+0x11C));
}
/* localdecomp:end func_L07_003DC790 */

/* localdecomp:start func_L07_003DC940 */
typedef int Q_003DC940 __attribute__((mode(TI)));
extern void rope_segment_draw(void *, void *, void *);
extern f32 rand_range(f32, f32);
extern void ribbon_l07_draw(void *, s32, s32, s32, s32, s32, f32, f32);

/* Draws the rope: scrolls its texture, draws the glow along each of the seven segments and then
   a ribbon through the points, wider when moby byte 0x95 is 1. */
void rope_draw(u8 *moby)
{
    u8 *pvars;
    s32 i;
    Q_003DC940 *point;
    f32 width, width_ratio;
    Q_003DC940 a, b;

    if (moby == 0 || moby[0x20] == 0xFE || moby[0x20] == 0xFD) {
        return;
    }
    pvars = *(u8 **)(moby + 0x68);
    *(f32 *)(pvars + 0x120) += 0.1f;
    if (*(f32 *)(pvars + 0x120) >= 4.0f) {
        *(f32 *)(pvars + 0x120) -= 4.0f;
    }
    point = (Q_003DC940 *)(pvars + 0x10);
    for (i = 0; i < 7; i++) {
        a = point[-1];
        b = point[0];
        point++;
        rope_segment_draw(moby, &a, &b);
    }
    width = rand_range(0.03f, 0.05f);
    width_ratio = rand_range(3.0f, 5.0f);
    if (moby[0x95] == 1) {
        width = rand_range(0.05f, 0.07f);
        width_ratio = rand_range(3.0f, 5.0f);
    }
    ribbon_l07_draw(pvars, 7, 79, 0x7F7F7F, 0xFF2020, 0, width, width_ratio);
}
/* localdecomp:end func_L07_003DC940 */
