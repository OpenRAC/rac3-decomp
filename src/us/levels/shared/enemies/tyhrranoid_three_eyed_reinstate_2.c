#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_enemies.h"

#include "vu0.h"
#include "structs/moby.h"
extern void moby_set_state(void *, s32, s32);
extern s32 moby_substate_entered(void *);
extern s32 rand_int_us(s32, s32);
extern s32 timer_tick_short_us(void *);
extern f32 vec_distance_xy_us(void *, void *);
extern s32 tyhrranoid_three_eyed_target_behind_post(u8 *, struct TyhrranoidThreeEyedVars *);
extern u8 *shape_group_table_marcadia_us;

/* localdecomp:start func_L04_00362198 */
extern s32 level_current_us;

typedef struct {
    /* 0x00 */ u8 pad_00[0x32];
    /* 0x32 */ s16 unk_32;
} TyhrranoidThreeEyedReinstate2Row;


/* Moby AI check: sometimes arms a random 0-40 timer, and when the timer fires picks the next state
 * via moby_set_state (9, 10, 0x12 or 0xD) from the target fields; returns 1 when a transition was
 * made. */
s32 tyhrranoid_three_eyed_check_combat_start_no_alert_us(struct Moby *a0) {
    struct TyhrranoidThreeEyedVars *pv = a0->pvar;
    TyhrranoidThreeEyedReinstate2Row *row;
    if (moby_substate_entered(a0) != 0 && pv->unk_374 == 0 && pv->timer_2F6 == 0) {
        if (level_current_us == 0x1D) {
            pv->path_index2 = -1;
        }
        pv->timer_2F6 = rand_int_us(0, 40);
    }
    if (pv->target_info.valid != 1) {
        return 0;
    }
    if (timer_tick_short_us(&pv->timer_2F6) != 0) {
        if (level_current_us != 0x1D || pv->unk_4D8 == 0) {
            moby_set_state(a0, 0xB, 3);
            if (pv->path_index2 != -1) {
                moby_set_state(a0, 9, -1);
            } else if (pv->unk_304 != -1 || (pv->area_index_38C != -1 && (row = shape_group_table_marcadia_us + pv->area_index_38C * 0x30, row->unk_32 != 0))) {
                moby_set_state(a0, 10, -1);
            } else if (pv->unk_308 != 0 && pv->damage.infected == 0) {
                if (0.5f < vec_distance_xy_us(&a0->position, &pv->start_position)) {
                    moby_set_state(a0, 10, -1);
                } else if (tyhrranoid_three_eyed_target_behind_post(a0, pv) != 0) {
                    moby_set_state(a0, 0x12, -1);
                } else {
                    moby_set_state(a0, 0xD, -1);
                }
            }
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L04_00362198 */
