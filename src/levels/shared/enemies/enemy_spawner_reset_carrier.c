#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/variants/levels/shared/enemies/enemy_spawner_reset_carrier.h"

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
extern Fn_003B52B0 *func_L01_00326D98(void);
extern void pool_moby_reset(void *owner, PoolMoby *m, PoolMoby *src);
extern u8 *enemy_pool_take(s32);

/* localdecomp:start func_L01_003B7140 */
extern Fn_003B52B0 *func_L01_00326D98(void);
extern u8 *moby_array_003B7140[];

/* Resets the spawner's carrier moby, owned by the spawner, and runs its class setup. */
void enemy_spawner_reset_carrier(u8 *self, s32 *spawner) {
    Fn_003B52B0 *iface;
    u8 *carrier;

    iface = func_L01_00326D98();
    carrier = moby_array_003B7140[0] + (spawner[27] << 8);
    pool_moby_reset(self, (PoolMoby *)carrier, 0);
    (*iface)(carrier, 0);
}
/* localdecomp:end func_L01_003B7140 */

/* localdecomp:start func_L01_003B71B0 */
extern Fn_003B52B0 *func_L01_00326D98(void);
extern u8 *enemy_pool_take(s32);
extern u8 *moby_array_003B71B0[];

/* Used when the spawned class is the carrier class itself: creates one, copies the template
   carrier's settings into it, sets it up and counts it. Returns 0 if the pool is empty. */
s32 enemy_spawner_spawn_carrier(u8 *self, u8 *spawner) {
    Fn_003B52B0 *iface;
    u8 *carrier_template;
    u8 *carrier;
    s32 i;
    iface = func_L01_00326D98();
    carrier_template = moby_array_003B71B0[0] + (*(s32 *)(spawner + 0x6C) << 8);
    for (i = 3; i >= 0; i--) {
        *(s32 *)(spawner + 0xA0 + i * 4) = -1;
    }
    carrier = enemy_pool_take(*(s32 *)spawner);
    if (carrier == 0) {
        return 0;
    }
    ((void (*)(u8 *, u8 *))iface[5])(carrier, carrier_template);
    pool_moby_reset(self, (PoolMoby *)carrier, 0);
    (*iface)(carrier, 0);
    *(s32 *)(spawner + 0xC0) += 1;
    return 1;
}
/* localdecomp:end func_L01_003B71B0 */

/* localdecomp:start func_L01_003B7290 */
extern Fn_003B52B0 *enemy_class_vtable_get(s32);
extern u8 *enemy_spawner_pick_point(u8 *, f32, f32, s32 *);
extern u8 *enemy_spawner_create_moby(u8 *a0, s32 *a1, s32 a2, s32 a3, Fn_003B52B0 *cb);
extern s32 enemy_spawner_add_to_group(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4);
extern void moby_update_once(void *a, void *b, UpdatableMoby *o);
extern void enemy_spawner_spawn_effect(void *a, char *b, char *c);
extern void enemy_spawner_spawn_wave(u8 *a0, u8 *a1, s32 a2, s32 a3, s32 a4);

/* Spawns up to count Tyhrranoid saucers (class 0x18AD). The spawn point's settings can add a
   two-eyed Tyhrranoid rider (0x16E4) and a squad of one-eyed ones (0x16BD), which are linked to
   the saucer. */
void enemy_spawner_spawn_saucers(u8 *self, u8 *spawner, s32 count, f32 f) {
    s32 i;
    Fn_003B52B0 *saucer_iface;
    Fn_003B52B0 *rider_iface;
    f32 saucer_clearance;
    f32 rider_clearance;
    s32 group;
    s32 set_index;
    s32 rider_set_index;
    u8 *group_slots;

    saucer_iface = enemy_class_vtable_get(0x18AD);
    if (saucer_iface[1] != 0) {
        saucer_clearance = ((f32 (*)(void))saucer_iface[1])();
    } else {
        saucer_clearance = 0.0f;
    }
    rider_clearance = 0.0f;
    rider_iface = enemy_class_vtable_get(0x16E4);
    if (rider_iface != 0 && rider_iface[1] != 0) {
        rider_clearance = ((f32 (*)(void))rider_iface[1])();
    }
    group_slots = spawner + 0xF0;
    group = 0xFF;
    for (i = 0; i < count; i++) {
        u8 *point;
        u8 *point_vars;
        s32 slot;
        u8 *saucer;
        u8 *rider;
        s32 troop_group;

        point = enemy_spawner_pick_point(spawner, f, saucer_clearance, &set_index);
        if (point == 0) {
            *(s32 *)(spawner + 0x24) = 1;
            break;
        }
        point_vars = *(u8 **)(point + 0x68);
        if (set_index < 0) {
            slot = *(s32 *)(spawner + 0x124);
        } else {
            slot = *(s32 *)(group_slots + (set_index << 2));
        }
        saucer = enemy_spawner_create_moby(self, (s32 *)spawner, (s32)point, 0x18AD, saucer_iface);
        if (saucer == 0) {
            return;
        }
        if ((*(s32 *)(spawner + 0x28) != 0 && count >= 2) || slot >= 0) {
            group = enemy_spawner_add_to_group((s32)self, (s32)spawner, (s32)saucer, group, slot);
        }
        rider = 0;
        if (*(s32 *)(point_vars + 0x3C) != 0 && enemy_spawner_pick_point(spawner, 0.0f, rider_clearance, &rider_set_index) != 0) {
            s32 rider_slot;
            if (rider_set_index < 0) {
                rider_slot = *(s32 *)(spawner + 0x124);
            } else {
                rider_slot = *(s32 *)(group_slots + (rider_set_index << 2));
            }
            rider = enemy_spawner_create_moby(self, (s32 *)spawner, (s32)point, 0x16E4, rider_iface);
            if (rider != 0) {
                if ((*(s32 *)(spawner + 0x28) != 0 && count >= 2) || slot >= 0) {
                    group = enemy_spawner_add_to_group((s32)self, (s32)spawner, (s32)rider, group, rider_slot);
                }
                moby_update_once(self, spawner, (UpdatableMoby *)rider);
            }
        }
        *(s32 *)(spawner + 0x78) = 2;
        troop_group = 0xFF;
        if (*(s32 *)(point_vars + 0x4C) != 0) {
            troop_group = ((s32 (*)(u8 *, u8 *, f32, s32, s32, s32))enemy_spawner_spawn_wave)(self, spawner, 0.0f, 0x16BD, *(s32 *)(point_vars + 0x4C), 0);
        }
        *(s32 *)(spawner + 0x78) = 0;
        ((void (*)(u8 *, u8 *, s32))saucer_iface[6])(saucer, rider, troop_group);
        moby_update_once(self, spawner, (UpdatableMoby *)saucer);
        ((void (*)(void *, u8 *, u8 *, s32, s32))enemy_spawner_spawn_effect)(self, spawner, saucer, 0, 0);
    }
}
/* localdecomp:end func_L01_003B7290 */
