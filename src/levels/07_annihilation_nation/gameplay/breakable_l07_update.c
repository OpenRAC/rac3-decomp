#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/annihilation_nation_records.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"


extern struct Moby *annihilation_moby_base;

/* localdecomp:start func_L07_003D8B18 */
extern f32 breakable_l07_debris_up_speed;
extern f32 D_L07_001DE8F8;
extern s32 breakable_l07_burst_duration;
extern s32 breakable_l07_burst_interval;
extern s32 annihilation_frame_counter;
extern struct AnnihilationCamera annihilation_camera;
__asm__(".extern D_L07_001DE8F4, 4");
__asm__(".extern D_L07_001DE8F8, 4");
__asm__(".extern D_L07_001DE8FC, 4");
__asm__(".extern D_L07_001DE900, 4");
/* Update for a destructible object. Damage accumulates and breaks pieces off each time it passes
   a threshold; when hit points run out it throws debris, drops bolts, hides, keeps bursting for
   a while and is then removed. */
void breakable_l07_update(struct Moby *moby) {
    extern u8 *damage_queue_get(void *, s32, s32);
    extern void moby_explosions_l07_spawn(void *, s32, s32, f32, f32, f32, f32, s32);
    extern void moby_play_sound(s32, s32, void *);
    extern void vec_scale(void *, void *, f32);
    extern f32 rand_range(f32, f32);
    extern s32 rand_int(s32, s32);
    extern void crate_debris_spawn(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32,
                                 f32, f32, f32, f32, f32, f32, f32, f32);
    extern void bolts_drop_level(void *, s32, f32);
    extern void moby_set_state(s32, s32, s32);
    extern s32 timer_tick(void *);
    extern void moby_remove(void *);
    struct BreakableVars *pvars = moby->pvar;
    struct Moby *damage_entry;
    f32 size_ratio, zero, size;
    s32 life;
    switch (moby->state) {
    case 0:
        damage_entry = damage_queue_get(moby, -1, 1);
        if (damage_entry == 0) break;
        pvars->unk_08 += damage_entry->scale;
        if (pvars->unk_08 > pvars->unk_0C) {
            f32 radius = 4.0f;
            f32 speed = 1.5f;
            pvars->unk_04 -= pvars->unk_0C;
            *(s32 *)&pvars->unk_08 = 0;
            zero = pvars->unk_08;
            size_ratio = moby->scale / moby->pclass->scale;
            moby_explosions_l07_spawn(moby, 5, 255, zero, radius, speed, size_ratio, 1);
            moby_explosions_l07_spawn(moby, 5, 255, zero, radius, speed, size_ratio, 1);
        }
        if (pvars->unk_04 <= 0.0f) {
            moby_play_sound(0, 0, moby);
            {
                vu0_v4 v = {0};
                v.z = 1.0f;
                vec_scale(&v, &v, breakable_l07_debris_up_speed * 0.020000001415610313f);
                size = rand_range(20.0f, 40.0f);
                life = rand_int(70, 100);
                crate_debris_spawn(moby, 127, &v, 255, life, 0, 0, 35, 0, 3,
                                  3.0f, 6.0f, 3.0f, 6.0f, D_L07_001DE8F8, size, 1.0f, 1.0f);
            }
            bolts_drop_level(moby, 1, 0.0f);
            {
                struct AnnihilationCamera *g = &annihilation_camera;
                g->state = 0;
                g->timer = 25;
                g->scale = 1.0f;
            }
            moby->in_view = 0;
            {
                s32 count = breakable_l07_burst_duration;
                moby->mode_flags |= 1;
                pvars->timer = (count * 5 + 2) / 6;
            }
            moby_set_state((s32)moby, 1, -1);
        }
        break;
    case 1:
        if (annihilation_frame_counter % breakable_l07_burst_interval == 0) {
            size_ratio = moby->scale / moby->pclass->scale;
            moby_explosions_l07_spawn(moby, 5, 255, 0.0f, 4.0f, 1.5f, size_ratio, 2);
        }
        if (timer_tick(pvars)) moby_set_state((s32)moby, 2, -1);
        break;
    case 2:
        moby_remove(moby);
        return;
    }
    moby->hit = 255;
}
/* localdecomp:end func_L07_003D8B18 */

