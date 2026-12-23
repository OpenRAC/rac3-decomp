#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/levels/single/d_l01_001e0058.h"
#include "names/levels/single/d_l01_0021de20.h"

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
extern void enemy_spawner_init(u8 *a0, u8 *a1);

/* localdecomp:start func_L01_003B56B8 */
typedef struct {
    u8 p0[4];
    s32 w4;
    s32 w8;
    f32 fC;
    s32 w10;
    f32 f14;
    u8 p18[0x30 - 0x18];
    s32 w30;
    u8 p34[0x54 - 0x34];
    s32 w54;
    s32 w58;
    u8 p5C[0x78 - 0x5C];
    s32 w78;
    u8 p7C[0xB0 - 0x7C];
    s32 wB0;
    s32 wB4;
    s32 wB8;
    s32 wBC;
    u8 pC0[0xC8 - 0xC0];
    s32 wC8;
    s32 wCC;
    s32 aD0[4];
    s32 aE0[4];
    u8 pF0[0x100 - 0xF0];
    s32 a100[4];
} EnemySpawnerVars;
extern s16 *moby_groups[];
extern s32 moby_group_total;

/* Sets up an enemy spawner from its placement data: computes the total spawn budget (-1 for
   endless), counts and compacts its two sets of spawn points, fills in default shares for the
   first set and enters state 1. */
void enemy_spawner_init(u8 *self, u8 *pvars) {
    EnemySpawnerVars *spawner = (EnemySpawnerVars *)pvars;
    s16 *entry;
    u8 *member;
    s32 first_set_count;
    s32 second_set_count;
    s32 i;

    self[0x30] = 0xFF;
    spawner->wBC = spawner->w10;
    if (spawner->w30 < 0) {
        spawner->wBC = -1;
    } else {
        spawner->wBC += spawner->w30;
    }
    first_set_count = 0;
    if (spawner->w4 != -1) {
        entry = moby_groups[spawner->w4];
        while ((spawner->w4 & 0xFF) != 0xFF && spawner->w4 <= moby_group_total && entry != 0 && (entry[-1] >= 0 || entry == moby_groups[spawner->w4])) {
            member = moby_array + ((*(u16 *)entry & 0x7FFF) << 8);
            if (member == 0) break;
            first_set_count++;
            entry++;
        }
    }
    spawner->wB0 = first_set_count;
    if (spawner->w8 != -1) first_set_count++;
    spawner->wB4 = first_set_count;
    second_set_count = 0;
    spawner->wC8 = 0;
    spawner->wCC = 0;
    for (i = 0; i < 4; i++) {
        spawner->a100[i] = 0;
        if (spawner->aD0[i] != -1) {
            entry = moby_groups[spawner->aD0[i]];
            while ((spawner->aD0[i] & 0xFF) != 0xFF && spawner->aD0[i] <= moby_group_total && entry != 0 && (entry[-1] >= 0 || entry == moby_groups[spawner->aD0[i]])) {
                member = moby_array + ((*(u16 *)entry & 0x7FFF) << 8);
                if (member == 0) break;
                spawner->a100[i]++;
                entry++;
            }
            second_set_count += spawner->a100[i];
            if (spawner->wC8 < i) {
                spawner->aD0[spawner->wC8] = spawner->aD0[i];
                spawner->aD0[i] = -1;
                spawner->a100[spawner->wC8] = spawner->a100[i];
                spawner->a100[i] = 0;
            }
            spawner->wC8++;
        }
        if (spawner->aE0[i] != -1) {
            second_set_count++;
            if (spawner->wCC < i) {
                spawner->aE0[spawner->wCC] = spawner->aE0[i];
                spawner->aE0[i] = -1;
            }
            spawner->wCC++;
        }
    }
    spawner->wB8 = second_set_count;
    if (spawner->fC < 0.0f) {
        if (second_set_count == 0) {
            spawner->fC = 1.0f;
        } else {
            spawner->fC = (f32)first_set_count / (f32)(first_set_count + second_set_count);
            if (spawner->fC > 1.0f) {
                spawner->fC = 1.0f;
            } else if (spawner->fC < 0.0f) {
                spawner->fC = 0.0f;
            }
        }
    } else if (spawner->fC > 1.0f) {
        spawner->fC = 1.0f;
    }
    if (spawner->f14 < 0.0f) {
        if (second_set_count == 0) {
            spawner->f14 = 1.0f;
        } else {
            spawner->f14 = (f32)first_set_count / (f32)(first_set_count + second_set_count);
            if (spawner->f14 > 1.0f) {
                spawner->f14 = 1.0f;
            } else if (spawner->f14 < 0.0f) {
                spawner->f14 = 0.0f;
            }
        }
    } else if (spawner->f14 > 1.0f) {
        spawner->f14 = 1.0f;
    }
    spawner->w54 = 0;
    spawner->w58 = 0;
    spawner->w78 = 0;
    ((void (*)(u8 *, s32, s32))moby_set_state)(self, 1, -1);
}
/* localdecomp:end func_L01_003B56B8 */
