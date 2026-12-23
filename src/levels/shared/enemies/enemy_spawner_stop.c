#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/variants/levels/shared/enemies/enemy_spawner_stop.h"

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
extern void moby_set_state(s32, s32, s32);
extern Fn_003B52B0 *func_L01_00326D98(void);

/* localdecomp:start func_L01_003B6108 */
extern void moby_set_state(s32, s32, s32);
extern void challenge_track_member(s32 a0);

/* Shuts a spawner down: registers it in the mission's spawner list if it asks for that, then
   enters state 3 while spawned enemies are still alive, else state 1. */
void enemy_spawner_stop(u8 *self)
{
    u8 *spawner = *(u8 **)(self + 104);

    if (*(s32 *)(spawner + 80) != 0 && *(s32 *)(spawner + 84) == 0) {
        ((void (*)(void))challenge_track_member)();
    }
    if (*(s32 *)(spawner + 196) < *(s32 *)(spawner + 192)) {
        ((void (*)(u8 *, s32, s32))moby_set_state)(self, 3, -1);
    } else if (self[32] == 4) {
        self[188] = 1;
    } else {
        ((void (*)(u8 *, s32, s32))moby_set_state)(self, 1, -1);
    }
}
/* localdecomp:end func_L01_003B6108 */

/* localdecomp:start func_L01_003B61A0 */
/* Retail reads this variable through lui/lw here, the file's sized `moby_array` through $gp: an unsized alias. */
extern u8 *moby_array_003B61A0[];
extern void moby_group_remove(s32, u8 *);
extern void enemy_spawner_set_mark(u8 *, u8 *, s32);

/* Records the death of a moby belonging to the spawner: removes it from its group, clears its
   mark and adds to the kill count if it has the spawned class. A report about the carrier itself
   only increments the counter at +0x8C. */
void enemy_spawner_on_death(u8 *self, u8 *moby) {
    u8 *spawner = *(u8 **)(self + 104);
    s32 carrier_index = *(s32 *)(spawner + 108);

    if (carrier_index != -1 && moby == moby_array_003B61A0[0] + (carrier_index << 8)) {
        *(s32 *)(spawner + 140) += 1;
        return;
    }
    if (moby[33] != 0xFF) {
        moby_group_remove(moby[33], moby);
    }
    enemy_spawner_set_mark(self, moby, 0);
    if (*(s16 *)(moby + 170) == *(s32 *)spawner) {
        *(s32 *)(spawner + 196) += 1;
    }
}
/* localdecomp:end func_L01_003B61A0 */

/* localdecomp:start func_L01_003B6250 */
extern s32 moby_is_triggered(u8 *);
extern void moby_set_triggered(u8 *, s32);
/* Marks or unmarks a spawned moby of the spawner's class (according to on) and keeps the count
   of marked mobys at +0x4C. Does nothing if the mark already matches. */
void enemy_spawner_set_mark(u8 *self, u8 *moby, s32 on) {
    u8 *spawner = *(u8 **)(self + 104);
    s32 was_marked;
    u8 x, y;
    if (*(s16 *)(moby + 170) == *(s32 *)spawner) {
        was_marked = moby_is_triggered(moby);
        x = on != 0;
        y = was_marked == 0;
        x ^= y;
        if (!x) {
            if (was_marked != 0) {
                *(s32 *)(spawner + 76) -= 1;
            } else {
                *(s32 *)(spawner + 76) += 1;
            }
            moby_set_triggered(moby, on);
        }
    }
}
/* localdecomp:end func_L01_003B6250 */

/* localdecomp:start func_L01_003B62E0 */
extern u8 *moby_array_003B62E0[];
extern void moby_group_remove(s32, u8 *);

/* Takes a moby that left without being killed out of the spawner's accounting: removes it from
   its group and either counts it as killed (+0x84 set) or reduces the spawned count. The carrier
   is ignored. */