/* localdecomp:start func_L07_003D8E28 */
/* Update for a hatch with two sliding doors that sends out enemies. pvars+0x2C is how far the
   doors are open and pvars+0x28 how far the platform has travelled; states 1 to 7 open, deliver,
   wait and close. */
void enemy_hatch_update(s32 moby) {
    extern void enemy_hatch_init(s32);
    extern s32 enemy_hatch_members_cleared(struct Moby *);
    extern void moby_set_state(s32, s32, s32);
    extern void enemy_hatch_move_doors(s32);
    extern void enemy_hatch_move_platform(s32);
    struct EnemyHatchVars2 *pvars;
    enemy_hatch_init(moby);
    pvars = ((struct Moby *)moby)->pvar;
    switch (((struct Moby *)moby)->state) {
    case 1: break;
    case 2:
        if (pvars->unk_2C != 0.0f) {
            pvars->unk_2C -= 0.018000001087784767f;
            if (pvars->unk_2C <= 0.0f) pvars->unk_2C = 0.0f;
        }
        if (enemy_hatch_members_cleared(moby)) moby_set_state(moby, 7, -1);
        enemy_hatch_move_doors(moby);
        break;
    case 3:
        if (enemy_hatch_members_cleared(moby)) moby_set_state(moby, 6, -1);
        break;
    case 4:
        pvars->unk_2C += 0.018000001087784767f;
        if (pvars->unk_2C > 1.0f) {
            pvars->unk_2C = 1.0f;
            if (pvars->unk_3C) moby_set_state(moby, 5, -1);
            else moby_set_state(moby, 3, -1);
        }
        enemy_hatch_move_doors(moby);
        break;
    case 5:
        pvars->unk_28 += 0.012f;
        if (pvars->unk_28 > 1.0f) {
            pvars->unk_28 = 1.0f;
            moby_set_state(moby, 2, -1);
        }
        enemy_hatch_move_platform(moby);
        break;
    case 6:
        pvars->unk_2C -= 0.018000001087784767f;
        if (pvars->unk_2C <= 0.0f) {
            pvars->unk_2C = 0.0f;
            moby_set_state(moby, 1, -1);
        }
        enemy_hatch_move_doors(moby);
        break;
    case 7:
        if (pvars->unk_2C != 0.0f) {
            pvars->unk_2C -= 0.018000001087784767f;
            if (pvars->unk_2C <= 0.0f) pvars->unk_2C = 0.0f;
            enemy_hatch_move_doors(moby);
        }
        pvars->unk_28 += 0.012f;
        if (pvars->unk_28 >= 2.0f && pvars->unk_2C <= 0.0f) {
            pvars->unk_28 = 0.0f;
            moby_set_state(moby, 1, -1);
        }
        enemy_hatch_move_platform(moby);
        break;
    }
}
/* localdecomp:end func_L07_003D8E28 */

/* localdecomp:start func_L07_003D90A8 */
extern struct EnemyHatchDoor *moby_spawn(s32, s32);
extern void moby_update_bounds(void *);
extern void enemy_hatch_reset(s32);
extern void enemy_hatch_trigger(s32);

/* On the first frame copies this moby's placement to the linked moby, spawns the two door mobys
   (class 0x1CA1, turned opposite ways) and resets the hatch. */
void enemy_hatch_init(s32 moby_address) {
    struct Moby *moby = (struct Moby *)moby_address;
    struct EnemyHatch2Vars *pvars;
    struct EnemyHatchDoor *door;
    u8 **doors;
    struct EnemyHatchLinkedMoby *linked_moby;
    s32 i;
    if (moby->state == 0) {
        pvars = moby->pvar;
        linked_moby = (u8 *)annihilation_moby_base + (pvars->unk_30 << 8);
        linked_moby->position = moby->position;
        linked_moby->rotation = moby->rotation;
        linked_moby->update_dist = moby->update_dist;
        linked_moby->draw_dist = moby->draw_dist;
        doors = (u8 **)((u8 *)pvars + 0x34);
        i = 0;
        do {
            door = moby_spawn(0x1CA1, 0x80);
            if (door != 0) {
                door->unk_31 = 1;
                door->draw_dist = moby->draw_dist;
                door->update_dist = moby->update_dist;
                door->light = moby->light;
                if (i != 0) {
                    door->unk_34 |= 0x8000;
                }
                door->position = moby->position;
                door->position.y -= 7.07f;
                door->unk_F8 = (f32)i * 3.1415927f;
                moby_update_bounds(door);
            }
            doors[i] = door;
            i++;
        } while (i < 2);
        pvars->unk_04 = enemy_hatch_reset;
        pvars->unk_08 = enemy_hatch_trigger;
        enemy_hatch_reset(moby_address);
    }
}
/* localdecomp:end func_L07_003D90A8 */

