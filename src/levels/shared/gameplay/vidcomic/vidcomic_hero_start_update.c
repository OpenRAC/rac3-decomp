#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_30.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L30_0031AC60 */

extern struct Hero hero;
extern s32 moby_array;

extern void vidcomic_camera_start(GatlingVec4 *a, GatlingVec4 *b, struct Moby *moby, f32 f);
extern void hero_set_character_vidcomic(s32 a, s32 b, struct Moby *moby);
extern void moby_set_state(struct Moby *moby, s32 a, s32 b);

/*
 * Update function that acts once, in state 0: calls `vidcomic_camera_start` with the up and Y axes
 * and a value of 15, starts sound or event 154 (mode 5), records the moby numbered by pvars[0] in
 * the hero data, and moves to state 1.
 */
void vidcomic_hero_start_update(struct Moby *moby) {
    GatlingVec4 up_axis;
    GatlingVec4 y_axis;
    struct VidcomicHeroVars *pvars = moby->pvar;
    struct Hero *base;
    if (moby->state != 0) {
        return;
    }
    up_axis.q = 0;
    y_axis.q = 0;
    up_axis.f[2] = 1.0f;
    up_axis.f[3] = 1.0f;
    y_axis.f[1] = 1.0f;
    y_axis.f[3] = 1.0f;
    vidcomic_camera_start(&up_axis, &y_axis, moby, 15.0f);
    hero_set_character_vidcomic(5, 154, moby);
    base = &hero;
    base->unk_1B00 = moby_array + (pvars->moby_index << 8);
    base->vidcomic_weapon = 0;
    base->vidcomic_ammo = 0;
    moby_set_state(moby, 1, -1);
}
/* localdecomp:end func_L30_0031AC60 */
