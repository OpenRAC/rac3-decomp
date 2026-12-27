#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_enemies.h"
#include "structs/moby.h"
#include "structs/shared_enemies_records.h"

typedef struct {
    /* 0x000 */ u8 pad_00[0x3B8];
    /* 0x3B8 */ s32 unk_3B8;
} MechaTyhrranoidClearLauncherVarsView;


/* localdecomp:start func_L01_003A45F0 */
/* Forgets the moby that launched this one by clearing pvars +0x3B8. */
void mecha_tyhrranoid_clear_launcher(struct Moby *moby) {
    ((MechaTyhrranoidClearLauncherVarsView *)moby->pvar)->unk_3B8 = 0;
}
/* localdecomp:end func_L01_003A45F0 */

/* localdecomp:start func_L01_003A4600 */
extern s32 moby_pool_link(struct Moby *);
extern void moby_anim_blend(struct Moby *, s32, s32, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ u8 *unk_08;
} MechaTyhrranoidCopySpawnSettingsLink;

typedef struct {
    /* 0x00 */ u8 pad_00[0x78];
    /* 0x78 */ s32 unk_78;
} MechaTyhrranoidCopySpawnSettingsLinkedPvars;



/* Copies behavior settings from another moby's pvars (probably its spawner's) into this
   Mecha-Tyhrranoid's, and resets its animation. The two float settings are copied only when
   positive. */
void mecha_tyhrranoid_copy_spawn_settings(struct Moby *moby, struct Moby *source) {
    struct MechaTyhrranoidVars *pvars = moby->pvar;
    MechaTyhrranoidCopySpawnSettingsLink *link = moby_pool_link(moby);
    struct MechaTyhrranoidCopySourceVars *source_pvars = source->pvar;
    MechaTyhrranoidCopySpawnSettingsLinkedPvars *linked_pvars = ((struct Moby *)link->unk_08)->pvar;

    pvars->unk_2D0 = source_pvars->unk_00;
    if (0.0f < source_pvars->unk_04) {
        pvars->unk_2D4 = source_pvars->unk_04;
    }
    pvars->unk_2D8 = source_pvars->unk_08;
    if (0.0f < source_pvars->unk_0C) {
        pvars->unk_2DC = source_pvars->unk_0C;
    }
    pvars->unk_2EC = source_pvars->unk_10;
    pvars->unk_2F8 = source_pvars->unk_14;
    pvars->unk_2FC = source_pvars->unk_18;
    pvars->unk_3A8 = source_pvars->unk_1C;
    pvars->unk_3B0 = source_pvars->unk_20;
    pvars->unk_3C0 = source_pvars->unk_5C;
    pvars->unk_3C8 = source_pvars->unk_28;
    pvars->unk_3CC = source_pvars->unk_2C;
    pvars->unk_3D0 = source_pvars->unk_68;
    pvars->unk_410 = source_pvars->unk_74;
    pvars->unk_414 = source_pvars->unk_78;
    pvars->unk_424 = source_pvars->unk_88;
    pvars->unk_3B4 = linked_pvars->unk_78;
    if (moby->cur_seq != 0) {
        moby_anim_blend(moby, 0, 0, 0);
    }
}
/* localdecomp:end func_L01_003A4600 */
