#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_13.h"
#include "names/levels/shared.h"

typedef struct {
    void (*f0)(void *);
    void (*f4)(void *);
} TakeoverClassVtable;

/* localdecomp:start func_L13_003AE508 */
typedef struct {
    u8 pad0[0xAA];
    s16 hAA;
} TyhrranoidKillerMoby;
typedef struct {
    u8 pad0[0x47];
    u8 b47;
    TyhrranoidKillerMoby *p48;
    u8 pad4C[0x3E0 - 0x4C];
    void *p3E0;
} TyhrranoidDieVars;
extern s32 level_current;
extern s32 tyhrranoid_skill_point_15_count;
extern s32 tyhrranoid_skill_point_21_count;
extern void skill_point_award(s32);
extern void moby_remove(void *);
extern void moby_killed(void *, s32, s32);

/* Kills the Tyhrranoid: counts certain kills towards skill points on levels 12 and 18, deletes
   its pack and hands out the rewards for a kill. */
void tyhrranoid_die(u8 *moby) {
    TyhrranoidDieVars *pvars = *(TyhrranoidDieVars **)(moby + 0x68);

    if (level_current == 12 && pvars->p48 != 0 && pvars->b47 == 9) {
        if (++tyhrranoid_skill_point_15_count >= 20) {
            skill_point_award(15);
        }
    } else if (level_current == 18 && pvars->p48 != 0 && pvars->p48->hAA == 0x185E) {
        if (++tyhrranoid_skill_point_21_count >= 20) {
            skill_point_award(21);
        }
    }
    if (pvars->p3E0 != 0) {
        moby_remove(pvars->p3E0);
        pvars->p3E0 = 0;
    }
    moby_killed(moby, 0, 3);
}
/* localdecomp:end func_L13_003AE508 */
