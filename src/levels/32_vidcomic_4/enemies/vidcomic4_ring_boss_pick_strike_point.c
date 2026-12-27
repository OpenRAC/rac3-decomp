#include "common.h"
#include "names/levels/data_32.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"
#include "names/variants/levels/32_vidcomic_4/enemies/vidcomic4_ring_boss_pick_strike_point.h"
#include "pvars/vidcomic_4.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/shared_effects_records.h"
#include "structs/cuboid.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L32_003A1E58 */
extern u8 *cuboid_table;
__asm__(".extern D_L32_001DFF00, 16");
extern f32 vidcomic4_ring_boss_strike_clearance;
__asm__(".extern D_L32_001DE6AC, 4");
extern struct HeroPosition hero_position[];
extern s32 point_in_cuboid(void *, s32, s32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern f32 moby_target_size(u8 *);
extern void vec_split_along(void *, void *, void *, void *);
extern f32 vec_length(void *);
extern f32 vec_distance(void *, void *);


typedef struct {
    /* 0x00 */ u8 pad_00[0xC0];
    /* 0xC0 */ s32 cuboid_index;
} Vidcomic4RingBossPickStrikePointOff;


/* Chooses the point the ring boss will strike and stores it at pvars +0x1C0. Among up to eight
   points whose area holds the hero and that the boss can see, it prefers a line that passes well
   clear of him, and among those the point farthest from him. */
void vidcomic4_ring_boss_pick_strike_point(void *moby_ptr) {
    struct Moby *moby = moby_ptr;
    vu0_v4 best_point;
    vu0_v4 to_point;
    vu0_v4 to_hero;
    vu0_v4 hero_top;
    vu0_v4 along;
    vu0_v4 across;
    struct Vidcomic4RingBossVars *pvars = moby->pvar;
    s32 *points;
    s32 i;
    s32 off;
    f32 best_clearance;
    f32 best_distance;

    points = &pvars->points;
    best_distance = 0.0f;
    best_clearance = best_distance;
    best_point = ((Cuboid *)cuboid_table)[*points].position;
    for (i = 0, off = 0; i < 8; points++, i++, off += 4) {
        if (*points == -1 || ((Vidcomic4RingBossPickStrikePointOff *)((u8 *)pvars + off))->cuboid_index == -1) {
            continue;
        }
        if (point_in_cuboid(hero_position, ((Vidcomic4RingBossPickStrikePointOff *)((u8 *)pvars + off))->cuboid_index, 0) == 0) {
            continue;
        }
        if (coll_line(&moby->position, &((Cuboid *)cuboid_table)[*points].position, 2, moby, 0) != 0) {
            continue;
        }
        hero_top = *(vu0_v4 *)hero_position;
        hero_top.z += moby_target_size((u8 *)hero_position->moby);
        vec_sub_ab(&to_point, &((Cuboid *)cuboid_table)[*points].position, &moby->position);
        vec_sub_ab(&to_hero, &hero_top, &moby->position);
        vec_split_along(&to_hero, &to_point, &along, &across);
        if ((vidcomic4_ring_boss_strike_clearance <= best_clearance && vidcomic4_ring_boss_strike_clearance <= vec_length(&across) &&
             best_distance < vec_distance(hero_position, &((Cuboid *)cuboid_table)[*points].position)) ||
            (best_clearance < vidcomic4_ring_boss_strike_clearance && best_clearance < vec_length(&across))) {
            best_point = ((Cuboid *)cuboid_table)[*points].position;
            best_clearance = vec_length(&across);
            best_distance = vec_distance(hero_position, &((Cuboid *)cuboid_table)[*points].position);
        }
    }
    pvars->target = best_point;
}
/* localdecomp:end func_L32_003A1E58 */
