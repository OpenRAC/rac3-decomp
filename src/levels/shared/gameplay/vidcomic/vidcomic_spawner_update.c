#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/vidcomic/vidcomic_spawner_update.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/cuboid.h"

/* localdecomp:start func_L31_00344A08 */
typedef struct {
    u8 pad0[0x180];
    s16 unk_180[12];
    s32 last_fired;
    s32 zone;
    s32 period;
    u8 unk_1A4;
    u8 unk_1A5;
    u8 unk_1A6;
    u8 unk_1A7;
    u8 unk_1A8;
    u8 unk_1A9;
    u8 pad1AA[2];
    s32 unk_1AC;
    s32 moby_index;
} VidcomicSpawnerVars;

extern s32 vidcomic_spawner_frame_counter;
extern u8 *vidcomic_moby_array;
extern f32 hero_position[];
extern void vidcomic_spawner_init(void *);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered(struct Moby *);
extern void moby_set_triggered(void *, s32);
extern void moby_remove(void *);
extern s32 point_in_shape_group(void *, s32);
extern s32 moby_is_triggered(void *);
extern s32 vidcomic_periodic_timer(s32, s32, s32, void *);
extern void *vidcomic_spawner_choose(void *);
extern void vidcomic_spawner_point(void *, void *, void *);
extern void vidcomic_spawner_spawn_entry(void *, void *, void *);

/* Update of a vid-comic spawner: while the hero is inside its trigger shape, spawns entries on a
   repeating schedule with per-entry delays. A timed spawner removes itself when its time is up,
   triggering a linked moby. */
void vidcomic_spawner_update(struct Moby *moby) {
    VidcomicSpawnerVars *vars = moby->pvar;
    u8 spawn_pos[16];
    void *entry;
    s32 delay;
    s32 i;

    switch (moby->state) {
    case 0:
        vidcomic_spawner_init(moby);
        moby_set_state(moby, 2, -1);
        break;
    case 1:
        if (moby_state_entered(moby) != 0) {
            vars->unk_1AC = vidcomic_spawner_frame_counter;
        }
        if (vars->unk_1A8 != 0 && vars->unk_1AC + vars->period < vidcomic_spawner_frame_counter) {
            if (vars->moby_index != -1) {
                moby_set_triggered(vidcomic_moby_array + (vars->moby_index << 8), 1);
            }
            moby_remove(moby);
            break;
        }
        if (point_in_shape_group(hero_position, vars->zone) != 0 || vars->unk_1A8 != 0) {
            delay = 0;
            for (i = 0; i < vars->unk_1A5; i++) {
                delay += vars->unk_180[i];
                if (vidcomic_periodic_timer(vars->period, vars->unk_1AC + delay, 5, &vars->last_fired) != 0) {
                    entry = vidcomic_spawner_choose(moby);
                    vidcomic_spawner_point(moby, entry, spawn_pos);
                    vidcomic_spawner_spawn_entry(moby, entry, spawn_pos);
                    vars->last_fired = vidcomic_spawner_frame_counter;
                }
            }
        } else if (vars->unk_1A9 != 0) {
            vars->unk_1AC = vidcomic_spawner_frame_counter;
        }
        break;
    case 2:
        if (vars->unk_1A7 != 0 && moby_is_triggered(moby) == 0) {
            break;
        }
        if (vars->unk_1A8 != 0 && point_in_shape_group(hero_position, vars->zone) == 0) {
            break;
        }
        moby_set_state(moby, 1, -1);
        break;
    }
}
/* localdecomp:end func_L31_00344A08 */

/* localdecomp:start func_L31_00344C30 */
typedef struct {
    u8 pad_00[3];
    u8 kind;
    s32 idx;
    u8 pad_08[0x28];
} VidcomicSpawnEntry;
typedef struct {
    /* 0x000 */ VidcomicSpawnEntry e[8];
} S_00344C30;
__asm__(".extern D_L31_001DCFB4, 4");
extern f32 vidcomic_spawn_edge_scale;
extern u8 *vidcomic_cuboid_array;
extern struct Hero hero;
extern vu0_v4 hero_position_00344C30;
extern void vidcomic_view_bounds(f32 *, f32 *, f32 *, f32 *, f32);
extern void cuboid_xz_bounds(u8 *, f32 *, f32 *, f32 *, f32 *);
extern f32 lerp(f32, f32, f32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern f32 rand_range(f32, f32);
/* Writes the world position where spawner entry idx appears, by its kind: the left or right edge
   of the view (0, 1), the top or bottom edge (2, 3), or a random point in its cuboid (4). */
void vidcomic_spawner_point(void *moby, void *index, void *out) {
    struct Moby *spawner = moby;
    s32 idx = (s32)index;
    vu0_v4 *result = out;
    vu0_v4 point;
    vu0_v4 view;
    vu0_v4 box;
    S_00344C30 *vars;
    VidcomicSpawnEntry *entry;
    s32 placed;
    s32 k;
    struct Hero *ratchet;

    vars = spawner->pvar;
    placed = 0;
    vidcomic_view_bounds(&view.x, &view.y, &view.z, &view.w, vidcomic_spawn_edge_scale);
    entry = &vars->e[idx];
    if (entry->kind < 2) {
        point = hero_position_00344C30;
        if (entry->kind == 0) {
            point.x = view.x;
        } else {
            point.x = view.y;
        }
        if (vars->e[idx].idx >= 0) {
            point.z = ((Cuboid *)vidcomic_cuboid_array)[vars->e[idx].idx].position.z;
            *result = point;
            return;
        }
        ratchet = &hero;
        for (k = 0; k < 4 && !placed; k++) {
            point.z = lerp(ratchet->pos.z, view.w, (f32)k / 3.0f);
            point.z = raycast_down_height_front(&point, 0, 0, 0.5f);
            if (view.z < point.z && point.z < view.w) {
                placed = 1;
                *result = point;
            }
        }
        if (!placed) {
            *result = hero_position_00344C30;
        }
    } else if ((u8)(entry->kind - 2) < 2) {
        *result = hero_position_00344C30;
        if (entry->kind == 2) {
            result->z = view.w;
        } else {
            result->z = view.z;
        }
        if (vars->e[idx].idx >= 0) {
            cuboid_xz_bounds(vidcomic_cuboid_array + vars->e[idx].idx * 128, &box.x, &box.y, &box.z, &box.w);
            result->x = rand_range(box.x, box.y);
        } else {
            f32 lo = view.x;
            f32 hi = view.y;
            result->x = lerp(lo, hi, rand_range(0.15f, 0.85f));
        }
    } else if (entry->kind == 4) {
        *(vu0_q *)result = *(vu0_q *)&((Cuboid *)vidcomic_cuboid_array)[vars->e[idx].idx].position;
        cuboid_xz_bounds(vidcomic_cuboid_array + vars->e[idx].idx * 128, &box.x, &box.y, &box.z, &box.w);
        result->x = rand_range(box.x, box.y);
        result->z = rand_range(box.z, box.w);
    }
}
/* localdecomp:end func_L31_00344C30 */
