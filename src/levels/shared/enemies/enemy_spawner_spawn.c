#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/variants/levels/shared/enemies/enemy_spawner_spawn.h"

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
extern Fn_003B52B0 *func_L01_00326D98(void);

/* localdecomp:start func_L01_003B78F8 */
extern s32 enemy_spawner_spawn_carrier(u8 *a0, u8 *a1);
extern void enemy_spawner_spawn_wave(u8 *a0, u8 *a1, s32 a2, s32 a3, s32 a4);
extern void enemy_spawner_fill_carrier(u8 *a0, u8 *a1, s32 a2);
extern void enemy_spawner_spawn_saucers(u8 *a0, u8 *a1, s32 a2);
extern void enemy_spawner_spawn_class_1ab4(u8 *a0, u8 *a1, s32 a2);
extern u8 *moby_array_003B78F8[];

/* Spawns a wave of count enemies the way the spawner is set up: through its carrier, as saucers,
   as class 0x1AB4, or directly. first_set_share is the share for the first spawn point set. */
void enemy_spawner_spawn(u8 *self, u8 *spawner, s32 count, f32 first_set_share) {
    Fn_003B52B0 *iface;
    if (*(s32 *)(spawner + 0x6C) != -1) {
        if (*(s32 *)spawner == 0x194C) {
            if (enemy_spawner_spawn_carrier(self, spawner) == 0) {
                *(s32 *)(spawner + 0x24) = 1;
            } else {
                *(s32 *)(spawner + 0x24) = *(s32 *)(spawner + 0x80);
            }
            return;
        }
        if (first_set_share == 1.0f && *(s32 *)(spawner + 0x70) == 0) {
            enemy_spawner_spawn_wave(self, spawner, *(s32 *)spawner, count, 1);
            return;
        }
        if (first_set_share == 0.0f && *(s32 *)(spawner + 0x74) == 0) {
            enemy_spawner_spawn_wave(self, spawner, *(s32 *)spawner, count, 1);
            return;
        }
        iface = func_L01_00326D98();
        if (((s32 (*)(u8 *))iface[2])(moby_array_003B78F8[0] + (*(s32 *)(spawner + 0x6C) << 8)) == 0) {
            *(s32 *)(spawner + 0x24) = 1;
            return;
        }
        enemy_spawner_fill_carrier(self, spawner, count);
        enemy_spawner_reset_carrier(self, (s32 *)spawner);
        *(s32 *)(spawner + 0x24) = *(s32 *)(spawner + 0x80);
        self[0xBC] = self[0x20];
        ((void (*)(u8 *, s32, s32))moby_set_state)(self, 4, -1);
    } else if (*(s32 *)spawner == 0x18AD) {
        enemy_spawner_spawn_saucers(self, spawner, count);
    } else if (*(s32 *)spawner == 0x1AB4) {
        enemy_spawner_spawn_class_1ab4(self, spawner, count);
    } else {
        enemy_spawner_spawn_wave(self, spawner, *(s32 *)spawner, count, 1);
    }
}
/* localdecomp:end func_L01_003B78F8 */
