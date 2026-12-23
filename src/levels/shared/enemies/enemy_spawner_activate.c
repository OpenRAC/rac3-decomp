#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/variants/levels/shared/enemies/enemy_spawner_activate.h"

typedef struct {
    u8 pad[0x34];
    u16 h34;
    u8 pad36[0x32];
    s32 *w68;
} MissionResultMoby;
typedef struct {
    u8 pad0[0x10];
    s32 w10;
    u8 pad14[0x1C - 0x14];
    s32 w1C;
    u8 pad20[0x30 - 0x20];
    s32 w30;
} EnemySpawnerCounts;
typedef struct {
    u8 pad0[0x68];
    EnemySpawnerCounts *p68;
} EnemySpawnerMoby;
typedef int u128_3B5048 __attribute__((mode(TI)));
typedef struct { u8 p0[0x10]; s32 w10; u8 p14[0x30]; u16 h44; } PoolMobyClass;
typedef struct { u8 p0[0x81]; u8 b81; u16 h82; } PoolMobySourceVars;
typedef struct {
    u8 p0[0x10]; u128_3B5048 pos; u8 b20; u8 b21; u8 p22[2]; PoolMobyClass *w24; u8 p28[8];
    u8 b30; u8 b31; u16 h32; u16 h34; u8 p36[0x32]; PoolMobySourceVars *w68; u8 p6C[0x13]; u8 b7F; u8 p80[0x15]; u8 b95;
    u8 p96[2]; s32 w98; u8 p9C[0x24]; u8 vC0[0x30]; u128_3B5048 vF0;
} PoolMoby;
typedef struct { f32 f0; s16 h4; } PoolMobyHealth;
typedef struct { s16 h0; s16 h2; u8 b4; u8 b5; u8 b6; u8 p7[0x13]; u8 b1A; u8 p1B[0x1D]; s16 h38; } PoolMobyTint;
typedef struct { u8 p0[8]; void *w8; } PoolMobyOwnerLink;
typedef struct UpdatableMoby {
    u8 pad[0x24];
    s32 w24;
    u8 pad28[0x3C];
    void (*fn64)(struct UpdatableMoby *);
} UpdatableMoby;
typedef void (*Fn_003B52B0)(u8 *, s32);

extern void moby_set_state(s32, s32, s32);
extern u8 *moby_array;
extern void challenge_round_release_carriers(u8 *a0);
extern u8 *challenge_next_round(u8 *a0);
extern u8 *level_cuboids_l01[];
extern void hero_teleport(u8 *, u8 *, s32, s32);
extern void camera_fixed_reset(s32);
extern s32 challenge_round_enemy_total(u8 *);

/* declared by functions of L01_003B2F80.c, which this file was cut from */
extern void moby_set_state(s32, s32, s32);
extern void enemy_spawner_spawn(u8 *a0, u8 *s, s32 a2, f32 t);

/* localdecomp:start func_L01_003B5FD8 */
extern u8 progress_flags[];
extern s32 level_current;
extern void enemy_spawner_spawn(u8 *a0, u8 *s, s32 a2, f32 t);

/* Activates a spawner: clears its counters, enters state 2 and, if its progress flag conditions
   allow, spawns the initial batch. */
void enemy_spawner_activate(u8 *self) {
    u8 *spawner = *(u8 **)(self + 0x68);
    s32 initial_count;
    *(s32 *)(spawner + 0x68) = 0xFF;
    *(s32 *)(spawner + 0x24) = 0;
    *(s32 *)(spawner + 0x60) = 0;
    *(s32 *)(spawner + 0x64) = 0;
    *(s32 *)(spawner + 0x4C) = 0;
    *(s32 *)(spawner + 0xC0) = 0;
    *(s32 *)(spawner + 0xC4) = 0;
    *(s32 *)(spawner + 0x78) = 0;
    *(s32 *)(spawner + 0x7C) = 0;
    *(s32 *)(spawner + 0x8C) = 0;
    *(s32 *)(spawner + 0x11C) = 0;
    if (self[0x20] == 4) {
        self[0xBC] = 2;
    } else {
        ((void (*)(u8 *, s32, s32))moby_set_state)(self, 2, -1);
    }
    *(u16 *)(self + 0x34) &= ~2;
    initial_count = *(s32 *)(spawner + 0x10);
    if (initial_count > 0) {
        if (*(s32 *)(spawner + 0x110) != -1 && !(progress_flags[*(s32 *)(spawner + 0x110) + level_current * 16] & 0x80)) {
            return;
        }
        if (*(s32 *)(spawner + 0x114) != -1 && (progress_flags[*(s32 *)(spawner + 0x114) + level_current * 16] & 0x80)) {
            return;
        }
        enemy_spawner_spawn(self, spawner, initial_count, *(f32 *)(spawner + 0x14));
        if (*(f32 *)(spawner + 0xC) != *(f32 *)(spawner + 0x14)) {
            *(s32 *)(spawner + 0x60) = 0;
            *(s32 *)(spawner + 0x64) = 0;
        }
    }
}
/* localdecomp:end func_L01_003B5FD8 */
