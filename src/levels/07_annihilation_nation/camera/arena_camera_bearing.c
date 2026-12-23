#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "names/variants/levels/07_annihilation_nation/camera/arena_camera_bearing.h"
#include "vu0.h"
#include "structs/hero.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_00334238 */
typedef int Q_00334238 __attribute__((mode(TI)));
typedef struct ArenaCameraView {
    Vec4f origin;
    u8 pad_10[0x370];
    Vec4f direction;
} ArenaCameraView;
extern ArenaCameraView annihilation_camera;
extern struct Hero hero;
extern void vec_set_length(void *, void *, f32);
extern s32 segment_clip_vertical_cylinder(void *, void *, void *, void *, void *, void *, void *, f32);
extern f32 fast_atan2(f32, f32);
/* Returns the heading from the arena controller to where the camera's view leaves a circle of
   radius 40 around it, or to the hero if the view does not cross the circle. */
f32 arena_camera_bearing(void *controller) {
    struct Moby *moby = controller;
    Vec4f ray_start __attribute__((aligned(16)));
    Vec4f ray_end __attribute__((aligned(16)));
    Vec4f entry_point __attribute__((aligned(16)));
    Vec4f exit_point __attribute__((aligned(16)));
    Vec4f centre __attribute__((aligned(16)));
    f32 entry_fraction, exit_fraction;
    f32 x, y;
    *(Q_00334238 *)&ray_start = *(Q_00334238 *)&annihilation_camera.origin;
    *(Q_00334238 *)&ray_end = *(Q_00334238 *)&annihilation_camera.direction;
    vec_set_length(&ray_end, &ray_end, 100.0f);
    vec_add_ab(&ray_end, &ray_start, &ray_end);
    *(Q_00334238 *)&centre = *(Q_00334238 *)&moby->position;
    if (segment_clip_vertical_cylinder(&entry_point, &exit_point, &entry_fraction, &exit_fraction, &ray_start, &ray_end, &centre, 40.0f)) {
        x = moby->position.x;
        x = exit_point.x - x;
        y = exit_point.y;
        y -= moby->position.y;
    } else {
        x = hero.pos.x;
        y = hero.pos.y;
        x -= moby->position.x;
        y -= moby->position.y;
    }
    return fast_atan2(x, y);
}
/* localdecomp:end func_L07_00334238 */

/* localdecomp:start func_L07_00334318 */
typedef struct { u8 b[16]; } ArenaSpawnerlessSectors;

extern ArenaSpawnerlessSectors arena_spawnerless_sectors;
extern f32 arena_camera_bearing(void *);
extern f32 angle_add(f32, f32);
extern f32 angle_to_positive(f32);

/* Picks where a wave starts spawning: the spawner (0 to 5) facing the camera's view and the
   direction (1 or -1) to go next, after removing from sixteen sectors those listed as having no
   spawner. */
void arena_first_spawner_pick(void *controller, s32 *spawner, s32 *direction) {
    ArenaSpawnerlessSectors skipped;
    s32 *skip;
    s32 sector;
    s32 i;
    f32 angle;

    angle = arena_camera_bearing(controller);
    angle = angle_add(angle, 0.39269909f);
    angle = angle_to_positive(angle);
    sector = (s32)(angle / 0.39269909f);
    skipped = arena_spawnerless_sectors;
    skip = (s32 *)skipped.b;
    for (i = 3; i >= 0; i--) {
        if (*skip < sector) {
            sector--;
        }
        skip++;
    }
    *spawner = sector >> 1;
    *direction = (sector & 1) ? 1 : -1;
}
/* localdecomp:end func_L07_00334318 */

/* localdecomp:start func_L07_003343E8 */
/* Returns 1 for enemy type 6, which is counted apart from the others when a wave is split. */
s32 arena_wave_type_group(s32 type) {
    if (type < 6) {
        return 0;
    }
    return type < 7;
}
/* localdecomp:end func_L07_003343E8 */

/* localdecomp:start func_L07_00334408 */
extern u16 *annihilation_group_members[];
extern u8 *annihilation_moby_base;
__asm__(".extern D_L07_001DF41C, 16");
extern s32 arena_group_attack_limits[2];
__asm__(".extern D_L07_001DCE98, 8");
extern s32 annihilation_last_group_id;
__asm__(".extern D_001DF458_sda, 4");

extern u8 *enemy_group_block(u8 *);
extern void arena_group_attack_order_release(u8 *);

/* Returns the enemy's place in the attack order: -1 in token states 2 and 3 or when its group
   has no limit, its existing place if it has one, else one more than the highest among its
   class's token holders. */
s32 arena_group_attack_order_next(u8 *moby) {
    u8 *block = enemy_group_block(moby);
    s16 order;
    s16 other_order;
    s32 highest;
    u16 *member;
    u8 *other;
    u8 *other_block;

    if ((u8)(block[0x1C] - 2) < 2) {
        if (*(s16 *)(block + 0xC) != -1) {
            arena_group_attack_order_release(moby);
        }
        return -1;
    }
    order = *(s16 *)(block + 0xC);
    if (order != -1) {
        return order;
    }
    if (arena_group_attack_limits[block[0x1D]] == -1) {
        return -1;
    }
    highest = -1;
    member = annihilation_group_members[moby[0x21]];
    while (moby[0x21] != 0xFF && moby[0x21] <= annihilation_last_group_id && member != 0 &&
           ((s16)member[-1] >= 0 || member == annihilation_group_members[moby[0x21]])) {
        other = annihilation_moby_base + ((*member & 0x7FFF) << 8);
        if (other == 0) break;
        if (other != moby && *(s16 *)(other + 0xAA) == *(s16 *)(moby + 0xAA) && other[0x20] != 1) {
            other_block = enemy_group_block(other);
            if (other_block[0x1C] == 1) {
                other_order = *(s16 *)(other_block + 0xC);
                highest = highest < other_order ? other_order : highest;
            }
        }
        member++;
    }
    return highest + 1;
}
/* localdecomp:end func_L07_00334408 */
