#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_30.h"
#include "pvars/vidcomic_unnamed.h"
#include "structs/moby.h"

/* localdecomp:start func_L30_00348DB8 */
extern s32 D_001DD230_sda[2];
__asm__(".extern D_001DD230_sda, 8");
extern f32 D_001DD2E8_sda[2];
__asm__(".extern D_001DD2E8_sda, 8");
extern f32 D_001DD2F8_sda[2];
__asm__(".extern D_001DD2F8_sda, 8");
extern f32 D_001DD308_sda[2];
__asm__(".extern D_001DD308_sda, 8");
extern s32 D_001DD334_sda;
__asm__(".extern D_001DD334_sda, 4");
extern f32 rand_range_us(f32, f32);
extern s32 rand_int_us(s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);

/* Picks the moby's next behavior for states 3-5: draws a random number against a per-state weight
 * table, stores the chosen index (4-6) and starts either animation 1 or 2 with a matching flag. */
void vidcomic_turret_boss_start_head_attack_us(struct Moby *a0) {
    f32 *tbl;
    f32 r;
    s32 i;
    struct VidcomicTurretBossVars *d;

    i = 0;
    d = a0->pvar;
    if (a0->state == 3) {
        tbl = D_001DD2E8_sda;
    } else if (a0->state == 4) {
        tbl = D_001DD2F8_sda;
    } else if (a0->state == 5) {
        tbl = D_001DD308_sda;
    } else {
        return;
    }
    d->timer_D0 = D_001DD230_sda[a0->state - 3];
    r = rand_range_us(0.0f, 1.0f);
    while (tbl[i] < r) {
        r -= tbl[i];
        i++;
    }
    i += 4;
    d->state = i;
    if (i == 4) {
        d->unk_C0 = rand_int_us(0, 1);
    }
    if (d->state == 6) {
        if (a0->cur_seq != 1) {
            moby_anim_blend_us(a0, 1, 0, D_001DD334_sda);
        }
        d->unk_A8 = 1;
    } else {
        if (a0->cur_seq != 2) {
            moby_anim_blend_us(a0, 2, 0, D_001DD334_sda);
        }
        d->unk_A8 = 0;
    }
}
/* localdecomp:end func_L30_00348DB8 */
