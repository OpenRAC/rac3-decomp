#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_enemies.h"
#include "structs/moby.h"
#include "structs/shared_enemies_records.h"

/* localdecomp:start func_L13_003AF6F8 */
void moby_anim_blend(s32, s32, s32, s32);
/* Copies a Tyhrranoid's settings (zones, radii, paths, areas and flags) from the pvars of source
   into those of moby, probably when a spawner creates it, and switches to animation 0. */
void tyhrranoid_copy_settings(struct Moby *moby, struct Moby *source) {
    f32 radius;
    f32 radius_2;
    struct TyhrranoidCopySettingsVars *pvars;
    struct TyhrranoidCopySettingsRecord *settings;

    settings = source->pvar;
    pvars = moby->pvar;
    pvars->unk_26D = (u8) (settings->unk_80);
    pvars->unk_370 = (s32) (settings->unk_00);
    radius = settings->radius;
    if (radius > 0.0f) {
        pvars->radius = radius;
    }
    pvars->unk_378 = (s32) (settings->unk_08);
    radius_2 = settings->radius_2;
    if (radius_2 > 0.0f) {
        pvars->radius_2 = radius_2;
    }
    pvars->unk_380 = (s32) (settings->unk_10);
    pvars->unk_384 = (s32) (settings->unk_14);
    pvars->unk_388 = (s32) (settings->unk_38);
    pvars->unk_394 = (s32) (settings->unk_68);
    pvars->unk_390 = (s32) (settings->unk_78);
    pvars->unk_398 = (s32) (settings->unk_2C);
    pvars->unk_39C = (s32) (settings->unk_28);
    pvars->unk_3AB = (u8) (settings->unk_30);
    pvars->unk_3C4 = (f32) (settings->unk_84);
    pvars->unk_3D0 = (s32) (settings->unk_88);
    pvars->unk_3A8 = (u16) (settings->unk_8C);
    if ((moby->cur_seq) != 0) {
        moby_anim_blend((s32) moby, 0, 0, 0);
    }
}
/* localdecomp:end func_L13_003AF6F8 */
