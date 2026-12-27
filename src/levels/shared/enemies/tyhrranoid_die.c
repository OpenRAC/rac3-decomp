#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_13.h"
#include "names/levels/shared.h"
#include "pvars/shared_enemies.h"
#include "structs/moby.h"


/* localdecomp:start func_L13_003AE508 */
extern s32 level_current;
extern s32 tyhrranoid_skill_point_15_count;
extern s32 tyhrranoid_skill_point_21_count;
extern void skill_point_award(s32);
extern void moby_remove(void *);
extern void moby_killed(void *, s32, s32);

/* Kills the Tyhrranoid: counts certain kills towards skill points on levels 12 and 18, deletes
   its pack and hands out the rewards for a kill. */
void tyhrranoid_die(struct Moby *moby) {
    struct TyhrranoidVars *pvars = moby->pvar;

    if (level_current == 12 && pvars->damage.attacker != 0 && pvars->damage.weapon == 9) {
        if (++tyhrranoid_skill_point_15_count >= 20) {
            skill_point_award(15);
        }
    } else if (level_current == 18 && pvars->damage.attacker != 0 && ((struct Moby *)pvars->damage.attacker)->oclass == 0x185E) {
        if (++tyhrranoid_skill_point_21_count >= 20) {
            skill_point_award(21);
        }
    }
    if (&pvars->unk_3E0->bsphere != 0) {
        moby_remove(&pvars->unk_3E0->bsphere);
        pvars->unk_3E0 = 0;
    }
    moby_killed(moby, 0, 3);
}
/* localdecomp:end func_L13_003AE508 */
