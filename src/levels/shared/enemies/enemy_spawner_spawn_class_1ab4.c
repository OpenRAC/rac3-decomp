#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/levels/single/d_l01_0021de20.h"
#include "names/variants/levels/shared/enemies/enemy_spawner_spawn_class_1ab4.h"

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

/* localdecomp:start func_L01_003B7568 */
typedef void (*Fn_003B7568)(u8 *, s32);

extern Fn_003B7568 *enemy_class_vtable_get(s32);
extern u8 *enemy_spawner_pick_point(u8 *, f32, f32, s32 *);
extern u8 *enemy_spawner_create_moby(u8 *a0, s32 *a1, s32 a2, s32 a3, Fn_003B7568 *cb);
extern s32 enemy_spawner_add_to_group(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4);
extern void moby_update_once(void *a, void *b, u8 *o);
extern void enemy_spawner_spawn_effect(void *a, char *b, char *c);
extern s32 enemy_spawner_spawn_wave(u8 *a0, u8 *a1, f32 f, s32 a2, s32 a3, s32 a4);
extern u8 *moby_array_003B7568;
extern s32 moby_group_total;
extern u16 *moby_groups[];

/* Returns the moby at an index of the level's moby array. */
static __inline__ u8 *moby_003B7568(s32 index) {
    return moby_array_003B7568 + (index << 8);
}

/* Spawns up to count class 0x1AB4 mobys, each with a two-eyed Tyhrranoid (0x16E4) when a point
   is free and four one-eyed ones (0x16BD), and links them to it. */
void enemy_spawner_spawn_class_1ab4(u8 *self, u8 *spawner, s32 count, f32 f) {
    s32 group;
    s32 i;
    Fn_003B7568 *iface;
    Fn_003B7568 *rider_iface;
    f32 clearance;
    f32 rider_clearance;
    s32 set_index;
    s32 rider_set_index;
    u8 *group_slots;

    iface = enemy_class_vtable_get(0x1AB4);
    if (iface[1] != 0) {
        clearance = ((f32 (*)(void))iface[1])();
    } else {
        clearance = 0.0f;
    }
    rider_clearance = 0.0f;
    rider_iface = enemy_class_vtable_get(0x16E4);
    if (rider_iface != 0 && rider_iface[1] != 0) {
        rider_clearance = ((f32 (*)(void))rider_iface[1])();
    }
    group = 0xFF;
    i = 0;
    group_slots = spawner + 0xF0;
    for (; i < count; i++) {
        u8 *point;
        s32 slot;
        u8 *moby;
        u8 *rider;
        s32 troop_group;

        point = enemy_spawner_pick_point(spawner, f, clearance, &set_index);
        if (point == 0) {
            *(s32 *)(spawner + 0x24) = 1;
            break;
        }
        if (set_index < 0) {
            slot = *(s32 *)(spawner + 0x124);
        } else {
            slot = *(s32 *)(group_slots + (set_index << 2));
        }
        moby = enemy_spawner_create_moby(self, (s32 *)spawner, (s32)point, 0x1AB4, iface);
        if (moby == 0) {
            return;
        }
        *(s32 *)(spawner + 0x118) = (moby - moby_array_003B7568) >> 8;
        if ((*(s32 *)(spawner + 0x28) != 0 && count >= 2) || slot >= 0) {
            group = enemy_spawner_add_to_group((s32)self, (s32)spawner, (s32)moby, group, slot);
        }
        rider = 0;
        point = enemy_spawner_pick_point(spawner, 0.0f, rider_clearance, &rider_set_index);
        if (point != 0) {
            if (rider_set_index < 0) {
                slot = *(s32 *)(spawner + 0x124);
            } else {
                slot = *(s32 *)(group_slots + (rider_set_index << 2));
            }
            rider = enemy_spawner_create_moby(self, (s32 *)spawner, (s32)point, 0x16E4, rider_iface);
            if (rider != 0) {
                if ((*(s32 *)(spawner + 0x28) != 0 && count >= 2) || slot >= 0) {
                    group = enemy_spawner_add_to_group((s32)self, (s32)spawner, (s32)rider, group, slot);
                }
                moby_update_once(self, spawner, rider);
            }
        }
        troop_group = enemy_spawner_spawn_wave(self, spawner, 0.0f, 0x16BD, 4, 0);
        moby_update_once(self, spawner, moby);
        ((void (*)(u8 *, u8 *, s32))iface[6])(moby, rider, troop_group);
        if (*(s32 *)(spawner + 0x120) != 0) {
            if (rider != 0) {
                ((void (*)(void *, u8 *, u8 *, s32, s32))enemy_spawner_spawn_effect)(self, spawner, rider, 0, 0);
            }
            if (troop_group != -1) {
                u16 *entry;
                for (entry = moby_groups[troop_group]; (troop_group & 0xFF) != 0xFF && troop_group <= moby_group_total && entry != 0 && ((s16)entry[-1] >= 0 || entry == moby_groups[troop_group]); entry++) {
                    moby = moby_003B7568(*entry & 0x7FFF);
                    if (moby == 0) break;
                    ((void (*)(void *, u8 *, u8 *, s32, s32))enemy_spawner_spawn_effect)(self, spawner, moby, 0, 0);
                }
            }
        }
    }
}
/* localdecomp:end func_L01_003B7568 */
