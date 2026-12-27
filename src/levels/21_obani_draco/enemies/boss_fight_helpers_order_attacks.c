#include "common.h"
#include "names/levels/data_21.h"
#include "names/levels/level_21.h"
#include "names/levels/shared.h"
#include "names/variants/levels/21_obani_draco/enemies/boss_fight_helpers_order_attacks.h"
#include "pvars/obani_draco.h"
#include "structs/moby.h"
#include "structs/obani_draco_records.h"

/* declared by functions of L21_00336EF0.c, which this file was cut from */
extern s32 class_vtable_get(s32, s32, s32);

/* localdecomp:start func_L21_00338B00 */
extern u8 *level_moby_array_base_00338B00;
extern s32 moby_group_last_index;
extern u16 *level_moby_groups[];
/* For every helper in status 3 whose ready check passes, calls its first function with 0
   (probably telling it to attack). */
void boss_fight_helpers_order_attacks(struct Moby *moby)
{
    struct BossFightVars *pvars = moby->pvar;
    struct BossHelperMethods *helper_funcs = class_vtable_get(0x1C18, 0, 0x44);
    u16 *member_ref;
    s32 k;
    u8 *helper;

    if (helper_funcs == 0)
        return;
    member_ref = level_moby_groups[pvars->idx];
    while (1) {
        k = pvars->idx;
        if ((k & 0xFF) == 0xFF) break;
        if (moby_group_last_index < k) break;
        if (member_ref == 0) break;
        if (!((s16)member_ref[-1] >= 0 || member_ref == level_moby_groups[k])) break;
        helper = level_moby_array_base_00338B00 + ((*member_ref & 0x7FFF) << 8);
        if (helper == 0) break;
        if (((s32 (*)(u8 *))(helper_funcs->unk_1C))(helper) == 3)
            if (((s32 (*)(u8 *))(helper_funcs->unk_40))(helper) != 0)
                ((void (*)(u8 *, s32))(helper_funcs->unk_00))(helper, 0);
        member_ref++;
    }
}
/* localdecomp:end func_L21_00338B00 */

/* localdecomp:start func_L21_00338C20 */
extern s32 level_moby_array_base;

typedef struct {
    /* 0x00 */ u8 pad_00[0x2C];
    /* 0x2C */ void *unk_2C;
} BossFightHelpersOrderAttacksBossFuncs;


/* Reports through `out` that both busy flags (0x7B, 0x7E) are clear. */
static __inline__ void check_00338C20(struct BossFightVars *p, s32 *out) {
    if (p->unk_7B == 0) {
        if (p->unk_7E == 0) {
            *out = 1;
        }
    }
}

/* Returns 1 when no helpers are left to deal with: none are out (or one is and the boss holds a
   position) and none are waiting. */
s32 boss_fight_helpers_cleared(struct Moby *moby) {
    struct BossFightVars *pvars;
    s32 boss;
    BossFightHelpersOrderAttacksBossFuncs *boss_funcs;
    s32 result;

    pvars = moby->pvar;
    boss = level_moby_array_base + (pvars->moby_index << 8);
    result = 0;
    boss_funcs = (u8 *)class_vtable_get(0x1BC5, 0, 0x44);
    if (pvars->unk_7A == 0 || (pvars->unk_7A == 1 && ((s32 (*)(s32))(boss_funcs->unk_2C))(boss) != -1)) {
        check_00338C20(pvars, &result);
    }
    return result;
}
/* localdecomp:end func_L21_00338C20 */
