#include "common.h"
#include "names/levels/data_32.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"
#include "names/variants/levels/32_vidcomic_4/enemies/vidcomic4_ring_boss_pick_strike_point.h"
#include "vu0.h"

/* localdecomp:start func_L32_003A1E58 */
extern u8 *cuboid_table;
__asm__(".extern D_L32_001DFF00, 16");
extern f32 vidcomic4_ring_boss_strike_clearance;
__asm__(".extern D_L32_001DE6AC, 4");
extern u8 hero_position[];
extern s32 point_in_cuboid(void *, s32, s32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern f32 moby_target_size(u8 *);
extern void vec_split_along(void *, void *, void *, void *);
extern f32 vec_length(void *);
extern f32 vec_distance(void *, void *);

typedef struct {
    u8 pad0[0x30];
    vu0_v4 pos;
    u8 pad40[0x40];
} Vidcomic4StrikeCuboid;

/* Chooses the point the ring boss will strike and stores it at pvars +0x1C0. Among up to eight
   points whose area holds the hero and that the boss can see, it prefers a line that passes well
   clear of him, and among those the point farthest from him. */
void vidcomic4_ring_boss_pick_strike_point(void *moby_ptr) {
    u8 *moby = moby_ptr;
    vu0_v4 best_point;
    vu0_v4 to_point;
    vu0_v4 to_hero;
    vu0_v4 hero_top;
    vu0_v4 along;
    vu0_v4 across;
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 *points;
    s32 i;
    s32 off;
    f32 best_clearance;
    f32 best_distance;

    points = (s32 *)(pvars + 0xA0);
    best_distance = 0.0f;
    best_clearance = best_distance;
    best_point = ((Vidcomic4StrikeCuboid *)cuboid_table)[*points].pos;
    for (i = 0, off = 0; i < 8; points++, i++, off += 4) {
        if (*points == -1 || *(s32 *)(pvars + off + 0xC0) == -1) {
            continue;
        }
        if (point_in_cuboid(hero_position, *(s32 *)(pvars + off + 0xC0), 0) == 0) {
            continue;
        }
        if (coll_line(moby + 0x10, &((Vidcomic4StrikeCuboid *)cuboid_table)[*points].pos, 2, moby, 0) != 0) {
            continue;
        }
        hero_top = *(vu0_v4 *)hero_position;
        hero_top.z += moby_target_size(*(u8 **)(hero_position + 0x2540));
        vec_sub_ab(&to_point, &((Vidcomic4StrikeCuboid *)cuboid_table)[*points].pos, moby + 0x10);
        vec_sub_ab(&to_hero, &hero_top, moby + 0x10);
        vec_split_along(&to_hero, &to_point, &along, &across);
        if ((vidcomic4_ring_boss_strike_clearance <= best_clearance && vidcomic4_ring_boss_strike_clearance <= vec_length(&across) &&
             best_distance < vec_distance(hero_position, &((Vidcomic4StrikeCuboid *)cuboid_table)[*points].pos)) ||
            (best_clearance < vidcomic4_ring_boss_strike_clearance && best_clearance < vec_length(&across))) {
            best_point = ((Vidcomic4StrikeCuboid *)cuboid_table)[*points].pos;
            best_clearance = vec_length(&across);
            best_distance = vec_distance(hero_position, &((Vidcomic4StrikeCuboid *)cuboid_table)[*points].pos);
        }
    }
    *(vu0_v4 *)(pvars + 0x1C0) = best_point;
}
/* localdecomp:end func_L32_003A1E58 */
