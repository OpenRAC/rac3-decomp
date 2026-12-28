#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_enemies.h"
#include "structs/shared_enemies_records.h"

#include "vu0.h"
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern s32 rand_int_us(s32, s32);
extern f32 vec_distance_xy_us(void *, void *);
extern s32 tyhrranoid_three_eyed_target_behind_post(struct TyhrranoidThreeEyedRecord *, struct TyhrranoidThreeEyedVars *);
extern u8 *shape_group_table_marcadia_us;

/* localdecomp:start func_L04_00362688 */
extern s32 anim_frame_reached_us(void *, f32);
extern s32 enemy_knockback_update(void *, void *);
extern void tyhrranoid_three_eyed_die(struct TyhrranoidThreeEyedRecord *);
extern void death_list_add(void *, s32, void *);
extern void func_L01_003559E0_00362688(void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x32];
    /* 0x32 */ s16 unk_32;
} TyhrranoidThreeEyedCheckKnockbackRow;


/* Handles a moby's hit and state decision: on a hit or end of its animation it runs its death
 * sequence via death_list_add and returns 5; otherwise picks the next state with moby_set_state
 * from its targets and timers. */
s32 tyhrranoid_three_eyed_check_knockback_us(struct TyhrranoidThreeEyedRecord *a0) {
    struct TyhrranoidThreeEyedVars *pv = a0->pvar;
    TyhrranoidThreeEyedCheckKnockbackRow *row;
    s32 hit;
    if (pv->damage.health <= 0.0f) {
        pv->probe_offset = pv->probe_range = 1.25f;
    }
    pv->walker.max_slope = DEG_TO_RAD(45.0f);
    hit = enemy_knockback_update(a0, pv->unk_160);
    pv->walker.max_slope = DEG_TO_RAD(85.0f);
    if ((hit & 1) || (a0->prev_seq == 0x15 && anim_frame_reached_us(a0, 23.0f) != 0)
        || (pv->damage.health <= 0.0f && a0->state_time > 120)) {
        tyhrranoid_three_eyed_die(a0);
        death_list_add(a0, 0, func_L01_003559E0_00362688);
        return 5;
    }
    if (hit & 2) {
        if (pv->target_info.valid == 1) {
            if (pv->unk_304 != -1) {
                moby_set_state(a0, 0xA, 3);
            } else if (pv->unk_308 != 0 && pv->damage.infected == 0) {
                if (0.5f < vec_distance_xy_us(a0->unk_10, &pv->start_position)) {
                    moby_set_state(a0, 0xA, 3);
                } else if (tyhrranoid_three_eyed_target_behind_post(a0, pv) != 0) {
                    moby_set_state(a0, 0x12, 3);
                } else {
                    moby_set_state(a0, 0xD, 3);
                }
            } else if (pv->area_index_38C != -1
                && (row = shape_group_table_marcadia_us + pv->area_index_38C * 0x30, row->unk_32 != 0)) {
                moby_set_state(a0, 0xA, 3);
            } else {
                moby_set_state(a0, 0xB, 3);
            }
        } else {
            moby_set_state(a0, 6, 2);
            pv->timer_2F0 = rand_int_us(0x244, 0x258);
            if (a0->cur_seq != 0) {
                moby_anim_blend_us(a0, 0, 0, 0);
            }
            if (*(long *)&pv->blocker_index != -1) {
                moby_set_state(a0, 5, 6);
            }
            if (pv->path_index != -1) {
                moby_set_state(a0, 2, -1);
            } else if (pv->unk_318 == 0) {
                moby_set_state(a0, 4, -1);
            } else if (pv->unk_4E4 != 0) {
                moby_set_state(a0, 3, -1);
            }
        }
        pv->damage.unk_31[0] = 0;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L04_00362688 */
