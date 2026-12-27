#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "pvars/shared_audio.h"
#include "structs/moby.h"
#include "structs/shared_audio_records.h"
#include "vu0.h"


/* localdecomp:start func_L01_003057A0 */

extern u8 *lava_stream_points;
extern void projectile_curve_release(s32);
extern s32 projectile_curve_acquire(struct Moby *, struct LavaStreamAddRecord *, f32, f32, f32);

/* Adds a point with position, velocity and lifetime to the Lava Gun's ring of 35 stream points
   and gives it a gravity-curve slot. */
void lava_stream_add(struct Moby *gun, vu0_q *position, vu0_q *velocity, s32 life) {
    struct LavaVars *pvars = gun->pvar;
    s32 point;
    if (lava_stream_points != 0) {
        struct LavaStreamAddRecord *entry = lava_stream_points + (pvars->next_point << 6);
        *(vu0_q *)&entry->unk_00 = *position;
        *(vu0_q *)&entry->unk_10 = *velocity;
        if (entry->curve >= 0) {
            projectile_curve_release(entry->curve);
        }
        entry->curve = projectile_curve_acquire(gun, entry, 1.0f, 1.0f, 1.0f);
        entry->life = life;
        entry->unk_34 = 0;
    }
    point = pvars->next_point;
    pvars->newest_point = point;
    pvars->next_point = point + 1;
    if (point + 1 >= 35) {
        pvars->next_point = 0;
        pvars->ring_full = 1;
    } else if (pvars->ring_full != 1) {
        pvars->point_count++;
    }
}
/* localdecomp:end func_L01_003057A0 */
