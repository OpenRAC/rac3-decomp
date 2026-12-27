#include "common.h"
#include "names/levels/data_24.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "names/levels/shared.h"
#include "pvars/insomniac_museum.h"
#include "structs/moby.h"
#include "structs/insomniac_museum_records.h"

/* localdecomp:start func_L24_003554A8 */
#include "vu0.h"
extern f32 vec_distance_xy(void *, void *);
extern s32 moby_is_triggered(void *);
extern s32 point_in_level_polygon(s32, s32, s32);
extern void moby_set_triggered(void *, s32);
extern u8 *moby_list_head;
__asm__(".extern D_L24_001DF528, 16");
extern u8 *shape_group_table;

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ s16 unk_30;
    /* 0x32 */ u8 pad_32[0xA];
    /* 0x3C */ s32 *unk_3C;
} WalkerFindThrowableShapeGroupTable;

__asm__(".extern D_L24_001DF1CC, 16");

/* Looks for the nearest free crate or throwable object (class 500 or 0x1663) within 20 units,
   roughly level with the walker and inside its allowed area. Claims it, stores it at pvars
   +0x2E0 and returns 1, or clears the slot and returns 0. */
s32 walker_find_throwable(struct Moby *moby) {
    struct WalkerFindThrowableVars *pvars = moby->pvar;
    struct Moby *candidate;
    u8 *best;
    f32 best_distance;
    s32 in_area;
    s32 area;
    s32 fallback_area;

    if (pvars->unk_2F0 != 0) {
        pvars->best = 0;
        return 0;
    }
    best_distance = 0.0f;
    best = 0;
    for (candidate = moby_list_head; candidate != 0; candidate = candidate->next) {
        if (vec_distance_xy(&moby->position, &candidate->position) <= 20.0f) {
            if (fabs_asm(candidate->position.z - moby->position.z) < 5.0f
                && (candidate->oclass == 0x1F4 || candidate->oclass == 0x1663) && (s16)candidate->uid != 0
                && moby_is_triggered(candidate) == 0) {
                area = pvars->area;
                do {
                    fallback_area = pvars->fallback_area;
                    if (area != -1 || fallback_area != -1) {
                        struct WalkerFindThrowableAreaEntry *area_entry = shape_group_table + area * 0x30;
                        if (area_entry->unk_30 != 0 || ((WalkerFindThrowableShapeGroupTable *)(shape_group_table + fallback_area * 0x30))->unk_30 != 0) {
                            if (fallback_area != -1) {
                                fallback_area = *((WalkerFindThrowableShapeGroupTable *)(shape_group_table + fallback_area * 0x30))->unk_3C;
                            } else {
                                fallback_area = *area_entry->unk_3C;
                            }
                            in_area = point_in_level_polygon((s32)(&candidate->position), fallback_area, 0) != 0;
                            break;
                        }
                    }
                    in_area = 1;
                } while (0);
                if (best == 0 && in_area) {
                    best = candidate;
                    best_distance = vec_distance_xy(&moby->position, best + 0x10);
                } else if (vec_distance_xy(&moby->position, &candidate->position) <= best_distance && in_area) {
                    best_distance = vec_distance_xy(&moby->position, &candidate->position);
                    best = candidate;
                }
            }
        }
    }
    if (best != 0) {
        pvars->best = best;
        moby_set_triggered(best, 1);
        return 1;
    }
    pvars->best = 0;
    return 0;
}
/* localdecomp:end func_L24_003554A8 */

/* localdecomp:start func_L24_003556A8 */
#include "vu0.h"
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);

/*
 * Probes the ground one unit ahead of the walker for a drop deeper than pvars +0x7C. Returns 0 if
 * there is none, 1 if the ground 7.5 units ahead is at most 5 units down (storing its height), and
 * 2 if it is deeper.
 */
s32 walker_check_ledge(struct Moby *moby) {
    struct WalkerCheckLedgeVars *pvars = moby->pvar;
    f32 probe[4];
    f32 step[4];
    f32 ground_z;

    *(vu0_q *)probe = *(vu0_q *)&moby->position;
    step[0] = fast_cos(moby->rotation.z);
    step[1] = fast_sin(moby->rotation.z);
    step[2] = 0.0f;
    vec_add_ab(probe, probe, step);
    ground_z = raycast_down_height_front(probe, 0, 0, 0.5f);
    if (ground_z < moby->position.z) {
        if (pvars->walker.step_down < fabs_asm(ground_z - moby->position.z)) {
            step[0] = fast_cos(moby->rotation.z) * 7.5f;
            step[1] = fast_sin(moby->rotation.z) * 7.5f;
            step[2] = 0.0f;
            vec_add_ab(probe, &moby->position, step);
            ground_z = raycast_down_height_front(probe, 0, 0, 1.0f);
            if (moby->position.z - 5.0f < ground_z) {
                pvars->ground_z = ground_z;
                return 1;
            }
            return 2;
        }
    }
    return 0;
}
/* localdecomp:end func_L24_003556A8 */
