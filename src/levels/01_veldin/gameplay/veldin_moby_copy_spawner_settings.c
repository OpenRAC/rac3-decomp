#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "pvars/veldin.h"
#include "structs/moby.h"

/* localdecomp:start func_L01_003BE0B8 */
/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */
typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ f32 fc;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 pad18[0x60 - 0x18];
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ f32 unk_64;
} SrcData;
extern void moby_anim_blend(void *, s32, s32, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x68];
    /* 0x68 */ void *settings;
} VeldinMobyCopySpawnerSettingsSpawner;

/* Copies the spawn settings from the spawner moby's pvars into the moby's, defaulting two values
   to 15 and 100, then blends to animation 1. */
void veldin_moby_copy_spawner_settings(struct Moby *moby, SrcData *spawner) {
    SrcData *settings;
    struct VeldinMobyCopySpawnerSettingsVars *pvars;
    settings = (((VeldinMobyCopySpawnerSettingsSpawner *)spawner)->settings);
    pvars = moby->pvar;
    pvars->unk_2F0 = settings->unk_00;
    if (settings->unk_04 > 0.0f) pvars->unk_2F4 = settings->unk_04;
    pvars->unk_2F8 = settings->unk_08;
    /* Overwrites the value set two lines up; the parallel copy suggests +0x2FC was meant. */
    if (settings->fc > 0.0f) pvars->unk_2F4 = settings->fc;
    pvars->unk_320 = settings->unk_14;
    if (settings->unk_60 > 0.0f) pvars->unk_334 = settings->unk_60;
    else pvars->unk_334 = 15.0f;
    if (settings->unk_64 > 0.0f) pvars->unk_338 = settings->unk_64;
    else pvars->unk_338 = 100.0f;
    if (moby->cur_seq != 1) moby_anim_blend(moby, 1, 0, 0);
}
/* localdecomp:end func_L01_003BE0B8 */
