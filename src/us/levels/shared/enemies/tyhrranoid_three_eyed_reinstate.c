#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_enemies.h"

#include "vu0.h"
#include "structs/moby.h"
#include "structs/enemies_types.h"
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);

/* localdecomp:start func_L04_00361F10 */
extern s32 moby_substate_entered(void *);
extern s32 rand_int_us(s32, s32);
extern s32 timer_tick_short_us(void *);
extern f32 vec_distance_xy_us(void *, void *);
extern s32 tyhrranoid_three_eyed_target_behind_post(u8 *, struct TyhrranoidThreeEyedVars *);
extern s32 moby_is_triggered(void *);
extern void moby_play_sound_us(s32, s32, void *);
extern u8 *shape_group_table_marcadia_us;
extern u8 *moby_array_base_marcadia_us;


/* Decides the next state of a moby with a data block: sets a random delay, then on timer expiry
 * picks moby_set_state targets from its flags and distance to a target; returns 1 if it changed
 * state, else 0. */
s32 tyhrranoid_three_eyed_check_combat_start_us(struct Moby *a0) {
    struct TyhrranoidThreeEyedVars *pv = a0->pvar;
    TyhrranoidThreeEyedReinstateAlertArea *row;
    TyhrranoidThreeEyedReinstateAlertArea *nav;
    s32 ok;
    if (moby_substate_entered(a0) != 0 && pv->unk_374 == 0 && pv->timer_2F6 == 0) {
        pv->timer_2F6 = rand_int_us(0, 40);
    }
    ok = 1;
    if (pv->moby_index != -1 && moby_is_triggered(moby_array_base_marcadia_us + (pv->moby_index << 8)) == 0) {
        ok = 0;
    }
    if (pv->target_info.valid == 1 && ok != 0 && timer_tick_short_us(&pv->timer_2F6) != 0) {
        if (pv->unk_504 != 0) {
            moby_play_sound_us(2, 0, a0);
        }
        moby_set_state(a0, 0xB, 3);
        if (pv->path_index2 != -1) {
            moby_set_state(a0, 9, -1);
        } else if (pv->unk_304 != -1) {
            moby_set_state(a0, 10, -1);
        } else if (pv->area_index_38C != -1 && (row = shape_group_table_marcadia_us + pv->area_index_38C * 0x30, row->unk_32 != 0)) {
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
        if (pv->unk_4E8 != 0) {
            moby_set_state(a0, 0xC, -1);
        }
        return 1;
    }
    if (pv->unk_4D8 != 0) {
        if (pv->area_index_4D4 != -1 && (nav = shape_group_table_marcadia_us + pv->area_index_4D4 * 0x30, nav->unk_32 != 0)) {
            if (a0->cur_seq != 3) {
                moby_anim_blend_us(a0, 3, 0, 10);
            }
            moby_set_state(a0, 10, 4);
        }
        return 0;
    }
    if (pv->unk_2F8 != 0 && timer_tick_short_us(&pv->timer_2F6) != 0) {
        moby_set_state(a0, 6, 2);
        pv->unk_2F8 = 0;
        if (pv->timer_2F0 < 0x12C) {
            pv->timer_2F0 = rand_int_us(0x1E0, 0x258);
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L04_00361F10 */
