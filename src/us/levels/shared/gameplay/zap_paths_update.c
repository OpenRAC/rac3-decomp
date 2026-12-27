#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"
#include "structs/shared_gameplay_records.h"
#include "common.h"
#include "vu0.h"
#include "structs/moby.h"

/* localdecomp:start func_L05_003BB120 */

extern u16 zap_path_rebuild_timers_us[][4];
extern u16 D_L05_002A6590[][4];
extern s16 zap_path_rebuild_periods_daxx_us[][4];
extern u8 zap_strand_points_daxx_us[];
extern f32 zap_curve_end_handle_length_daxx_us;
__asm__(".extern D_L05_001DEB28, 4");
extern f32 zap_strand_jitter_daxx_us;
__asm__(".extern D_L05_001DEB2C, 4");

extern s32 timer_tick_short_us(void *);
extern void vec_set_length_us(void *, void *, f32);
extern void vec_cubic(void *, void *, void *, void *, void *, f32);
extern f32 rand_range_signed_us(f32, f32);

/* Rebuilds the zap's lightning paths when their timers expire: a 10-point curve from the zap to
   its target, and three randomly jittered copies of it. */
void zap_paths_update_us(struct Moby *obj) {
    struct ZapPathsVars *p = obj->pvar;
    vu0_v4 tmp0;
    vu0_v4 tmp1;
    vu0_v4 tmp2;
    s32 n;
    s32 i;
    s32 j;
    s32 k;
    s32 l;

    for (n = 0; n < 4; n++) {
        if (timer_tick_short_us(&zap_path_rebuild_timers_us[p->unk_60][n]) != 0) {
            D_L05_002A6590[p->unk_60][n] = 0;
            zap_path_rebuild_timers_us[p->unk_60][n] = (zap_path_rebuild_periods_daxx_us[p->unk_60][n]);
            tmp0 = *(vu0_v4 *)&p->unk_30;
            vec_sub_ba(&tmp1, &tmp0, &obj->position);
            vec_set_length_us(&tmp1, &tmp1, zap_curve_end_handle_length_daxx_us);
            vec_add_ab(&tmp1, &tmp0, &tmp1);
            for (i = 0; i < 10; i++) {
                s32 off;
                f32 t = (f32)i * 0.1f;
                if (i == 9) {
                    t = 1.0f;
                }
                vec_cubic(&tmp2, &obj->position, &tmp0, &p->unk_40, &tmp1, t);
                off = p->unk_60 * 0x280;
                *(vu0_v4 *)(zap_strand_points_daxx_us + off + n * 0xA0 + i * 16) = tmp2;
            }
        }
        for (j = 2; j < 10; j++) {
            tmp0 = *(vu0_v4 *)(zap_strand_points_daxx_us + p->unk_60 * 0x280 + j * 16);
            tmp0.x += rand_range_signed_us(0.0f, zap_strand_jitter_daxx_us);
            tmp0.y += rand_range_signed_us(0.0f, zap_strand_jitter_daxx_us);
            tmp0.z += rand_range_signed_us(0.0f, zap_strand_jitter_daxx_us);
            *(vu0_v4 *)(zap_strand_points_daxx_us + 0xA0 + p->unk_60 * 0x280 + j * 16) = tmp0;
        }
        for (k = 2; k < 10; k++) {
            tmp0 = *(vu0_v4 *)(zap_strand_points_daxx_us + p->unk_60 * 0x280 + k * 16);
            tmp0.x += rand_range_signed_us(0.0f, zap_strand_jitter_daxx_us);
            tmp0.y += rand_range_signed_us(0.0f, zap_strand_jitter_daxx_us);
            tmp0.z += rand_range_signed_us(0.0f, zap_strand_jitter_daxx_us);
            *(vu0_v4 *)(zap_strand_points_daxx_us + 0x140 + p->unk_60 * 0x280 + k * 16) = tmp0;
        }
        for (l = 2; l < 10; l++) {
            tmp0 = *(vu0_v4 *)(zap_strand_points_daxx_us + p->unk_60 * 0x280 + l * 16);
            tmp0.x += rand_range_signed_us(0.0f, zap_strand_jitter_daxx_us);
            tmp0.y += rand_range_signed_us(0.0f, zap_strand_jitter_daxx_us);
            tmp0.z += rand_range_signed_us(0.0f, zap_strand_jitter_daxx_us);
            *(vu0_v4 *)(zap_strand_points_daxx_us + 0x1E0 + p->unk_60 * 0x280 + l * 16) = tmp0;
        }
    }
}
/* localdecomp:end func_L05_003BB120 */
