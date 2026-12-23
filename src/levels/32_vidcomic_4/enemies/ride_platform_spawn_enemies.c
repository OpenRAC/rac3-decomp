#include "common.h"
#include "names/levels/data_32.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L32_003B6618 */
extern s32 rand_int(s32, s32);

/* Picks at random one of the platform's 16 x marks already passed. Returns an index from -1 up
   to the last passed mark, or -2 if none has been passed; values of 1.0 or less are unused
   marks. */
s32 ride_platform_random_passed_mark(void *moby) {
    s32 i;
    s32 last_passed;
    f32 *marks;
    f32 moby_x;

    last_passed = -1;
    moby_x = *(f32 *)((u8 *)moby + 0x10);
    marks = (f32 *)(*(u8 **)((u8 *)moby + 0x68) + 0xB0);
    for (i = 0; i < 16; i++, marks++) {
        if (*marks <= moby_x) {
            if (*marks > 1.0f) {
                last_passed = i;
            }
        }
    }
    if (last_passed == -1) {
        return -2;
    }
    return rand_int(-1, last_passed);
}
/* localdecomp:end func_L32_003B6618 */

/* localdecomp:start func_L32_003B66A0 */
#include "vu0.h"
typedef int u128_t __attribute__((mode(TI)));
extern f32 ride_platform_smoke_spin_rate; __asm__(".extern D_L32_001DEF44, 4");
extern f32 ride_platform_smoke_end_size_min; __asm__(".extern D_L32_001DEF4C, 4");
extern f32 ride_platform_smoke_end_size_max; __asm__(".extern D_L32_001DEF48, 4");
extern f32 ride_platform_smoke_heading_spread; __asm__(".extern D_L32_001DEF1C, 4");
extern f32 ride_platform_smoke_speed_min; __asm__(".extern D_L32_001DEF64, 4");
extern f32 ride_platform_smoke_speed_max; __asm__(".extern D_L32_001DEF60, 4");
extern f32 ride_platform_smoke_spawn_radius; __asm__(".extern D_L32_001DEF58, 4");
extern f32 ride_platform_smoke_y_offset; __asm__(".extern D_L32_001DEF68, 4");
extern s32 ride_platform_smoke_start_color_a; __asm__(".extern D_L32_001DEF30, 4");
extern s32 ride_platform_smoke_start_color_b; __asm__(".extern D_L32_001DEF2C, 4");
extern s32 ride_platform_smoke_end_color_a; __asm__(".extern D_L32_001DEF28, 4");
extern s32 ride_platform_smoke_end_color_b; __asm__(".extern D_L32_001DEF24, 4");
extern f32 ride_platform_smoke_z_accel; __asm__(".extern D_L32_001DEF20, 4");
extern f32 ride_platform_smoke_start_size; __asm__(".extern D_L32_001DEF50, 4");
extern f32 D_L32_001DEF18; __asm__(".extern D_L32_001DEF18, 4");
extern u8 D_L32_001E9980[];
extern f32 rand_range(f32, f32);
extern f32 angle_wrap_front(f32);
extern f32 angle_add(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 lerp(f32, f32, f32);
extern void moby_point_position(void *, s32, void *);
extern f32 progress_ease_in(s32, s32, f32);
extern s32 colour_lerp(f32, s32, s32);
extern s32 coll_line(void *, void *, s32, void *, s32);

/* Particle update for the platform's flying sparks or smoke. A new one starts near the moby's
   point 0 with a random horizontal velocity; then it falls behind, slides off collision it hits,
   and changes size, color, rotation and opacity with age. */
void ride_platform_smoke_particle_update(u8 *particle, u8 *info) {
    u8 *moby;
    u8 *emitter;
    f32 spawn_angle, f21, speed, heading, f24, start_rotation, rotation_change, end_size;
    f32 fs, fz;
    u16 spin;
    f32 next_pos[4];
    f32 offset[4];
    f32 velocity[4];
    if (info != 0) {
        moby = *(u8 **)info;
        emitter = *(u8 **)(info + 4);
        if (moby != 0) if (emitter != 0) {
            spin = *(u16 *)(info + 0xE);
            start_rotation = (f32)(spin & 0xFF);
            rotation_change = ride_platform_smoke_spin_rate * (f32)*(s16 *)(info + 8) * (f32)(spin >> 8) * 0.00390625f;
            end_size = lerp(ride_platform_smoke_end_size_min, ride_platform_smoke_end_size_max, (f32)*(u8 *)(info + 0xC) * 0.00390625f);
            if (*(u16 *)(info + 0xA) & 1) {
                f21 = 0.0f;
                f24 = 1.0f;
                heading = angle_add(angle_wrap_front(rand_range(-ride_platform_smoke_heading_spread, ride_platform_smoke_heading_spread)), 3.1415927f);
                speed = rand_range(ride_platform_smoke_speed_min, ride_platform_smoke_speed_max);
                spawn_angle = angle_wrap_front(rand_range(f21, 6.2831855f));
                moby_point_position(moby, 0, particle + 0x10);
                offset[0] = fast_cos(spawn_angle) * ride_platform_smoke_spawn_radius;
                offset[2] = fast_sin(spawn_angle) * ride_platform_smoke_spawn_radius;
                offset[1] = f21;
                vec_add_ab(particle + 0x10, particle + 0x10, offset);
                *(f32 *)(particle + 0x14) += ride_platform_smoke_y_offset;
                velocity[0] = fast_cos(heading) * speed;
                velocity[2] = fast_sin(heading) * speed;
                *(f32 *)(info + 0x10) = velocity[0];
                velocity[1] = f21;
                *(f32 *)(info + 0x14) = velocity[2];
                *(s32 *)(info + 0x18) = colour_lerp(rand_range(f21, f24), ride_platform_smoke_start_color_a, ride_platform_smoke_start_color_b);
                *(s32 *)(info + 0x1C) = colour_lerp(rand_range(f21, f24), ride_platform_smoke_end_color_a, ride_platform_smoke_end_color_b);
            }
            *(f32 *)(info + 0x14) += ride_platform_smoke_z_accel;
            *(u128_t *)next_pos = *(u128_t *)(particle + 0x10);
            next_pos[0] += *(f32 *)(info + 0x10);
            next_pos[2] += *(f32 *)(info + 0x14);
            if (coll_line(particle + 0x10, next_pos, 1, moby, 0) != 0) {
                u8 *g = D_L32_001E9980;
                if (*(s32 *)(g + 0x18) != 0) {
                    f32 z = next_pos[2];
                    f32 d = *(f32 *)(info + 0x10) * 0.74f;
                    next_pos[0] = *(f32 *)(particle + 0x10) + d;
                    next_pos[2] = (*(f32 *)(particle + 0x14) <= *(f32 *)(g + 0x24)) ? z - d : z + d;
                }
            }
            *(u128_t *)(particle + 0x10) = *(u128_t *)next_pos;
            fs = start_rotation + rotation_change;
            fz = 0.0f;
            *(f32 *)(particle + 0xC) = lerp(ride_platform_smoke_start_size, end_size, progress_ease_in(*(s16 *)(particle + 0xA), *(s16 *)(info + 8), fz));
            *(s32 *)(particle + 4) = colour_lerp(progress_ease_in(*(s16 *)(particle + 0xA), *(s16 *)(info + 8), fz), *(s32 *)(info + 0x18), *(s32 *)(info + 0x1C));
            *(s32 *)(particle + 4) = (*(s32 *)(particle + 4) & 0xFFFFFF) + ((s32)(progress_ease_in(*(s16 *)(info + 8) - *(s16 *)(particle + 0xA), *(s16 *)(info + 8), D_L32_001DEF18) * 128.0f) << 24);
            *(u8 *)(particle + 8) = (s32)lerp(start_rotation, fs, progress_ease_in(*(s16 *)(particle + 0xA), *(s16 *)(info + 8), fz)) % 256;
        }
    }
}
/* localdecomp:end func_L32_003B66A0 */

/* localdecomp:start func_L32_003B6A58 */
extern s32 ring_boss_frame_counter;
extern s32 ride_platform_spawn_intervals;
__asm__(".extern D_L32_001DEE70, 4");
extern s32 D_L32_001DEE70_sdata[] __attribute__((section(".sdata")));
typedef int u128_003B6A58 __attribute__((mode(TI)));
typedef struct RidePlatformPathSpawnerVars {
    u8 pad00[0x80];
    u8 f80[0x210 - 0x80];
} RidePlatformPathSpawnerVars;
typedef struct RidePlatformPathMoby {
    u8 pad00[0x68];
    RidePlatformPathSpawnerVars *f68;
    u8 pad6C[0x100 - 0x6C];
} RidePlatformPathMoby;
extern RidePlatformPathMoby *moby_array[] __attribute__((section(".sdata")));

typedef struct {
    u8 pad00[0x68];
    f32 *geometry;
} RidePlatformEnemy;
typedef struct {
    u8 pad00[0x130];
    f32 anchorX;
    u8 pad134[0x1C];
    struct RidePlatformEnemySlots { RidePlatformEnemy *items[48]; } slots;
    u8 pad210[0x14];
    f32 band0, band1, maxX;
    s32 tile;
    u8 pad234[4];
    f32 minX;
    u8 pad23C[0x14];
    f32 anchorZ;
} SpawnerState_003B6A58;
typedef struct {
    u8 pad00[0x10];
    f32 x, y, z;
    u8 pad1C[0x4C];
    SpawnerState_003B6A58 *state;
} RidePlatformSpawnMoby;
/* Every few frames, at a rate set by how far in x the platform is, spawns a vid-comic enemy in a
   free one of its 48 slots at the moby's point 1, using one of a spawner's path sets shifted by
   how far the platform has moved. Dead enemies are cleared from the slots first. */
void ride_platform_spawn_enemies(RidePlatformSpawnMoby *moby)
{
    extern void moby_point_position(void *, s32, void *);
    extern s32 rand_int(s32, s32);
    extern RidePlatformEnemy *vidcomic_enemy_1946_spawn(u128_003B6A58 *, s32, s32, f32 *, f32 *);
    SpawnerState_003B6A58 *pvars;
    struct RidePlatformEnemySlots *table;
    RidePlatformEnemy **q, **slot;
    s32 i, spawn_now, found, path_index, j, lo, hi, off, size;
    u128_003B6A58 spawn_pos;
    f32 y;
    f32 *p;
    RidePlatformEnemy *enemy;

    spawn_now = 0;
    pvars = moby->state;
    table = &pvars->slots;
    q = table->items;
    i = 0x2F;
loop1:
    if (*q != 0) {
        if (!(((u8 *)*q)[0x20] < 0xFD)) {
            *q = 0;
        }
    }
    i--;
    q++;
    if (i >= 0) goto loop1;
    y = moby->x;
    if (!(pvars->maxX < y)) {
        if (pvars->band1 < y) {
            spawn_now = (ring_boss_frame_counter % D_L32_001DEE70_sdata[2]) == 0;
        } else if (pvars->band0 < y) {
            spawn_now = (ring_boss_frame_counter % D_L32_001DEE70_sdata[1]) == 0;
        } else if (pvars->minX < y) {
            spawn_now = (ring_boss_frame_counter % ride_platform_spawn_intervals) == 0;
        }
    }
    if (spawn_now) {
        found = 0;
        i = 0;
        size = 0x210;
        for (; i < 0x30 && !found; i++) {
            slot = &table->items[i];
            if (*slot == 0) {
                found = 1;
                moby_point_position(moby, 1, &spawn_pos);
                if (moby->x > pvars->band1) {
                    hi = 3;
                    lo = 2;
                } else {
                    hi = 1;
                    lo = 0;
                }
                path_index = rand_int(lo, hi);
                off = path_index * size + 0x80;
                enemy = vidcomic_enemy_1946_spawn(&spawn_pos, (s32)moby_array[0][pvars->tile].f68 + off, 1, 0, 0);
                do {
                    *slot = enemy;
                } while (0);
                if (table->items[i] != 0) {
                    p = table->items[i]->geometry + 64;
                    for (j = 0x1F; j >= 0; j--, p++) {
                        p[-0x20] += moby->x - pvars->anchorX;
                        p[0] += moby->z - pvars->anchorZ;
                    }
                }
            }
        }
    }
}
/* localdecomp:end func_L32_003B6A58 */
