#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"

typedef struct {
    u8 pad[0x14];
    f32 f14;
    f32 f18;
    u8 tail[0x100 - 0x1C];
} HatchPlatformMoby;

extern HatchPlatformMoby *annihilation_moby_base;

/* localdecomp:start func_L07_003D8B18 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec_003D8B18;
extern f32 breakable_l07_debris_up_speed;
extern f32 D_L07_001DE8F8;
extern s32 breakable_l07_burst_duration;
extern s32 breakable_l07_burst_interval;
extern s32 annihilation_frame_counter;
typedef struct { u8 pad[0x20]; f32 scale; s32 pad24, timer, state; } BreakableCameraShake;
extern BreakableCameraShake annihilation_camera;
__asm__(".extern D_L07_001DE8F4, 4");
__asm__(".extern D_L07_001DE8F8, 4");
__asm__(".extern D_L07_001DE8FC, 4");
__asm__(".extern D_L07_001DE900, 4");
/* Update for a destructible object. Damage accumulates and breaks pieces off each time it passes
   a threshold; when hit points run out it throws debris, drops bolts, hides, keeps bursting for
   a while and is then removed. */
void breakable_l07_update(u8 *moby) {
    extern u8 *damage_queue_get(void *, s32, s32);
    extern void moby_explosions_l07_spawn(void *, s32, s32, f32, f32, f32, f32, s32);
    extern void moby_play_sound(s32, s32, void *);
    extern void vec_scale(void *, void *, f32);
    extern f32 rand_range(f32, f32);
    extern s32 rand_int(s32, s32);
    extern void func_L01_00451FE0(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32,
                                 f32, f32, f32, f32, f32, f32, f32, f32);
    extern void func_L01_00451E78(void *, s32, f32);
    extern void moby_set_state(s32, s32, s32);
    extern s32 timer_tick(void *);
    extern void moby_remove(void *);
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *damage_entry;
    f32 size_ratio, zero, size;
    s32 life;
    switch (moby[0x20]) {
    case 0:
        damage_entry = damage_queue_get(moby, -1, 1);
        if (damage_entry == 0) break;
        *(f32 *)(pvars + 8) += *(f32 *)(damage_entry + 0x2C);
        if (*(f32 *)(pvars + 8) > *(f32 *)(pvars + 0xC)) {
            f32 radius = 4.0f;
            f32 speed = 1.5f;
            *(f32 *)(pvars + 4) -= *(f32 *)(pvars + 0xC);
            *(s32 *)(pvars + 8) = 0;
            zero = *(f32 *)(pvars + 8);
            size_ratio = *(f32 *)(moby + 0x2C) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
            moby_explosions_l07_spawn(moby, 5, 255, zero, radius, speed, size_ratio, 1);
            moby_explosions_l07_spawn(moby, 5, 255, zero, radius, speed, size_ratio, 1);
        }
        if (*(f32 *)(pvars + 4) <= 0.0f) {
            moby_play_sound(0, 0, moby);
            {
                Vec_003D8B18 v = {0};
                v.z = 1.0f;
                vec_scale(&v, &v, breakable_l07_debris_up_speed * 0.020000001415610313f);
                size = rand_range(20.0f, 40.0f);
                life = rand_int(70, 100);
                func_L01_00451FE0(moby, 127, &v, 255, life, 0, 0, 35, 0, 3,
                                  3.0f, 6.0f, 3.0f, 6.0f, D_L07_001DE8F8, size, 1.0f, 1.0f);
            }
            func_L01_00451E78(moby, 1, 0.0f);
            {
                BreakableCameraShake *g = &annihilation_camera;
                g->state = 0;
                g->timer = 25;
                g->scale = 1.0f;
            }
            moby[0x31] = 0;
            {
                s32 count = breakable_l07_burst_duration;
                *(u16 *)(moby + 0x34) |= 1;
                *(s32 *)pvars = (count * 5 + 2) / 6;
            }
            moby_set_state((s32)moby, 1, -1);
        }
        break;
    case 1:
        if (annihilation_frame_counter % breakable_l07_burst_interval == 0) {
            size_ratio = *(f32 *)(moby + 0x2C) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
            moby_explosions_l07_spawn(moby, 5, 255, 0.0f, 4.0f, 1.5f, size_ratio, 2);
        }
        if (timer_tick(pvars)) moby_set_state((s32)moby, 2, -1);
        break;
    case 2:
        moby_remove(moby);
        return;
    }
    moby[0xA8] = 255;
}
/* localdecomp:end func_L07_003D8B18 */

