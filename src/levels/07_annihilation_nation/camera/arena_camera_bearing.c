#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "names/variants/levels/07_annihilation_nation/camera/arena_camera_bearing.h"
#include "structs/annihilation_nation_records.h"
#include "vu0.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L07_00334238 */
extern struct AnnihilationCamera annihilation_camera;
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
    *(vu0_q *)&ray_start = *(vu0_q *)&annihilation_camera;
    *(vu0_q *)&ray_end = *(vu0_q *)&annihilation_camera.direction;
    vec_set_length(&ray_end, &ray_end, 100.0f);
    vec_add_ab(&ray_end, &ray_start, &ray_end);
    *(vu0_q *)&centre = *(vu0_q *)&moby->position;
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
typedef struct {
    /* 0x00 */ u8 b[16];
} ArenaSpawnerlessSectors;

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

extern u8 *enemy_group_block(struct Moby *);
extern void arena_group_attack_order_release(struct Moby *);

/* Returns the enemy's place in the attack order: -1 in token states 2 and 3 or when its group
   has no limit, its existing place if it has one, else one more than the highest among its
   class's token holders. */
s32 arena_group_attack_order_next(struct Moby *moby) {
    struct ArenaGroupAttackRecord *block = enemy_group_block(moby);
    s16 order;
    s16 other_order;
    s32 highest;
    u16 *member;
    struct Moby *other;
    struct ArenaGroupAttackOrderNextOtherBlock *other_block;

    if ((u8)(block->unk_1C - 2) < 2) {
        if (block->order != -1) {
            arena_group_attack_order_release(moby);
        }
        return -1;
    }
    order = block->order;
    if (order != -1) {
        return order;
    }
    if (arena_group_attack_limits[block->unk_1D] == -1) {
        return -1;
    }
    highest = -1;
    member = annihilation_group_members[moby->group];
    while (moby->group != 0xFF && moby->group <= annihilation_last_group_id && member != 0 &&
           ((s16)member[-1] >= 0 || member == annihilation_group_members[moby->group])) {
        other = annihilation_moby_base + ((*member & 0x7FFF) << 8);
        if (other == 0) break;
        if (other != moby && other->oclass == moby->oclass && other->state != 1) {
            other_block = enemy_group_block(other);
            if (other_block->unk_1C == 1) {
                other_order = other_block->other_order;
                highest = highest < other_order ? other_order : highest;
            }
        }
        member++;
    }
    return highest + 1;
}
/* localdecomp:end func_L07_00334408 */
