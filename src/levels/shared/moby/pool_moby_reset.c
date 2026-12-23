#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e001c.h"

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

/* localdecomp:start func_L01_003B6848 */
extern void mat3_from_euler_vu0(void *, void *);
extern PoolMobyOwnerLink *moby_pool_link(PoolMoby *);
extern void moby_anim_cut(PoolMoby *, s32, s32);
extern PoolMobyHealth *moby_damage_record(PoolMoby *);
extern void enemy_pool_apply_stats(PoolMoby *, PoolMobyHealth *);
extern PoolMobyTint *moby_reaction_vars(PoolMoby *);
extern void moby_set_colour(PoolMoby *, s32, s32, s32);

/* Resets a pooled moby for reuse: copies the placement from source (if given), links it to its
   owner, restores visibility, collision class, animation, health and tint, and enters state 0. */
void pool_moby_reset(void *owner, PoolMoby *moby, PoolMoby *source) {
    PoolMobyClass *moby_class;
    PoolMobyHealth *health_record;
    PoolMobyTint *tint_record;
    moby->b7F = 0;
    if (owner != 0) {
        moby->b21 = 255;
    }
    if (source != 0) {
        PoolMobySourceVars *source_vars = source->w68;
        moby->b30 = source_vars->b81;
        moby->h32 = source_vars->h82;
        moby->pos = source->pos;
        moby->vF0 = source->vF0;
        mat3_from_euler_vu0(moby->vC0, &moby->vF0);
    }
    moby_pool_link(moby)->w8 = owner;
    moby->b20 = 0;
    moby->h34 &= ~2;
    moby_class = moby->w24;
    moby->b95 = 0;
    if (moby_class != 0) {
        moby->h34 &= ~0x45;
        moby->h34 |= moby_class->h44 & 0x1000;
        moby->w98 = moby_class->w10;
        moby->b31 = 1;
        moby_anim_cut(moby, 0, 0);
    }
    health_record = moby_damage_record(moby);
    if (health_record != 0) {
        if (source != 0) {
            enemy_pool_apply_stats(moby, health_record);
        }
        health_record->f0 = health_record->h4;
    }
    tint_record = moby_reaction_vars(moby);
    if (tint_record != 0) {
        tint_record->b1A = 0;
        tint_record->h38 = 0;
        if (tint_record->h0 != 0) {
            tint_record->h0 = 0;
            moby_set_colour(moby, tint_record->b4, tint_record->b5, tint_record->b6);
            tint_record->h2 = 1;
        }
    }
}
/* localdecomp:end func_L01_003B6848 */

/* localdecomp:start func_L01_003B69A0 */

extern void moby_update_bounds(UpdatableMoby *);

/* Runs a moby's update function once, then refreshes its bounds if it has a class. The first two
   arguments are unused. */
void moby_update_once(void *a, void *b, UpdatableMoby *moby) {
    moby->fn64(moby);
    if (moby->w24) moby_update_bounds(moby);
}
/* localdecomp:end func_L01_003B69A0 */

/* localdecomp:start func_L01_003B69E0 */
extern s32 mission_group_slot_get(s32);
extern s32 moby_group_create(s32);
extern void mission_group_slot_set(s32, u8);
extern s32 moby_group_add(s32, s32);

/* Puts a spawned moby into a moby group and returns the group index, or 255 on failure. With a
   non-negative slot the group is shared through the controller's table; a group of 255 allocates
   a new one. */
s32 enemy_spawner_add_to_group(s32 self, s32 spawner, s32 moby, s32 group, s32 slot) {
    s32 no_slot = 0;
    if (slot < 0) no_slot = 1;
    if (no_slot == 0) {
        group = mission_group_slot_get(slot);
    }
    if (group == 255) {
        group = moby_group_create(moby);
        if (no_slot == 0) {
            mission_group_slot_set(slot, group);
        }
    } else if (moby_group_add(group, moby) == 0) {
        group = 255;
    }
    return group;
}
/* localdecomp:end func_L01_003B69E0 */

/* localdecomp:start func_L01_003B6A80 */
extern void materialize_fx_spawn_via_class(char *, char *, char *);
/* When the spawner's flag at +0x120 is 1, calls class 7721's interface with the new moby, its
   position and its angles (probably a spawn-in effect). */
void enemy_spawner_spawn_effect(void *self, char *spawner, char *moby) {
    if (*(int *)(spawner + 288) == 1) {
        materialize_fx_spawn_via_class(moby, moby + 16, moby + 240);
    }
}
/* localdecomp:end func_L01_003B6A80 */

/* localdecomp:start func_L01_003B6AB0 */
extern void pool_moby_reset(void *owner, PoolMoby *m, PoolMoby *src);

extern u8 *enemy_pool_take(s32);

/* Takes a moby of the class from its pool, places it like the source moby and runs its class
   setup. Counts it if it has the spawned class and remembers the first such moby at +0x11C.
   Returns 0 if the pool is empty. */
u8 *enemy_spawner_create_moby(u8 *self, s32 *spawner, s32 source, s32 class_id, Fn_003B52B0 *iface) {
    u8 *moby;

    moby = enemy_pool_take(class_id);
    if (moby == 0) {
        return 0;
    }
    ((void (*)(u8 *, u8 *, s32))pool_moby_reset)(self, moby, source);
    (*iface)(moby, source);
    if (class_id == spawner[0]) {
        spawner[48]++;
        if (spawner[71] == 0) {
            *(u8 **)&spawner[71] = moby;
        }
    }
    return moby;
}
/* localdecomp:end func_L01_003B6AB0 */