/* localdecomp:start func_L07_003D8E28 */
/* Update for a hatch with two sliding doors that sends out enemies. pvars+0x2C is how far the
   doors are open and pvars+0x28 how far the platform has travelled; states 1 to 7 open, deliver,
   wait and close. */
void enemy_hatch_update(s32 moby) {
    extern void enemy_hatch_init(s32);
    extern s32 enemy_hatch_members_cleared(u8 *);
    extern void moby_set_state(s32, s32, s32);
    extern void enemy_hatch_move_doors(s32);
    extern void enemy_hatch_move_platform(s32);
    u8 *pvars;
    enemy_hatch_init(moby);
    pvars = *(u8 **)(moby + 0x68);
    switch (*(u8 *)(moby + 0x20)) {
    case 1: break;
    case 2:
        if (*(f32 *)(pvars + 0x2C) != 0.0f) {
            *(f32 *)(pvars + 0x2C) -= 0.018000001087784767f;
            if (*(f32 *)(pvars + 0x2C) <= 0.0f) *(f32 *)(pvars + 0x2C) = 0.0f;
        }
        if (enemy_hatch_members_cleared((u8 *)moby)) moby_set_state(moby, 7, -1);
        enemy_hatch_move_doors(moby);
        break;
    case 3:
        if (enemy_hatch_members_cleared((u8 *)moby)) moby_set_state(moby, 6, -1);
        break;
    case 4:
        *(f32 *)(pvars + 0x2C) += 0.018000001087784767f;
        if (*(f32 *)(pvars + 0x2C) > 1.0f) {
            *(f32 *)(pvars + 0x2C) = 1.0f;
            if (pvars[0x3C]) moby_set_state(moby, 5, -1);
            else moby_set_state(moby, 3, -1);
        }
        enemy_hatch_move_doors(moby);
        break;
    case 5:
        *(f32 *)(pvars + 0x28) += 0.012f;
        if (*(f32 *)(pvars + 0x28) > 1.0f) {
            *(f32 *)(pvars + 0x28) = 1.0f;
            moby_set_state(moby, 2, -1);
        }
        enemy_hatch_move_platform(moby);
        break;
    case 6:
        *(f32 *)(pvars + 0x2C) -= 0.018000001087784767f;
        if (*(f32 *)(pvars + 0x2C) <= 0.0f) {
            *(f32 *)(pvars + 0x2C) = 0.0f;
            moby_set_state(moby, 1, -1);
        }
        enemy_hatch_move_doors(moby);
        break;
    case 7:
        if (*(f32 *)(pvars + 0x2C) != 0.0f) {
            *(f32 *)(pvars + 0x2C) -= 0.018000001087784767f;
            if (*(f32 *)(pvars + 0x2C) <= 0.0f) *(f32 *)(pvars + 0x2C) = 0.0f;
            enemy_hatch_move_doors(moby);
        }
        *(f32 *)(pvars + 0x28) += 0.012f;
        if (*(f32 *)(pvars + 0x28) >= 2.0f && *(f32 *)(pvars + 0x2C) <= 0.0f) {
            *(f32 *)(pvars + 0x28) = 0.0f;
            moby_set_state(moby, 1, -1);
        }
        enemy_hatch_move_platform(moby);
        break;
    }
}
/* localdecomp:end func_L07_003D8E28 */

