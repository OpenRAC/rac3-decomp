#include "common.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/levels/single/d_l01_001e0058.h"
#include "names/levels/single/d_l01_0021de20.h"
#include "pvars/shared_enemies.h"
#include "vu0.h"
#include "structs/moby.h"

typedef void (*Fn_003B52B0)(u8 *, s32);

extern void moby_set_state(s32, s32, s32);
extern u8 *moby_array;

/* declared by functions of L01_003B2F80.c, which this file was cut from */
extern void enemy_spawner_init(struct Moby *a0, struct EnemySpawner2Vars *a1);

/* localdecomp:start func_L01_003B56B8 */
typedef struct {
    u8 unk_00[4];
    s32 moby_group_index;
    s32 unk_08;
    f32 unk_0C;
    s32 unk_10;
    f32 unk_14;
    u8 unk_18[0x30 - 0x18];
    s32 unk_30;
    u8 unk_34[0x54 - 0x34];
    s32 unk_54;
    s32 unk_58;
    u8 unk_5C[0x78 - 0x5C];
    s32 unk_78;
    u8 unk_7C[0xB0 - 0x7C];
    s32 first_set_count;
    s32 first_set_count2;
    s32 second_set_count;
    s32 unk_BC;
    u8 unk_C0[0xC8 - 0xC0];
    s32 counter;
    s32 counter2;
    s32 unk_D0[4];
    s32 unk_E0[4];
    u8 unk_F0[0x100 - 0xF0];
    s32 unk_100[4];
} EnemySpawnerVars;
extern s16 *moby_groups[];
extern s32 moby_group_total;

/* Sets up an enemy spawner from its placement data: computes the total spawn budget (-1 for
   endless), counts and compacts its two sets of spawn points, fills in default shares for the
   first set and enters state 1. */
void enemy_spawner_init(struct Moby *self, struct EnemySpawner2Vars *pvars) {
    EnemySpawnerVars *spawner = (EnemySpawnerVars *)pvars;
    s16 *entry;
    u8 *member;
    s32 first_set_count;
    s32 second_set_count;
    s32 i;

    self->update_dist = 0xFF;
    spawner->unk_BC = spawner->unk_10;
    if (spawner->unk_30 < 0) {
        spawner->unk_BC = -1;
    } else {
        spawner->unk_BC += spawner->unk_30;
    }
    first_set_count = 0;
    if (spawner->moby_group_index != -1) {
        entry = moby_groups[spawner->moby_group_index];
        while ((spawner->moby_group_index & 0xFF) != 0xFF && spawner->moby_group_index <= moby_group_total && entry != 0 && (entry[-1] >= 0 || entry == moby_groups[spawner->moby_group_index])) {
            member = moby_array + ((*(u16 *)entry & 0x7FFF) << 8);
            if (member == 0) break;
            first_set_count++;
            entry++;
        }
    }
    spawner->first_set_count = first_set_count;
    if (spawner->unk_08 != -1) first_set_count++;
    spawner->first_set_count2 = first_set_count;
    second_set_count = 0;
    spawner->counter = 0;
    spawner->counter2 = 0;
    for (i = 0; i < 4; i++) {
        spawner->unk_100[i] = 0;
        if (spawner->unk_D0[i] != -1) {
            entry = moby_groups[spawner->unk_D0[i]];
            while ((spawner->unk_D0[i] & 0xFF) != 0xFF && spawner->unk_D0[i] <= moby_group_total && entry != 0 && (entry[-1] >= 0 || entry == moby_groups[spawner->unk_D0[i]])) {
                member = moby_array + ((*(u16 *)entry & 0x7FFF) << 8);
                if (member == 0) break;
                spawner->unk_100[i]++;
                entry++;
            }
            second_set_count += spawner->unk_100[i];
            if (spawner->counter < i) {
                spawner->unk_D0[spawner->counter] = spawner->unk_D0[i];
                spawner->unk_D0[i] = -1;
                spawner->unk_100[spawner->counter] = spawner->unk_100[i];
                spawner->unk_100[i] = 0;
            }
            spawner->counter++;
        }
        if (spawner->unk_E0[i] != -1) {
            second_set_count++;
            if (spawner->counter2 < i) {
                spawner->unk_E0[spawner->counter2] = spawner->unk_E0[i];
                spawner->unk_E0[i] = -1;
            }
            spawner->counter2++;
        }
    }
    spawner->second_set_count = second_set_count;
    if (spawner->unk_0C < 0.0f) {
        if (second_set_count == 0) {
            spawner->unk_0C = 1.0f;
        } else {
            spawner->unk_0C = (f32)first_set_count / (f32)(first_set_count + second_set_count);
            if (spawner->unk_0C > 1.0f) {
                spawner->unk_0C = 1.0f;
            } else if (spawner->unk_0C < 0.0f) {
                spawner->unk_0C = 0.0f;
            }
        }
    } else if (spawner->unk_0C > 1.0f) {
        spawner->unk_0C = 1.0f;
    }
    if (spawner->unk_14 < 0.0f) {
        if (second_set_count == 0) {
            spawner->unk_14 = 1.0f;
        } else {
            spawner->unk_14 = (f32)first_set_count / (f32)(first_set_count + second_set_count);
            if (spawner->unk_14 > 1.0f) {
                spawner->unk_14 = 1.0f;
            } else if (spawner->unk_14 < 0.0f) {
                spawner->unk_14 = 0.0f;
            }
        }
    } else if (spawner->unk_14 > 1.0f) {
        spawner->unk_14 = 1.0f;
    }
    spawner->unk_54 = 0;
    spawner->unk_58 = 0;
    spawner->unk_78 = 0;
    ((void (*)(u8 *, s32, s32))moby_set_state)(self, 1, -1);
}
/* localdecomp:end func_L01_003B56B8 */
