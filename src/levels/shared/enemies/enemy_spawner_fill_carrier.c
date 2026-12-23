#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/levels/single/d_l01_0021de20.h"
#include "names/variants/levels/shared/enemies/enemy_spawner_fill_carrier.h"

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

/* localdecomp:start func_L01_003B6EB8 */
typedef struct {
    s32 w0;
    u8 p4[0x78 - 0x4];
    s32 w78;
    s32 w7C;
    u8 p80[0x90 - 0x80];
    s32 w90[4];
    s32 wA0[4];
    u8 pB0[0xD0 - 0xB0];
    s32 wD0[4];
    u8 pE0[0xF0 - 0xE0];
    s32 wF0[4];
} CarrierSpawnerVars;

extern Fn_003B52B0 *enemy_class_vtable_get(s32);
extern u8 *enemy_spawner_create_moby(u8 *a0, s32 *a1, s32 a2, s32 a3, Fn_003B52B0 *cb);
extern s32 enemy_spawner_add_to_group(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4);
extern void moby_update_once(void *a, void *b, UpdatableMoby *o);
extern u8 *moby_array_003B6EB8;
__asm__(".extern D_L01_001E001C_003B6EB8, 16");
extern s32 moby_group_total;
__asm__(".extern D_L01_001E0058_003B6EB8, 16");
extern u16 *moby_groups[];

/* Returns the moby at an index of the level's moby array. */
static __inline__ u8 *moby_003B6EB8(s32 index) {
    return moby_array_003B6EB8 + (index << 8);
}

/* Spawns up to budget enemies from the four second-set groups, starting with a different group
   each time, puts each batch in a moby group and records it at +0xA0. Used for carrier
   deliveries. */
void enemy_spawner_fill_carrier(u8 *self, u8 *pvars, s32 budget) {
    CarrierSpawnerVars *spawner = (CarrierSpawnerVars *)pvars;
    Fn_003B52B0 *iface;
    s32 i;
    s32 j;
    s32 quota;
    s32 slot;
    s32 point;
    s32 group;
    u8 *moby;
    u16 *entry;

    iface = enemy_class_vtable_get(spawner->w0);
    for (i = 0; i < 4; i++) {
        spawner->wA0[i] = -1;
    }
    for (j = 0; j < 4; j++) {
        i = (j + spawner->w7C) % 4;
        if (spawner->wD0[i] == -1) continue;
        quota = spawner->w90[i];
        if (quota == 0) continue;
        slot = spawner->wF0[i];
        group = 0xFF;
        spawner->w78 = 1;
        point = 0;
        while (quota != 0 && budget > 0) {
            u16 *p = &moby_groups[spawner->wD0[i]][point];
            moby = enemy_spawner_create_moby(self, (s32 *)spawner, (s32)moby_003B6EB8(*p & 0x7FFF), spawner->w0, iface);
            point++;
            if (moby == 0) break;
            group = enemy_spawner_add_to_group((s32)self, (s32)spawner, (s32)moby, group, slot);
            quota--;
            budget--;
        }
        spawner->w78 = 0;
        for (entry = moby_groups[group]; (group & 0xFF) != 0xFF && group <= moby_group_total && entry != 0 && ((s16)entry[-1] >= 0 || entry == moby_groups[group]); entry++) {
            moby = moby_003B6EB8(*entry & 0x7FFF);
            if (moby == 0) break;
            if (moby[0x20] == 0) {
                moby_update_once(self, spawner, (UpdatableMoby *)moby);
            }
        }
        spawner->wA0[i] = group;
    }
    spawner->w7C = i + 1;
}
/* localdecomp:end func_L01_003B6EB8 */
