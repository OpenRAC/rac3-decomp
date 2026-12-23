#include "common.h"
#include "names/levels/level_31.h"

typedef struct VidcomicSpawnEntry {
    u8 f0;
    u8 f1;
    u8 weight;
    u8 pad[0x2D];
} VidcomicSpawnEntry;
typedef struct VidcomicSpawnerPvars {
    VidcomicSpawnEntry a[8];
    s16 delays[8];
    s32 f190;
    s32 total_weight;
    s32 f198;
    s32 f19C;
    s32 period;
    u8 entry_count;
    u8 delay_count;
} VidcomicSpawnerPvars;
typedef struct VidcomicSpawnerMoby {
    u8 pad[0x68];
    VidcomicSpawnerPvars *f68;
} VidcomicSpawnerMoby;

/* localdecomp:start func_L31_00344F00 */
/* Totals a spawner's tables: the number of spawn entries (up to the first weight of 0xFF) with
   the sum of their weights, and the number of delays (up to the first that is not positive) with
   their sum, the period. Also resets its counters. */
void vidcomic_spawner_init(VidcomicSpawnerMoby *moby) {
    VidcomicSpawnerPvars *pvars = moby->f68;
    VidcomicSpawnEntry *entries = pvars->a;
    s32 i;

    pvars->entry_count = 8;
    pvars->total_weight = 0;
    i = 0;
    do {
        if (entries[i].weight == 0xFF) {
            pvars->entry_count = i;
        } else {
            pvars->total_weight += entries[i].weight;
        }
        i++;
    } while (i < 8 && pvars->entry_count == 8);
    pvars->f190 = 0;
    pvars->delay_count = 8;
    i = 0;
    pvars->period = 0;
    pvars->f198 = 0;
    do {
        if (pvars->delays[i] <= 0) {
            pvars->delay_count = i;
        } else {
            pvars->period += pvars->delays[i];
        }
        i++;
    } while (i < 8 && pvars->delay_count == 8);
}
/* localdecomp:end func_L31_00344F00 */