/* localdecomp:start func_L07_003D9218 */
extern void moby_set_state(s32 a0, s32 a1, s32 a2);
extern void enemy_hatch_move_doors(s32 a0);
extern void enemy_hatch_move_platform(s32 a0);

/* Resets the hatch: doors closed, platform home, state 1. */
void enemy_hatch_reset(s32 moby) {
    s32 *pvars = ((struct Moby *)moby)->pvar;
    pvars[11] = 0;
    pvars[10] = 0;
    enemy_hatch_move_doors(moby);
    enemy_hatch_move_platform(moby);
    moby_set_state(moby, 1, -1);
}
/* localdecomp:end func_L07_003D9218 */

/* localdecomp:start func_L07_003D9260 */
void moby_set_state(s32, s32, s32);
void enemy_hatch_spawn();

/* Triggers the hatch: spawns its enemies and starts the doors opening (state 4). */
void enemy_hatch_trigger(s32 moby) {
    enemy_hatch_spawn();
    moby_set_state(moby, 4, -1);
}
/* localdecomp:end func_L07_003D9260 */

/* localdecomp:start func_L07_003D9298 */
extern f32 cosine_ease(f32, f32, f32);

/* Slides the two doors apart along x by up to 8 units, according to how far open the hatch is. */
void enemy_hatch_move_doors(s32 moby) {
    s32 *pvars = ((struct Moby *)moby)->pvar;
    s32 *door_slot = (s32 *)((u8 *)pvars + 0x34);
    f32 slide = cosine_ease(0.0f, 8.0f, ((struct EnemyHatchVars2 *)pvars)->unk_2C);
    s32 i = 0;

    do {
        f32 x = ((struct Moby *)moby)->position.x;
        s32 *door = (s32 *)*door_slot;
        if (i == 0) {
            x = x - slide;
        } else {
            x = x + slide;
        }
        ((struct EnemyHatchDoor *)door)->position.x = x;
        i++;
        moby_update_bounds((void *)*door_slot);
        door_slot++;
    } while (i < 2);
}
/* localdecomp:end func_L07_003D9298 */

/* localdecomp:start func_L07_003D9330 */


/* Places the linked platform from the travel value: the first unit moves it up to 15.01 along y,
   the second lowers it by up to 3. */
void enemy_hatch_move_platform(s32 moby) {
    struct EnemyHatchMovePlatformVars *pvars = ((struct Moby *)moby)->pvar;
    f32 t = pvars->unk_28;
    f32 slide;
    f32 lower;
    struct Moby *platform;
    s32 platform_index;

    if (1.0f < t) {
        slide = 1.0f;
        lower = t - 1.0f;
    } else {
        slide = t;
        lower = 0.0f;
    }
    platform_index = pvars->platform_index;
    platform = &annihilation_moby_base[platform_index];
    platform->position.y = ((struct Moby *)moby)->position.y - cosine_ease(0.0f, 15.01f, slide);
    platform->position.z = ((struct Moby *)moby)->position.z - cosine_ease(0.0f, 3.0f, lower);
}
/* localdecomp:end func_L07_003D9330 */

/* localdecomp:start func_L07_003D93F0 */
extern u8 voice_line_1c_heard[];
extern u8 voice_line_1b_heard[];
extern void sound_stream_queue_add(s32, s32, s32, s32);
extern u8 *arena_lone_enemy_moby(void *, s32);
extern void enemy_hatch_place_member(void *, void *, s32, s32, f32);

