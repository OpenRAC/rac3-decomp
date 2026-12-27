#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"

/* declared by functions of L30_00343398.c, which this file was cut from */
extern u8 hero_position[];

/* localdecomp:start func_L30_00343CD0 */


extern void platform_apply_transform(struct Moby *);
extern void platform_box_get(struct Moby *, vu0_v4 *, f32 *, f32 *);
extern void moby_sway_update(void *, void *, s32);
extern s32 hero_is_on_moby(struct Moby *);

/* Common per-frame update of a vid-comic platform: applies its transform, fires the one-shot
   trigger at pvars+0x19C once the hero stands on it, clears or sets bit 0 of pvars+0x6C from the
   hero's x relative to the platform's two edges, and records whether the hero is on it
   (pvars+0x1B8). */
void vidcomic_platform_post_update(struct Moby *moby) {
    struct VidcomicVars *pvars = moby->pvar;
    vu0_v4 pos;
    f32 half_width;
    f32 half_height;

    platform_apply_transform(moby);
    platform_box_get(moby, &pos, &half_width, &half_height);
    if (pvars->unk_1B0 == 0 && moby->state != 8 && moby->state != 10) {
        *(vu0_v4 *)&pvars->unk_80 = pos;
        moby_sway_update(moby, &pvars->wobble, 0);
    }
    if (pvars->unk_1B1 != 0 && pvars->unk_19C == 0) {
        if (hero_is_on_moby(moby) != 0) {
            pvars->unk_19C = 1;
        }
    }
    if (pvars->unk_1B3 == 0 && pvars->position.x + half_width > *(f32 *)hero_position) {
        pvars->unk_6C &= ~1;
    } else if (pvars->unk_1B4 == 0 && pvars->position.x - half_width < *(f32 *)hero_position) {
        pvars->unk_6C &= ~1;
    } else {
        pvars->unk_6C |= 1;
    }
    pvars->unk_1B8 = hero_is_on_moby(moby);
}
/* localdecomp:end func_L30_00343CD0 */
