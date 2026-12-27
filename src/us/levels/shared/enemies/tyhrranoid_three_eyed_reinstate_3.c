#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_enemies.h"

/*
 * NTSC-U version of `tyhrranoid_three_eyed_check_combat_start_now` in
 * src/levels/shared/enemies/tyhrranoid_three_eyed_reinstate.c. Constants changed from PAL to
 * NTSC-U: 8 -> 10.
 */
#include "vu0.h"
#include "structs/moby.h"
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern f32 vec_distance_xy_us(void *, void *);
extern s32 tyhrranoid_three_eyed_target_behind_post(u8 *, struct TyhrranoidThreeEyedVars *);
extern u8 *shape_group_table_marcadia_us;

/* localdecomp:start func_L04_00362338 */

typedef struct {
    /* 0x00 */ u8 pad_00[0x32];
    /* 0x32 */ s16 unk_32;
} TyhrranoidThreeEyedReinstate3Row;

typedef struct {
    /* 0x00 */ u8 pad_00[0x32];
    /* 0x32 */ s16 unk_32;
} TyhrranoidThreeEyedReinstate3Nav;


/*
 * Picks the next moby state from its data block: when the flag is 1 it sets state 0xB then chooses
 * 9, 0xA, 0x12 or 0xD from target data, returning 1; otherwise may blend an animation and set
 * state 0xA, returning 0.
 */
s32 tyhrranoid_three_eyed_check_combat_start_now_us(struct Moby *a0) {
    struct TyhrranoidThreeEyedVars *pv = a0->pvar;
    TyhrranoidThreeEyedReinstate3Row *row;
    TyhrranoidThreeEyedReinstate3Nav *nav;
    if (pv->target_info.valid == 1) {
        moby_set_state(a0, 0xB, 3);
        if (pv->path_index2 != -1) {
            moby_set_state(a0, 9, -1);
        } else if (pv->unk_304 != -1) {
            moby_set_state(a0, 0xA, -1);
        } else if (pv->area_index_38C != -1
            && (row = shape_group_table_marcadia_us + pv->area_index_38C * 0x30, row->unk_32 != 0)) {
            moby_set_state(a0, 0xA, -1);
        } else if (pv->unk_308 != 0 && pv->damage.infected == 0) {
            if (0.5f < vec_distance_xy_us(&a0->position, &pv->start_position)) {
                moby_set_state(a0, 0xA, -1);
            } else if (tyhrranoid_three_eyed_target_behind_post(a0, pv) != 0) {
                moby_set_state(a0, 0x12, -1);
            } else {
                moby_set_state(a0, 0xD, -1);
            }
        }
        if (pv->unk_4E4 != 0) {
            moby_set_state(a0, 0xD, -1);
        }
        return 1;
    }
    if (pv->unk_4D8 != 0 && pv->area_index_4D4 != -1
        && (nav = shape_group_table_marcadia_us + pv->area_index_4D4 * 0x30, nav->unk_32 != 0)) {
        if (a0->cur_seq != 3) {
            moby_anim_blend_us(a0, 3, 0, 10);
        }
        moby_set_state(a0, 0xA, 4);
    }
    return 0;
}
/* localdecomp:end func_L04_00362338 */
