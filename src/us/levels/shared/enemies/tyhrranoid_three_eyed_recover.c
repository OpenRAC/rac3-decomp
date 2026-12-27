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
extern s32 level_current_us;
extern s32 anim_frame_reached_us(void *, f32);
extern s32 moby_state_entered();
extern f32 rand_range_us(f32, f32);

/* localdecomp:start func_L04_003644F0 */

typedef struct {
    /* 0x00 */ u8 pad_00[0x32];
    /* 0x32 */ s16 unk_32;
} TyhrranoidThreeEyedRecoverRow;


/* Per-frame behavior check for an enemy moby: when its random-timed animation test fires, picks
 * state 0xA, 0xB or 0xD from its pathing data and distance to targets, switches animation and
 * returns 2, else returns 0. */
s32 tyhrranoid_three_eyed_recover_us(struct TyhrranoidThreeEyedRecord *a0) {
    struct TyhrranoidThreeEyedVars *pv = a0->pvar;
    TyhrranoidThreeEyedRecoverRow *row;
    if (moby_state_entered(a0) != 0) {
        if (a0->cur_seq != 0x13) {
            moby_anim_blend_us(a0, 0x13, 0, rand_int_us(6, 10));
        }
        a0->anim_speed = rand_range_us(0.899999976f, 1.5f);
    }
    if (anim_frame_reached_us(a0, 50.0f) != 0) {
        if (pv->unk_304 != -1 || tyhrranoid_three_eyed_target_behind_post(a0, pv) != 0) {
            moby_set_state(a0, 0xA, -1);
            if (vec_distance_xy_us(a0->unk_10, &pv->start_position) != 0.0f) {
                if (a0->cur_seq != 4) {
                    moby_anim_blend_us(a0, 4, 0, 0xF);
                }
                moby_set_state(a0, 0xD, -1);
            }
        } else if (pv->area_index_38C != -1
            && (row = shape_group_table_marcadia_us + pv->area_index_38C * 0x30, row->unk_32 != 0)) {
            moby_set_state(a0, 0xA, -1);
        } else {
            moby_set_state(a0, 0xB, -1);
            if (vec_distance_xy_us(a0->unk_10, &pv->target_info.position) < 17.0f) {
                if (a0->cur_seq != 4) {
                    moby_anim_blend_us(a0, 4, 0, 10);
                }
                moby_set_state(a0, 0xD, -1);
            }
        }
        if (a0->behavior == 4) {
            moby_set_state(a0, 0xA, -1);
        }
        if (pv->unk_4E8 != 0 || (level_current_us == 0x10 && pv->unk_4E4 != 0)) {
            moby_set_state(a0, 0xD, -1);
        }
        return 2;
    }
    return 0;
}
/* localdecomp:end func_L04_003644F0 */