void enemy_spawner_forget_moby(u8 *self, u8 *moby) {
    u8 *spawner = *(u8 **)(self + 104);
    s16 class_id;

    if (moby != moby_array_003B62E0[0] + (*(s32 *)(spawner + 0x6C) << 8)) {
        if (moby[0x21] != 0xFF) {
            moby_group_remove(moby[0x21], moby);
        }
        class_id = *(s16 *)(moby + 0xAA);
        if (class_id == *(s32 *)spawner) {
            if (*(s32 *)(spawner + 0x84) != 0) {
                *(s32 *)(spawner + 0xC4) += 1;
            } else {
                *(s32 *)(spawner + 0xC0) -= 1;
            }
        }
    }
}
/* localdecomp:end func_L01_003B62E0 */

/* localdecomp:start func_L01_003B6370 */
extern void moby_group_remove(s32, u8 *);
extern void enemy_spawner_set_mark(u8 *, u8 *, s32);
extern Fn_003B52B0 *enemy_class_vtable_get(s32);
extern u8 *moby_array_003B6370[];

/* Despawns a moby belonging to the spawner: removes it from its group and fixes the counts and
   marks, then calls entry 3 of its class interface. The carrier is left alone. */
void enemy_spawner_despawn_moby(u8 *self, u8 *moby) {
    u8 *spawner = *(u8 **)(self + 104);
    s32 carrier_index = *(s32 *)(spawner + 0x6C);
    Fn_003B52B0 *iface;
    if (carrier_index != -1 && moby == moby_array_003B6370[0] + (carrier_index << 8)) {
        return;
    }
    if (moby[0x21] != 0xFF) {
        moby_group_remove(moby[0x21], moby);
    }
    if (*(s16 *)(moby + 0xAA) == *(s32 *)spawner) {
        enemy_spawner_set_mark(self, moby, 0);
        if (*(s32 *)(spawner + 0x6C) != -1 && *(s32 *)(spawner + 0x84) != 0) {
            *(s32 *)(spawner + 0xC4) += 1;
        } else {
            *(s32 *)(spawner + 0xC0) -= 1;
        }
        if (moby == *(u8 **)(spawner + 0x11C)) {
            *(s32 *)(spawner + 0x11C) = 0;
        }
    }
    iface = enemy_class_vtable_get(*(s16 *)(moby + 0xAA));
    ((void (*)(u8 *))iface[3])(moby);
}
/* localdecomp:end func_L01_003B6370 */

/* localdecomp:start func_L01_003B6458 */
extern Fn_003B52B0 *func_L01_00326D98(void);

/* If the spawner has a carrier and entry 2 of the carrier's interface returns 0, calls entry 3
   on it (probably sending it away). */
void enemy_spawner_release_carrier(u8 *self) {
    s32 carrier_index = *(s32 *)(*(u8 **)(self + 0x68) + 0x6C);
    u8 *carrier;
    Fn_003B52B0 *iface;
    if (carrier_index != -1) {
        carrier = moby_array + (carrier_index << 8);
        iface = func_L01_00326D98();
        if (((s32 (*)(u8 *))iface[2])(carrier) == 0) {
            ((void (*)(u8 *))iface[3])(carrier);
        }
    }
}
/* localdecomp:end func_L01_003B6458 */

/* localdecomp:start func_L01_003B64C0 */


/* Returns the number of enemies the spawner stands for: the initial count plus the
   reinforcements, or plus two waves when it is endless. */
s32 enemy_spawner_total_enemies(EnemySpawnerMoby *self) {
    s32 total = self->p68->w10 * 0;
    EnemySpawnerCounts *spawner = self->p68;
    total = spawner->w10;
    if (spawner->w30 > 0) {
        total += spawner->w30;
    } else if (spawner->w30 < 0) {
        total += spawner->w1C * 2;
    }
    return total;
}
/* localdecomp:end func_L01_003B64C0 */