/* Spawns what the hatch has been asked for, one enemy in the middle or two side by side, queuing
   a voice line the first time, then clears the request bytes. */
void enemy_hatch_spawn(struct Moby *moby) {
    struct EnemyHatchL07Vars *pvars = moby->pvar;
    s32 i;
    s32 j;
    u8 *p;

    for (i = 1; i >= 0; i--) {
        ((s32 *)(&pvars->unk_16[10]))[i] = 0;
    }
    if (pvars->unk_13 != 0) {
        if (voice_line_1c_heard[0] == 0) {
            sound_stream_queue_add(0x1C, pvars->controller, 0, 0x64);
        }
        pvars->unk_3C = 1;
        enemy_hatch_place_member(moby, arena_lone_enemy_moby((void *)pvars->controller, 0), pvars->unk_3C, 0, 0.0f);
    } else if (pvars->unk_14 != 0) {
        if (voice_line_1b_heard[0] == 0) {
            sound_stream_queue_add(0x1B, pvars->controller, 0, 0x64);
        }
        pvars->unk_3C = 1;
        enemy_hatch_place_member(moby, arena_lone_enemy_moby((void *)pvars->controller, 1), pvars->unk_3C, 0, 1.0f);
        enemy_hatch_place_member(moby, arena_lone_enemy_moby((void *)pvars->controller, 2), pvars->unk_3C, 1, -1.0f);
    }
    p = (u8 *)pvars + 0x15;
    for (j = 2; j >= 0; j--) {
        *p = 0;
        p--;
    }
}
/* localdecomp:end func_L07_003D93F0 */

/* localdecomp:start func_L07_003D9548 */
typedef unsigned int Q_003D9548 __attribute__((mode(TI)));
typedef struct {
    /* 0x00 */ u8 pad[0x20];
    /* 0x20 */ void *objects[2];
} EnemyHatchMembers;
/* Places a newly taken group member at the hatch, 1.5 above it and offset sideways by 3 times
   offset, and records it in the given pvars slot. */
void enemy_hatch_place_member(void *hatch, void *member, s32 unused, s32 slot, f32 offset) {
    extern u8 *enemy_group_block(void *);
    extern void arena_call_moby_callback(void *, void *);
    extern void arena_track_moby(void *, void *);
    struct Moby *moby = hatch;
    struct Moby *spawned = member;
    u8 *pvars = moby->pvar;
    u8 slot_index = slot;
    struct EnemyHatchPlaceMemberGroupBlock *group_block = enemy_group_block(spawned);
    group_block->unk_0E = 0x3E;
    if (pvars[0x3C]) group_block->unk_0E = 0x91;
    group_block->unk_1E = 0;
    spawned->position = moby->position;
    spawned->position.z += 1.5f;
    if (offset != 0.0f) spawned->position.x += offset * 3.0f;
    arena_call_moby_callback(group_block->callback, spawned);
    spawned->rotation.z = moby->rotation.z;
    arena_track_moby(*(void **)pvars, spawned);
    ((EnemyHatchMembers *)pvars)->objects[slot_index] = spawned;
}
/* localdecomp:end func_L07_003D9548 */

/* localdecomp:start func_L07_003D9630 */
extern s32 arena_target_is_gone(void *);
extern f32 dist2_xy(void *, void *);

/* Forgets each of the two spawned members for which `arena_target_is_gone` is true or that is within
   22 units of the moby in pvars word 0. Returns 0 at the first one that is neither, else 1. */
s32 enemy_hatch_members_cleared(struct Moby *moby) {
    s32 *member_slot;
    struct VarsRecord *pvars;
    s32 i = 0;

    pvars = moby->pvar;
    member_slot = (s32 *)pvars->unk_20;
    do {
        if (*member_slot != 0) {
            if (arena_target_is_gone((void *)*member_slot) == 0) {
                if (484.0f < dist2_xy((u8 *)*member_slot + 0x10, (u8 *)pvars->unk_00 + 0x10)) {
                    return 0;
                }
            }
            *member_slot = 0;
        }
        i++;
        member_slot++;
    } while (i < 2);
    return 1;
}
/* localdecomp:end func_L07_003D9630 */
