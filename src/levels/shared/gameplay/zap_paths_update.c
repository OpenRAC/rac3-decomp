#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/moby.h"

/* localdecomp:start func_L05_003BD078 */

extern u16 zap_path_rebuild_timers[][4];
extern u16 D_L05_002A6510[][4];
extern s16 zap_path_rebuild_periods_daxx[][4];
extern u8 zap_strand_points_daxx[];
extern f32 zap_curve_end_handle_length_daxx;
__asm__(".extern D_L05_001DEAE8, 4");
extern f32 zap_strand_jitter_daxx;
__asm__(".extern D_L05_001DEAEC, 4");

extern s32 timer_tick_short(void *);
extern void vec_set_length(void *, void *, f32);
extern void vec_cubic(void *, void *, void *, void *, void *, f32);
extern f32 rand_range_signed(f32, f32);

/* Rebuilds the zap's lightning paths when their timers expire: a 10-point curve from the zap to
   its target, and three randomly jittered copies of it. */
void zap_paths_update(struct Moby *zap) {
    struct ZapPathsVars *pvars = zap->pvar;
    vu0_v4 point;
    vu0_v4 control;
    vu0_v4 curve_point;
    s32 n;
    s32 i;
    s32 j;
    s32 k;
    s32 l;

    for (n = 0; n < 4; n++) {
        if (timer_tick_short(&zap_path_rebuild_timers[pvars->unk_60][n]) != 0) {
            D_L05_002A6510[pvars->unk_60][n] = 0;
            zap_path_rebuild_timers[pvars->unk_60][n] = (zap_path_rebuild_periods_daxx[pvars->unk_60][n] * 5 + 2) / 6;
            point = *(vu0_v4 *)&pvars->unk_30;
            vec_sub_ba(&control, &point, &zap->position);
            vec_set_length(&control, &control, zap_curve_end_handle_length_daxx);
            vec_add_ab(&control, &point, &control);
            for (i = 0; i < 10; i++) {
                s32 off;
                f32 t = (f32)i * 0.1f;
                if (i == 9) {
                    t = 1.0f;
                }
                vec_cubic(&curve_point, &zap->position, &point, &pvars->unk_40, &control, t);
                off = pvars->unk_60 * 0x280;
                *(vu0_v4 *)(zap_strand_points_daxx + off + n * 0xA0 + i * 16) = curve_point;
            }
        }
        for (j = 2; j < 10; j++) {
            point = *(vu0_v4 *)(zap_strand_points_daxx + pvars->unk_60 * 0x280 + j * 16);
            point.x += rand_range_signed(0.0f, zap_strand_jitter_daxx);
            point.y += rand_range_signed(0.0f, zap_strand_jitter_daxx);
            point.z += rand_range_signed(0.0f, zap_strand_jitter_daxx);
            *(vu0_v4 *)(zap_strand_points_daxx + 0xA0 + pvars->unk_60 * 0x280 + j * 16) = point;
        }
        for (k = 2; k < 10; k++) {
            point = *(vu0_v4 *)(zap_strand_points_daxx + pvars->unk_60 * 0x280 + k * 16);
            point.x += rand_range_signed(0.0f, zap_strand_jitter_daxx);
            point.y += rand_range_signed(0.0f, zap_strand_jitter_daxx);
            point.z += rand_range_signed(0.0f, zap_strand_jitter_daxx);
            *(vu0_v4 *)(zap_strand_points_daxx + 0x140 + pvars->unk_60 * 0x280 + k * 16) = point;
        }
        for (l = 2; l < 10; l++) {
            point = *(vu0_v4 *)(zap_strand_points_daxx + pvars->unk_60 * 0x280 + l * 16);
            point.x += rand_range_signed(0.0f, zap_strand_jitter_daxx);
            point.y += rand_range_signed(0.0f, zap_strand_jitter_daxx);
            point.z += rand_range_signed(0.0f, zap_strand_jitter_daxx);
            *(vu0_v4 *)(zap_strand_points_daxx + 0x1E0 + pvars->unk_60 * 0x280 + l * 16) = point;
        }
    }
}
/* localdecomp:end func_L05_003BD078 */
