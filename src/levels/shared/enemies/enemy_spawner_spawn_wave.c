#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/levels/single/d_l01_0021de20.h"
#include "names/variants/levels/shared/enemies/enemy_spawner_spawn_wave.h"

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
extern Fn_003B52B0 *enemy_class_vtable_get(s32);

/* localdecomp:start func_L01_003B6B68 */
typedef struct {
    s32 w0;
    u8 p4[0x24 - 0x4];
    s32 w24;
    s32 w28;
    s32 w2C;
    u8 p30[0x68 - 0x30];
    s32 w68;
    u8 p6C[0xF0 - 0x6C];
    s32 wF0[13];
    s32 w124;
} WaveSpawnerVars;
typedef struct {
    u8 p0[0x10];
    s32 w10;
    u8 p14[0x44 - 0x14];
    u16 h44;
} WaveSpawnClass;
typedef struct {
    u8 p0[0x20];
    u8 b20;
    u8 p21[0x24 - 0x21];
    WaveSpawnClass *w24;
    u8 p28[0x34 - 0x28];
    u16 h34;
    u8 p36[0x98 - 0x36];
    s32 w98;
} WaveSpawnedMoby;

typedef void (*Fn_003B6B68)(u8 *, s32);

extern Fn_003B6B68 *enemy_class_vtable_get(s32);
extern u8 *enemy_spawner_pick_point(u8 *, f32, f32, s32 *);
extern u8 *enemy_spawner_create_moby(u8 *a0, s32 *a1, s32 a2, s32 a3, Fn_003B6B68 *cb);
extern s32 enemy_spawner_add_to_group(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4);
extern void moby_update_once(void *a, void *b, WaveSpawnedMoby *o);
extern void enemy_spawner_spawn_effect(void *a, char *b, char *c);
extern s32 moby_class_is_500_to_540(s32);
extern void moby_update_bounds(WaveSpawnedMoby *);
extern u8 *moby_array_003B6B68;
extern s32 moby_group_total;
extern u16 *moby_groups[];

/* Returns the moby at an index of the level's moby array. */
static __inline__ u8 *moby_003B6B68(s32 index) {
    return moby_array_003B6B68 + (index << 8);
}

/* Spawns up to count mobys of class oclass at free spawn points, grouping them and running a
   first update; first_set_share applies to the first spawn point set and with_effect adds the
   spawn effect. Returns the last group index (255 for none). */
s32 enemy_spawner_spawn_wave(u8 *self, u8 *pvars, f32 first_set_share, s32 oclass, s32 count, s32 with_effect) {
    WaveSpawnerVars *spawner = (WaveSpawnerVars *)pvars;
    Fn_003B6B68 *iface;
    f32 clearance;
    s32 group;
    s32 i;
    s32 set_index;
    s32 slot;
    u8 *point;
    WaveSpawnedMoby *moby;

    iface = enemy_class_vtable_get(oclass);
    if (iface[1] != 0) {
        clearance = ((f32 (*)(void))iface[1])();
    } else {
        clearance = 0.0f;
    }
    group = 0xFF;
    if (spawner->w28 != 0 && spawner->w2C != 0) {
        group = spawner->w68;
    }
    for (i = 0; i < count; i++) {
        point = enemy_spawner_pick_point(pvars, first_set_share, clearance, &set_index);
        if (point == 0) {
            spawner->w24 = 1;
            break;
        }
        if (set_index < 0) {
            slot = spawner->w124;
        } else {
            slot = spawner->wF0[set_index];
        }
        moby = (WaveSpawnedMoby *)enemy_spawner_create_moby(self, (s32 *)pvars, (s32)point, oclass, iface);
        if (moby == 0) {
            break;
        }
        if ((spawner->w28 != 0 && count >= 2) || slot >= 0) {
            group = enemy_spawner_add_to_group((s32)self, (s32)pvars, (s32)moby, group, slot);
        }
        if (group == 0xFF) {
            moby_update_once(self, pvars, moby);
        }
        if (with_effect != 0) {
            ((void (*)(void *, u8 *, u8 *, s32, s32))enemy_spawner_spawn_effect)(self, pvars, (u8 *)moby, 0, 0);
        }
    }
    if (group != 0xFF) {
        if (moby_class_is_500_to_540(oclass) != 0) {
            u16 *entry;
            for (entry = moby_groups[group]; (group & 0xFF) != 0xFF && group <= moby_group_total && entry != 0 && ((s16)entry[-1] >= 0 || entry == moby_groups[group]); entry++) {
                moby = (WaveSpawnedMoby *)moby_003B6B68(*entry & 0x7FFF);
                if (moby == 0) break;
                moby->h34 &= ~0x41;
                moby->h34 |= moby->w24->h44 & 0x1000;
                moby->w98 = moby->w24->w10;
                moby_update_bounds(moby);
            }
        }
        {
            u16 *entry;
            for (entry = moby_groups[group]; (group & 0xFF) != 0xFF && group <= moby_group_total && entry != 0 && ((s16)entry[-1] >= 0 || entry == moby_groups[group]); entry++) {
                moby = (WaveSpawnedMoby *)moby_003B6B68(*entry & 0x7FFF);
                if (moby == 0) break;
                if (moby->b20 == 0) {
                    moby_update_once(self, pvars, moby);
                }
            }
        }
    }
    spawner->w68 = group;
    return group;
}
/* localdecomp:end func_L01_003B6B68 */
