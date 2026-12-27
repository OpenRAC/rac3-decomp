#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"

typedef struct {
    s32 a;
    f32 first_radius;
    s32 c;
    f32 second_radius;
} TurretSearchSettings;


/* declared by functions of L12_003D2E60.c, which this file was cut from */
extern void moby_anim_cut(void *a0, s32 a1, s32 a2);

/* localdecomp:start func_L12_003D3B00 */


/* Copies the two target search settings from the source moby's pvars into this moby's (positive
   radii only) and restarts animation 0. */
void turret_copy_search_settings(struct Moby *moby, struct Moby *source)
{
    TurretSearchSettings *settings = source->pvar;
    struct TurretCopySearchSettingsVars *pvars = moby->pvar;

    pvars->unk_260 = settings->a;
    if (0.0f < settings->first_radius) {
        pvars->first_radius = settings->first_radius;
    }
    pvars->unk_268 = settings->c;
    if (0.0f < settings->second_radius) {
        pvars->second_radius = settings->second_radius;
    }
    moby_anim_cut(moby, 0, 0);
}
/* localdecomp:end func_L12_003D3B00 */
