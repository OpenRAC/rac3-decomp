#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L05_003BD078 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_L05_003BB120;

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
void zap_paths_update(u8 *zap) {
    u8 *pvars = *(u8 **)(zap + 0x68);
    V4_L05_003BB120 point;
    V4_L05_003BB120 control;
    V4_L05_003BB120 curve_point;
    s32 n;
    s32 i;
    s32 j;
    s32 k;
    s32 l;

    for (n = 0; n < 4; n++) {
        if (timer_tick_short(&zap_path_rebuild_timers[*(s32 *)(pvars + 0x60)][n]) != 0) {
            D_L05_002A6510[*(s32 *)(pvars + 0x60)][n] = 0;
            zap_path_rebuild_timers[*(s32 *)(pvars + 0x60)][n] = (zap_path_rebuild_periods_daxx[*(s32 *)(pvars + 0x60)][n] * 5 + 2) / 6;
            point = *(V4_L05_003BB120 *)(pvars + 0x30);
            vec_sub_ba(&control, &point, zap + 0x10);
            vec_set_length(&control, &control, zap_curve_end_handle_length_daxx);
            vec_add_ab(&control, &point, &control);
            for (i = 0; i < 10; i++) {
                s32 off;
                f32 t = (f32)i * 0.1f;
                if (i == 9) {
                    t = 1.0f;
                }
                vec_cubic(&curve_point, zap + 0x10, &point, pvars + 0x40, &control, t);
                off = *(s32 *)(pvars + 0x60) * 0x280;
                *(V4_L05_003BB120 *)(zap_strand_points_daxx + off + n * 0xA0 + i * 16) = curve_point;
            }
        }
        for (j = 2; j < 10; j++) {
            point = *(V4_L05_003BB120 *)(zap_strand_points_daxx + *(s32 *)(pvars + 0x60) * 0x280 + j * 16);
            point.x += rand_range_signed(0.0f, zap_strand_jitter_daxx);
            point.y += rand_range_signed(0.0f, zap_strand_jitter_daxx);
            point.z += rand_range_signed(0.0f, zap_strand_jitter_daxx);
            *(V4_L05_003BB120 *)(zap_strand_points_daxx + 0xA0 + *(s32 *)(pvars + 0x60) * 0x280 + j * 16) = point;
        }
        for (k = 2; k < 10; k++) {
            point = *(V4_L05_003BB120 *)(zap_strand_points_daxx + *(s32 *)(pvars + 0x60) * 0x280 + k * 16);
            point.x += rand_range_signed(0.0f, zap_strand_jitter_daxx);
            point.y += rand_range_signed(0.0f, zap_strand_jitter_daxx);
            point.z += rand_range_signed(0.0f, zap_strand_jitter_daxx);
            *(V4_L05_003BB120 *)(zap_strand_points_daxx + 0x140 + *(s32 *)(pvars + 0x60) * 0x280 + k * 16) = point;
        }
        for (l = 2; l < 10; l++) {
            point = *(V4_L05_003BB120 *)(zap_strand_points_daxx + *(s32 *)(pvars + 0x60) * 0x280 + l * 16);
            point.x += rand_range_signed(0.0f, zap_strand_jitter_daxx);
            point.y += rand_range_signed(0.0f, zap_strand_jitter_daxx);
            point.z += rand_range_signed(0.0f, zap_strand_jitter_daxx);
            *(V4_L05_003BB120 *)(zap_strand_points_daxx + 0x1E0 + *(s32 *)(pvars + 0x60) * 0x280 + l * 16) = point;
        }
    }
}
/* localdecomp:end func_L05_003BD078 */
