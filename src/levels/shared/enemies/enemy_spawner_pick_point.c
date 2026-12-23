#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/levels/single/d_l01_0021de20.h"
#include "names/variants/levels/shared/enemies/enemy_spawner_pick_point.h"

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

/* localdecomp:start func_L01_003B64F0 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_003B64F0;
typedef struct {
    u8 p0[0x10];
    V4_003B64F0 pos;
} SpawnPointMoby;
typedef struct {
    s32 w0;
    s32 group;
    s32 one;
    u8 pC[0x5C - 0xC];
    s32 random;
    s32 used;
    s32 used2;
    u8 p68[0xB0 - 0x68];
    s32 oneIdx;
    s32 count;
    s32 count2;
    u8 pBC[0xC8 - 0xBC];
    s32 nGroups;
    u8 pCC[4];
    s32 groups[4];
    s32 singles[8];
    s32 sizes[8];
} SpawnPointVars;

extern s16 *moby_groups[];
extern u8 *moby_array_003B64F0;
__asm__(".extern D_L01_001E001C_003B64F0, 16");
extern s32 rand_below(s32);
extern s32 coll_sphere_push(void *, f32, s32, void *);

/* Returns the moby a group list entry refers to: the low 15 bits are its index. */
static __inline__ u8 *MobyFromHandle_003B64F0(s32 handle) {
    return moby_array_003B64F0 + ((handle & 0x7FFF) << 8);
}

/* Picks the next spawn point moby, from the first or second set so that the first set's share
   stays near first_set_share, randomly or in turn. Skips points blocked within clearance.
   Returns 0 if none is free; out receives -1 for the first set, else the group or single index. */
u8 *enemy_spawner_pick_point(u8 *pvars, f32 first_set_share, f32 clearance, s32 *out) {
    SpawnPointVars *spawner = (SpawnPointVars *)pvars;
    f32 used_share;
    s32 idx;
    s32 i;
    u8 *point;

    if (spawner->used == 0) {
        used_share = 0.0f;
    } else if (spawner->used2 == 0) {
        used_share = 1.0f;
    } else {
        used_share = (f32)spawner->used / (f32)(spawner->used + spawner->used2);
    }
    if ((used_share == 0.0f && 0.0f < first_set_share) || used_share <= first_set_share) {
        if (out != 0) {
            *out = -1;
        }
        if (spawner->random != 0) {
            idx = rand_below(spawner->count);
        } else {
            idx = spawner->used % spawner->count;
        }
        for (i = 0; i < spawner->count; i++) {
            V4_003B64F0 v;
            if (idx == spawner->oneIdx) {
                point = moby_array_003B64F0 + (spawner->one << 8);
            } else {
                point = MobyFromHandle_003B64F0(*(u16 *)((u8 *)moby_groups[spawner->group] + (idx << 1)));
            }
            v = ((SpawnPointMoby *)point)->pos;
            v.z += clearance;
            if (clearance == 0.0f || coll_sphere_push(&v, clearance, 1, 0) == 0) {
                spawner->used++;
                return point;
            }
            idx = (idx + 1) % spawner->count;
        }
    } else {
        if (out != 0) {
            *out = 0;
        }
        if (spawner->random != 0) {
            idx = rand_below(spawner->count2);
        } else {
            idx = spawner->used2 % spawner->count2;
        }
        point = 0;
        for (i = 0; i < spawner->count; i++) {
            /* The number of attempts is the first set's size, while the index wraps on the
               second set's. */
            s32 k = idx;
            s32 j;
            for (j = 0; j < spawner->nGroups; j++) {
                if (k < spawner->sizes[j]) {
                    point = MobyFromHandle_003B64F0(*(u16 *)((u8 *)moby_groups[spawner->groups[j]] + (k << 1)));
                    break;
                }
                k -= spawner->sizes[j];
            }
            if (j == spawner->nGroups) {
                point = moby_array_003B64F0 + (spawner->singles[k] << 8);
                if (out != 0) {
                    *out = k;
                }
            } else if (out != 0) {
                *out = j;
            }
            if (coll_sphere_push(point + 0x10, clearance, 1, 0) == 0) {
                spawner->used2++;
                return point;
            }
            idx = (idx + 1) % spawner->count2;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_003B64F0 */
