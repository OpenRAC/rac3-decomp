#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "pvars/vidcomic_unnamed.h"
#include "structs/moby.h"

/* localdecomp:start func_L30_00349280 */
__asm__(".extern D_001DF71C, 16");
extern u8 *vidcomic_boss_moby_array_base;
extern s32 timer_tick(void *);
extern void vidcomic_turret_setup(void *, f32, s32, s32);

/* For each pair of the boss's turrets whose attack timer has run out, puts both back into turret
   state 4. */
void vidcomic_turret_boss_rest_turrets(struct Moby *moby) {
    struct VidcomicTurretBossVars *pvars = moby->pvar;

    if (timer_tick(&pvars->duration_110)) {
        vidcomic_turret_setup(vidcomic_boss_moby_array_base + (pvars->moby_index3 << 8), -0.77f, 4, 0x3C);
        vidcomic_turret_setup(vidcomic_boss_moby_array_base + (pvars->moby_index4 << 8), -0.77f, 4, 0x3C);
    }
    if (timer_tick(&pvars->duration_120)) {
        vidcomic_turret_setup(vidcomic_boss_moby_array_base + (pvars->moby_index5 << 8), -0.77f, 4, 0x3C);
        vidcomic_turret_setup(vidcomic_boss_moby_array_base + (pvars->unk_118 << 8), -0.77f, 4, 0x3C);
    }
}
/* localdecomp:end func_L30_00349280 */
