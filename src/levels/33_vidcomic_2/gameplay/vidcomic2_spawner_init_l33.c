#include "common.h"
#include "names/levels/level_33.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L33_0034ADF0 */
typedef struct {
    u8 pad0[2];
    u8 b2;
    u8 pad3[0x2D];
} VidcomicSpawnerWeightEntry;

typedef struct {
    VidcomicSpawnerWeightEntry e[8];
    s16 s180[8];
    s32 f190;
    s32 f194;
    s32 f198;
    s32 pad19C;
    s32 f1A0;
    u8 f1A4;
    u8 f1A5;
} VidcomicSpawnerVars;

extern void moby_sounds_stop(void *, s32);

/* Initializes a moby with two weighted lists of up to eight entries: finds each list's length
   (ended by weight 0xFF and by a weight of 0 or less) and total weight, then hides and silences
   the moby. */
void vidcomic2_spawner_init_l33(u8 *moby) {
    VidcomicSpawnerVars *pvars = *(VidcomicSpawnerVars **)(moby + 0x68);
    s32 i;
    VidcomicSpawnerWeightEntry *entry;

    pvars->f1A4 = 8;
    pvars->f194 = 0;
    entry = pvars->e;
    for (i = 0; i < 8 && pvars->f1A4 == 8; i++, entry++) {
        if (entry->b2 == 0xFF) {
            pvars->f1A4 = i;
        } else {
            pvars->f194 += entry->b2;
        }
    }
    pvars->f190 = 0;
    pvars->f1A5 = 8;
    pvars->f1A0 = 0;
    pvars->f198 = 0;
    for (i = 0; i < 8 && pvars->f1A5 == 8; i++) {
        if (pvars->s180[i] <= 0) {
            pvars->f1A5 = i;
        } else {
            pvars->f1A0 += pvars->s180[i];
        }
    }
    *(s32 *)(moby + 0x98) = 0;
    *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & ~0x1000;
    moby_sounds_stop(moby, 1);
}
/* localdecomp:end func_L33_0034ADF0 */
