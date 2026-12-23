#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_00450010 */
typedef struct {
    u8 pad0[0x20];
    u8 type;
    u8 pad21[0x24 - 0x21];
    u8 *cls;
    u8 pad28[0x31 - 0x28];
    u8 b31;
    u8 pad32[0x34 - 0x32];
    u16 flags;
    u8 pad36[0xAA - 0x36];
    s16 id;
} TargetSearchMoby;
typedef struct {
    f32 v[4];
} __attribute__((aligned(16))) Vec4_450010;

extern TargetSearchMoby *target_mobys[];
extern f32 *moby_damage_record(TargetSearchMoby *);
extern f32 target_l01_score(f32 *, f32 *, f32, f32, f32, f32, s32 *);

/* target_search_level: of the mobys it may look at, the closest to `ref_yaw` within range
 * (the score `target_l01_score` gives); `enemies_only` skips the ones that aren't enemy targets. */
TargetSearchMoby *target_search_level(Vec4_450010 *pos, s32 enemies_only, f32 ref_yaw, f32 range, f32 max_yaw, f32 max_elev) {
    Vec4_450010 from = *pos;
    f32 *from_p = (f32 *)&from;
    s32 i = 0;
    TargetSearchMoby *moby = target_mobys[0];
    TargetSearchMoby *best = 0;
    f32 best_score = 1e8f;
    f32 score;
    s32 out;

    for (; moby != 0; moby = target_mobys[++i]) {
        f32 *scale = moby_damage_record(moby);
        if (scale == 0 || *scale == 0.0f) {
            continue;
        }
        if (enemies_only != 0) {
            if (moby->flags & 2) continue;
            if (moby == 0) continue; /* retail tests it again here (70 words off without it) */
            if (moby->type == 0xFE) continue;
            if (moby->type == 0xFD) continue;
            if (moby->b31 == 0) continue;
            if (moby->cls == 0) continue;
            if (moby->cls[0x46] != 5) continue;
            if (moby->id == 0x1A17 || moby->id == 0x1B27 || moby->id == 0x1AE6 || moby->id == 0x107E || moby->id == 0x1D87) continue;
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
