#include "common.h"
#include "names/levels/level_33.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L33_0034ADF0 */
typedef struct {
    u8 pad0[2];
    u8 unk_02;
    u8 pad3[0x2D];
} VidcomicSpawnerWeightEntry;

typedef struct {
    VidcomicSpawnerWeightEntry e[8];
    s16 unk_180[8];
    s32 unk_190;
    s32 unk_194;
    s32 unk_198;
    s32 pad19C;
    s32 unk_1A0;
    u8 unk_1A4;
    u8 unk_1A5;
} VidcomicSpawnerVars;

extern void moby_sounds_stop(void *, s32);

/* Initializes a moby with two weighted lists of up to eight entries: finds each list's length
   (ended by weight 0xFF and by a weight of 0 or less) and total weight, then hides and silences
   the moby. */
void vidcomic2_spawner_init_l33(struct Moby *moby) {
    VidcomicSpawnerVars *pvars = moby->pvar;
    s32 i;
    VidcomicSpawnerWeightEntry *entry;

    pvars->unk_1A4 = 8;
    pvars->unk_194 = 0;
    entry = pvars->e;
    for (i = 0; i < 8 && pvars->unk_1A4 == 8; i++, entry++) {
        if (entry->unk_02 == 0xFF) {
            pvars->unk_1A4 = i;
        } else {
            pvars->unk_194 += entry->unk_02;
        }
    }
    pvars->unk_190 = 0;
    pvars->unk_1A5 = 8;
    pvars->unk_1A0 = 0;
    pvars->unk_198 = 0;
    for (i = 0; i < 8 && pvars->unk_1A5 == 8; i++) {
        if (pvars->unk_180[i] <= 0) {
            pvars->unk_1A5 = i;
        } else {
            pvars->unk_1A0 += pvars->unk_180[i];
        }
    }
    moby->collision = 0;
    moby->mode_flags = (moby->mode_flags | 0x41) & ~0x1000;
    moby_sounds_stop(moby, 1);
}
/* localdecomp:end func_L33_0034ADF0 */
