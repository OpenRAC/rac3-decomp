#include "common.h"

/* localdecomp:start func_L32_003B6618 */
extern s32 func_00382498(s32, s32);

/* Picks at random one of the platform's 16 x marks already passed. Returns an index from -1 up
   to the last passed mark, or -2 if none has been passed; values of 1.0 or less are unused
   marks. */
s32 func_L32_003B6618(void *moby) {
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
    return func_00382498(-1, last_passed);
}
/* localdecomp:end func_L32_003B6618 */

/* localdecomp:start func_L32_003B66A0 */
#include "vu0.h"
typedef int u128_t __attribute__((mode(TI)));
extern f32 D_L32_001DEF44; __asm__(".extern D_L32_001DEF44, 4");
extern f32 D_L32_001DEF4C; __asm__(".extern D_L32_001DEF4C, 4");
extern f32 D_L32_001DEF48; __asm__(".extern D_L32_001DEF48, 4");
extern f32 D_L32_001DEF1C; __asm__(".extern D_L32_001DEF1C, 4");
extern f32 D_L32_001DEF64; __asm__(".extern D_L32_001DEF64, 4");
extern f32 D_L32_001DEF60; __asm__(".extern D_L32_001DEF60, 4");
extern f32 D_L32_001DEF58; __asm__(".extern D_L32_001DEF58, 4");
extern f32 D_L32_001DEF68; __asm__(".extern D_L32_001DEF68, 4");
extern s32 D_L32_001DEF30; __asm__(".extern D_L32_001DEF30, 4");
extern s32 D_L32_001DEF2C; __asm__(".extern D_L32_001DEF2C, 4");
extern s32 D_L32_001DEF28; __asm__(".extern D_L32_001DEF28, 4");
extern s32 D_L32_001DEF24; __asm__(".extern D_L32_001DEF24, 4");
extern f32 D_L32_001DEF20; __asm__(".extern D_L32_001DEF20, 4");
extern f32 D_L32_001DEF50; __asm__(".extern D_L32_001DEF50, 4");
extern f32 D_L32_001DEF18; __asm__(".extern D_L32_001DEF18, 4");
extern u8 D_L32_001E9980[];
extern f32 func_003824E0(f32, f32);
extern f32 func_0038DB48(f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_003C4088(f32, f32, f32);
extern void func_003C2F58(void *, s32, void *);
extern f32 func_L03_0034B148(s32, s32, f32);
extern s32 func_0038DBD8(f32, s32, s32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);

/* Particle update for the platform's flying sparks or smoke. A new one starts near the moby's
   point 0 with a random horizontal velocity; then it falls behind, slides off collision it hits,
   and changes size, color, rotation and opacity with age. */
void func_L32_003B66A0(u8 *particle, u8 *info) {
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
            rotation_change = D_L32_001DEF44 * (f32)*(s16 *)(info + 8) * (f32)(spin >> 8) * 0.00390625f;
            end_size = func_003C4088(D_L32_001DEF4C, D_L32_001DEF48, (f32)*(u8 *)(info + 0xC) * 0.00390625f);
            if (*(u16 *)(info + 0xA) & 1) {
                f21 = 0.0f;
                f24 = 1.0f;
                heading = func_0038DAB8(func_0038DB48(func_003824E0(-D_L32_001DEF1C, D_L32_001DEF1C)), 3.1415927f);
                speed = func_003824E0(D_L32_001DEF64, D_L32_001DEF60);
                spawn_angle = func_0038DB48(func_003824E0(f21, 6.2831855f));
                func_003C2F58(moby, 0, particle + 0x10);
                offset[0] = func_0038D098(spawn_angle) * D_L32_001DEF58;
                offset[2] = func_0038D0B0(spawn_angle) * D_L32_001DEF58;
                offset[1] = f21;
                vec_add_ab(particle + 0x10, particle + 0x10, offset);
                *(f32 *)(particle + 0x14) += D_L32_001DEF68;
                velocity[0] = func_0038D098(heading) * speed;
                velocity[2] = func_0038D0B0(heading) * speed;
                *(f32 *)(info + 0x10) = velocity[0];
                velocity[1] = f21;
                *(f32 *)(info + 0x14) = velocity[2];
                *(s32 *)(info + 0x18) = func_0038DBD8(func_003824E0(f21, f24), D_L32_001DEF30, D_L32_001DEF2C);
                *(s32 *)(info + 0x1C) = func_0038DBD8(func_003824E0(f21, f24), D_L32_001DEF28, D_L32_001DEF24);
            }
            *(f32 *)(info + 0x14) += D_L32_001DEF20;
            *(u128_t *)next_pos = *(u128_t *)(particle + 0x10);
            next_pos[0] += *(f32 *)(info + 0x10);
            next_pos[2] += *(f32 *)(info + 0x14);
            if (func_003D3CB0(particle + 0x10, next_pos, 1, moby, 0) != 0) {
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
            *(f32 *)(particle + 0xC) = func_003C4088(D_L32_001DEF50, end_size, func_L03_0034B148(*(s16 *)(particle + 0xA), *(s16 *)(info + 8), fz));
            *(s32 *)(particle + 4) = func_0038DBD8(func_L03_0034B148(*(s16 *)(particle + 0xA), *(s16 *)(info + 8), fz), *(s32 *)(info + 0x18), *(s32 *)(info + 0x1C));
            *(s32 *)(particle + 4) = (*(s32 *)(particle + 4) & 0xFFFFFF) + ((s32)(func_L03_0034B148(*(s16 *)(info + 8) - *(s16 *)(particle + 0xA), *(s16 *)(info + 8), D_L32_001DEF18) * 128.0f) << 24);
            *(u8 *)(particle + 8) = (s32)func_003C4088(start_rotation, fs, func_L03_0034B148(*(s16 *)(particle + 0xA), *(s16 *)(info + 8), fz)) % 256;
        }
    }
}
/* localdecomp:end func_L32_003B66A0 */

