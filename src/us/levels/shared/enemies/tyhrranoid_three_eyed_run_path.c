#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_enemies.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `tyhrranoid_three_eyed_run_path` in
 * src/levels/shared/enemies/tyhrranoid_three_eyed_reinstate.c. Constants changed from PAL to
 * NTSC-U: 0.0064 -> 0.00444444; 0.12 -> 0.1; 0.0100531 -> 0.00698132; 0.251327 -> 0.20944; 8 ->
 * 10.
 */
#include "vu0.h"
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern f32 vec_distance_xy_us(void *, void *);
extern s32 tyhrranoid_three_eyed_target_behind_post(struct Moby *, struct TyhrranoidThreeEyedVars *);
extern u8 *shape_group_table_marcadia_us;
extern s32 level_current_us;
extern s32 moby_state_entered();
extern void walker_set_params(void *, f32, f32, f32, f32);
extern s32 walker_follow_path_by_index(void *, s32);
extern s32 *map_path_table_marcadia_us[];

/* localdecomp:start func_L04_00362ED8 */
extern s32 walker_l04_follow_path(struct Moby *, s32 *);
extern void matrix_to_angles_us(void *, void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x32];
    /* 0x32 */ s16 unk_32;
} TyhrranoidThreeEyedRunPathRow;

typedef struct {
    /* 0x00 */ u8 pad_00[0x32];
    /* 0x32 */ s16 unk_32;
} TyhrranoidThreeEyedRunPathNav;


/* Picks the walker's next state after its current move ends: sets walker_set_params and a blend
 * when stuck, then returns 0 to keep going or, once the target is reached, chooses moby_set_state
 * 0xA, 0xB, 0xD or 0x12 from its fields and returns 1. */
s32 tyhrranoid_three_eyed_run_path_us(struct Moby *a0) {
    struct TyhrranoidThreeEyedVars *pv = a0->pvar;
    TyhrranoidThreeEyedRunPathRow *row;
    TyhrranoidThreeEyedRunPathNav *nav;
    if (moby_state_entered(a0) != 0) {
        walker_set_params(a0, 0.00444444455f, 0.100000009f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        if (a0->cur_seq != 3) {
            moby_anim_blend_us(a0, 3, 0, 10);
        }
    }
    if (pv->unk_4E4 != 0) {
        if (walker_l04_follow_path(a0, map_path_table_marcadia_us[pv->path_index2]) != 0 || (vec_distance_xy_us(&a0->position, &pv->target_info.position) < 6.0f && pv->unk_4A4 == 0)) {
        } else {
            return 0;
        }
        if (pv->unk_508 != 0) {
            a0->mode_flags &= ~0x100;
            matrix_to_angles_us(a0->matrix, &a0->rotation);
            pv->unk_4E4 = 0;
        }
        pv->path_index2 = -1;
        if (pv->unk_304 != -1) {
            moby_set_state(a0, 0xA, -1);
        } else if (pv->area_index_38C != -1 && (row = shape_group_table_marcadia_us + pv->area_index_38C * 0x30, row->unk_32 != 0)) {
            moby_set_state(a0, 0xA, -1);
        } else if (pv->unk_308 != 0 && pv->damage.infected == 0) {
            if (0.5f < vec_distance_xy_us(&a0->position, &pv->start_position)) {
                moby_set_state(a0, 0xA, -1);
            } else if (tyhrranoid_three_eyed_target_behind_post(a0, pv) != 0) {
                moby_set_state(a0, 0x12, -1);
            } else {
                moby_set_state(a0, 0xD, -1);
            }
        } else {
            moby_set_state(a0, 0xB, -1);
        }
        if (level_current_us == 0x10 && pv->unk_4E4 != 0) {
            moby_set_state(a0, 0xD, -1);
        }
        return 1;
    }
    if (walker_follow_path_by_index(a0, pv->path_index2) != 0 || (vec_distance_xy_us(&a0->position, &pv->target_info.position) < 6.0f && pv->unk_4A4 == 0)) {
    } else {
        return 0;
    }
    if (pv->unk_508 != 0) {
        pv->unk_4E4 = 0;
    }
    pv->path_index2 = -1;
    if (pv->unk_304 != -1) {
        moby_set_state(a0, 0xA, -1);
    } else if (pv->area_index_38C != -1 && (nav = shape_group_table_marcadia_us + pv->area_index_38C * 0x30, nav->unk_32 != 0)) {
        moby_set_state(a0, 0xA, -1);
    } else if (pv->unk_308 != 0 && pv->damage.infected == 0) {
        if (0.5f < vec_distance_xy_us(&a0->position, &pv->start_position)) {
            moby_set_state(a0, 0xA, -1);
        } else if (tyhrranoid_three_eyed_target_behind_post(a0, pv) != 0) {
            moby_set_state(a0, 0x12, -1);
        } else {
            moby_set_state(a0, 0xD, -1);
        }
    } else {
        moby_set_state(a0, 0xB, -1);
    }
    return 1;
}
/* localdecomp:end func_L04_00362ED8 */