/* localdecomp:start func_L07_003D90A8 */
typedef int Quad_3D90A8 __attribute__((mode(TI)));
extern u8 *moby_spawn(s32, s32);
extern void moby_update_bounds(void *);
extern void enemy_hatch_reset(s32);
extern void enemy_hatch_trigger(s32);

/* On the first frame copies this moby's placement to the linked moby, spawns the two door mobys
   (class 0x1CA1, turned opposite ways) and resets the hatch. */
void enemy_hatch_init(s32 moby_address) {
    u8 *moby = (u8 *)moby_address;
    u8 *pvars;
    u8 *door;
    u8 **doors;
    u8 *linked_moby;
    s32 i;
    if (moby[0x20] == 0) {
        pvars = *(u8 **)(moby + 0x68);
        linked_moby = (u8 *)annihilation_moby_base + (*(s32 *)(pvars + 0x30) << 8);
        *(Quad_3D90A8 *)(linked_moby + 0x10) = *(Quad_3D90A8 *)(moby + 0x10);
        *(Quad_3D90A8 *)(linked_moby + 0xF0) = *(Quad_3D90A8 *)(moby + 0xF0);
        linked_moby[0x30] = moby[0x30];
        *(u16 *)(linked_moby + 0x32) = *(u16 *)(moby + 0x32);
        doors = (u8 **)(pvars + 0x34);
        i = 0;
        do {
            door = moby_spawn(0x1CA1, 0x80);
            if (door != 0) {
                door[0x31] = 1;
                *(u16 *)(door + 0x32) = *(u16 *)(moby + 0x32);
                door[0x30] = moby[0x30];
                *(unsigned long *)(door + 0x38) = *(unsigned long *)(moby + 0x38);
                if (i != 0) {
                    *(u16 *)(door + 0x34) |= 0x8000;
                }
                *(Quad_3D90A8 *)(door + 0x10) = *(Quad_3D90A8 *)(moby + 0x10);
                *(f32 *)(door + 0x14) -= 7.07f;
                *(f32 *)(door + 0xF8) = (f32)i * 3.1415927f;
                moby_update_bounds(door);
            }
            doors[i] = door;
            i++;
        } while (i < 2);
        *(void (**)(s32))(pvars + 4) = enemy_hatch_reset;
        *(void (**)(s32))(pvars + 8) = enemy_hatch_trigger;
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
    s32 *pvars = *(s32 **)(moby + 0x68);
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
extern void moby_update_bounds(void *);

/* Slides the two doors apart along x by up to 8 units, according to how far open the hatch is. */
void enemy_hatch_move_doors(s32 moby) {
    s32 *pvars = *(s32 **)(moby + 0x68);
    s32 *door_slot = (s32 *)((u8 *)pvars + 0x34);
    f32 slide = cosine_ease(0.0f, 8.0f, *(f32 *)((u8 *)pvars + 0x2C));
    s32 i = 0;

    do {
        f32 x = *(f32 *)((u8 *)moby + 0x10);
        s32 *door = (s32 *)*door_slot;
        if (i == 0) {
            x = x - slide;
        } else {
            x = x + slide;
        }
        *(f32 *)((u8 *)door + 0x10) = x;
        i++;
        moby_update_bounds((void *)*door_slot);
        door_slot++;
    } while (i < 2);
}
/* localdecomp:end func_L07_003D9298 */

/* localdecomp:start func_L07_003D9330 */
extern f32 cosine_ease(f32, f32, f32);


/* Places the linked platform from the travel value: the first unit moves it up to 15.01 along y,
   the second lowers it by up to 3. */
void enemy_hatch_move_platform(s32 moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 t = *(f32 *)(pvars + 0x28);
    f32 slide;
    f32 lower;
    HatchPlatformMoby *platform;
    s32 platform_index;

    if (1.0f < t) {
        slide = 1.0f;
        lower = t - 1.0f;
    } else {
        slide = t;
        lower = 0.0f;
    }
    platform_index = *(s32 *)(pvars + 0x30);
    platform = &annihilation_moby_base[platform_index];
    platform->f14 = *(f32 *)(moby + 0x14) - cosine_ease(0.0f, 15.01f, slide);
    platform->f18 = *(f32 *)(moby + 0x18) - cosine_ease(0.0f, 3.0f, lower);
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
void enemy_hatch_spawn(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 i;
    s32 j;
    u8 *p;

    for (i = 1; i >= 0; i--) {
        *(s32 *)(pvars + 0x20 + i * 4) = 0;
    }
    if (pvars[0x13] != 0) {
        if (voice_line_1c_heard[0] == 0) {
            sound_stream_queue_add(0x1C, *(s32 *)pvars, 0, 0x64);
        }
        pvars[0x3C] = 1;
        enemy_hatch_place_member(moby, arena_lone_enemy_moby(*(void **)pvars, 0), pvars[0x3C], 0, 0.0f);
    } else if (*(u16 *)(pvars + 0x14) != 0) {
        if (voice_line_1b_heard[0] == 0) {
            sound_stream_queue_add(0x1B, *(s32 *)pvars, 0, 0x64);
        }
        pvars[0x3C] = 1;
        enemy_hatch_place_member(moby, arena_lone_enemy_moby(*(void **)pvars, 1), pvars[0x3C], 0, 1.0f);
        enemy_hatch_place_member(moby, arena_lone_enemy_moby(*(void **)pvars, 2), pvars[0x3C], 1, -1.0f);
    }
    p = pvars + 0x15;
    for (j = 2; j >= 0; j--) {
        *p = 0;
        p--;
    }
}
/* localdecomp:end func_L07_003D93F0 */

/* localdecomp:start func_L07_003D9548 */
typedef unsigned int Q_003D9548 __attribute__((mode(TI)));
typedef struct { u8 pad[0x20]; void *objects[2]; } EnemyHatchMembers;
/* Places a newly taken group member at the hatch, 1.5 above it and offset sideways by 3 times
   offset, and records it in the given pvars slot. */
void enemy_hatch_place_member(void *hatch, void *member, s32 unused, s32 slot, f32 offset) {
    extern u8 *enemy_group_block(void *);
    extern void arena_call_moby_callback(void *, void *);
    extern void arena_track_moby(void *, void *);
    u8 *moby = hatch;
    u8 *spawned = member;
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 slot_index = slot;
    u8 *group_block = enemy_group_block(spawned);
    *(s16 *)(group_block + 0xE) = 0x3E;
    if (pvars[0x3C]) *(s16 *)(group_block + 0xE) = 0x91;
    group_block[0x1E] = 0;
    *(Q_003D9548 *)(spawned + 0x10) = *(Q_003D9548 *)(moby + 0x10);
    *(f32 *)(spawned + 0x18) += 1.5f;
    if (offset != 0.0f) *(f32 *)(spawned + 0x10) += offset * 3.0f;
    arena_call_moby_callback(*(void **)(group_block + 4), spawned);
    *(f32 *)(spawned + 0xF8) = *(f32 *)(moby + 0xF8);
    arena_track_moby(*(void **)pvars, spawned);
    ((EnemyHatchMembers *)pvars)->objects[slot_index] = spawned;
}
/* localdecomp:end func_L07_003D9548 */

/* localdecomp:start func_L07_003D9630 */
extern s32 arena_target_is_gone(void *);
extern f32 dist2_xy(void *, void *);

/* Forgets each of the two spawned members for which `arena_target_is_gone` is true or that is within
   22 units of the moby in pvars word 0. Returns 0 at the first one that is neither, else 1. */
s32 enemy_hatch_members_cleared(u8 *moby) {
    s32 *member_slot;
    u8 *pvars;
    s32 i = 0;

    pvars = *(u8 **)(moby + 0x68);
    member_slot = (s32 *)(pvars + 0x20);
    do {
        if (*member_slot != 0) {
            if (arena_target_is_gone((void *)*member_slot) == 0) {
                if (484.0f < dist2_xy((u8 *)*member_slot + 0x10, *(u8 **)pvars + 0x10)) {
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
