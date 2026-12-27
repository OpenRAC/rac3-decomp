#include "common.h"
#include "names/levels/data_32.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/vidcomic_4_records.h"

/* localdecomp:start func_L32_003B6618 */
extern s32 rand_int(s32, s32);

/* Picks at random one of the platform's 16 x marks already passed. Returns an index from -1 up
   to the last passed mark, or -2 if none has been passed; values of 1.0 or less are unused
   marks. */
s32 ride_platform_random_passed_mark(struct Moby *moby) {
    s32 i;
    s32 last_passed;
    f32 *marks;
    f32 moby_x;

    last_passed = -1;
    moby_x = moby->position.x;
    marks = (f32 *)((u8 *)moby->pvar + 0xB0);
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
void ride_platform_smoke_particle_update(struct RidePlatformSmokeRecord2 *particle, struct RidePlatformSmokeRecord *info) {
    struct Moby *moby;
    u8 *emitter;
    f32 spawn_angle, f21, speed, heading, f24, start_rotation, rotation_change, end_size;
    f32 fs, fz;
    u16 spin;
    f32 next_pos[4];
    f32 offset[4];
    f32 velocity[4];
    if (info != 0) {
        moby = info->moby;
        emitter = info->emitter;
        if (moby != 0) if (emitter != 0) {
            spin = info->spin;
            start_rotation = (f32)(spin & 0xFF);
            rotation_change = ride_platform_smoke_spin_rate * (f32)info->total * (f32)(spin >> 8) * 0.00390625f;
            end_size = lerp(ride_platform_smoke_end_size_min, ride_platform_smoke_end_size_max, (f32)info->unk_0C * 0.00390625f);
            if (info->unk_0A & 1) {
                f21 = 0.0f;
                f24 = 1.0f;
                heading = angle_add(angle_wrap_front(rand_range(-ride_platform_smoke_heading_spread, ride_platform_smoke_heading_spread)), 3.1415927f);
                speed = rand_range(ride_platform_smoke_speed_min, ride_platform_smoke_speed_max);
                spawn_angle = angle_wrap_front(rand_range(f21, 6.2831855f));
                moby_point_position(moby, 0, &particle->unk_10);
                offset[0] = fast_cos(spawn_angle) * ride_platform_smoke_spawn_radius;
                offset[2] = fast_sin(spawn_angle) * ride_platform_smoke_spawn_radius;
                offset[1] = f21;
                vec_add_ab(&particle->unk_10, &particle->unk_10, offset);
                particle->unk_10.y += ride_platform_smoke_y_offset;
                velocity[0] = fast_cos(heading) * speed;
                velocity[2] = fast_sin(heading) * speed;
                info->unk_10 = velocity[0];
                velocity[1] = f21;
                info->unk_14 = velocity[2];
                info->color = colour_lerp(rand_range(f21, f24), ride_platform_smoke_start_color_a, ride_platform_smoke_start_color_b);
                info->color2 = colour_lerp(rand_range(f21, f24), ride_platform_smoke_end_color_a, ride_platform_smoke_end_color_b);
            }
            info->unk_14 += ride_platform_smoke_z_accel;
            *(vu0_q *)next_pos = *(vu0_q *)&particle->unk_10;
            next_pos[0] += info->unk_10;
            next_pos[2] += info->unk_14;
            if (coll_line(&particle->unk_10, next_pos, 1, moby, 0) != 0) {
                struct RidePlatformSmokeParticleRecord *g = D_L32_001E9980;
                if (g->unk_18 != 0) {
                    f32 z = next_pos[2];
                    f32 d = info->unk_10 * 0.74f;
                    next_pos[0] = particle->unk_10.x + d;
                    next_pos[2] = (particle->unk_10.y <= g->unk_24) ? z - d : z + d;
                }
            }
            *(vu0_q *)&particle->unk_10 = *(vu0_q *)next_pos;
            fs = start_rotation + rotation_change;
            fz = 0.0f;
            particle->unk_0C = lerp(ride_platform_smoke_start_size, end_size, progress_ease_in(particle->unk_0A, info->total, fz));
            particle->color = colour_lerp(progress_ease_in(particle->unk_0A, info->total, fz), info->color, info->color2);
            particle->color = (particle->color & 0xFFFFFF) + ((s32)(progress_ease_in(info->total - particle->unk_0A, info->total, D_L32_001DEF18) * 128.0f) << 24);
            particle->unk_08 = (s32)lerp(start_rotation, fs, progress_ease_in(particle->unk_0A, info->total, fz)) % 256;
        }
    }
}
/* localdecomp:end func_L32_003B66A0 */

/* localdecomp:start func_L32_003B6A58 */
extern s32 ring_boss_frame_counter;
extern s32 ride_platform_spawn_intervals;
__asm__(".extern D_L32_001DEE70, 4");
extern s32 D_L32_001DEE70_sdata[] __attribute__((section(".sdata")));
extern struct Moby *moby_array[] __attribute__((section(".sdata")));

typedef struct {
    u8 pad00[0x130];
    f32 anchorX;
    u8 pad134[0x1C];
    struct RidePlatformEnemySlots { struct Moby *items[48]; } slots;
    u8 pad210[0x14];
    f32 band0, band1, maxX;
    s32 tile;
    u8 pad234[4];
    f32 minX;
    u8 pad23C[0x14];
    f32 anchorZ;
} SpawnerState;
/* Every few frames, at a rate set by how far in x the platform is, spawns a vid-comic enemy in a
   free one of its 48 slots at the moby's point 1, using one of a spawner's path sets shifted by
   how far the platform has moved. Dead enemies are cleared from the slots first. */
void ride_platform_spawn_enemies(struct Moby *moby)
{
    extern void moby_point_position(void *, s32, void *);
    extern s32 rand_int(s32, s32);
    extern struct Moby *vidcomic_enemy_1946_spawn(vu0_q *, s32, s32, f32 *, f32 *);
    SpawnerState *pvars;
    struct RidePlatformEnemySlots *table;
    struct Moby **q, **slot;
    s32 i, spawn_now, found, path_index, j, lo, hi, off, size;
    vu0_q spawn_pos;
    f32 y;
    f32 *p;
    struct Moby *enemy;

    spawn_now = 0;
    pvars = moby->pvar;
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
    y = moby->position.x;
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
                if (moby->position.x > pvars->band1) {
                    hi = 3;
                    lo = 2;
                } else {
                    hi = 1;
                    lo = 0;
                }
                path_index = rand_int(lo, hi);
                off = path_index * size + 0x80;
                enemy = vidcomic_enemy_1946_spawn(&spawn_pos, (s32)moby_array[0][pvars->tile].pvar + off, 1, 0, 0);
                do {
                    *slot = enemy;
                } while (0);
                if (table->items[i] != 0) {
                    p = *(f32 **)&table->items[i]->pvar + 64;
                    for (j = 0x1F; j >= 0; j--, p++) {
                        p[-0x20] += moby->position.x - pvars->anchorX;
                        p[0] += moby->position.z - pvars->anchorZ;
                    }
                }
            }
        }
    }
}
/* localdecomp:end func_L32_003B6A58 */
