#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/effects_types.h"
#include "structs/enemy.h"

/* localdecomp:start func_L01_00450010 */

extern struct Moby *target_mobys[];
extern struct DamageRecord *moby_damage_record(struct Moby *);
extern f32 target_l01_score(f32 *, f32 *, f32, f32, f32, f32, s32 *);

/*
 * Of the mobys it may look at, the closest to `ref_yaw` within range (the score `target_l01_score`
 * gives); `enemies_only` skips the ones that aren't enemy targets.
 */
struct Moby *target_search_level(Vec4 *pos, s32 enemies_only, f32 ref_yaw, f32 range, f32 max_yaw, f32 max_elev) {
    Vec4 from = *pos;
    f32 *from_p = (f32 *)&from;
    s32 i = 0;
    struct Moby *moby = target_mobys[0];
    struct Moby *best = 0;
    f32 best_score = 1e8f;
    f32 score;
    s32 out;

    for (; moby != 0; moby = target_mobys[++i]) {
        struct DamageRecord *scale = moby_damage_record(moby);
        if (scale == 0 || scale->health == 0.0f) {
            continue;
        }
        if (enemies_only != 0) {
            if (moby->mode_flags & 2) continue;
            if (moby == 0) continue; /* retail tests it again here (70 words off without it) */
            if (moby->state == 0xFE) continue;
            if (moby->state == 0xFD) continue;
            if (moby->in_view == 0) continue;
            if (moby->pclass == 0) continue;
            if (moby->pclass->kind != 5) continue;
            if (moby->oclass == 0x1A17 || moby->oclass == 0x1B27 || moby->oclass == 0x1AE6 || moby->oclass == 0x107E || moby->oclass == 0x1D87) continue;
        }
        score = target_l01_score(from_p, (f32 *)moby, ref_yaw, range, max_yaw, max_elev, &out);
        if (out == 0 && score < best_score) {
            best_score = score;
            best = moby;
        }
    }
    return best;
}
/* localdecomp:end func_L01_00450010 */
