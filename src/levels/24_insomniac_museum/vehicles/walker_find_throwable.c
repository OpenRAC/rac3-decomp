#include "common.h"
#include "names/levels/data_24.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L24_003554A8 */
#include "vu0.h"
extern f32 vec_distance_xy(void *, void *);
extern s32 moby_is_triggered(void *);
extern s32 point_in_level_polygon(s32, s32, s32);
extern void moby_set_triggered(void *, s32);
extern u8 *moby_list_head;
__asm__(".extern D_L24_001DF528, 16");
extern u8 *shape_group_table;
__asm__(".extern D_L24_001DF1CC, 16");

/* Looks for the nearest free crate or throwable object (class 500 or 0x1663) within 20 units,
   roughly level with the walker and inside its allowed area. Claims it, stores it at pvars
   +0x2E0 and returns 1, or clears the slot and returns 0. */
s32 walker_find_throwable(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *candidate;
    u8 *best;
    f32 best_distance;
    s32 in_area;
    s32 area;
    s32 fallback_area;

    if (*(s32 *)(pvars + 0x2F0) != 0) {
        *(u8 **)(pvars + 0x2E0) = 0;
        return 0;
    }
    best_distance = 0.0f;
    best = 0;
    for (candidate = moby_list_head; candidate != 0; candidate = *(u8 **)(candidate + 0x28)) {
        if (vec_distance_xy(moby + 0x10, candidate + 0x10) <= 20.0f) {
            if (fabs_asm(*(f32 *)(candidate + 0x18) - *(f32 *)(moby + 0x18)) < 5.0f
                && (*(s16 *)(candidate + 0xAA) == 0x1F4 || *(s16 *)(candidate + 0xAA) == 0x1663) && *(s16 *)(candidate + 0xB2) != 0
                && moby_is_triggered(candidate) == 0) {
                area = *(s32 *)(pvars + 0x2C0);
                do {
                    fallback_area = *(s32 *)(pvars + 0x2F8);
                    if (area != -1 || fallback_area != -1) {
                        u8 *area_entry = shape_group_table + area * 0x30;
                        if (*(s16 *)(area_entry + 0x30) != 0 || *(s16 *)(shape_group_table + fallback_area * 0x30 + 0x30) != 0) {
                            if (fallback_area != -1) {
                                fallback_area = **(s32 **)(shape_group_table + fallback_area * 0x30 + 0x3C);
                            } else {
                                fallback_area = **(s32 **)(area_entry + 0x3C);
                            }
                            in_area = point_in_level_polygon((s32)(candidate + 0x10), fallback_area, 0) != 0;
                            break;
                        }
                    }
                    in_area = 1;
                } while (0);
                if (best == 0 && in_area) {
                    best = candidate;
                    best_distance = vec_distance_xy(moby + 0x10, best + 0x10);
                } else if (vec_distance_xy(moby + 0x10, candidate + 0x10) <= best_distance && in_area) {
                    best_distance = vec_distance_xy(moby + 0x10, candidate + 0x10);
                    best = candidate;
                }
            }
        }
    }
    if (best != 0) {
        *(u8 **)(pvars + 0x2E0) = best;
        moby_set_triggered(best, 1);
        return 1;
    }
    *(u8 **)(pvars + 0x2E0) = 0;
    return 0;
}
/* localdecomp:end func_L24_003554A8 */

/* localdecomp:start func_L24_003556A8 */
#include "vu0.h"
typedef int u128_t __attribute__((mode(TI)));
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);

/* Probes the ground one unit ahead of the walker for a drop deeper than pvars +0x7C. Returns 0
   if there is none, 1 if the ground 7.5 units ahead is at most 5 units down (storing its height
   at +0x308), and 2 if it is deeper. */
s32 walker_check_ledge(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 probe[4];
    f32 step[4];
    f32 ground_z;

    *(u128_t *)probe = *(u128_t *)(moby + 0x10);
    step[0] = fast_cos(*(f32 *)(moby + 0xF8));
    step[1] = fast_sin(*(f32 *)(moby + 0xF8));
    step[2] = 0.0f;
    vec_add_ab(probe, probe, step);
    ground_z = raycast_down_height_front(probe, 0, 0, 0.5f);
    if (ground_z < *(f32 *)(moby + 0x18)) {
        if (*(f32 *)(pvars + 0x7C) < fabs_asm(ground_z - *(f32 *)(moby + 0x18))) {
            step[0] = fast_cos(*(f32 *)(moby + 0xF8)) * 7.5f;
            step[1] = fast_sin(*(f32 *)(moby + 0xF8)) * 7.5f;
            step[2] = 0.0f;
            vec_add_ab(probe, moby + 0x10, step);
            ground_z = raycast_down_height_front(probe, 0, 0, 1.0f);
            if (*(f32 *)(moby + 0x18) - 5.0f < ground_z) {
                *(f32 *)(pvars + 0x308) = ground_z;
                return 1;
            }
            return 2;
        }
    }
    return 0;
}
/* localdecomp:end func_L24_003556A8 */
