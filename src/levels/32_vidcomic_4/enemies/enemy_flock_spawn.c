#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"
#include "pvars/vidcomic_4.h"
#include "structs/moby.h"
#include "vu0.h"

/* declared by functions of L32_003B5828.c, which this file was cut from */

/* localdecomp:start func_L32_003B8390 */

extern struct Moby *moby_spawn(s32, s32);
extern void moby_sounds_stop(struct Moby *, s32);
extern f32 enemy_flock_default_pull_strength;
__asm__(".extern D_L32_001DEF90, 4");
extern f32 enemy_flock_default_pull_radius;
__asm__(".extern D_L32_001DEF8C, 4");

/* Spawns an empty enemy flock controller (class 0x1C96) at pos with the given pull strength and
   pull radius (defaults are used for values of 0 or less), and returns it. */
struct Moby *enemy_flock_spawn(u8 *pos, f32 strength, f32 radius) {
    struct Moby *moby;
    struct EnemyFlockVars *pvars;
    s32 *slot;
    s32 i;

    moby = moby_spawn(0x1C96, 0x90);
    if (moby == 0) {
        return 0;
    }
    moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
    moby->collision = 0;
    moby->update_dist = 0xFF;
    moby_sounds_stop(moby, 1);
    *(vu0_q *)&moby->position = *(vu0_q *)pos;
    pvars = moby->pvar;
    slot = (s32 *)&pvars->unk_00[124];
    i = 31;
    do {
        *slot = 0;
        slot--;
        i--;
    } while (i >= 0);
    pvars->unk_80 = (0.0f < strength) ? strength : enemy_flock_default_pull_strength;
    pvars->unk_84 = (0.0f < radius) ? radius : enemy_flock_default_pull_radius;
    pvars->unk_88 = 1;
    return moby;
}
/* localdecomp:end func_L32_003B8390 */
