#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/variants/levels/shared/gameplay/mission_result_init.h"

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
typedef struct { u8 p0[8]; void *w8; } E_3B5048;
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
extern s32 timer_tick(u8 *);
extern void moby_set_state(s32, s32, s32);
extern void mission_result_show(MissionResultMoby *m, s32 value);

/* localdecomp:start func_L01_003B5498 */
extern void moby_set_state(s32, s32, s32);
/* Sets up the mission result controller: sets its byte at +0x30 to 255 and enters the idle state
   1. */
void mission_result_init(u8 *self) {
    self[48] = 255;
    ((void (*)(u8 *, s32, s32))moby_set_state)(self, 1, -1);
}
/* localdecomp:end func_L01_003B5498 */

/* localdecomp:start func_L01_003B54C0 */
extern void moby_set_state(s32, s32, s32);


/* Starts the mission result sequence: stores whether the mission succeeded, enters state 2 and
   clears the moby's mode bit 1. */
void mission_result_show(MissionResultMoby *self, s32 succeeded) {
    self->w68[3] = succeeded;
    ((void (*)(MissionResultMoby *, s32, s32))moby_set_state)(self, 2, -1);
    self->h34 &= ~2;
}
/* localdecomp:end func_L01_003B54C0 */

/* localdecomp:start func_L01_003B5500 */
extern u8 *level_cuboids_l01[];
extern void hero_teleport(u8 *, u8 *, s32, s32);
/* Teleports the hero to the position and angles of the given cuboid, resetting the camera. The
   first two arguments are unused. */
void mission_result_teleport_hero(s32 a0, s32 a1, s32 cuboid) {
    u8 *cuboid_data = level_cuboids_l01[0] + (cuboid << 7);
    hero_teleport(cuboid_data + 48, cuboid_data + 112, 0, 1);
}
/* localdecomp:end func_L01_003B5500 */

/* localdecomp:start func_L01_003B5538 */
extern s32 mission_result_interface;
/* Class interface lookup: for kind 6 returns the table `mission_result_interface` and stores its size, 4;
   returns 0 for other kinds. */
s32 *mission_result_get_interface(s32 a0, s32 kind, s32 *size_out) {
    if (kind == 6) {
        *size_out = 4;
        return &mission_result_interface;
    }
    return 0;
}
/* localdecomp:end func_L01_003B5538 */

/* localdecomp:start func_L01_003B5558 */
extern void enemy_spawner_init(u8 *a0, u8 *a1);
extern s32 enemy_spawner_wave_size(u8 *a0, u8 *a1);
extern void enemy_spawner_spawn(u8 *a0, u8 *s, s32 a2, f32 t);
extern Fn_003B52B0 *func_L01_00326D98(void);
extern u8 *moby_array_003B5558[];

/* Update of the enemy spawner. While active it waits for its respawn timer and spawns the next
   wave; state 3 waits for the remaining enemies to die, and state 4 waits for the carrier to be
   ready again. */
void enemy_spawner_update(u8 *self) {
    u8 *spawner = *(u8 **)(self + 104);
    Fn_003B52B0 *iface;
    s32 count;
    if (self[32] == 0) {
        enemy_spawner_init(self, spawner);
    }
    switch (self[32]) {
    case 1:
        *(u16 *)(self + 52) |= 2;
        break;
    case 2:
        if (*(s32 *)(spawner + 36) != 0) {
            if (timer_tick(spawner + 36) != 0) {
                count = enemy_spawner_wave_size(self, spawner);
                if (count != 0) {
                    enemy_spawner_spawn(self, spawner, count, *(f32 *)(spawner + 12));
                }
            }
        } else {
            if (enemy_spawner_wave_size(self, spawner) != 0) {
                *(s32 *)(spawner + 36) = *(s32 *)(spawner + 32);
            }
        }
        break;
    case 3:
        if (*(s32 *)(spawner + 196) == *(s32 *)(spawner + 192)) {
            moby_set_state(self, 1, -1);
        }
        break;
    case 4:
        if (timer_tick(spawner + 36) != 0) {
            iface = func_L01_00326D98();
            if (((s32 (*)(u8 *))iface[2])(moby_array_003B5558[0] + (*(s32 *)(spawner + 108) << 8)) != 0) {
                moby_set_state(self, self[188], -1);
            }
        }
        break;
    }
}
/* localdecomp:end func_L01_003B5558 */
