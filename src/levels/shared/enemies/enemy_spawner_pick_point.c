#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_0021de20.h"
#include "names/variants/levels/shared/enemies/enemy_spawner_pick_point.h"
#include "structs/moby.h"
#include "vu0.h"

typedef void (*Fn_003B52B0)(u8 *, s32);


/* localdecomp:start func_L01_003B64F0 */
typedef struct {
    s32 unk_00;
    s32 group;
    s32 one;
    u8 unk_0C[0x5C - 0xC];
    s32 random;
    s32 used;
    s32 used2;
    u8 unk_68[0xB0 - 0x68];
    s32 oneIdx;
    s32 count;
    s32 count2;
    u8 unk_BC[0xC8 - 0xBC];
    s32 nGroups;
    u8 unk_CC[4];
    s32 groups[4];
    s32 singles[8];
    s32 sizes[8];
} SpawnPointVars;

extern s16 *moby_groups[];
extern u8 *moby_array;
__asm__(".extern D_L01_001E001C_003B64F0, 16");
extern s32 rand_below(s32);
extern s32 coll_sphere_push(void *, f32, s32, void *);

/* Returns the moby a group list entry refers to: the low 15 bits are its index. */
static __inline__ u8 *MobyFromHandle_003B64F0(s32 handle) {
    return moby_array + ((handle & 0x7FFF) << 8);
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
            vu0_v4 v;
            if (idx == spawner->oneIdx) {
                point = moby_array + (spawner->one << 8);
            } else {
                point = MobyFromHandle_003B64F0(*(u16 *)((u8 *)moby_groups[spawner->group] + (idx << 1)));
            }
            v = ((struct Moby *)point)->position;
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
                point = moby_array + (spawner->singles[k] << 8);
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
