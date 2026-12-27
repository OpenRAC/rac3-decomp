#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_effects.h"
#include "structs/moby.h"

/* localdecomp:start func_L01_003989D8 */
#include "vu0.h"
/* Four strands share their middle points. When a timer expires,
 * build a new curve using the unscaled NTSC-U period. */
extern s16 lightning_strand_timers_us[4];
extern s16 D_L01_001E20C8[4];
extern s16 lightning_strand_periods_us[4];
extern vu0_v4 D_L01_002A1C70_003989D8[][10];
extern f32 D_L01_001DE128_003989D8;
__asm__(".extern D_L01_001DE128_003989D8, 4");
extern f32 lightning_strand_jitter_us;
__asm__(".extern D_L01_001DE12C, 4");
extern s32 timer_tick_short_us(void *);
extern f32 rand_range_us(f32, f32);
extern f32 rand_range_signed_us(f32, f32);
extern void vec_cubic(void *, void *, void *, void *, void *, f32);

/* the engine's quadword copy (rac2-decomp's qcopy) */
static __inline__ void qcopy_003989D8(void *d, void *s) {
    *(vu0_q *)d = *(vu0_q *)s;
}

/* Gives each of the four strands of a lightning bolt a new random curve when its timer runs out.
   */
void lightning_bolt_strands_update_us(struct Moby *obj) {
    extern void vec_set_length_us(void *, void *, f32);
    vu0_v4 p, delta, out, diffs[10];
    struct LightningBoltVars *vars = obj->pvar;
    s32 g, i, j, l, n;

    for (g = 0; g < 4; g++) {
        if (timer_tick_short_us(&lightning_strand_timers_us[g])) {
            D_L01_001E20C8[g] = 0;
            lightning_strand_timers_us[g] = lightning_strand_periods_us[g];
            qcopy_003989D8(&p, &vars->unk_30);
            p.x += rand_range_us(-0.5f, 0.5f);
            p.y += rand_range_us(-0.5f, 0.5f);
            p.z += rand_range_us(-0.5f, 0.5f);
            vec_sub_ba(&delta, &p, &obj->position);
            vec_set_length_us(&delta, &delta, D_L01_001DE128_003989D8);
            vec_add_ab(&delta, &p, &delta);
            for (i = 0; i < 10; i++) {
                f32 t = i * 0.1f;
                if (i == 9)
                    t = 1.0f;
                vec_cubic(&out, &obj->position, &p, &vars->unk_40, &delta, t);
                qcopy_003989D8(&D_L01_002A1C70_003989D8[g][i], &out);
            }
        } else {
            for (j = 1; j < 10; j++) {
                vec_sub_ab(&diffs[j], &D_L01_002A1C70_003989D8[g][j], &D_L01_002A1C70_003989D8[g][j - 1]);
                diffs[j].x += rand_range_signed_us(0.0f, 0.05f);
                diffs[j].y += rand_range_signed_us(0.0f, 0.05f);
                diffs[j].z += rand_range_signed_us(0.0f, 0.05f);
            }
            qcopy_003989D8(&D_L01_002A1C70_003989D8[g][0], &obj->position);
            for (j = 1; j < 10; j++)
                vec_add_ab(&D_L01_002A1C70_003989D8[g][j], &D_L01_002A1C70_003989D8[g][j - 1], &diffs[j]);
        }
        for (l = 2; l < 9; l++) {
            qcopy_003989D8(&p, &D_L01_002A1C70_003989D8[0][l]);
            p.x += rand_range_signed_us(0.0f, lightning_strand_jitter_us);
            p.y += rand_range_signed_us(0.0f, lightning_strand_jitter_us);
            p.z += rand_range_signed_us(0.0f, lightning_strand_jitter_us);
            qcopy_003989D8(&D_L01_002A1C70_003989D8[1][l], &p);
        }
        for (n = 2; n < 9; n++) {
            qcopy_003989D8(&p, &D_L01_002A1C70_003989D8[0][n]);
            p.x += rand_range_signed_us(0.0f, lightning_strand_jitter_us);
            p.y += rand_range_signed_us(0.0f, lightning_strand_jitter_us);
            p.z += rand_range_signed_us(0.0f, lightning_strand_jitter_us);
            qcopy_003989D8(&D_L01_002A1C70_003989D8[2][n], &p);
        }
        for (i = 2; i < 9; i++) {
            qcopy_003989D8(&p, &D_L01_002A1C70_003989D8[0][i]);
            p.x += rand_range_signed_us(0.0f, lightning_strand_jitter_us);
            p.y += rand_range_signed_us(0.0f, lightning_strand_jitter_us);
            p.z += rand_range_signed_us(0.0f, lightning_strand_jitter_us);
            qcopy_003989D8(&D_L01_002A1C70_003989D8[3][i], &p);
        }
    }
}
/* localdecomp:end func_L01_003989D8 */
