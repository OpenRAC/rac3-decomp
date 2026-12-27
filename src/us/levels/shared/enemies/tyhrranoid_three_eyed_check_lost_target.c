#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_enemies.h"
#include "structs/shared_enemies_records.h"

#include "vu0.h"
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern s32 moby_substate_entered(void *);
extern s32 rand_int_us(s32, s32);
extern u8 *shape_group_table_marcadia_us;
extern s32 level_current_us;

/* localdecomp:start func_L04_003624D0 */
extern void alert_group_e81e0(s32, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x32];
    /* 0x32 */ s16 unk_32;
} TyhrranoidThreeEyedCheckLostTargetRow;


/* Checks whether a walking enemy should leave its current behaviour: when the walker test passes it
 * picks an animation and state (4, 6 or 7) and sets a random 0x244-0x258 timer, returning 1; for
 * level 0x1D it may switch to state 10. Otherwise returns 0. */
s32 tyhrranoid_three_eyed_check_lost_target_us(struct TyhrranoidThreeEyedRecord *a0) {
    struct TyhrranoidThreeEyedVars *pv = a0->pvar;
    TyhrranoidThreeEyedCheckLostTargetRow *row;
    if (pv->target_info.valid != 1 && moby_substate_entered(a0) == 0) {
        if (a0->group != 0xFF) {
            alert_group_e81e0(a0->group, 0);
        }
        if (pv->path_index2 == -1) {
            if (a0->cur_seq != 2) {
                moby_anim_blend_us(a0, 2, 0, 10);
            }
            moby_set_state(a0, 4, 2);
            if (pv->unk_318 != 0) {
                moby_set_state(a0, 7, -1);
            }
            if (pv->unk_4E4 != 0) {
                if (a0->cur_seq != 1) {
                    moby_anim_blend_us(a0, 1, 0, 10);
                }
                moby_set_state(a0, 4, 2);
            }
        } else {
            if (a0->cur_seq != 0) {
                moby_anim_blend_us(a0, 0, 0, 10);
            }
            moby_set_state(a0, 6, 2);
        }
        pv->timer_2F0 = rand_int_us(0x244, 0x258);
        return 1;
    }
    if (level_current_us == 0x1D && pv->unk_4D8 != 0 && pv->area_index_4D4 != -1
        && (row = shape_group_table_marcadia_us + pv->area_index_4D4 * 0x30, row->unk_32 != 0)) {
        if (a0->cur_seq != 3) {
            moby_anim_blend_us(a0, 3, 0, 10);
        }
        moby_set_state(a0, 10, 4);
    }
    return 0;
}
/* localdecomp:end func_L04_003624D0 */