/* localdecomp:start func_L32_003B6A58 */
extern s32 D_L32_001DF9C0;
extern s32 D_L32_001DEE70;
__asm__(".extern D_L32_001DEE70, 4");
extern s32 D_L32_001DEE70_sdata[] __attribute__((section(".sdata")));
typedef int u128_003B6A58 __attribute__((mode(TI)));
typedef struct Q_003B6A58 {
    u8 pad00[0x80];
    u8 f80[0x210 - 0x80];
} Q_003B6A58;
typedef struct R_003B6A58 {
    u8 pad00[0x68];
    Q_003B6A58 *f68;
    u8 pad6C[0x100 - 0x6C];
} R_003B6A58;
extern R_003B6A58 *D_L32_001DFE1C[] __attribute__((section(".sdata")));

typedef struct {
    u8 pad00[0x68];
    f32 *geometry;
} Spawned_003B6A58;
typedef struct {
    u8 pad00[0x130];
    f32 anchorX;
    u8 pad134[0x1C];
    struct SpawnTable_003B6A58 { Spawned_003B6A58 *items[48]; } slots;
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
} Spawner_003B6A58;
/* Every few frames, at a rate set by how far in x the platform is, spawns a vid-comic enemy in a
   free one of its 48 slots at the moby's point 1, using one of a spawner's path sets shifted by
   how far the platform has moved. Dead enemies are cleared from the slots first. */
void func_L32_003B6A58(Spawner_003B6A58 *moby)
{
    extern void func_003C2F58(void *, s32, void *);
    extern s32 func_00382498(s32, s32);
    extern Spawned_003B6A58 *func_L32_0039FE78(u128_003B6A58 *, s32, s32, f32 *, f32 *);
    SpawnerState_003B6A58 *pvars;
    struct SpawnTable_003B6A58 *table;
    Spawned_003B6A58 **q, **slot;
    s32 i, spawn_now, found, path_index, j, lo, hi, off, size;
    u128_003B6A58 spawn_pos;
    f32 y;
    f32 *p;
    Spawned_003B6A58 *enemy;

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
            spawn_now = (D_L32_001DF9C0 % D_L32_001DEE70_sdata[2]) == 0;
        } else if (pvars->band0 < y) {
            spawn_now = (D_L32_001DF9C0 % D_L32_001DEE70_sdata[1]) == 0;
        } else if (pvars->minX < y) {
            spawn_now = (D_L32_001DF9C0 % D_L32_001DEE70) == 0;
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
                func_003C2F58(moby, 1, &spawn_pos);
                if (moby->x > pvars->band1) {
                    hi = 3;
                    lo = 2;
                } else {
                    hi = 1;
                    lo = 0;
                }
                path_index = func_00382498(lo, hi);
                off = path_index * size + 0x80;
                enemy = func_L32_0039FE78(&spawn_pos, (s32)D_L32_001DFE1C[0][pvars->tile].f68 + off, 1, 0, 0);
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
