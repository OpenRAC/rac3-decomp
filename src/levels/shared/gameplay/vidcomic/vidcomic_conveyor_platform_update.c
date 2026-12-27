#include "common.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L30_00345990 */
__asm__(".extern D_L30_001DF2C0, 16");
extern s32 frame_counter;
extern s32 hero_is_on_moby(struct Moby *);
extern void moby_play_sound(s32, s32, struct Moby *);
extern f32 progress_ease_in(s32, s32, f32);
extern void platform_set_fraction(u8 *, f32);

/* Update of a one-way platform on a clock: it travels from start to end (state 0x11), moves on
   the end point while shrinking to nothing (0x12), then grows back at the start (0x10).
   Collision is off while it is small. */
void vidcomic_conveyor_platform_update(struct Moby *moby) {
    struct VidcomicVars *pvars = moby->pvar;
    s32 cycle_time;
    s32 fade_time;
    f32 progress;

    if (pvars->unk_1B8 == 0 && hero_is_on_moby(moby) && moby->oclass == 0x1745) {
        moby_play_sound(0, 0, moby);
    }
    fade_time = pvars->total_190;
    cycle_time = (frame_counter + pvars->unk_188) % (fade_time * 2 + pvars->total_17C);
    if (cycle_time < pvars->total_17C) {
        moby->state = 0x11;
        progress = 1.0f - progress_ease_in(cycle_time, pvars->total_17C, 0.0f);
        pvars->progress2 = 1.0f;
        pvars->progress22 = 1.0f;
        pvars->progress = progress;
        platform_set_fraction(moby, progress);
        if (pvars->unk_198 == 1) {
            pvars->unk_198 = 2;
        }
        if (pvars->unk_198 == 0) {
            moby->collision = moby->pclass->collision;
        }
        return;
    }
    cycle_time -= pvars->total_17C;
    if (cycle_time < fade_time) {
        moby->state = 0x12;
        pvars->position = pvars->end;
        progress = 1.0f - progress_ease_in(cycle_time, pvars->total_190, 0.0f);
        pvars->progress = progress;
        pvars->progress2 = 1.0f - progress;
        pvars->progress22 = 1.0f - progress;
        if (progress > 0.75f) {
            if (pvars->unk_198 == 2) {
                pvars->unk_198 = 1;
            }
            if (pvars->unk_198 == 0) {
                moby->collision = 0;
            }
        }
        return;
    }
    moby->state = 0x10;
    pvars->position = pvars->position2;
    pvars->progress = 1.0f - progress_ease_in(cycle_time - fade_time, pvars->total_190, 0.0f);
    pvars->progress2 = pvars->progress;
    pvars->progress22 = pvars->progress;
    if (pvars->progress > 0.25f) {
        if (pvars->unk_198 == 1) {
            pvars->unk_198 = 2;
        }
        if (pvars->unk_198 == 0) {
            moby->collision = moby->pclass->collision;
        }
    }
}
/* localdecomp:end func_L30_00345990 */

/* localdecomp:start func_L30_00345B68 */
/* For a class 0x1745 platform in state 0x13, plays sound 0 on the first frame the hero stands on
   it. */
void vidcomic_platform_step_sound(struct Moby *moby) {
    struct VidcomicVars *pvars = moby->pvar;
    if (moby->state == 19 && pvars->unk_1B8 == 0 && hero_is_on_moby(moby) && moby->oclass == 5957) {
        moby_play_sound(0, 0, moby);
    }
}
/* localdecomp:end func_L30_00345B68 */
